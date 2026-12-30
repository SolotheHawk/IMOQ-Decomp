// regs [-a] [-n LOCAL] SYMBOL RETAIL.txt [NAME=REG...] -- COMPILE COMMAND
// How the compiler gives out one function's registers, beside retail's: run by tools/scripts/regs.
//
// The compile runs under ptrace with hardware breakpoints at the entry and the end of the coloring routine of
// mwccps2.exe 3.0.1 (020123), and where merged copies are applied. There the tool reads the interference graph: a node for
// each variable, with its number, neighbours, cost and register. The compiler orders the nodes (0x4aed10) and colors them (0x4af040) so:
//   - it goes over the nodes by ascending number and takes out each that has fewer than K neighbours left, pass after
//     pass, until a pass takes out none; then it takes out the one with the lowest cost / neighbours left, and goes on;
//   - the node taken out last is colored first. Each gets the lowest free register of those in use so far; when none is
//     free, the next callee-saved one (s0, s1, ...) is added.
// The tool replays both and says so if the result isn't the compiler's own. The replay then answers the question a
// register wall asks: which local, given another number, would put every recorded local where retail has it?
// RETAIL.txt: "name<TAB>register" lines, from retail's debug info. REGS_RECORDS=1 also prints what our own debug info should
// record for each local, a check on the reading of the merges. Work on the compiler's own data only: reads, no writes.
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ptrace.h>
#include <sys/user.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

enum
{
    COLOR_ENTRY = 0x4af040,   // argument: the first node of the order
    MERGE_APPLY = 0x4a6f90,   // a round of merged copies is about to be written into the instructions
    COLOR_END = 0x4af1be,     // every node colored, the graph still there
    CLASS = 0x57e036,         // the register class being colored (signed char)
    FUNCTION = 0x57b6bc,      // the function's object; +0x30: its name's record
    NODES = 0x57c778,         // the nodes, 30 bytes each, by number
    NODE_NUM = 0x57caa4,      // [class] how many
    REG_NUM = 0x57c704,       // [class] registers, the numbers below the first variable's
    RESERVED = 0x56ced0,      // [class][32] registers never given out
    SCRATCH = 0x56b100,       // [class][32] the caller-saved ones
    SCRATCH_NUM = 0x57b67c,   // [class]
    SAVED = 0x56b518,         // [class][32] the callee-saved ones, in the order they are added
    SAVED_NUM = 0x57c724,     // [class]
    SAVED_USED = 0x565b68,    // how many a function starts with (short)
    MERGED = 0x5535e8,        // points to: [number] the variable a copy was merged into (short)
    COST_80 = 0x53cfe8,       // the cost of nodes with flag 0x80, and with 0x400 (float)
    COST_400 = 0x53cfec,
    LOCALS_A = 0x57caa0,      // the function's variables, two lists
    LOCALS_B = 0x57c904,
    BLOCKS = 0x57c750,        // the function's blocks, with their instructions
    F_PAIR = 0x200, F_80 = 0x80, F_400 = 0x400,
    INT = 0, MAXCLASS = 7, NONE = -1
};

typedef struct
{
    int num, cost, flags, degree, reg, fixed, in;   // fixed: the register of a node that isn't in the order
    int left, place, pass, spill;                   // of the replay
    int *adj, adjNum;
    int line, defs;
    char name[96];
} Node;

typedef struct { char name[80]; int num, node; } Local;    // its own number, and the variable it was merged into

typedef struct
{
    Local *local;
    int localNum;
    int valid, n, k, regNum, usedAtStart;
    Node *node;
    int *order, orderNum;       // the compiler's own, first colored first
    int *seq, seqNum;           // the numbers it went over, ascending
    int scratch[32], scratchNum, saved[32], savedNum;
    unsigned char reserved[32];
    long double cost80, cost400;
} Graph;

typedef struct { char name[96], reg[16]; int used; } Want;

static int memFd;
static Graph graph[MAXCLASS];
static Want want[1024];
static int wantNum;
static const char *const intNames[32] = {
    "zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
    "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra" };

static void Die( const char *what )
{
    fprintf( stderr, "regs: %s\n", what );
    exit( 2 );
}

static void *Alloc( size_t n )
{
    void *p = calloc( 1, n ? n : 1 );

    if ( !p )
    {
        Die( "out of memory" );
    }
    return p;
}

static int Read( uint32_t addr, void *to, size_t n )
{
    memset( to, 0, n );
    return pread( memFd, to, n, addr ) == (ssize_t)n;
}

static uint32_t U32( uint32_t addr ) { uint32_t v; Read( addr, &v, 4 ); return v; }
static int S16( uint32_t addr ) { int16_t v; Read( addr, &v, 2 ); return v; }
static int S8( uint32_t addr ) { signed char v; Read( addr, &v, 1 ); return v; }

static void ReadName( uint32_t record, char *to, size_t size )
{
    Read( record + 0xa, to, size - 1 );
    to[size - 1] = 0;
    for ( char *p = to; *p; p++ )
    {
        if ( *p < 32 || *p > 126 )
        {
            *p = 0;
            break;
        }
    }
}

static const char *RegName( int cls, int reg )
{
    static char buf[4][16];
    static int turn;

    if ( reg < 0 )
    {
        return "stack";
    }
    if ( cls == INT && reg < 32 )
    {
        return intNames[reg];
    }
    turn = ( turn + 1 ) % 4;
    snprintf( buf[turn], sizeof( buf[turn] ), "$f%d", reg );
    return buf[turn];
}

// ---- reading the compiler's graph

static int merged[MAXCLASS][32768];         // by number: the variable its copies were merged into, over all the rounds

// one round's merges, added to those of the rounds before
static void AddMerges( int cls, int n )
{
    uint32_t table = U32( MERGED );
    int16_t *to;

    if ( n <= 0 || n > 32768 )
    {
        return;
    }
    to = Alloc( n * sizeof( *to ) );
    Read( table, to, n * sizeof( *to ) );
    for ( int v = 0; v < n; v++ )
    {
        int w = merged[cls][v];
        for ( int i = 0; i < 1000 && w >= 0 && w < n && to[w] != w && to[w] >= 0; i++ )
        {
            w = to[w];
        }
        merged[cls][v] = w;
    }
    free( to );
}

static void AddName( Node *node, const char *name )
{
    size_t n = strlen( node->name );

    snprintf( node->name + n, sizeof( node->name ) - n, "%s%s", n ? "," : "", name );
}

static void ReadLocals( Graph *g, int cls, uint32_t list )
{
    for ( uint32_t l = U32( list ); l; l = U32( l ) )
    {
        uint32_t o = U32( l + 4 ), r = U32( o + 0x28 );
        char name[80];
        int v;

        if ( S8( o + 2 ) != 1 || !r || S8( r + 0x2f ) != cls )
        {
            continue;
        }
        v = S16( r + 0x30 );
        if ( v < g->regNum || v >= g->n )
        {
            continue;
        }
        ReadName( U32( o + 8 ), name, sizeof( name ) );
        if ( name[0] )
        {
            AddName( &g->node[merged[cls][v]], name );
            g->local = realloc( g->local, ( g->localNum + 1 ) * sizeof( Local ) );
            if ( !g->local )
            {
                Die( "out of memory" );
            }
            snprintf( g->local[g->localNum].name, sizeof( name ), "%s", name );
            g->local[g->localNum].num = v;
            g->local[g->localNum++].node = merged[cls][v];
        }
    }
}

static void ReadLines( Graph *g, int cls )
{
    for ( uint32_t b = U32( BLOCKS ); b; b = U32( b ) )
    {
        for ( uint32_t p = U32( b + 0x14 ); p; p = U32( p ) )
        {
            int line = U32( p + 0x18 ), n = S16( p + 0x22 );
            for ( int i = 0; i < n && i < 64; i++ )
            {
                unsigned char op[6];
                Read( p + 0x34 + i * 0x16, op, sizeof( op ) );
                int v = (int16_t)( op[4] | op[5] << 8 );
                if ( op[0] == 0 && (signed char)op[1] == cls && ( op[2] & 2 ) && v >= g->regNum && v < g->n )
                {
                    Node *d = &g->node[merged[cls][v]];
                    if ( !d->defs++ )
                    {
                        d->line = line;
                    }
                }
            }
        }
    }
}

static void ReadGraph( int cls, const int *order, int orderNum )
{
    Graph *g = &graph[cls];
    uint32_t base = U32( NODES );
    float f;

    memset( g, 0, sizeof( *g ) );
    g->n = U32( NODE_NUM + cls * 4 );
    g->regNum = U32( REG_NUM + cls * 4 );
    if ( g->n <= 0 || g->n > 32767 || g->regNum <= 0 || g->regNum > 32 )
    {
        return;
    }
    g->node = Alloc( g->n * sizeof( Node ) );
    g->seq = Alloc( g->n * sizeof( int ) );
    g->order = Alloc( ( orderNum + 1 ) * sizeof( int ) );
    memcpy( g->order, order, orderNum * sizeof( int ) );
    g->orderNum = orderNum;
    for ( int i = 0; i < orderNum; i++ )
    {
        g->node[order[i]].in = 1;
    }
    for ( int i = 0; i < g->n; i++ )
    {
        Node *d = &g->node[i];
        unsigned char raw[30];
        uint32_t e;
        int room = 0;

        Read( base + i * 30, raw, sizeof( raw ) );
        d->num = i;
        memcpy( &d->cost, raw + 0xc, 4 );
        d->reg = (int16_t)( raw[0x12] | raw[0x13] << 8 );
        d->flags = raw[0x14] | raw[0x15] << 8;
        d->degree = (int16_t)( raw[0x18] | raw[0x19] << 8 );
        d->fixed = d->in ? NONE : d->reg;
        memcpy( &e, raw + 0x1a, 4 );
        while ( e )
        {
            struct { uint32_t head, nextLow, nextHigh; int16_t low, high; } edge;
            if ( !Read( e, &edge, sizeof( edge ) ) || d->adjNum > g->n )
            {
                Die( "the graph doesn't read as expected: another compiler build?" );
            }
            if ( d->adjNum == room )
            {
                room = room ? room * 2 : 16;
                d->adj = realloc( d->adj, room * sizeof( int ) );
                if ( !d->adj )
                {
                    Die( "out of memory" );
                }
            }
            d->adj[d->adjNum++] = i < edge.high ? edge.high : edge.low;
            e = i < edge.high ? edge.nextLow : edge.nextHigh;
        }
    }
    for ( int i = g->regNum; i < g->n; i++ )
    {
        if ( g->node[i].in )
        {
            g->seq[g->seqNum++] = i;
        }
    }
    Read( RESERVED + cls * 32, g->reserved, 32 );
    for ( int i = 0; i < g->regNum; i++ )
    {
        g->k += !g->reserved[i];
    }
    g->scratchNum = U32( SCRATCH_NUM + cls * 4 );
    g->savedNum = U32( SAVED_NUM + cls * 4 );
    if ( g->scratchNum < 0 || g->scratchNum > 32 || g->savedNum < 0 || g->savedNum > 32 )
    {
        Die( "the register tables don't read as expected" );
    }
    for ( int i = 0; i < 32; i++ )
    {
        g->scratch[i] = U32( SCRATCH + ( cls * 32 + i ) * 4 );
        g->saved[i] = U32( SAVED + ( cls * 32 + i ) * 4 );
    }
    g->usedAtStart = S16( SAVED_USED );
    Read( COST_80, &f, 4 );
    g->cost80 = f;
    Read( COST_400, &f, 4 );
    g->cost400 = f;
    ReadLocals( g, cls, LOCALS_A );
    ReadLocals( g, cls, LOCALS_B );
    ReadLines( g, cls );
    g->valid = 1;
}

static void SetBreaks( pid_t pid )
{
    unsigned long control = 1 | 1 << 2 | 1 << 4;     // three execution breakpoints, one byte each

    if ( ptrace( PTRACE_POKEUSER, pid, offsetof( struct user, u_debugreg[0] ), COLOR_ENTRY ) ||
         ptrace( PTRACE_POKEUSER, pid, offsetof( struct user, u_debugreg[1] ), COLOR_END ) ||
         ptrace( PTRACE_POKEUSER, pid, offsetof( struct user, u_debugreg[2] ), MERGE_APPLY ) ||
         ptrace( PTRACE_POKEUSER, pid, offsetof( struct user, u_debugreg[7] ), control ) )
    {
        Die( "no hardware breakpoints here" );
    }
}

static int CompilesNow( const char *symbol )
{
    uint32_t f = U32( FUNCTION ), record = f ? U32( f + 0x30 ) : 0;
    char name[512] = "";

    if ( record )
    {
        ReadName( record, name, sizeof( name ) );
    }
    return !strcmp( name, symbol ) && S8( CLASS ) >= 0 && S8( CLASS ) < MAXCLASS;
}

static int RunCompiler( char **cmd, const char *symbol )
{
    pid_t pid;
    int status, cls = NONE, *order = 0, orderNum = 0, stops = 0;
    char path[64];

    for ( int c = 0; c < MAXCLASS; c++ )
    {
        for ( int v = 0; v < 32768; v++ )
        {
            merged[c][v] = v;
        }
    }
    pid = fork();
    if ( pid < 0 )
    {
        Die( "fork failed" );
    }
    if ( pid == 0 )
    {
        int null = open( "/dev/null", O_RDWR );
        dup2( null, 0 );
        dup2( null, 1 );
        dup2( null, 2 );
        ptrace( PTRACE_TRACEME, 0, 0, 0 );
        execvp( cmd[0], cmd );
        _exit( 127 );
    }
    if ( waitpid( pid, &status, 0 ) != pid || !WIFSTOPPED( status ) )
    {
        Die( "the compiler didn't start" );
    }
    ptrace( PTRACE_SETOPTIONS, pid, 0, PTRACE_O_EXITKILL );
    snprintf( path, sizeof( path ), "/proc/%d/mem", (int)pid );
    memFd = open( path, O_RDONLY );
    if ( memFd < 0 )
    {
        Die( "can't read the compiler's memory" );
    }
    SetBreaks( pid );
    ptrace( PTRACE_CONT, pid, 0, 0 );
    while ( waitpid( pid, &status, 0 ) == pid && WIFSTOPPED( status ) )
    {
        int sig = WSTOPSIG( status );
        struct user_regs_struct r;

        ptrace( PTRACE_GETREGS, pid, 0, &r );
        if ( sig == SIGTRAP && r.rip == COLOR_ENTRY )
        {
            stops++;
            cls = NONE;
            if ( CompilesNow( symbol ) )
            {
                uint32_t base = U32( NODES );
                cls = S8( CLASS );
                order = realloc( order, ( U32( NODE_NUM + cls * 4 ) + 1 ) * sizeof( int ) );
                orderNum = 0;
                for ( uint32_t n = U32( (uint32_t)r.rsp + 4 ); n && orderNum < (int)U32( NODE_NUM + cls * 4 ); n = U32( n ) )
                {
                    order[orderNum++] = ( n - base ) / 30;
                }
            }
        }
        else if ( sig == SIGTRAP && r.rip == MERGE_APPLY )
        {
            if ( CompilesNow( symbol ) )
            {
                AddMerges( S8( CLASS ), U32( NODE_NUM + S8( CLASS ) * 4 ) );
            }
        }
        else if ( sig == SIGTRAP && r.rip == COLOR_END && cls != NONE )
        {
            ReadGraph( cls, order, orderNum );   // a function that spills is colored again: the last time counts
            cls = NONE;
        }
        if ( sig == SIGTRAP )
        {
            ptrace( PTRACE_POKEUSER, pid, offsetof( struct user, u_debugreg[6] ), 0 );
            r.eflags |= 0x10000;                 // go on past the breakpoint
            ptrace( PTRACE_SETREGS, pid, 0, &r );
            sig = 0;
        }
        ptrace( PTRACE_CONT, pid, 0, sig );
    }
    free( order );
    if ( !stops )
    {
        Die( "the compiler never reached its register allocator (a compile error, or another build)" );
    }
    return WIFEXITED( status ) ? WEXITSTATUS( status ) : 1;
}

// ---- the replay

static int *stack, *leftOver, *simReg;

static void TakeOut( Graph *g, Node *d, int pass, int spill, int *stackNum )
{
    for ( int i = 0; i < d->adjNum; i++ )
    {
        Node *o = &g->node[d->adj[i]];
        o->left -= ( ( d->flags | o->flags ) & F_PAIR ) ? 2 : 1;
    }
    d->pass = pass;
    d->spill = spill;
    d->place = 1;
    stack[( *stackNum )++] = d->num;
}

// the registers the compiler would give if it went over the nodes in the order of seq; into simReg, by node
static int Replay( Graph *g, const int *seq )
{
    int stackNum = 0, pass = 1, used = g->usedAtStart;
    uint32_t mask = 0;

    for ( int i = 0; i < g->n; i++ )
    {
        g->node[i].left = g->node[i].degree;
        g->node[i].place = 0;
        simReg[i] = g->node[i].fixed;
    }
    for ( ;; )
    {
        int removed, rest;
        do
        {
            removed = rest = 0;
            for ( int i = 0; i < g->seqNum; i++ )
            {
                Node *d = &g->node[seq[i]];
                if ( d->place )
                {
                    continue;
                }
                if ( d->left < g->k )
                {
                    TakeOut( g, d, pass, 0, &stackNum );
                    removed = 1;
                }
                else
                {
                    leftOver[rest++] = d->num;
                }
            }
            pass++;
        } while ( removed );
        if ( !rest )
        {
            break;
        }
        Node *best = 0;
        long double bestCost = 0;
        while ( rest-- )      // the compiler's list has the last one first
        {
            Node *d = &g->node[leftOver[rest]];
            long double c = d->flags & F_80 ? g->cost80 : d->flags & F_400 ? g->cost400 : (long double)d->cost / d->left;
            if ( !best || c < bestCost )
            {
                best = d;
                bestCost = c;
            }
        }
        TakeOut( g, best, pass, 1, &stackNum );
    }
    for ( int i = 0; i < g->scratchNum; i++ )
    {
        if ( !g->reserved[g->scratch[i]] )
        {
            mask |= 1u << g->scratch[i];
        }
    }
    for ( int s = stackNum - 1; s >= 0; s-- )
    {
        Node *d = &g->node[stack[s]];
        for ( ;; )
        {
            uint32_t is_free = mask;
            for ( int i = 0; i < d->adjNum; i++ )
            {
                int o = d->adj[i];
                if ( simReg[o] != NONE )
                {
                    is_free &= ~( ( g->node[o].flags & F_PAIR ? 3u : 1u ) << simReg[o] );
                }
            }
            for ( int r = 0; r < g->regNum; r += d->flags & F_PAIR ? 2 : 1 )
            {
                uint32_t bits = ( d->flags & F_PAIR ? 3u : 1u ) << r;
                if ( ( is_free & bits ) == bits )
                {
                    simReg[d->num] = r;
                    break;
                }
            }
            if ( simReg[d->num] != NONE || used >= g->savedNum )
            {
                break;
            }
            mask |= 1u << g->saved[used++];
        }
    }
    return stackNum;
}

// ---- comparing with retail

typedef struct { int node, reg, local; } Goal;      // the register retail has a node in; local: which one (NONE: given as #N)

static Goal goal[1024];
static int goalNum;

static int RegNumber( int cls, const char *s )
{
    if ( cls != INT )
    {
        return !strncmp( s, "$f", 2 ) ? atoi( s + 2 ) : !strncmp( s, "f", 1 ) && s[1] >= '0' && s[1] <= '9' ? atoi( s + 1 ) : NONE;
    }
    for ( int i = 0; i < 32; i++ )
    {
        if ( !strcmp( s, intNames[i] ) )
        {
            return i;
        }
    }
    return !strcmp( s, "s8" ) ? 30 : NONE;
}

// A local merged into another variable leaves a node nobody uses, which gets the first free register: the v0 of the debug info
static int IsMerged( Graph *g, int local ) { return local != NONE && g->local[local].num != g->local[local].node; }

// what our debug info records for a local
static int Recorded( Graph *g, int local ) { return IsMerged( g, local ) ? 2 : g->node[g->local[local].node].reg; }

static void AddGoal( Want *w, int node, int reg, int local )
{
    if ( goalNum < 1024 )
    {
        w->used = 1;
        goal[goalNum].node = node;
        goal[goalNum].local = local;
        goal[goalNum++].reg = reg;
    }
}

// retail's register for each local. A name several locals have: first the pairs that agree, then the others in order
static void FindGoals( Graph *g, int cls )
{
    char *taken = Alloc( g->localNum );

    goalNum = 0;
    for ( int i = 0; i < wantNum; i++ )
    {
        want[i].used = 0;
    }
    for ( int round = 0; round < 2; round++ )
    {
        for ( int i = 0; i < wantNum; i++ )
        {
            int reg = RegNumber( cls, want[i].reg );
            if ( reg == NONE )
            {
                continue;
            }
            if ( want[i].name[0] == '#' && !want[i].used && atoi( want[i].name + 1 ) > 0 && atoi( want[i].name + 1 ) < g->n )
            {
                AddGoal( &want[i], atoi( want[i].name + 1 ), reg, NONE );
            }
            for ( int k = 0; k < g->localNum && !want[i].used; k++ )
            {
                if ( !taken[k] && !strcmp( g->local[k].name, want[i].name ) && ( round || Recorded( g, k ) == reg ) )
                {
                    taken[k] = 1;
                    AddGoal( &want[i], g->local[k].node, reg, k );
                }
            }
        }
    }
    free( taken );
}

// recorded in v0 by retail: merged into another variable, whose register isn't recorded (or really in v0, as ours is)
static int Unknown( Graph *g, int cls, const Goal *o )
{
    return cls == INT && o->reg == 2 && o->local != NONE && ( IsMerged( g, o->local ) || g->node[o->node].reg != 2 );
}

static int Score( Graph *g, int cls )
{
    int bad = 0;

    for ( int i = 0; i < goalNum; i++ )
    {
        bad += !Unknown( g, cls, &goal[i] ) && simReg[goal[i].node] != goal[i].reg;
    }
    return bad;
}

static const char *Label( Graph *g, int num )
{
    static char buf[4][160];
    static int turn;
    Node *d = &g->node[num];

    turn = ( turn + 1 ) % 4;
    if ( d->name[0] )
    {
        snprintf( buf[turn], sizeof( buf[turn] ), "%s (#%d)", d->name, num );
    }
    else
    {
        snprintf( buf[turn], sizeof( buf[turn] ), "#%d (line %d)", num, d->line );
    }
    return buf[turn];
}

// seq with the node at place from moved so that it stands before what was at place to
static void Move( const int *seq, int n, int from, int to, int *out )
{
    int k = 0;

    for ( int i = 0; i <= n; i++ )
    {
        if ( i == to )
        {
            out[k++] = seq[from];
        }
        if ( i < n && i != from )
        {
            out[k++] = seq[i];
        }
    }
}

static double Seconds( void )
{
    struct timespec t;

    clock_gettime( CLOCK_MONOTONIC, &t );
    return t.tv_sec + t.tv_nsec / 1e9;
}

static int PrintPlace( Graph *g, const int *seq, int who, int from, int to )
{
    printf( "  %s ", Label( g, who ) );
    if ( from == 0 )
    {
        printf( "before %s\n", Label( g, seq[to] ) );
    }
    else if ( to >= g->seqNum )
    {
        printf( "after %s\n", Label( g, seq[from - 1] ) );
    }
    else
    {
        printf( "after %s and before %s\n", Label( g, seq[from - 1] ), Label( g, seq[to] ) );
    }
    return 1;
}

// one node's cost (its uses, times their loops' weight) or neighbour count changed: the smallest change each way that
// puts every local where retail has it. Costs count only where the graph is full (pass with !)
static int SearchWeights( Graph *g, int cls, double end )
{
    int found = 0;

    printf( "uses or neighbours changed (the least change; a use counts 2, a store 1, more in a loop):\n" );
    for ( int k = 0; k < g->seqNum; k++ )
    {
        Node *d = &g->node[g->seq[k]];
        if ( !d->name[0] )
        {
            continue;
        }
        for ( int what = 0; what < 2; what++ )
        {
            int *field = what ? &d->degree : &d->cost, was = *field, limit = what ? 20 : was + 200;
            for ( int sign = -1; sign <= 1; sign += 2 )
            {
                for ( int by = 1; by <= limit && was + sign * by >= 0 && Seconds() < end; by++ )
                {
                    // costs far away move in larger steps
                    if ( !what && by > 40 && by % 8 )
                    {
                        continue;
                    }
                    *field = was + sign * by;
                    Replay( g, g->seq );
                    if ( Score( g, cls ) == 0 )
                    {
                        printf( "  %s: %s %d to %d\n", Label( g, d->num ), what ? "neighbours" : "cost", was, *field );
                        found++;
                        break;
                    }
                }
                *field = was;
            }
        }
    }
    if ( !found )
    {
        printf( "  none\n" );
    }
    return found;
}

static void Search( Graph *g, int cls )
{
    int *a = Alloc( ( g->seqNum + 1 ) * sizeof( int ) ), *b = Alloc( ( g->seqNum + 1 ) * sizeof( int ) );
    int *named = Alloc( g->seqNum * sizeof( int ) ), namedNum = 0, found = 0, startBad, best, bestAt = 0, bestTo = 0, tried = 0;
    double end = Seconds() + 40;

    Replay( g, g->seq );
    startBad = best = Score( g, cls );
    if ( !startBad )
    {
        printf( "every recorded local whose register retail shows sits where retail has it\n" );
        goto done;
    }
    for ( int i = 0; i < g->seqNum; i++ )
    {
        if ( g->node[g->seq[i]].name[0] )
        {
            named[namedNum++] = i;
        }
    }
    // one local with another number; a run of places that all do is one answer
    printf( "one number changed (which local, and its new place among the numbers):\n" );
    for ( int x = 0; x < namedNum; x++ )
    {
        int run = NONE;
        for ( int to = 0; to <= g->seqNum + 1; to++ )
        {
            int ok = 0;
            if ( to <= g->seqNum && Seconds() < end )
            {
                Move( g->seq, g->seqNum, named[x], to, a );
                Replay( g, a );
                int bad = Score( g, cls );
                tried++;
                ok = bad == 0;
                if ( bad < best )
                {
                    best = bad;
                    bestAt = named[x];
                    bestTo = to;
                }
            }
            if ( ok && run == NONE )
            {
                run = to;
            }
            if ( !ok && run != NONE )
            {
                found += PrintPlace( g, g->seq, g->seq[named[x]], run, to - 1 );
                run = NONE;
            }
        }
    }
    int single = found;
    if ( !found )
    {
        printf( "  none gives all of retail's registers" );
        if ( best < startBad )
        {
            printf( "; the nearest, %d of %d still elsewhere:\n", best, startBad );
            PrintPlace( g, g->seq, g->seq[bestAt], bestTo, bestTo );
        }
        else
        {
            printf( ", or even one more\n" );
        }
    }
    if ( !SearchWeights( g, cls, end ) && !single )
    {
        // two locals, each before the first number, after the last, or next to another local
        printf( "two numbers changed:\n" );
        for ( int x = 0; x < namedNum && found < 8; x++ )
        {
            for ( int tx = -1; tx <= namedNum && found < 8; tx++ )
            {
                int toX = tx < 0 ? 0 : tx == namedNum ? g->seqNum : named[tx];
                Move( g->seq, g->seqNum, named[x], toX, a );
                for ( int y = x + 1; y < namedNum && found < 8; y++ )
                {
                    int at = 0;
                    while ( a[at] != g->seq[named[y]] )
                    {
                        at++;
                    }
                    for ( int ty = -1; ty <= namedNum && found < 8 && Seconds() < end; ty++ )
                    {
                        int toY = 0;
                        if ( ty == namedNum )
                        {
                            toY = g->seqNum;
                        }
                        else if ( ty >= 0 )
                        {
                            while ( a[toY] != g->seq[named[ty]] )
                            {
                                toY++;
                            }
                        }
                        Move( a, g->seqNum, at, toY, b );
                        Replay( g, b );
                        tried++;
                        if ( Score( g, cls ) == 0 )
                        {
                            printf( "  %s %s%s, %s %s%s\n", Label( g, g->seq[named[x]] ), tx < 0 ? "first" : tx == namedNum ? "last" : "before ",
                                    tx < 0 || tx == namedNum ? "" : Label( g, g->seq[named[tx]] ), Label( g, g->seq[named[y]] ),
                                    ty < 0 ? "first" : ty == namedNum ? "last" : "before ", ty < 0 || ty == namedNum ? "" : Label( g, g->seq[named[ty]] ) );
                            found++;
                        }
                    }
                }
            }
        }
        if ( !found )
        {
            printf( "  none\n" );
        }
    }
    printf( "%d orders tried%s\n", tried, Seconds() >= end ? "; stopped after 40 seconds" : "" );
done:
    free( a );
    free( b );
    free( named );
}

// The record says whether retail's local was merged into a variable with a lower number: set straight from an inline's result,
// a ?: or an expression the compiler keeps (the variables named @N, and those without a name), or from a parameter
static void Hints( Graph *g, int cls )
{
    for ( int i = 0; cls == INT && i < goalNum; i++ )
    {
        const Goal *o = &goal[i];
        const char *name = o->local == NONE ? "" : g->local[o->local].name;

        if ( o->reg != 2 && IsMerged( g, o->local ) )
        {
            printf( "hint: %s is merged into %s here. Retail records it in %s, a variable of its own: NOT set straight\n"
                    "      from an inline's result, a ?:, a kept expression or a parameter\n",
                    name, Label( g, o->node ), RegName( cls, o->reg ) );
        }
        else if ( o->reg == 2 && o->local != NONE && !IsMerged( g, o->local ) && g->node[o->node].reg != 2 )
        {
            printf( "hint: %s is a variable of its own here. Retail records it in v0: set straight from an inline's result,\n"
                    "      a ?:, a kept expression or a parameter\n", name );
        }
    }
}

// what is alive beside a variable (its name, or #N): the first set at which line, and its register
static int Neighbours( Graph *g, int cls, const char *who )
{
    int found = 0;

    for ( int i = 0; i < g->seqNum; i++ )
    {
        Node *d = &g->node[g->seq[i]];
        int mine = who[0] == '#' && atoi( who + 1 ) == d->num;

        for ( int j = 0; j < g->localNum; j++ )
        {
            mine |= g->local[j].node == d->num && !strcmp( g->local[j].name, who );
        }
        if ( !mine )
        {
            continue;
        }
        found = 1;
        printf( "neighbours of %s: %d (the register names are the machine's own)\n", Label( g, d->num ), d->degree );
        for ( int j = 0; j < d->adjNum; j++ )
        {
            Node *o = &g->node[d->adj[j]];
            if ( o->num < g->regNum )
            {
                printf( "  %s\n", RegName( cls, o->num ) );
            }
            else
            {
                printf( "  %-6s %s", RegName( cls, o->reg ), Label( g, o->num ) );
                printf( o->name[0] && o->line > 0 ? " (line %d)\n" : "\n", o->line );
            }
        }
    }
    return found;
}

static void Report( int cls, int all, const char *who )
{
    Graph *g = &graph[cls];
    int differs = 0, shown = 0;

    stack = Alloc( g->n * sizeof( int ) );
    leftOver = Alloc( g->n * sizeof( int ) );
    simReg = Alloc( g->n * sizeof( int ) );
    FindGoals( g, cls );
    int taken = Replay( g, g->seq );
    int same = taken == g->orderNum;
    for ( int i = 0; same && i < taken; i++ )
    {
        same = stack[taken - 1 - i] == g->order[i];
    }
    for ( int i = 0; i < g->n; i++ )
    {
        differs += g->node[i].in && simReg[i] != g->node[i].reg;
    }
    printf( "%s registers: %d variables, %d registers to give out\n", cls == INT ? "integer" : "float", g->seqNum, g->k );
    printf( "  %-6s %-8s %-6s %-5s %-10s %-6s %s\n", "ours", "retail", "number", "pass", "neighbours", "cost", "local (first set at line)" );
    for ( int i = 0; i < g->orderNum; i++ )
    {
        Node *d = &g->node[g->order[i]];
        const Goal *o = 0;
        char retail[24] = "";

        for ( int j = 0; j < goalNum; j++ )
        {
            if ( goal[j].node == d->num )
            {
                o = &goal[j];
            }
        }
        if ( o )
        {
            snprintf( retail, sizeof( retail ), "%s%s", RegName( cls, o->reg ), Unknown( g, cls, o ) ? "?" : "" );
        }
        if ( !all && !d->name[0] && !o )
        {
            continue;
        }
        shown++;
        printf( "%s %-6s %-8s %-6d %d%-4s %-10d %-6d %s", o && !Unknown( g, cls, o ) && o->reg != d->reg ? "*" : " ", RegName( cls, d->reg ), retail,
                d->num, d->pass, d->spill ? "!" : "", d->degree, d->cost, d->name[0] ? d->name : "-" );
        printf( d->line > 0 ? " (%d)\n" : "\n", d->line );
    }
    printf( "  (%d of %d shown, first served first; pass: when it was taken out, ! as the cheapest of a full graph; v0?: retail set it\n"
            "  from an inline's result, its register isn't recorded)\n", shown, g->orderNum );
    if ( !same || differs )
    {
        printf( "the replay does NOT agree with the compiler (order %s, %d registers differ): no search\n", same ? "same" : "differs", differs );
        return;
    }
    if ( getenv( "REGS_RECORDS" ) )
    {
        for ( int i = 0; i < g->localNum; i++ )
        {
            printf( "record %s %s\n", g->local[i].name, RegName( cls, Recorded( g, i ) ) );
        }
    }
    if ( who )
    {
        if ( !Neighbours( g, cls, who ) )
        {
            printf( "no %s variable %s\n", cls == INT ? "integer" : "float", who );
        }
        return;
    }
    Hints( g, cls );
    Search( g, cls );
}

int main( int argc, char **argv )
{
    int all = 0, a = 1, reported = 0;
    const char *symbol, *who = 0;
    char line[512];
    FILE *f;

    for ( ; a < argc && argv[a][0] == '-'; a++ )
    {
        if ( !strcmp( argv[a], "-a" ) )
        {
            all = 1;
        }
        else if ( !strcmp( argv[a], "-n" ) && a + 1 < argc )
        {
            who = argv[++a];
        }
        else
        {
            break;
        }
    }
    if ( argc - a < 4 )
    {
        Die( "usage: regs [-a] [-n LOCAL] SYMBOL RETAIL.txt [NAME=REG...] -- COMPILE COMMAND" );
    }
    symbol = argv[a++];
    f = fopen( argv[a++], "r" );
    if ( !f )
    {
        Die( "no list of retail's locals" );
    }
    for ( ; a < argc && strcmp( argv[a], "--" ); a++ )     // these replace what the debug info says of the same name
    {
        char *eq = strchr( argv[a], '=' );
        if ( !eq || wantNum == 1024 )
        {
            Die( "expected NAME=REG" );
        }
        snprintf( want[wantNum].name, sizeof( want[0].name ), "%.*s", (int)( eq - argv[a] ), argv[a] );
        snprintf( want[wantNum++].reg, sizeof( want[0].reg ), "%s", eq + 1 );
    }
    int given = wantNum;
    while ( fgets( line, sizeof( line ), f ) && wantNum < 1024 )
    {
        char *tab = strchr( line, '\t' );
        int skip = !tab;

        line[strcspn( line, "\n" )] = 0;
        if ( tab )
        {
            *tab = 0;
        }
        for ( int i = 0; i < given; i++ )
        {
            skip |= !strcmp( want[i].name, line );
        }
        if ( !skip )
        {
            snprintf( want[wantNum].name, sizeof( want[0].name ), "%s", line );
            snprintf( want[wantNum++].reg, sizeof( want[0].reg ), "%s", tab + 1 );
        }
    }
    fclose( f );
    if ( a + 1 >= argc )
    {
        Die( "no compile command" );
    }
    int status = RunCompiler( argv + a + 1, symbol );
    if ( status )
    {
        fprintf( stderr, "regs: the compiler ended with %d\n", status );
    }
    for ( int c = 0; c < MAXCLASS; c++ )
    {
        int named = 0;
        for ( int i = 0; graph[c].valid && i < graph[c].seqNum; i++ )
        {
            named |= graph[c].node[graph[c].seq[i]].name[0] != 0;
        }
        if ( named || ( all && graph[c].valid && graph[c].seqNum ) )
        {
            Report( c, all, who );
            reported++;
        }
    }
    if ( !reported )
    {
        printf( "regs: no named variable of %s is given a register\n", symbol );
        return 1;
    }
    return 0;
}
