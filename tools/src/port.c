/*
 * port.c -- the other games of the series, whose discs carry no symbols, debug info or relocations.
 *
 *   port table ELF PRGDIR DONOR...            find and name the game's functions; DONOR is ELF:PRGDIR:FUNCTIONS.TSV:XREF.TSV
 *   port check [-v] [-s SYMBOL] [-m FILE] [-N FILE] [-D FILE [-I ELF:PRGDIR:FILE]] ELF PRGDIR TABLE OBJ...
 *                                             compare compiled functions with the game's (-m: write the address of every name;
 *                                             -N: such a file from a whole run, for a run on one unit alone;
 *                                             -D: compare the data too, and write one line an object to FILE)
 *   port check -w SYMBOL ELF PRGDIR TABLE OBJ  one function word by word, in fcheck -v's format (`uninit -g`): without -N the
 *                                             verdict doesn't cover whether its names lead where other units' uses do
 *   port check -n SYMBOL -N FILE ELF PRGDIR TABLE   what each word of the game's function refers to, one line a word, as
 *                                             tools/src/align.c reads it: `  <- TYPE NAME`, `@` for an address without a name
 *   port check -x -N FILE ELF PRGDIR TABLE     the same for every function, in the form of build/xref.tsv (overlay, address, type, name+offset;
 *                                             `@ADDRESS` without a name): what `disasm` and `xref` read for this game
 *   port check -t SYMBOL -N FILE ELF PRGDIR TABLE OBJ  the game's function as assembly with relocations, the target of a
 *                                             permuter search (`permute -g`). An address without a sure name takes the one OBJ
 *                                             uses at the same places (data only this function uses), else `@0`, a literal
 *
 * table. A function ends at the `jr ra` no branch of its own passes, or where the next called address starts. The linker
 * kept the order of the units, so the game's functions, by address, are lined up with those of a game that has symbols,
 * overlay by overlay (the alignment with the highest total likeness), then once more with their calls compared. The best donor gives each function its name, unit
 * and kind. Last column: `same` (every word but the relocated fields), a likeness from 0.50 to 0.99, or `new`.
 *
 * check. Without relocations in the game, a relocated word shows only the final address. So every use of a name must
 * lead to one address: a function's is the table's, any other name's the one most of its uses give, and a use that
 * disagrees is a difference. An anonymous literal is compared by its bytes, a switch table by the places it points to.
 * A name that one function alone uses can't be cross-checked; the last line counts the matches that rest on such names.
 *
 * data (-D). An initialized object that a matching function uses has an address; its bytes there must be the game's. A pointer in
 * it must lead to the named function or object, or to a literal of the same bytes; a named object without an address gets
 * it from such a pointer. With -I ELF:PRGDIR:FILE, Infection's own files and its -D list, what follows an object is compared
 * with what follows it in Infection: where a zero or another object ended it there and more data goes on here, the game may have
 * made the array longer (LONGER, a lead: a new neighbour looks the same). FILE: SAME, DIFF or UNKNOWN (no matching function leads to it: unused, or its users are open), unit,
 * overlay, address, size, name, the first difference. The pointers to names without an address are counted, not judged.
 */
#include <elf.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { NOV = 5, MAXFN = 9000, BINS = 128 };
static const char *g_ov[NOV] = { "main", "gcmn", "demo", "desktop", "toppage" };
static const char *g_prg[NOV] = { 0, "GCMN", "DEMO", "DESKTOP", "TOPPAGE" };

typedef struct { uint8_t *b; uint32_t base, len, text; } Img;          /* text: where the code ends, 0 if not known */
typedef struct { int o; uint32_t addr, size; char *unit, *kind, *name, *sym; float like; uint8_t bins[BINS]; int total; int used; } Fn;
typedef struct { int o; uint32_t addr; char type; char *sym; } Rel;
typedef struct { Img img[NOV]; uint32_t gp; Fn *fn; int nfn; Rel *rel; int nrel; } Game;

static void die( const char *m, const char *a ) { fprintf( stderr, "port: %s: %s\n", m, a ); exit( 2 ); }
static uint32_t rd32( const uint8_t *p ) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

static uint8_t *Slurp( const char *path, uint32_t *len )
{
    FILE *f = fopen( path, "rb" );
    uint8_t *b;
    long n;
    if ( !f ) die( "can't read", path );
    fseek( f, 0, SEEK_END ); n = ftell( f ); rewind( f );
    b = calloc( n + 8, 1 );
    if ( fread( b, 1, n, f ) != (size_t)n ) die( "short read", path );
    fclose( f );
    *len = n;
    return b;
}

static int Overlay( const char *name )
{
    int o;
    for ( o = 0; o < NOV; o++ ) if ( !strcmp( name, g_ov[o] ) ) return o;
    return -1;
}

/* the word at an address, as overlay o sees it: the overlay's own image, else main */
static const uint8_t *At( const Game *g, int o, uint32_t addr, uint32_t len )
{
    const Img *m = &g->img[o];
    if ( addr >= m->base && addr - m->base + len <= m->len ) return m->b + ( addr - m->base );
    m = &g->img[0];
    if ( addr >= m->base && addr - m->base + len <= m->len ) return m->b + ( addr - m->base );
    return NULL;
}

static void LoadImages( Game *g, const char *elf, const char *dir )
{
    uint32_t n;
    uint8_t *e = Slurp( elf, &n );
    Elf32_Ehdr *h = (Elf32_Ehdr *)e;
    Elf32_Shdr *s = (Elf32_Shdr *)( e + h->e_shoff );
    int i;
    for ( i = 0; i < h->e_shnum; i++ )
    {
        if ( s[i].sh_type == SHT_PROGBITS && s[i].sh_size > 1 && s[i].sh_flags & SHF_ALLOC && !g->img[0].b )
        {
            g->img[0].b = e + s[i].sh_offset; g->img[0].base = s[i].sh_addr;
            /* a stripped ELF gives its sections the size 1: the segment has the real one */
            g->img[0].len = s[i].sh_size;
        }
        if ( s[i].sh_type == SHT_MIPS_REGINFO ) g->gp = rd32( e + s[i].sh_offset + 20 );
    }
    {
        Elf32_Phdr *p = (Elf32_Phdr *)( e + h->e_phoff );
        if ( h->e_phnum ) { g->img[0].b = e + p[0].p_offset; g->img[0].base = p[0].p_vaddr; g->img[0].len = p[0].p_filesz; }
    }
    if ( !g->img[0].b || !g->gp ) die( "no main segment or no gp value", elf );
    for ( i = 1; i < NOV; i++ )
    {
        char path[600];
        Img *m = &g->img[i];
        snprintf( path, sizeof path, "%s/%s.PRG", dir, g_prg[i] );
        m->b = Slurp( path, &m->len );
        if ( memcmp( m->b, "MWo3", 4 ) ) die( "not an overlay", path );
        m->base = rd32( m->b + 8 );
        m->text = m->base + 0x40 + rd32( m->b + 12 );
    }
}

/* ------------------------------------------------------------------ tables */

static int CmpFn( const void *a, const void *b ) { const Fn *x = a, *y = b; return x->o != y->o ? x->o - y->o : x->addr < y->addr ? -1 : x->addr > y->addr; }
static int CmpRel( const void *a, const void *b ) { const Rel *x = a, *y = b; return x->o != y->o ? x->o - y->o : x->addr < y->addr ? -1 : x->addr > y->addr; }

static int Split( char *l, char **c, int max )
{
    int n = 0;
    l[strcspn( l, "\r\n" )] = 0;
    while ( n < max ) { c[n++] = l; if ( !( l = strchr( l, '\t' ) ) ) break; *l++ = 0; }
    return n;
}

static void LoadTable( Game *g, const char *path )
{
    static char l[8192];
    char *c[9];
    FILE *f = fopen( path, "r" );
    if ( !f ) die( "can't read", path );
    g->fn = calloc( MAXFN, sizeof( Fn ) );
    while ( fgets( l, sizeof l, f ) )
    {
        int n = Split( l, c, 9 ), o;
        Fn *x = &g->fn[g->nfn];
        if ( n < 7 || ( o = Overlay( c[0] ) ) < 0 ) continue;
        if ( g->nfn == MAXFN ) die( "too many functions", path );
        x->o = o; x->addr = strtoul( c[1], NULL, 16 ); x->size = atoi( c[2] );
        x->unit = strdup( c[3] ); x->kind = strdup( c[4] ); x->name = strdup( c[5] ); x->sym = strdup( c[6] );
        g->nfn++;
    }
    fclose( f );
    qsort( g->fn, g->nfn, sizeof( Fn ), CmpFn );
}

static void LoadRels( Game *g, const char *path )
{
    static char l[8192];
    char *c[5];
    FILE *f = fopen( path, "r" );
    int max = 0;
    if ( !f ) die( "can't read", path );
    while ( fgets( l, sizeof l, f ) )
    {
        int o;
        if ( Split( l, c, 5 ) < 4 || ( o = Overlay( c[0] ) ) < 0 ) continue;
        if ( g->nrel == max ) g->rel = realloc( g->rel, ( max = max * 2 + 65536 ) * sizeof( Rel ) );
        c[3][strcspn( c[3], "+\r\n" )] = 0;
        g->rel[g->nrel].o = o; g->rel[g->nrel].addr = strtoul( c[1], NULL, 16 ); g->rel[g->nrel].sym = strstr( c[2], "_26" ) ? strdup( c[3] ) : "";
        g->rel[g->nrel++].type = strstr( c[2], "_26" ) ? R_MIPS_26 : strstr( c[2], "_32" ) ? R_MIPS_32 : R_MIPS_LO16;
    }
    fclose( f );
    qsort( g->rel, g->nrel, sizeof( Rel ), CmpRel );
}

static uint32_t FieldMask( int type ) { return type == R_MIPS_26 ? 0x03ffffff : type == R_MIPS_32 ? 0xffffffff : 0xffff; }

/* ------------------------------------------------------------------ table */

/* where a branch goes, 0 if the word is none */
static uint32_t BranchTo( uint32_t w, uint32_t pc )
{
    uint32_t op = w >> 26, rs = w >> 21 & 31;
    if ( op == 2 ) return ( pc & 0xf0000000 ) | ( w & 0x3ffffff ) << 2;
    if ( op == 1 ? ( w >> 16 & 31 ) >= 24 || ( w >> 16 & 12 ) : !( ( op >= 4 && op <= 7 ) || ( op >= 20 && op <= 23 ) || ( op >= 16 && op <= 18 && rs == 8 ) ) ) return 0;
    return pc + 4 + (int32_t)( (int16_t)w ) * 4;
}

static uint8_t *g_called[NOV];      /* one byte per word: a jal in the code goes there, or a j that leaves its function (a last call) */

/* a j ahead over code that nothing ends stays in its function (sceVu0RotMatrixX) */
static int JumpsInside( const Img *m, uint32_t from, uint32_t to )
{
    uint32_t a;
    int code = 0;
    if ( to <= from || to - from > 0x1000 ) return 0;
    for ( a = from + 8; a < to; a += 4 )
    {
        uint32_t w = rd32( m->b + ( a - m->base ) );
        if ( w == 0x03e00008 || w >> 26 == 2 ) return 0;
        code |= w != 0;
    }
    return code;
}

static void MarkCalls( Game *g, int o, uint32_t from, uint32_t to, uint32_t *mainEnd )
{
    uint32_t a;
    for ( a = from; a < to; a += 4 )
    {
        uint32_t w = rd32( g->img[o].b + ( a - g->img[o].base ) ), t = ( w & 0x3ffffff ) << 2;
        int k = t < g->img[1].base ? 0 : o;
        if ( ( w >> 26 != 3 && w >> 26 != 2 ) || t < g->img[k].base || t - g->img[k].base >= g->img[k].len ) continue;
        if ( w >> 26 == 2 && k == o && JumpsInside( &g->img[o], a, t ) ) continue;
        g_called[k][( t - g->img[k].base ) / 4] = 1;
        if ( !k && t > *mainEnd ) *mainEnd = t;
    }
}

static uint32_t EndOf( const Game *g, int o, uint32_t start, uint32_t limit )
{
    const Img *m = &g->img[o];
    uint32_t a, far = 0;
    for ( a = start; a < limit; a += 4 )
    {
        uint32_t w = rd32( m->b + ( a - m->base ) ), t = BranchTo( w, a );
        if ( a > start && g_called[o][( a - m->base ) / 4] )
        {
            while ( a > start + 8 && !rd32( m->b + ( a - 4 - m->base ) ) && !BranchTo( rd32( m->b + ( a - 8 - m->base ) ), a - 8 ) ) a -= 4;
            return a;
        }
        if ( t > far && t < start + 0x20000 && t < limit ) far = t;
        /* a called address right behind it is the next function, not a delay slot: this `jr ra` is a stray one after hand-written code */
        if ( w == 0x03e00008 && a + 8 > far ) return a + 4 < limit && g_called[o][( a + 4 - m->base ) / 4] ? a + 4 : a + 8;
        /* a loop without an exit, or a jump to another function: nothing reaches what follows */
        if ( ( w >> 16 == 0x1000 || w >> 26 == 2 ) && a + 8 > far ) return a + 8;
    }
    return limit;
}

/* the compiler's start-up functions stand behind the data, before the table that lists them: an overlay's header says where
   the table is; main's is found as the rising run of pointers to code that ends where the run starts */
static void StartUp( Game *g, int o )
{
    Img *m = &g->img[o];
    uint32_t a, b, from = 0, to = 0;
    if ( o ) { from = rd32( m->b + 24 ); to = rd32( m->b + 28 ); }
    else for ( a = m->base + m->len - 4; a > m->text && !from; a -= 4 )
    {
        uint32_t w = rd32( m->b + ( a - m->base ) ), prev = a;
        if ( w >= a || w < a - 512 || w < m->text || w & 7 ) continue;
        for ( b = a; b > m->text; b -= 4 ) { w = rd32( m->b + ( b - m->base ) ); if ( w >= prev || w + 0x4000 < b || w & 7 ) break; prev = w; }
        if ( a - b >= 12 && prev < b ) { from = b + 4; to = a + 4; }
    }
    for ( a = from; a < to; a += 4 )
    {
        uint32_t w = rd32( m->b + ( a - m->base ) );
        if ( w < m->base || w - m->base >= m->len ) continue;
        if ( g->nfn == MAXFN ) die( "too many functions", g_ov[o] );
        g->fn[g->nfn].o = o; g->fn[g->nfn].addr = w; g->fn[g->nfn].size = EndOf( g, o, w, from ) - w; g->nfn++;
    }
}

static void FindFunctions( Game *g )
{
    uint32_t end = 0, from = g->img[0].base;
    int o;
    for ( o = 0; o < NOV; o++ ) g_called[o] = calloc( g->img[o].len / 4 + 1, 1 );
    for ( o = 1; o < NOV; o++ ) MarkCalls( g, o, g->img[o].base + 0x80, g->img[o].text, &end );
    /* main's code ends with the last function anything calls */
    while ( from < end ) { uint32_t to = end; MarkCalls( g, 0, from, to, &end ); from = to; }
    g->img[0].text = g->img[0].base + g->img[0].len;
    g->img[0].text = EndOf( g, 0, end, g->img[0].text );
    g->fn = calloc( MAXFN, sizeof( Fn ) );
    for ( o = 0; o < NOV; o++ )
    {
        const Img *m = &g->img[o];
        uint32_t a = m->base + ( o ? 0x80 : 0 );
        while ( a < m->text )
        {
            Fn *x = &g->fn[g->nfn];
            if ( !rd32( m->b + ( a - m->base ) ) && !g_called[o][( a - m->base ) / 4] ) { a += 4; continue; }
            if ( g->nfn == MAXFN ) die( "too many functions", g_ov[o] );
            x->o = o; x->addr = a; a = EndOf( g, o, a, m->text ); x->size = a - x->addr;
            g->nfn++;
        }
        StartUp( g, o );
    }
}

/* how often each pair of neighbouring operations occurs: what the likeness of two functions is measured on */
static void Bins( const Game *g, Fn *x )
{
    const uint8_t *p = At( g, x->o, x->addr, x->size );
    uint32_t i, prev = 0;
    if ( !p ) die( "a function outside its image", x->sym ? x->sym : "?" );
    memset( x->bins, 0, BINS );
    for ( i = 0; i < x->size; i += 4 )
    {
        uint32_t w = rd32( p + i ), op = w >> 26, k = !w ? 255 : !op ? 64 + ( w & 63 ) : op == 1 ? 128 + ( w >> 16 & 31 ) : op == 17 ? 160 + ( w & 63 ) : op;
        uint8_t *b = &x->bins[( prev * 37 + k * 101 ) % BINS];
        if ( *b < 255 ) ++*b;
        prev = k;
    }
    x->total = 0;
    for ( i = 0; i < BINS; i++ ) x->total += x->bins[i];
}

static float Likeness( const Fn *a, const Fn *b )
{
    int i, s = 0, most = a->total > b->total ? a->total : b->total;
    if ( !most || a->size > b->size * 2 + 32 || b->size > a->size * 2 + 32 ) return 0;
    for ( i = 0; i < BINS; i++ ) s += a->bins[i] < b->bins[i] ? a->bins[i] : b->bins[i];
    return (float)s / most;
}

static int SameCode( const Game *d, const Fn *x, const Game *g, const Fn *y )
{
    const uint8_t *p, *q;
    Rel key;
    int lo = 0, hi = d->nrel;
    uint32_t i;
    if ( x->size != y->size ) return 0;
    p = At( d, x->o, x->addr, x->size ); q = At( g, y->o, y->addr, y->size );
    key.o = x->o; key.addr = x->addr;
    while ( lo < hi ) { int mid = ( lo + hi ) / 2; if ( CmpRel( &d->rel[mid], &key ) < 0 ) lo = mid + 1; else hi = mid; }
    for ( i = 0; i < x->size; i += 4 )
    {
        uint32_t m = 0;
        while ( lo < d->nrel && d->rel[lo].o == x->o && d->rel[lo].addr == x->addr + i ) m |= FieldMask( d->rel[lo++].type );
        if ( ( rd32( p + i ) ^ rd32( q + i ) ) & ~m ) return 0;
    }
    return 1;
}

static int CmpAddr( const void *a, const void *b ) { return CmpFn( *(Fn *const *)a, *(Fn *const *)b ); }

/* the game's function that starts at an address overlay o calls, or -1 */
static int Called( const Game *g, int o, uint32_t addr )
{
    static const Game *of;
    static Fn **v;
    Fn key, *k = &key, **hit;
    int i;
    if ( of != g ) { of = g; v = realloc( v, ( g->nfn + 1 ) * sizeof( Fn * ) ); for ( i = 0; i < g->nfn; i++ ) v[i] = &g->fn[i]; qsort( v, g->nfn, sizeof( Fn * ), CmpAddr ); }
    key.o = addr < g->img[1].base ? 0 : o; key.addr = addr;
    hit = bsearch( &k, v, g->nfn, sizeof( Fn * ), CmpAddr );
    return hit ? (int)( *hit - g->fn ) : -1;
}

/* the calls of two functions with the same code that an earlier line-up says lead to different functions: small ones that wrap one
   call (operator new[] and delete[], the math library's) have nothing else to tell them apart */
static int OtherCalls( const Game *d, const Fn *x, const Game *g, const Fn *y, const int *from )
{
    Rel key;
    int lo = 0, hi = d->nrel, n = 0;
    key.o = x->o; key.addr = x->addr;
    while ( lo < hi ) { int mid = ( lo + hi ) / 2; if ( CmpRel( &d->rel[mid], &key ) < 0 ) lo = mid + 1; else hi = mid; }
    for ( ; lo < d->nrel && d->rel[lo].o == x->o && d->rel[lo].addr < x->addr + x->size; lo++ )
    {
        int j;
        if ( d->rel[lo].type != R_MIPS_26 ) continue;
        j = Called( g, y->o, ( rd32( At( g, y->o, y->addr + d->rel[lo].addr - x->addr, 4 ) ) & 0x3ffffff ) << 2 );
        if ( j >= 0 && from[j] >= 0 && strcmp( d->fn[from[j]].sym, d->rel[lo].sym ) ) n++;
    }
    return n;
}

/* line up a donor's functions with the game's: from[j] is the donor's function for the game's j, or -1. `before`: an earlier
   line-up, by which the calls are compared too: a call that leads elsewhere costs a little, enough to choose between equals */
static void LineUp( const Game *d, const Game *g, int *from, float *like, const int *before )
{
    int o, i, j;
    for ( j = 0; j < g->nfn; j++ ) { from[j] = -1; like[j] = 0; }
    for ( o = 0; o < NOV; o++ )
    {
        int a0 = 0, an = 0, b0 = 0, bn = 0;
        float *best, *l;
        for ( i = 0; i < d->nfn; i++ ) if ( d->fn[i].o == o ) { if ( !an++ ) a0 = i; }
        for ( j = 0; j < g->nfn; j++ ) if ( g->fn[j].o == o ) { if ( !bn++ ) b0 = j; }
        best = calloc( (size_t)( an + 1 ) * ( bn + 1 ), sizeof( float ) );
        l = calloc( (size_t)an * bn + 1, sizeof( float ) );
#define BEST( i, j ) best[(size_t)( i ) * ( bn + 1 ) + ( j )]
        for ( i = an - 1; i >= 0; i-- )
            for ( j = bn - 1; j >= 0; j-- )
            {
                const Fn *x = &d->fn[a0 + i], *y = &g->fn[b0 + j];
                float s = SameCode( d, x, g, y ) ? 1.0f : Likeness( x, y ) * 0.99f, v = 0, w;
                l[(size_t)i * bn + j] = s;
                if ( before && s == 1.0f && OtherCalls( d, x, g, y, before ) ) s = 0.98f;
                w = y->size >= 256 ? 8 : 1 + y->size * ( 7.0f / 256 );
                if ( s >= 0.5f ) v = w * s * s + BEST( i + 1, j + 1 );
                if ( BEST( i + 1, j ) > v ) v = BEST( i + 1, j );
                if ( BEST( i, j + 1 ) > v ) v = BEST( i, j + 1 );
                BEST( i, j ) = v;
            }
        for ( i = j = 0; i < an && j < bn; )
        {
            if ( BEST( i, j ) == BEST( i + 1, j ) ) i++;
            else if ( BEST( i, j ) == BEST( i, j + 1 ) ) j++;
            else { from[b0 + j] = a0 + i; like[b0 + j] = l[(size_t)i * bn + j]; i++; j++; }
        }
        free( best ); free( l );
    }
}

static int Table( int argc, char **argv )
{
    static Game g, d[4];
    static int from[4][MAXFN], first[MAXFN];
    static float like[4][MAXFN];
    int nd = argc - 2, k, j, i, same = 0, near = 0, fresh = 0, differ = 0;
    if ( nd < 1 || nd > 4 ) die( "usage", "port table ELF PRGDIR ELF:PRGDIR:FUNCTIONS:XREF..." );
    LoadImages( &g, argv[0], argv[1] );
    FindFunctions( &g );
    for ( j = 0; j < g.nfn; j++ ) Bins( &g, &g.fn[j] );
    for ( k = 0; k < nd; k++ )
    {
        char *p[4], *s = argv[2 + k];
        for ( i = 0; i < 4; i++ ) { p[i] = s; s = strchr( s, ':' ); if ( i < 3 && !s ) die( "a donor has four parts", argv[2 + k] ); if ( s && i < 3 ) *s++ = 0; }
        LoadImages( &d[k], p[0], p[1] ); LoadTable( &d[k], p[2] ); LoadRels( &d[k], p[3] );
        for ( i = 0; i < d[k].nfn; i++ ) Bins( &d[k], &d[k].fn[i] );
        LineUp( &d[k], &g, first, like[k], NULL );
        LineUp( &d[k], &g, from[k], like[k], first );
    }
    /* game code without debug info: only Infection's table names its unit (config/no-debug.tsv); a Japanese disc's says sdk */
    for ( k = 0; k < nd; k++ )
        for ( i = 0; i < d[k].nfn; i++ )
        {
            Fn *x = &d[k].fn[i], *o;
            int n;
            if ( strcmp( x->kind, "sdk" ) ) continue;
            for ( n = 0; n < nd; n++ )
                for ( o = d[n].fn; o < d[n].fn + d[n].nfn; o++ )
                    if ( !strcmp( o->sym, x->sym ) && !strcmp( o->kind, "game" ) ) { x->unit = o->unit; x->kind = o->kind; x->name = o->name; n = nd; break; }
        }
    printf( "#overlay\taddr\tsize\tunit\tkind\tname\tsymbol\tlikeness\n" );
    for ( j = 0; j < g.nfn; j++ )
    {
        Fn *y = &g.fn[j];
        int b = -1;
        for ( k = 0; k < nd; k++ ) if ( from[k][j] >= 0 && ( b < 0 || like[k][j] > like[b][j] ) ) b = k;
        for ( k = 0; k < nd; k++ ) if ( b >= 0 && k != b && from[k][j] >= 0 && strcmp( d[k].fn[from[k][j]].sym, d[b].fn[from[b][j]].sym ) ) { differ++; break; }
        if ( b >= 0 )
        {
            Fn *x = &d[b].fn[from[b][j]];
            /* two donors can give one name to two functions: the better one keeps it */
            for ( i = 0; i < j; i++ ) if ( g.fn[i].sym && g.fn[i].o == y->o && !strcmp( g.fn[i].sym, x->sym ) && !strcmp( g.fn[i].unit, x->unit ) ) break;
            if ( i < j && g.fn[i].like >= like[b][j] ) b = -1;
            else { if ( i < j ) g.fn[i].sym = NULL; y->unit = x->unit; y->kind = x->kind; y->name = x->name; y->sym = x->sym; y->like = like[b][j]; }
        }
    }
    for ( j = 0; j < g.nfn; j++ )
    {
        Fn *y = &g.fn[j];
        char nm[32], g8[16];
        if ( !y->sym )
        {
            /* a function no donor has: its unit is its neighbours' */
            for ( i = j - 1; i >= 0 && !g.fn[i].sym; i-- ) ;
            for ( k = j + 1; k < g.nfn && !g.fn[k].sym; k++ ) ;
            y->unit = i >= 0 && k < g.nfn && g.fn[i].o == y->o && g.fn[k].o == y->o && !strcmp( g.fn[i].unit, g.fn[k].unit ) ? g.fn[i].unit : "?";
            y->kind = i >= 0 && g.fn[i].o == y->o ? g.fn[i].kind : "game";
            snprintf( nm, sizeof nm, "func_%08x", y->addr );
            printf( "%s\t%08x\t%u\t%s\t%s\t%s\t%s\tnew\n", g_ov[y->o], y->addr, y->size, y->unit, y->kind, nm, nm );
            fresh++;
            continue;
        }
        if ( y->like >= 1 ) { strcpy( g8, "same" ); same++; } else { snprintf( g8, sizeof g8, "%.2f", y->like ); near++; }
        printf( "%s\t%08x\t%u\t%s\t%s\t%s\t%s\t%s\n", g_ov[y->o], y->addr, y->size, y->unit, y->kind, y->name, y->sym, g8 );
    }
    fprintf( stderr, "port: %d functions: %d the same as a donor's, %d alike, %d new; the donors disagree on %d names\n", g.nfn, same, near, fresh, differ );
    return 0;
}

/* ------------------------------------------------------------------ check */

typedef struct { char *key; uint32_t addr; int fn; } Use;             /* one use of a name, and the address it gives */
typedef struct { char *key; uint32_t addr, size; int fns, defined; } Name;
typedef struct { const char *path; char unit[200]; uint8_t *b; Elf32_Shdr *sh; int nsh; Elf32_Sym *sym; int nsym; const char *str; } Obj;
typedef struct { Obj *ob; Elf32_Sym *s; Fn *to; int bad, words, use0, use1; char why[300]; } Cand;

static Use *g_use; static int g_nuse, g_maxUse;
static Name *g_name; static int g_nname;
static Cand *g_cand; static int g_ncand;

static void LoadObj( Obj *ob, const char *path )
{
    uint32_t n;
    int i;
    const char *u;
    ob->path = path; ob->b = Slurp( path, &n );
    ob->nsh = ( (Elf32_Ehdr *)ob->b )->e_shnum; ob->sh = (Elf32_Shdr *)( ob->b + ( (Elf32_Ehdr *)ob->b )->e_shoff );
    for ( i = 0; i < ob->nsh; i++ ) if ( ob->sh[i].sh_type == SHT_SYMTAB )
    {
        ob->sym = (Elf32_Sym *)( ob->b + ob->sh[i].sh_offset ); ob->nsym = ob->sh[i].sh_size / sizeof( Elf32_Sym );
        ob->str = (char *)ob->b + ob->sh[ob->sh[i].sh_link].sh_offset;
    }
    u = strstr( path, "/obj/" );
    snprintf( ob->unit, sizeof ob->unit, "%s", u ? u + 5 : path );
    ob->unit[strcspn( ob->unit, "." )] = 0;
}

/* does a table's unit (source/area01.cpp) belong to the object: a file compiled inside another is in its host's (config/groups.tsv) */
static int UnitIs( const Obj *ob, const char *unit )
{
    static char *member[64], *host[64];
    static int n = -1;
    int i;
    if ( n < 0 )
    {
        char l[600], *c[3];
        FILE *f = fopen( "config/groups.tsv", "r" );
        for ( n = 0; f && n < 64 && fgets( l, sizeof l, f ); ) if ( l[0] != '#' && Split( l, c, 3 ) >= 2 ) { member[n] = strdup( c[0] ); host[n++] = strdup( c[1] ); }
        if ( f ) fclose( f );
    }
    for ( i = 0; i < n; i++ ) if ( !strcmp( member[i], unit ) ) { unit = host[i]; break; }
    {
        size_t len = strcspn( unit, "." );
        return strlen( ob->unit ) == len && !strncmp( ob->unit, unit, len );
    }
}

static int Anonymous( const Obj *ob, const Elf32_Sym *s ) { return ELF32_ST_TYPE( s->st_info ) == STT_SECTION || ob->str[s->st_name] == '@'; }

static Elf32_Rel *RelAt( const Obj *ob, int sec, uint32_t off, int *more )
{
    int k;
    uint32_t i;
    for ( k = more ? *more : 0; k < ob->nsh; k++ )
    {
        if ( ob->sh[k].sh_type != SHT_REL || (int)ob->sh[k].sh_info != sec ) continue;
        for ( i = 0; i < ob->sh[k].sh_size / 8; i++ )
        {
            Elf32_Rel *r = (Elf32_Rel *)( ob->b + ob->sh[k].sh_offset ) + i;
            if ( r->r_offset == off ) return r;
        }
    }
    return NULL;
}

/* does the literal an object refers to hold the game's bytes at addr; 1 yes, 0 no, -1 nothing to compare (.bss) */
static int SameLiteral( const Obj *ob, const Elf32_Sym *s, int32_t add, const Game *g, const Fn *in, const Elf32_Sym *inSym, uint32_t addr, int depth )
{
    const Elf32_Shdr *h;
    uint32_t at, len, k;
    const uint8_t *p, *q;
    if ( s->st_shndx == 0 || s->st_shndx >= ob->nsh ) return 0;
    h = &ob->sh[s->st_shndx];
    if ( h->sh_type == SHT_NOBITS ) return -1;
    at = s->st_value + add;
    if ( at >= h->sh_size ) return 0;
    p = ob->b + h->sh_offset + at;
    if ( s->st_size && (uint32_t)add < s->st_size ) len = s->st_size - add;
    else { for ( len = 0; at + len < h->sh_size && p[len]; len++ ) ; len++; if ( at + len > h->sh_size ) len = h->sh_size - at; }
    if ( !( q = At( g, in->o, addr, len ) ) ) return 0;
    for ( k = 0; k < len; k++ )
    {
        Elf32_Rel *r = !( ( at + k ) & 3 ) && k + 4 <= len ? RelAt( ob, s->st_shndx, at + k, NULL ) : NULL;
        if ( r )
        {
            const Elf32_Sym *t = &ob->sym[ELF32_R_SYM( r->r_info )];
            uint32_t v = rd32( p + k ), w = rd32( q + k );
            if ( t->st_shndx == inSym->st_shndx ) { if ( in->addr + ( t->st_value + v - inSym->st_value ) != w ) return 0; }
            else if ( depth < 4 && Anonymous( ob, t ) && !SameLiteral( ob, t, v, g, in, inSym, w, depth + 1 ) ) return 0;
            k += 3;
        }
        else if ( p[k] != q[k] ) return 0;
    }
    return 1;
}

static void Differ( Cand *c, uint32_t off, const char *what, const char *name )
{
    if ( !c->bad++ ) snprintf( c->why, sizeof c->why, "+0x%x %s%s%s", off, what, name ? " " : "", name ? name : "" );
}

/* the address a use of a symbol gives, minus the object's own addend; anonymous ones are compared here and now */
static void Refer( const Game *g, Cand *c, int n, const Elf32_Sym *s, uint32_t addr, int32_t add, uint32_t off )
{
    char key[700], *d;
    const char *nm = c->ob->str + s->st_name;
    Use *u;
    if ( s->st_shndx == c->s->st_shndx && s->st_shndx )
    {
        if ( c->to->addr + ( s->st_value - c->s->st_value ) + add != addr ) Differ( c, off, "a place in itself", NULL );
        return;
    }
    if ( Anonymous( c->ob, s ) )
    {
        if ( !SameLiteral( c->ob, s, add, g, c->to, c->s, addr, 0 ) ) Differ( c, off, "another literal", NULL );
        return;
    }
    /* a static is one unit's own; an overlay's copy of a global is its own, main's is everyone's */
    if ( ELF32_ST_BIND( s->st_info ) == STB_LOCAL )
    {
        snprintf( key, sizeof key, "%s:%s", nm, c->ob->unit );
        if ( strchr( nm, '$' ) ) snprintf( key, sizeof key, "%s:%s", nm, c->ob->unit );
    }
    else snprintf( key, sizeof key, "%s", nm );
    d = key + strlen( key );
    snprintf( d, key + sizeof key - d, "@%s", g_ov[c->to->o] );
    if ( g_nuse == g_maxUse ) g_use = realloc( g_use, ( g_maxUse = g_maxUse * 2 + 65536 ) * sizeof( Use ) );
    u = &g_use[g_nuse++];
    u->key = strdup( key ); u->addr = addr - add; u->fn = n;
}

static void CompareCode( const Game *g, int n )
{
    Cand *c = &g_cand[n];
    const Obj *ob = c->ob;
    const uint8_t *p = ob->b + ob->sh[c->s->st_shndx].sh_offset + c->s->st_value, *q = At( g, c->to->o, c->to->addr, c->to->size );
    uint32_t i;
    int k;
    static struct { uint32_t sym, off, field; int32_t objhi; uint32_t hi; int paired; } hi[4096];
    int nhi = 0;
    c->words = c->to->size / 4;
    c->use0 = c->use1 = g_nuse;
    if ( !q ) { Differ( c, 0, "outside the image", NULL ); return; }
    if ( c->s->st_size != c->to->size )
    {
        char t[60];
        snprintf( t, sizeof t, "size %u, the game's %u", c->s->st_size, c->to->size );
        Differ( c, 0, t, NULL );
        return;
    }
    {
        uint8_t *done = calloc( c->to->size / 4 + 1, 1 );
        for ( k = 0; k < ob->nsh; k++ )
        {
            Elf32_Rel *r = (Elf32_Rel *)( ob->b + ob->sh[k].sh_offset );
            uint32_t j;
            if ( ob->sh[k].sh_type == SHT_RELA && ob->sh[k].sh_info == c->s->st_shndx ) die( "an object with .rela sections", ob->path );
            if ( ob->sh[k].sh_type != SHT_REL || ob->sh[k].sh_info != c->s->st_shndx ) continue;
            for ( j = 0; j < ob->sh[k].sh_size / 8; j++ )
            {
                int ty = ELF32_R_TYPE( r[j].r_info ), si = ELF32_R_SYM( r[j].r_info ), h;
                uint32_t off = r[j].r_offset - c->s->st_value, ow, gw, m = FieldMask( ty );
                if ( off >= c->to->size ) continue;
                ow = rd32( p + off ); gw = rd32( q + off ); done[off / 4] = 1;
                if ( ( ow ^ gw ) & ~m ) { Differ( c, off, "the code", NULL ); continue; }
                switch ( ty )
                {
                case R_MIPS_26: Refer( g, c, n, &ob->sym[si], ( gw & m ) << 2, ( ow & m ) << 2, off ); break;
                case R_MIPS_32: Refer( g, c, n, &ob->sym[si], gw, ow, off ); break;
                case R_MIPS_GPREL16: Refer( g, c, n, &ob->sym[si], g->gp + (int16_t)gw, (int16_t)ow, off ); break;
                case R_MIPS_HI16:
                    if ( nhi == 4096 ) die( "too many HI16", ob->path );
                    hi[nhi].sym = si; hi[nhi].off = off; hi[nhi].field = gw & 0xffff; hi[nhi].objhi = ow & 0xffff; hi[nhi++].paired = 0; break;
                case R_MIPS_LO16:
                    /* every HI16 of the symbol since the last pair goes with this LO16; else the last one does again */
                    for ( h = nhi - 1; h >= 0 && hi[h].sym != (uint32_t)si; h-- ) ;
                    if ( h < 0 ) { Differ( c, off, "a LO16 without its HI16", NULL ); break; }
                    Refer( g, c, n, &ob->sym[si], ( hi[h].field << 16 ) + (int16_t)gw, ( hi[h].objhi << 16 ) + (int16_t)ow, off );
                    for ( ; h >= 0; h-- ) if ( hi[h].sym == (uint32_t)si )
                    {
                        if ( hi[h].paired ) break;
                        hi[h].paired = 1;
                        Refer( g, c, n, &ob->sym[si], ( hi[h].field << 16 ) + (int16_t)gw, ( hi[h].objhi << 16 ) + (int16_t)ow, hi[h].off );
                    }
                    break;
                default: Differ( c, off, "a relocation type this tool doesn't know", NULL );
                }
            }
        }
        for ( k = 0; k < nhi; k++ ) if ( !hi[k].paired ) Differ( c, hi[k].off, "a HI16 without its LO16", NULL );
        for ( i = 0; i < c->to->size; i += 4 ) if ( !done[i / 4] && rd32( p + i ) != rd32( q + i ) ) Differ( c, i, "the code", NULL );
        free( done );
    }
    c->use1 = g_nuse;
}

static int CmpUse( const void *a, const void *b )
{
    const Use *x = *(Use *const *)a, *y = *(Use *const *)b;
    int k = strcmp( x->key, y->key );
    return k ? k : x->addr != y->addr ? ( x->addr < y->addr ? -1 : 1 ) : x->fn - y->fn;
}

static Name *g_known; static int g_nknown;                             /* -N */

static Name *FindName( const char *key )
{
    int lo = 0, hi = g_nname;
    while ( lo < hi ) { int m = ( lo + hi ) / 2, k = strcmp( g_name[m].key, key ); if ( !k ) return &g_name[m]; if ( k < 0 ) lo = m + 1; else hi = m; }
    return NULL;
}

/* each name's address: the table's for a function, else the one most functions give it (exact ones count alone if there are any) */
static void Settle( const Game *g )
{
    Use **v = malloc( ( g_nuse + 1 ) * sizeof( Use * ) );
    int i, j, k, n = 0;
    (void)g;
    for ( i = 0; i < g_nuse; i++ ) if ( !g_cand[g_use[i].fn].bad ) v[n++] = &g_use[i];
    qsort( v, n, sizeof( Use * ), CmpUse );
    g_name = calloc( n + 1, sizeof( Name ) ); g_nname = 0;
    for ( i = 0; i < n; i = j )
    {
        Name *m = &g_name[g_nname++];
        m->key = v[i]->key;
        for ( j = i; j < n && !strcmp( v[j]->key, v[i]->key ); j = k )
        {
            int fns = 0, last = -1;
            for ( k = j; k < n && !strcmp( v[k]->key, v[i]->key ) && v[k]->addr == v[j]->addr; k++ ) if ( v[k]->fn != last ) { fns++; last = v[k]->fn; }
            if ( fns > m->fns ) { m->fns = fns; m->addr = v[j]->addr; }
        }
        for ( k = 0; k < g_nknown; k++ ) if ( !strcmp( g_known[k].key, m->key ) ) { m->addr = g_known[k].addr; m->fns = g_known[k].fns + 1; break; }
    }
    free( v );
}

static int Unpaired( const Game *g, const Cand *c );

/* one compiled function's words beside the game's; `*` marks one that differs outside its relocated field */
static void Words( const Game *g, const Cand *c )
{
    const Obj *ob = c->ob;
    const uint8_t *p = ob->b + ob->sh[c->s->st_shndx].sh_offset + c->s->st_value, *q = At( g, c->to->o, c->to->addr, c->to->size );
    uint32_t i, n = c->to->size > c->s->st_size ? c->to->size : c->s->st_size, bad = 0;
    int pass;
    if ( !q ) die( "outside the image", c->to->sym );
    for ( pass = 0; pass < 2; pass++ )
    {
        if ( pass ) 
        {
            printf( "%s  %s", c->bad ? "DIFF" : "MATCH", c->to->sym );
            if ( c->bad ) printf( "  %u of %u words  (%d unpaired)", bad, n / 4, Unpaired( g, c ) );
            if ( c->to->size != c->s->st_size ) printf( "  size differs: the game's %u, compiled %u", c->to->size, c->s->st_size );
            if ( c->bad ) printf( "  first: %s", c->why );
            puts( "" );
        }
        for ( i = 0; i < n; i += 4 )
        {
            int inG = i < c->to->size, inO = i < c->s->st_size, k = 0, differs = 1;
            if ( inG && inO )
            {
                Elf32_Rel *r = RelAt( ob, c->s->st_shndx, c->s->st_value + i, &k );
                differs = ( ( rd32( p + i ) ^ rd32( q + i ) ) & ~( r ? FieldMask( ELF32_R_TYPE( r->r_info ) ) : 0 ) ) != 0;
            }
            if ( !pass ) { bad += differs; continue; }
            printf( "%6x %c ", i, differs ? '*' : ' ' );
            if ( inG ) printf( "%08x | ", rd32( q + i ) ); else printf( "%8s | ", "" );
            if ( inO ) printf( "%08x\n", rd32( p + i ) ); else printf( "\n" );
        }
    }
}

static void LoadNames( const char *path )
{
    static char l[8192];
    char *c[4];
    FILE *f = fopen( path, "r" );
    int max = 0;
    if ( !f ) die( "can't read", path );
    while ( fgets( l, sizeof l, f ) )
    {
        if ( Split( l, c, 4 ) < 4 ) continue;
        if ( g_nknown == max ) g_known = realloc( g_known, ( max = max * 2 + 4096 ) * sizeof( Name ) );
        g_known[g_nknown].key = strdup( c[0] ); g_known[g_nknown].addr = strtoul( c[1], NULL, 16 );
        g_known[g_nknown].fns = atoi( c[2] ); g_known[g_nknown++].size = strtoul( c[3], NULL, 10 );
    }
    fclose( f );
}

/* the name an address of overlay o has, and where that name starts: a function's, else the one of the names (this run's, or -N's) it
   lies in; `@` without one */
static const char *NameAt( const Game *g, int o, uint32_t addr, uint32_t *base )
{
    static char out[4][700];
    static int turn;
    char *r = out[turn++ & 3];
    const Name *t = g_nknown ? g_known : g_name;
    int n = g_nknown ? g_nknown : g_nname, i;
    *base = addr;
    for ( i = 0; i < g->nfn; i++ ) if ( g->fn[i].addr == addr && ( g->fn[i].o == o || !g->fn[i].o ) ) return g->fn[i].sym;
    for ( i = 0; i < n; i++ )
    {
        const char *at = strrchr( t[i].key, '@' );
        if ( addr < t[i].addr || addr - t[i].addr >= ( t[i].size ? t[i].size : 1 ) ) continue;
        if ( strcmp( at + 1, g_ov[o] ) && strcmp( at + 1, "main" ) ) continue;
        *base = t[i].addr;
        snprintf( r, 700, "%.*s", (int)( at - t[i].key ), t[i].key );
        { char *col = strrchr( r, ':' ); if ( col && strchr( col, '/' ) ) *col = 0; }
        return r;
    }
    return "@";
}

typedef struct { int type; const char *name; uint32_t addr, base; } Ref;   /* base: where the name starts */

/* one word's reference */
static void SetRef( const Game *g, int o, Ref *ref, int type, uint32_t addr )
{
    /* asked again and again for the same addresses when a whole game is read (-x) */
    static struct { uint32_t addr, base; int o; const char *name; } seen[1 << 16];
    uint32_t h = ( addr * 2654435761u + o ) >> 16;
    if ( !seen[h].name || seen[h].addr != addr || seen[h].o != o )
    {
        seen[h].addr = addr; seen[h].o = o;
        seen[h].name = strdup( NameAt( g, o, addr, &seen[h].base ) );
    }
    ref->type = type; ref->addr = addr; ref->name = seen[h].name; ref->base = seen[h].base;
}

/* what the game's words refer to: calls and jumps to a function, gp-relative operands, and lui with the addiu, load or store that completes it */
static void GameRefs( const Game *g, const Fn *x, Ref *ref )
{
    const uint8_t *q = At( g, x->o, x->addr, x->size );
    int at[32], r;
    uint32_t hi[32], i;
    for ( r = 0; r < 32; r++ ) at[r] = -1;
    memset( ref, 0, ( x->size / 4 ) * sizeof( Ref ) );
    for ( i = 0; q && i < x->size / 4; i++ )
    {
        uint32_t w = rd32( q + i * 4 ), op = w >> 26, rs = ( w >> 21 ) & 31, rt = ( w >> 16 ) & 31, rd = ( w >> 11 ) & 31;
        int load = ( op >= 32 && op <= 39 ) || op == 26 || op == 27 || op == 30 || op == 55, mem = load || ( op >= 40 && op <= 63 ) || op == 31;
        if ( op == 2 || op == 3 ) { SetRef( g, x->o, &ref[i], R_MIPS_26, ( w & 0x3ffffff ) << 2 ); continue; }
        if ( ( mem || op == 9 ) && rs == 28 ) SetRef( g, x->o, &ref[i], R_MIPS_GPREL16, g->gp + (int16_t)w );
        else if ( ( mem || op == 9 ) && at[rs] >= 0 )
        {
            uint32_t a = ( hi[rs] << 16 ) + (int16_t)w;
            if ( a >= g->img[0].base && a < 0x2000000 )
            {
                SetRef( g, x->o, &ref[i], R_MIPS_LO16, a );
                ref[at[rs]] = ref[i]; ref[at[rs]].type = R_MIPS_HI16;
            }
        }
        /* a register written holds no address half any more */
        if ( op == 15 ) { at[rt] = i; hi[rt] = w & 0xffff; }
        else if ( load || ( op >= 8 && op < 15 ) || op == 24 || op == 25 ) at[rt] = -1;
        else if ( op == 0 || op == 28 ) at[rd] = -1;
        else if ( op == 17 && rs < 4 ) at[rt] = -1;
    }
}

static const char *TypeName( int t );

/* -x: a function that two names have (one body merged) is listed once */
static void AllRefs( const Game *g )
{
    int i, j;
    for ( i = 0; i < g->nfn; i++ )
    {
        const Fn *x = &g->fn[i];
        Ref *ref;
        if ( i && x[-1].o == x->o && x[-1].addr == x->addr ) continue;
        ref = calloc( x->size / 4 + 1, sizeof( Ref ) );
        GameRefs( g, x, ref );
        for ( j = 0; j < (int)x->size / 4; j++ )
        {
            const Ref *r = &ref[j];
            if ( !r->type ) continue;
            printf( "%s\t%08x\t%s\t", g_ov[x->o], x->addr + j * 4, TypeName( r->type ) );
            if ( r->name[0] == '@' ) printf( "@%08x\n", r->addr );
            else if ( r->addr != r->base ) printf( "%s+0x%x\n", r->name, r->addr - r->base );
            else printf( "%s\n", r->name );
        }
        free( ref );
    }
}

static const char *TypeName( int t )
{
    return t == R_MIPS_26 ? "R_MIPS_26" : t == R_MIPS_GPREL16 ? "R_MIPS_GPREL16" : t == R_MIPS_HI16 ? "R_MIPS_HI16" : "R_MIPS_LO16";
}

static int Unsure( const Ref *r ) { return r->type && ( r->name[0] == '@' || !strncmp( r->name, "func_", 5 ) || r->base != r->addr ); }

/* does the name start at this address: 1 yes, 0 not known, -1 it is known to be elsewhere */
static int StartsAt( const Game *g, const Fn *x, const Obj *ob, const char *nm, uint32_t base )
{
    char key[2][700];
    int i, seen = 0;
    for ( i = 0; i < g->nfn; i++ ) if ( !strcmp( g->fn[i].sym, nm ) && ( g->fn[i].o == x->o || !g->fn[i].o ) ) { if ( g->fn[i].addr == base ) return 1; seen = 1; }
    snprintf( key[0], 700, "%s@%s", nm, g_ov[x->o] ); snprintf( key[1], 700, "%s:%s@%s", nm, ob->unit, g_ov[x->o] );
    for ( i = 0; i < g_nknown; i++ ) if ( !strcmp( g_known[i].key, key[0] ) || !strcmp( g_known[i].key, key[1] ) ) { if ( g_known[i].addr == base ) return 1; seen = 1; }
    return -seen;
}

/* the game's function as assembly: its words, each relocated field reduced to what the name leaves over, as in an object */
static void Target( const Game *g, const Fn *x, const Obj *ob )
{
    const uint8_t *q = At( g, x->o, x->addr, x->size );
    int n = x->size / 4, i, j, k;
    Ref *ref = calloc( n + 1, sizeof( Ref ) );
    struct Pair { uint32_t addr, base; const char *name; int votes; } *pair = calloc( n + 1, sizeof( *pair ) );
    int npair = 0;
    const Elf32_Sym *s = NULL;
    if ( !q ) die( "outside the image", x->sym );
    GameRefs( g, x, ref );
    for ( i = 0; i < ob->nsym; i++ )
        if ( ELF32_ST_TYPE( ob->sym[i].st_info ) == STT_FUNC && ob->sym[i].st_shndx && !strcmp( ob->str + ob->sym[i].st_name, x->sym ) ) { s = &ob->sym[i]; break; }
    if ( !s ) die( "not in the object", x->sym );
    /* an address without a sure name (none, a placeholder's, or inside something that starts before it): what the object's word at the
       same offset refers to, if it is the same operation and the name isn't known to be elsewhere; most places win. So does a name
       known to be at the address when the function table has another one for it */
    for ( i = 0; i < n && i * 4 < (int)s->st_size; i++ )
    {
        const Elf32_Rel *r;
        const Elf32_Sym *to;
        const char *nm;
        uint32_t ow, base;
        k = 0;
        if ( !ref[i].type || ref[i].type == R_MIPS_HI16 ) continue;
        r = RelAt( ob, s->st_shndx, s->st_value + i * 4, &k );
        ow = rd32( ob->b + ob->sh[s->st_shndx].sh_offset + s->st_value + i * 4 );
        if ( !r || (int)ELF32_R_TYPE( r->r_info ) != ref[i].type || ( ow ^ rd32( q + i * 4 ) ) >> 26 ) continue;
        to = &ob->sym[ELF32_R_SYM( r->r_info )];
        nm = Anonymous( ob, to ) ? "@0" : ob->str + to->st_name;
        /* a high half other than 0 is an addend of 32 KB or more: the pair isn't looked up for it */
        base = ref[i].addr - ( ref[i].type == R_MIPS_26 ? ( ow & 0x3ffffff ) << 2 : (uint32_t)(int16_t)ow );
        j = nm[0] == '@' ? 0 : StartsAt( g, x, ob, nm, base );
        if ( j < 0 || ( !j && !Unsure( &ref[i] ) ) ) continue;
        for ( j = 0; j < npair && ( pair[j].addr != ref[i].addr || pair[j].base != base || strcmp( pair[j].name, nm ) ); j++ ) ;
        if ( j == npair ) { pair[npair].addr = ref[i].addr; pair[npair].base = base; pair[npair++].name = nm; }
        pair[j].votes++;
    }
    printf( ".set noreorder\n.set noat\n.text\n.align 4\n.globl \"%s\"\n.type \"%s\", @function\n\"%s\":\n", x->sym, x->sym, x->sym );
    for ( i = 0; i < n; i++ )
    {
        uint32_t w = rd32( q + i * 4 ), add, m;
        const char *name = ref[i].name;
        if ( i * 4 < (int)s->st_size )
        {
            /* the same word but for the object's relocation: a constant that looks like an address (no relocation there), or an
               address that looks like a constant (a microprogram's label) */
            const Elf32_Rel *r;
            uint32_t ow = rd32( ob->b + ob->sh[s->st_shndx].sh_offset + s->st_value + i * 4 );
            k = 0;
            r = RelAt( ob, s->st_shndx, s->st_value + i * 4, &k );
            if ( !r && ow == w ) { printf( "\t.word\t0x%08x\n", w ); continue; }
            if ( r && !ref[i].type && !( ( ow ^ w ) & ~FieldMask( ELF32_R_TYPE( r->r_info ) ) ) )
            {
                const Elf32_Sym *to = &ob->sym[ELF32_R_SYM( r->r_info )];
                printf( "\t.reloc\t., %s, \"%s\"\n\t.word\t0x%08x\n", TypeName( ELF32_R_TYPE( r->r_info ) ), Anonymous( ob, to ) ? "@0" : ob->str + to->st_name, ow );
                continue;
            }
        }
        if ( !ref[i].type ) { printf( "\t.word\t0x%08x\n", w ); continue; }
        add = ref[i].addr - ref[i].base;
        if ( name[0] == '@' ) { name = "@0"; add = 0; }
        {
            int best = 0;
            for ( j = 0; j < npair; j++ ) if ( pair[j].addr == ref[i].addr && pair[j].votes > best ) { best = pair[j].votes; name = pair[j].name; add = ref[i].addr - pair[j].base; }
        }
        m = FieldMask( ref[i].type );
        w = ( w & ~m ) | ( ( ref[i].type == R_MIPS_26 ? add >> 2 : ref[i].type == R_MIPS_HI16 ? ( add + 0x8000 ) >> 16 : add ) & m );
        printf( "\t.reloc\t., %s, \"%s\"\n\t.word\t0x%08x\n", TypeName( ref[i].type ), name, w );
    }
    printf( ".size \"%s\", . - \"%s\"\n", x->sym, x->sym );
}

/* a word by content: a relocated one by its symbol, a branch without its offset */
static uint64_t WordKey( uint32_t w, int type, const char *name )
{
    uint64_t h = 1469598103934665603ull;
    uint32_t op = w >> 26;
    if ( type )
    {
        for ( ; *name && *name != '$'; name++ ) { h = ( h ^ (uint8_t)*name ) * 1099511628211ull; if ( *name == '@' ) break; }
        return ( h << 32 ) ^ ( w & ~FieldMask( type ) );
    }
    if ( op == 1 || ( op >= 4 && op <= 7 ) || ( op >= 20 && op <= 23 ) || ( op == 17 && ( ( w >> 21 ) & 31 ) == 8 ) ) w &= 0xffff0000;
    return w;
}

/* the words left without a partner when the two sides are lined up by content: the stall limit's count */
static int Unpaired( const Game *g, const Cand *c )
{
    const Obj *ob = c->ob;
    const uint8_t *p = ob->b + ob->sh[c->s->st_shndx].sh_offset + c->s->st_value, *q = At( g, c->to->o, c->to->addr, c->to->size );
    int na = c->to->size / 4, nb = c->s->st_size / 4, i, j, k, res;
    Ref *ref = calloc( na + 1, sizeof( Ref ) );
    uint64_t *a = calloc( na + 1, 8 ), *b = calloc( nb + 1, 8 );
    int *prev = calloc( nb + 1, sizeof( int ) ), *cur = calloc( nb + 1, sizeof( int ) );
    if ( !q ) return na;
    GameRefs( g, c->to, ref );
    for ( i = 0; i < na; i++ ) a[i] = WordKey( rd32( q + i * 4 ), ref[i].type, ref[i].name );
    for ( i = 0; i < nb; i++ ) b[i] = WordKey( rd32( p + i * 4 ), 0, NULL );
    for ( k = 0; k < ob->nsh; k++ ) if ( ob->sh[k].sh_type == SHT_REL && ob->sh[k].sh_info == c->s->st_shndx )
        for ( i = 0; i < (int)( ob->sh[k].sh_size / 8 ); i++ )
        {
            const Elf32_Rel *r = (Elf32_Rel *)( ob->b + ob->sh[k].sh_offset ) + i;
            const Elf32_Sym *s = &ob->sym[ELF32_R_SYM( r->r_info )];
            uint32_t off = r->r_offset - c->s->st_value;
            if ( off < c->s->st_size ) b[off / 4] = WordKey( rd32( p + off ), ELF32_R_TYPE( r->r_info ), Anonymous( ob, s ) ? "@" : ob->str + s->st_name );
        }
    for ( i = 1; i <= na; i++ )
    {
        int *t;
        for ( j = 1; j <= nb; j++ ) cur[j] = a[i - 1] == b[j - 1] ? prev[j - 1] + 1 : prev[j] > cur[j - 1] ? prev[j] : cur[j - 1];
        t = prev; prev = cur; cur = t;
    }
    res = ( na > nb ? na : nb ) - prev[nb];
    free( ref ); free( a ); free( b ); free( prev ); free( cur );
    return res;
}

/* ------------------------------------------------------------------ data */

typedef struct { Obj *ob; const Elf32_Sym *s; int o; uint32_t addr; } Place;     /* an object of ours in the game */

static Place *g_place; static int g_nplace, g_maxPlace, g_blind;
static Obj *g_obj; static int g_nobj;

static int IsData( const Obj *ob, const Elf32_Sym *s )
{
    const Elf32_Shdr *h;
    if ( ELF32_ST_TYPE( s->st_info ) != STT_OBJECT || !s->st_size || !s->st_shndx || s->st_shndx >= ob->nsh || Anonymous( ob, s ) ) return 0;
    h = &ob->sh[s->st_shndx];
    return h->sh_type != SHT_NOBITS && h->sh_flags & SHF_ALLOC && ob->str[s->st_name] != '.';
}

static void AddPlace( Obj *ob, const Elf32_Sym *s, int o, uint32_t addr )
{
    int i;
    for ( i = 0; i < g_nplace; i++ )
    {
        const Place *p = &g_place[i];
        if ( p->addr != addr || strcmp( p->ob->str + p->s->st_name, ob->str + s->st_name ) ) continue;
        /* a global several objects hold (a vtable) is one */
        if ( p->s == s || ELF32_ST_BIND( s->st_info ) != STB_LOCAL ) return;
    }
    if ( g_nplace == g_maxPlace ) g_place = realloc( g_place, ( g_maxPlace = g_maxPlace * 2 + 4096 ) * sizeof( Place ) );
    g_place[g_nplace].ob = ob; g_place[g_nplace].s = s; g_place[g_nplace].o = o; g_place[g_nplace++].addr = addr;
}

/* the address the matching functions give a symbol in overlay o, 0 without one */
static uint32_t AddrOf( const Obj *ob, const Elf32_Sym *s, int o )
{
    char key[700];
    const Name *n;
    int local = ELF32_ST_BIND( s->st_info ) == STB_LOCAL;
    snprintf( key, sizeof key, "%s%s%s@%s", ob->str + s->st_name, local ? ":" : "", local ? ob->unit : "", g_ov[o] );
    return ( n = FindName( key ) ) ? n->addr : 0;
}

/* does the game have this function of ours at addr; -1: its table doesn't know the name */
static int FunctionAt( const Game *g, const char *sym, int o, uint32_t addr )
{
    int i, seen = 0;
    for ( i = 0; i < g->nfn; i++ )
    {
        if ( ( g->fn[i].o != o && g->fn[i].o ) || strcmp( g->fn[i].sym, sym ) ) continue;
        if ( g->fn[i].addr == addr ) return 1;
        seen = 1;
    }
    return seen ? 0 : -1;
}

/* up to 40 bytes of a text, a zero as \0, another control byte as a dot */
static const char *Shown( const uint8_t *s, uint32_t n, char *out )
{
    char *d = out;
    for ( ; n-- && d - out < 40; s++ ) if ( *s ) *d++ = *s < ' ' ? '.' : *s; else { *d++ = '\\'; *d++ = '0'; }
    *d = 0;
    return out;
}

/* our bytes [at, at+len) of a section against the game's at addr; 0 with the first difference in why */
static int SameBytes( const Game *g, Obj *ob, int sec, uint32_t at, uint32_t len, int o, uint32_t addr, int depth, char *why, size_t max )
{
    const uint8_t *p = ob->b + ob->sh[sec].sh_offset + at, *q = At( g, o, addr, len );
    uint32_t k;
    if ( !q ) { snprintf( why, max, "outside the image" ); return 0; }
    for ( k = 0; k < len; k++ )
    {
        Elf32_Rel *r = !( ( at + k ) & 3 ) && k + 4 <= len ? RelAt( ob, sec, at + k, NULL ) : NULL;
        const Elf32_Sym *t;
        const char *nm;
        uint32_t add, to, a;
        int i, f;
        if ( !r )
        {
            if ( p[k] == q[k] ) continue;
            if ( !( at & 3 ) && ( k & ~3u ) + 4 <= len && !RelAt( ob, sec, ( at + k ) & ~3u, NULL ) )
                snprintf( why, max, "+0x%x 0x%x, the game's 0x%x", k & ~3u, rd32( p + ( k & ~3u ) ), rd32( q + ( k & ~3u ) ) );
            else snprintf( why, max, "+0x%x byte 0x%x, the game's 0x%x", k, p[k], q[k] );
            return 0;
        }
        t = &ob->sym[ELF32_R_SYM( r->r_info )]; nm = ob->str + t->st_name; add = rd32( p + k ); to = rd32( q + k );
        if ( Anonymous( ob, t ) )
        {
            const Elf32_Shdr *h = &ob->sh[t->st_shndx];
            uint32_t from = t->st_value + add, n;
            /* a place in a function (a switch table), or data that isn't in the file: nothing to read */
            if ( h->sh_type == SHT_NOBITS || h->sh_flags & SHF_EXECINSTR || depth > 3 ) g_blind++;
            else
            {
                const uint8_t *lit = ob->b + h->sh_offset + from;
                char in[300];
                if ( t->st_size > add ) n = t->st_size - add;
                else { for ( n = 0; from + n < h->sh_size && lit[n]; n++ ) ; n += from + n < h->sh_size; }
                if ( !SameBytes( g, ob, t->st_shndx, from, n, o, to, depth + 1, in, sizeof in ) )
                {
                    const char *s = (const char *)At( g, o, to, 1 );
                    int text = s && n > 1 && !lit[n - 1] && lit[0] >= ' ' && lit[0] < 127;
                    if ( text )
                    {
                        uint32_t c = 0, w = 0;                         /* from the word that differs */
                        char x[2][60];
                        for ( ; c + 1 < n && (uint8_t)s[c] == lit[c]; c++ ) if ( lit[c] <= ' ' ) w = c + 1;
                        if ( c - w > 30 ) w = c - 30;
                        snprintf( why, max, "+0x%x text at %u: \"%s\", the game's \"%s\"", k, w, Shown( lit + w, n - w, x[0] ), Shown( (const uint8_t *)s + w, n - w, x[1] ) );
                    }
                    else snprintf( why, max, "+0x%x leads to other data: %s", k, in );
                    return 0;
                }
                /* a literal can hold several strings, and the game records no sizes: bytes between our end and the next place a literal
                   can start (every eighth) are more of the game's */
                if ( !add && n == t->st_size && n && !lit[n - 1] && ob->str[t->st_name] == '@' && !( to & 7 ) )
                {
                    const uint8_t *s = At( g, o, to, ( n + 7 ) & ~7u );
                    uint32_t c = n;
                    char x[60];
                    while ( s && c & 7 && !s[c] ) c++;
                    if ( s && c & 7 )
                    {
                        snprintf( why, max, "+0x%x text ends at %u, the game's goes on: \"%s\"", k, n, Shown( s + n, 24, x ) );
                        return 0;
                    }
                }
            }
        }
        else if ( ( f = FunctionAt( g, nm, o, to - add ) ) >= 0 )
        {
            if ( !f )
            {
                uint32_t base;
                snprintf( why, max, "+0x%x %s, the game's 0x%x %s", k, nm, to, NameAt( g, o, to, &base ) );
                return 0;
            }
        }
        else if ( ( a = AddrOf( ob, t, o ) ) || ( a = AddrOf( ob, t, 0 ) ) )
        {
            if ( a + add != to ) { snprintf( why, max, "+0x%x %s is at 0x%x, the game's points to 0x%x", k, nm, a + add, to ); return 0; }
        }
        else if ( IsData( ob, t ) ) AddPlace( ob, t, o, to - add );
        else
        {
            /* another unit's */
            Obj *d = NULL;
            const Elf32_Sym *ds = NULL;
            int j;
            for ( i = 0; i < g_nobj && !d && !t->st_shndx; i++ ) for ( j = 0; j < g_obj[i].nsym; j++ )
            {
                const Elf32_Sym *u = &g_obj[i].sym[j];
                if ( ELF32_ST_BIND( u->st_info ) != STB_LOCAL && IsData( &g_obj[i], u ) && !strcmp( g_obj[i].str + u->st_name, nm ) ) { d = &g_obj[i]; ds = u; break; }
            }
            if ( d ) AddPlace( d, ds, o, to - add ); else g_blind++;
        }
        k += 3;
    }
    return 1;
}

typedef struct { char unit[200], name[300]; int o; uint32_t addr, size; } Known;

static const Known *KnownAt( const Known *k, int n, int o, uint32_t addr )
{
    int i;
    for ( i = 0; i < n; i++ ) if ( k[i].addr == addr && ( k[i].o == o || !k[i].o ) ) return &k[i];
    return NULL;
}

/* the objects that may be longer than Infection's: see -I above */
static int Longer( const Game *g, char *infection, FILE *f )
{
    static Game d;
    static char l[8192];
    char *dir = strchr( infection, ':' ), *file = dir ? strchr( dir + 1, ':' ) : NULL, *c[8];
    Known *k = calloc( 20000, sizeof( Known ) );
    FILE *in;
    int n = 0, i, j, found = 0;
    if ( !file ) die( "usage", "-I ELF:PRGDIR:FILE" );
    *dir++ = 0; *file++ = 0;
    LoadImages( &d, infection, dir );
    if ( !( in = fopen( file, "r" ) ) ) die( "can't read", file );
    while ( n < 20000 && fgets( l, sizeof l, in ) )
    {
        int o;
        if ( Split( l, c, 8 ) < 6 || ( o = Overlay( c[2] ) ) < 0 ) continue;
        snprintf( k[n].unit, sizeof k[n].unit, "%s", c[1] ); snprintf( k[n].name, sizeof k[n].name, "%s", c[5] );
        k[n].o = o; k[n].addr = strtoul( c[3], NULL, 16 ); k[n++].size = atoi( c[4] );
    }
    fclose( in );
    for ( i = 0; i < g_nplace; i++ )
    {
        const Place *p = &g_place[i];
        const char *nm = p->ob->str + p->s->st_name;
        uint32_t end = p->addr + p->s->st_size, base;
        const uint8_t *q = At( g, p->o, end, 4 ), *was;
        const Known *next;
        if ( !strncmp( nm, "__vt__", 6 ) || p->s->st_size < 8 || end & 3 || !q || !rd32( q ) ) continue;
        for ( j = 0; j < n && ( strcmp( k[j].name, nm ) || strcmp( k[j].unit, p->ob->unit ) ); j++ ) ;
        if ( j == n || !( was = At( &d, k[j].o, k[j].addr + k[j].size, 4 ) ) ) continue;
        next = KnownAt( k, n, k[j].o, k[j].addr + k[j].size );
        if ( !next && rd32( was ) ) continue;
        /* another object of ours starts there */
        for ( j = 0; j < g_nplace && ( g_place[j].addr != end || ( g_place[j].o != p->o && g_place[j].o ) ); j++ ) ;
        if ( j < g_nplace || ( NameAt( g, p->o, end, &base )[0] != '@' && base == end ) ) continue;
        /* the neighbour it had, if that has no address in the game, is most likely what stands there */
        if ( next )
        {
            for ( j = 0; j < g_nplace && strcmp( g_place[j].ob->str + g_place[j].s->st_name, next->name ); j++ ) ;
            if ( j == g_nplace ) continue;
        }
        {
            uint32_t v = rd32( q );
            const uint8_t *t = v >= g->img[0].base ? At( g, p->o, v, 24 ) : NULL;
            char x[60];
            found++;
            fprintf( f, "LONGER\t%s\t%s\t%08x\t%u\t%s\tdata goes on at 0x%08x: 0x%x", p->ob->unit, g_ov[p->o], p->addr, p->s->st_size, nm, end, v );
            if ( t && *t > ' ' ) fprintf( f, " \"%s\"", Shown( t, strnlen( (const char *)t, 24 ), x ) );
            fputc( '\n', f );
        }
    }
    free( k );
    return found;
}

static void Data( const Game *g, const char *path, char *infection )
{
    FILE *f = fopen( path, "w" );
    int i, j, o, same = 0, differ = 0, unknown = 0, longer = infection ? 0 : -1;
    if ( !f ) die( "can't write", path );
    for ( i = 0; i < g_nobj; i++ )
    {
        Obj *ob = &g_obj[i];
        int in[NOV] = { 0 }, any = 0;
        for ( j = 0; j < g->nfn; j++ ) if ( UnitIs( ob, g->fn[j].unit ) ) in[g->fn[j].o] = any = 1;
        for ( j = 0; j < ob->nsym; j++ ) if ( IsData( ob, &ob->sym[j] ) ) for ( o = 0; o < NOV; o++ )
        {
            uint32_t a = AddrOf( ob, &ob->sym[j], o );
            const Img *m = &g->img[0];
            /* an overlay has a global of its own only where the unit is linked into it */
            if ( a && ( !any || in[o] || ( a >= m->base && a - m->base < m->len ) ) ) AddPlace( ob, &ob->sym[j], o, a );
        }
    }
    for ( i = 0; i < g_nplace; i++ )                                    /* grows while it runs */
    {
        Place p = g_place[i];
        char why[300] = "";
        int ok = SameBytes( g, p.ob, p.s->st_shndx, p.s->st_value, p.s->st_size, p.o, p.addr, 0, why, sizeof why );
        ok ? same++ : differ++;
        fprintf( f, "%s\t%s\t%s\t%08x\t%u\t%s\t%s\n", ok ? "SAME" : "DIFF", p.ob->unit, g_ov[p.o], p.addr, p.s->st_size, p.ob->str + p.s->st_name, why );
    }
    for ( i = 0; i < g_nobj; i++ ) for ( j = 0; j < g_obj[i].nsym; j++ )
    {
        const Elf32_Sym *s = &g_obj[i].sym[j];
        const char *nm = g_obj[i].str + s->st_name;
        int k;
        if ( !IsData( &g_obj[i], s ) ) continue;
        for ( k = 0; k < g_nplace; k++ )
            if ( g_place[k].s == s || ( ELF32_ST_BIND( s->st_info ) != STB_LOCAL && !strcmp( g_place[k].ob->str + g_place[k].s->st_name, nm ) ) ) break;
        if ( k < g_nplace ) continue;
        unknown++;
        fprintf( f, "UNKNOWN\t%s\t-\t-\t%u\t%s\t\n", g_obj[i].unit, s->st_size, nm );
    }
    if ( infection ) longer = Longer( g, infection, f );
    fclose( f );
    printf( "port: data: %d objects the same, %d differ, %d no matching function leads to; %d pointers not judged", same, differ, unknown, g_blind );
    if ( longer >= 0 ) printf( "; %d may be longer than ours", longer );
    puts( "" );
}

typedef struct { const char *name; uint32_t size; } Sized;
static int CmpSized( const void *a, const void *b ) { return strcmp( ( (const Sized *)a )->name, ( (const Sized *)b )->name ); }

static int Check( int argc, char **argv )
{
    static Game g;
    int verbose = 0, all = 0, a = 0, i, j, k, ok = 0, okb = 0, tot = 0, lone = 0, conflicts = 0;
    const char *only = NULL, *mapTo = NULL, *words = NULL, *refs = NULL, *target = NULL, *data = NULL;
    char *infection = NULL;
    Sized *sized = NULL;
    int nsized = 0, maxSized = 0;
    for ( ; a < argc && argv[a][0] == '-'; a++ )
    {
        if ( !strcmp( argv[a], "-v" ) ) verbose = 1;
        else if ( !strcmp( argv[a], "-x" ) ) all = 1;
        else if ( !strcmp( argv[a], "-s" ) && a + 1 < argc ) only = argv[++a];
        else if ( !strcmp( argv[a], "-w" ) && a + 1 < argc ) words = argv[++a];
        else if ( !strcmp( argv[a], "-n" ) && a + 1 < argc ) refs = argv[++a];
        else if ( !strcmp( argv[a], "-t" ) && a + 1 < argc ) target = argv[++a];
        else if ( !strcmp( argv[a], "-N" ) && a + 1 < argc ) LoadNames( argv[++a] );
        else if ( !strcmp( argv[a], "-m" ) && a + 1 < argc ) mapTo = argv[++a];
        else if ( !strcmp( argv[a], "-D" ) && a + 1 < argc ) data = argv[++a];
        else if ( !strcmp( argv[a], "-I" ) && a + 1 < argc ) infection = argv[++a];
        else die( "unknown option", argv[a] );
    }
    if ( argc - a < ( refs || all ? 3 : 4 ) ) die( "usage", "port check [-v] [-s SYMBOL] [-m FILE] ELF PRGDIR TABLE OBJ..." );
    LoadImages( &g, argv[a], argv[a + 1] ); LoadTable( &g, argv[a + 2] );
    if ( all ) { AllRefs( &g ); return 0; }
    if ( refs )
    {
        for ( k = 0; k < g.nfn && strcmp( g.fn[k].sym, refs ); k++ ) ;
        if ( k == g.nfn ) die( "not in the table", refs );
        Ref *ref = calloc( g.fn[k].size / 4 + 1, sizeof( Ref ) );
        GameRefs( &g, &g.fn[k], ref );
        for ( i = 0; i < (int)g.fn[k].size / 4; i++ ) if ( ref[i].type ) printf( "  <- %s %s\n", TypeName( ref[i].type ), ref[i].name ); else puts( "" );
        return 0;
    }
    if ( target )
    {
        static Obj ob;
        LoadObj( &ob, argv[a + 3] );
        /* a static's name can be in several units: the object's own */
        for ( k = 0, j = -1; k < g.nfn; k++ ) if ( !strcmp( g.fn[k].sym, target ) && ( j < 0 || UnitIs( &ob, g.fn[k].unit ) ) ) j = k;
        if ( j < 0 ) die( "not in the table", target );
        Target( &g, &g.fn[j], &ob );
        return 0;
    }
    g_cand = calloc( MAXFN * 4, sizeof( Cand ) );
    g_obj = calloc( argc, sizeof( Obj ) );
    for ( i = a + 3; i < argc; i++ )
    {
        Obj *ob = &g_obj[g_nobj++];
        LoadObj( ob, argv[i] );
        for ( j = 0; j < ob->nsym; j++ )
        {
            Elf32_Sym *s = &ob->sym[j];
            if ( ELF32_ST_TYPE( s->st_info ) == STT_OBJECT && s->st_size && s->st_shndx )
            {
                char nm[700];
                if ( ELF32_ST_BIND( s->st_info ) == STB_LOCAL ) snprintf( nm, sizeof nm, "%s:%s", ob->str + s->st_name, ob->unit );
                else snprintf( nm, sizeof nm, "%s", ob->str + s->st_name );
                if ( nsized == maxSized ) sized = realloc( sized, ( maxSized = maxSized * 2 + 8192 ) * sizeof( Sized ) );
                sized[nsized].name = strdup( nm ); sized[nsized++].size = s->st_size;
            }
            if ( ELF32_ST_TYPE( s->st_info ) != STT_FUNC || !s->st_size || !s->st_shndx || s->st_shndx >= ob->nsh ) continue;
            for ( k = 0; k < g.nfn; k++ )
            {
                Fn *x = &g.fn[k];
                /* the unit's own function; a merged copy or a header's is any unit's, a group's file its host's */
                if ( strcmp( x->sym, ob->str + s->st_name ) ) continue;
                if ( ELF32_ST_BIND( s->st_info ) == STB_LOCAL && !words && !UnitIs( ob, x->unit ) && x->unit[0] != '?' ) continue;
                if ( g_ncand == MAXFN * 4 ) die( "too many functions", ob->path );
                g_cand[g_ncand].ob = ob; g_cand[g_ncand].s = s; g_cand[g_ncand++].to = x;
            }
        }
    }
    for ( i = 0; i < g_ncand; i++ ) CompareCode( &g, i );
    Settle( &g );
    /* each name's size: its definition's; without one (data no unit of ours defines) up to the next name, 1 KB at most */
    qsort( sized, nsized, sizeof( Sized ), CmpSized );
    for ( i = 0; i < g_nname; i++ )
    {
        char nm[700];
        Sized w = { nm, 0 }, *z;
        snprintf( nm, sizeof nm, "%s", g_name[i].key ); *strrchr( nm, '@' ) = 0;
        z = bsearch( &w, sized, nsized, sizeof( Sized ), CmpSized );
        if ( ( g_name[i].size = z ? z->size : 0 ) ) { g_name[i].defined = 1; continue; }
        for ( g_name[i].size = 1024, j = 0; j < g_nname; j++ )
            if ( g_name[j].addr > g_name[i].addr && g_name[j].addr - g_name[i].addr < g_name[i].size ) g_name[i].size = g_name[j].addr - g_name[i].addr;
    }
    for ( i = 0; i < g_ncand; i++ )
    {
        Cand *c = &g_cand[i];
        int one = 0;
        for ( j = c->use0; j < c->use1; j++ )
        {
            Use *u = &g_use[j];
            char nm[700];
            int seen = 0, hit = 0;
            Name *n = FindName( u->key );
            snprintf( nm, sizeof nm, "%s", u->key ); *strrchr( nm, '@' ) = 0;
            { char *col = strrchr( nm, ':' ); if ( col && strchr( col, '/' ) ) *col = 0; }
            for ( k = 0; k < g.nfn; k++ ) if ( !strcmp( g.fn[k].sym, nm ) && ( g.fn[k].o == c->to->o || !g.fn[k].o ) ) { seen = 1; if ( g.fn[k].addr == u->addr ) { hit = 1; break; } }
            if ( seen && !hit ) Differ( c, 0, "another function than", nm );
            else if ( !seen && n && n->addr != u->addr ) { Differ( c, 0, "another address than its other users for", nm ); conflicts++; }
            else if ( !seen && n && n->fns < 2 ) one = 1;
        }
        c->use0 = one;
    }
    if ( words )
    {
        for ( i = 0; i < g_ncand && strcmp( words, g_cand[i].to->sym ); i++ ) ;
        if ( i == g_ncand ) die( "not in the object, or not in the table", words );
        Words( &g, &g_cand[i] );
        return 0;
    }
    /* a function several objects hold is one: right if any copy is */
    for ( i = 0; i < g_ncand; i++ )
    {
        Cand *c = &g_cand[i], *b = c;
        if ( c->to->used++ ) continue;
        for ( j = i; j < g_ncand; j++ ) if ( g_cand[j].to == c->to && ( g_cand[j].bad < b->bad ) ) b = &g_cand[j];
        if ( only && strcmp( only, c->to->sym ) ) continue;
        tot++;
        if ( !b->bad ) { ok++; okb += c->to->size; lone += b->use0; }
        if ( verbose || only ) printf( "%s\t%s\t%s\t%08x\t%d\t%s\t%s\t%d\n", b->bad ? "DIFF" : "MATCH", c->to->unit, g_ov[c->to->o], c->to->addr, c->to->size, c->to->sym, b->bad ? b->why : "", b->bad ? Unpaired( &g, b ) : 0 );
    }
    for ( i = j = k = 0; i < g.nfn; i++ ) if ( !strcmp( g.fn[i].kind, "game" ) || !strcmp( g.fn[i].kind, "inline" ) ) { j++; k += g.fn[i].size; }
    printf( "port: %d of %d functions match, %d of %d bytes (%.2f%%); %d compiled ones differ, %d are not in our source\n", ok, j, okb, k, 100.0 * okb / k, tot - ok, j - tot );
    printf( "port: %d of the matches use a name nothing else confirms; %d uses of a name disagree\n", lone, conflicts );
    if ( mapTo )
    {
        FILE *f = fopen( mapTo, "w" );
        if ( !f ) die( "can't write", mapTo );
        for ( i = 0; i < g_nname; i++ ) fprintf( f, "%s\t%08x\t%d\t%u\t%s\n", g_name[i].key, g_name[i].addr, g_name[i].fns, g_name[i].size, g_name[i].defined ? "ours" : "-" );
        fclose( f );
    }
    if ( data ) Data( &g, data, infection );
    return 0;
}

int main( int argc, char **argv )
{
    if ( argc > 2 && !strcmp( argv[1], "table" ) ) return Table( argc - 2, argv + 2 );
    if ( argc > 2 && !strcmp( argv[1], "check" ) ) return Check( argc - 2, argv + 2 );
    fprintf( stderr, "usage: port table ELF PRGDIR DONOR... | port check [-v] [-s SYMBOL] [-m FILE] ELF PRGDIR TABLE OBJ...\n" );
    return 2;
}
