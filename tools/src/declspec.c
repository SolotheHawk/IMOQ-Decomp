/*
 * declspec.c -- the orders of a function's local declarations, as a SPEC for `variants` (variants -d)
 *
 *   declspec FILE SYMBOL [NAME...]     NAME...: the function's locals in the order the debug info lists them
 *
 *   declspec -m FILE SYMBOL [NAME...]  for a function that matches: the original's order alone, all the runs together
 *                                     (`original`) and each by itself (`run2-original`). Two locals of one name: the
 *                                     first run gets the first of them, or (`original-nth`) each run the next one. A
 *                                     run with a comment on several of its locals is left to be done by hand
 *
 * A run is two or more declarations one after the other at one indent, with nothing but comments and blank lines
 * between them: at the function's start, or anywhere a block opens. An initializer may cover several lines; a comment
 * moves with the declaration below it, the blank lines above it go. A run whose text appears twice is left out, as a replacement couldn't name it.
 *
 * Orders, each a variant, at most 24:
 *   debug-info, debug-reverse    the debug info's order and its reverse (names it lacks last)
 *   reverse                      the source's order reversed
 *   reverse-scalars              the same with the arrays left where they are: they take stack slots, the rest registers
 * for all the runs together, then for each run alone where there are several (`run2-reverse`), then
 *   first-NAME, last-NAME        one declaration moved to an end of its run, the longest run first
 * An order equal to the source's, or to one already given, is not repeated. The runs found go to stderr. Exit 1: no run.
 */
#include <ctype.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "extent.h"

#define MAX_LINES 4096
#define MAX_RUNS  32
#define MAX_DECLS 128
#define MAX_VARIANTS 24

typedef struct
{
    int from, to;               /* its lines: the comments above it, to the end of its initializer */
    char name[128];
    int isArray;
} decl_t;

typedef struct
{
    decl_t decl[MAX_DECLS];
    int num;
} run_t;

static char *line[MAX_LINES];
static int numLines;
static run_t run[MAX_RUNS];
static int numRuns;
static char **want;             /* the debug info's order */
static int numWant;
static char *given[MAX_VARIANTS + 1];
static int numGiven;
static int matched;             /* -m */

static void Die( const char *msg, const char *arg )
{
    fprintf( stderr, "declspec: %s%s\n", msg, arg );
    exit( 2 );
}

/* the lines of SYMBOL's parked block without its #ifdef, or of its definition */
static void ReadBlock( const char *path, const char *symbol )
{
    FILE *f = fopen( path, "rb" );
    const char *lo = NULL, *hi = NULL;
    char *text;
    long n;

    if ( !f )
    {
        Die( "can't read ", path );
    }
    fseek( f, 0, SEEK_END );
    n = ftell( f );
    rewind( f );
    text = malloc( n + 1 );
    text[fread( text, 1, n, f )] = 0;
    fclose( f );
    if ( !Extent( text, symbol, &lo, &hi ) )
    {
        Die( "not found, or not alone: ", symbol );
    }
    if ( !strncmp( lo, "#ifdef", 6 ) )
    {
        lo = strchr( lo, '\n' ) + 1;
    }
    while ( lo < hi && numLines < MAX_LINES )
    {
        size_t len = strcspn( lo, "\n" );

        line[numLines] = strndup( lo, len );
        line[numLines][strcspn( line[numLines], "\r" )] = 0;
        numLines++;
        lo += len + 1;
    }
}

static int Indent( const char *s )
{
    return (int)strspn( s, " \t" );
}

/* is line i the start of a declaration; its name, and whether it is an array */
static int IsDeclaration( int i, decl_t *d )
{
    static regex_t start, keyword;
    static int ready;
    const char *s = line[i] + Indent( line[i] );
    regmatch_t m[9];

    if ( !ready )
    {
        /* type words, then the name, array bounds, and `;`, an initializer or constructor arguments */
        regcomp( &start, "^((const|unsigned|signed|static|volatile|struct|class|enum) +)*[A-Za-z_][A-Za-z0-9_:]*( +(const|int|char|short|long))*"
                         "( +|( *[*&])+ *)([A-Za-z_][A-Za-z0-9_]*)((\\[[^]]*\\])*)( *=.*| *\\( .*\\) *;.*| *;.*)$", REG_EXTENDED );
        regcomp( &keyword, "^(return|delete|goto|else|case|new|throw|typedef|break|continue)[^A-Za-z0-9_]", REG_EXTENDED | REG_NOSUB );
        ready = 1;
    }
    if ( !Indent( line[i] ) || !regexec( &keyword, s, 0, NULL, 0 ) || regexec( &start, s, 9, m, 0 ) )
    {
        return 0;
    }
    snprintf( d->name, sizeof( d->name ), "%.*s", (int)( m[7].rm_eo - m[7].rm_so ), s + m[7].rm_so );
    d->isArray = m[8].rm_eo > m[8].rm_so;
    return 1;
}

/* the last line of the statement that starts at line i: brackets closed and a `;` at its end */
static int EndOf( int i )
{
    int depth = 0, j;

    for ( j = i; j < numLines; j++ )
    {
        const char *s, *last = "";

        for ( s = line[j]; *s && strncmp( s, "//", 2 ); s++ )
        {
            depth += ( *s == '{' || *s == '(' ) - ( *s == '}' || *s == ')' );
            last = isspace( (unsigned char)*s ) ? last : s;
        }
        if ( depth <= 0 && *last == ';' )
        {
            return j;
        }
    }
    return i;
}

/* does a comment between the run's declarations speak of more than one of them? */
static int Shared( const run_t *r )
{
    static const char *const word[] = { " these", " them", " both ", " their" };
    int i, k;
    size_t w;

    for ( k = 0; k < r->num; k++ )
    {
        for ( i = r->decl[k].from; i <= r->decl[k].to; i++ )
        {
            const char *s = strstr( line[i], "//" );

            for ( w = 0; s && w < sizeof( word ) / sizeof( word[0] ); w++ )
            {
                if ( strstr( s, word[w] ) )
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}

static void AddRun( const run_t *r )
{
    int i, k, at, size = r->num ? r->decl[r->num - 1].to - r->decl[0].from + 1 : 0, found = 0;

    if ( r->num < 2 || numRuns == MAX_RUNS )
    {
        return;
    }
    for ( at = 0; at + size <= numLines; at++ )
    {
        for ( i = 0; i < size && !strcmp( line[at + i], line[r->decl[0].from + i] ); i++ )
        {
        }
        found += i == size;
    }
    if ( found > 1 )
    {
        return;
    }
    if ( matched && Shared( r ) )
    {
        fprintf( stderr, "by hand: %s ... %s\n", r->decl[0].name, r->decl[r->num - 1].name );
        return;
    }
    run[numRuns++] = *r;
    fprintf( stderr, "run %d:", numRuns );
    for ( k = 0; k < r->num; k++ )
    {
        fprintf( stderr, " %s", r->decl[k].name );
    }
    fprintf( stderr, "\n" );
}

static void FindRuns( void )
{
    static run_t r;
    int i, j, indent = -1, lead = -1, inType = -1;

    for ( i = 0; i < numLines; i++ )
    {
        const char *s = line[i] + Indent( line[i] );
        decl_t d;

        /* a local struct: its members are no locals */
        if ( inType >= 0 )
        {
            inType = Indent( line[i] ) == inType && *s == '}' ? -1 : inType;
            continue;
        }
        if ( ( !strncmp( s, "struct ", 7 ) || !strncmp( s, "union ", 6 ) || !strcmp( s, "struct" ) || !strcmp( s, "union" ) ) && !strpbrk( s, ";=(" ) )
        {
            AddRun( &r );
            r.num = 0;
            lead = -1;
            inType = Indent( line[i] );
            continue;
        }
        if ( !*s || !strncmp( s, "//", 2 ) )
        {
            lead = lead < 0 ? i : lead;
            continue;
        }
        if ( IsDeclaration( i, &d ) )
        {
            if ( r.num == MAX_DECLS || ( r.num && Indent( line[i] ) != indent ) )
            {
                AddRun( &r );
                r.num = 0;
            }
            indent = Indent( line[i] );
            d.from = lead >= 0 ? lead : i;
            for ( j = d.from; !r.num && j < i; j++ )   /* above the first one: only the comment right on it */
            {
                d.from = line[j][Indent( line[j] )] ? d.from : j + 1;
            }
            d.to = i = EndOf( i );
            r.decl[r.num++] = d;
        }
        else
        {
            AddRun( &r );
            r.num = 0;
        }
        lead = -1;
    }
    AddRun( &r );
}

static size_t PutDecl( char *out, size_t cap, const decl_t *d, int blanks )
{
    size_t n = 0;
    int i;

    for ( i = d->from; i <= d->to && n < cap; i++ )
    {
        if ( !blanks && !line[i][Indent( line[i] )] )
        {
            continue;
        }
        n += snprintf( out + n, cap - n, "%s\n", line[i] );
    }
    return n;
}

/* one variant: order[k] is run k's new order, NULL where it stays */
static void Emit( const char *label, int *order[] )
{
    static char text[1 << 18];
    size_t n = 0;
    int k, i;

    for ( k = 0; k < numRuns; k++ )
    {
        for ( i = 0; order[k] && i < run[k].num && order[k][i] == i; i++ )
        {
        }
        if ( !order[k] || i == run[k].num )
        {
            continue;
        }
        n += snprintf( text + n, sizeof( text ) - n, "<<<<\n" );
        for ( i = 0; i < run[k].num; i++ )
        {
            n += PutDecl( text + n, sizeof( text ) - n, &run[k].decl[i], 1 );
        }
        n += snprintf( text + n, sizeof( text ) - n, "====\n" );
        for ( i = 0; i < run[k].num; i++ )
        {
            n += PutDecl( text + n, sizeof( text ) - n, &run[k].decl[order[k][i]], 0 );
        }
        n += snprintf( text + n, sizeof( text ) - n, ">>>>\n" );
        if ( n >= sizeof( text ) - 1 )
        {
            Die( "too much text", "" );
        }
    }
    for ( i = 0; i < numGiven && strcmp( given[i], text ); i++ )
    {
    }
    if ( !n || i < numGiven || numGiven == MAX_VARIANTS )
    {
        return;
    }
    given[numGiven++] = strdup( text );
    printf( "@@ %s\n%s", label, text );
}

enum { DEBUG_INFO, DEBUG_REVERSE, REVERSE, REVERSE_SCALARS, NUM_ORDERS };
static const char *orderName[NUM_ORDERS] = { "debug-info", "debug-reverse", "reverse", "reverse-scalars" };

static void Order( const run_t *r, int kind, int *o )
{
    int used[MAX_DECLS] = { 0 };
    int i, j, n = 0;

    if ( kind == REVERSE )
    {
        for ( i = 0; i < r->num; i++ )
        {
            o[i] = r->num - 1 - i;
        }
        return;
    }
    if ( kind == REVERSE_SCALARS )
    {
        for ( i = 0, j = r->num - 1; i < r->num; i++ )
        {
            o[i] = i;
            if ( !r->decl[i].isArray )
            {
                for ( ; r->decl[j].isArray; j-- )
                {
                }
                o[i] = j--;
            }
        }
        return;
    }
    for ( j = 0; j < numWant; j++ )
    {
        const char *name = want[kind == DEBUG_INFO ? j : numWant - 1 - j];

        for ( i = 0; i < r->num; i++ )
        {
            if ( !used[i] && !strcmp( r->decl[i].name, name ) )
            {
                o[n++] = i;
                used[i] = 1;
                break;
            }
        }
    }
    for ( i = 0; i < r->num; i++ )
    {
        if ( !used[i] )
        {
            o[n++] = i;
        }
    }
}

/* -m: the names were listed from the last declared to the first; NTH: a name's second run gets its second place */
static void Original( int nth, int *order[], int store[][MAX_DECLS] )
{
    int k, i, j, m, n;

    for ( k = 0; k < numRuns; k++ )
    {
        int place[MAX_DECLS];

        for ( i = 0; i < run[k].num; i++ )
        {
            const char *name = run[k].decl[i].name;

            for ( n = 0, m = 0; nth && m < k; m++ )
            {
                for ( j = 0; j < run[m].num; j++ )
                {
                    n += !strcmp( run[m].decl[j].name, name );
                }
            }
            place[i] = i ? place[i - 1] : -1;   /* one the debug info lacks stays behind the one above it */
            for ( j = 0; j < numWant; j++ )
            {
                if ( !strcmp( want[numWant - 1 - j], name ) )
                {
                    place[i] = j;
                    if ( !n-- )
                    {
                        break;
                    }
                }
            }
        }
        order[k] = store[k];
        for ( i = 0; i < run[k].num; i++ )      /* a stable insertion sort */
        {
            for ( j = i; j > 0 && place[order[k][j - 1]] > place[i]; j-- )
            {
                order[k][j] = order[k][j - 1];
            }
            order[k][j] = i;
        }
    }
}

int main( int argc, char **argv )
{
    static int store[MAX_RUNS][MAX_DECLS];
    int *order[MAX_RUNS];
    char label[256];
    int i, k, kind, longest, pass, size;

    if ( argc > 1 && !strcmp( argv[1], "-m" ) )
    {
        matched = 1;
        argv++;
        argc--;
    }
    if ( argc < 3 )
    {
        Die( "usage: declspec [-m] FILE SYMBOL [NAME...]", "" );
    }
    want = argv + 3;
    numWant = argc - 3;
    ReadBlock( argv[1], argv[2] );
    FindRuns();
    if ( !numRuns )
    {
        return 1;
    }
    for ( kind = 0; matched && kind < 2; kind++ )
    {
        int *all[MAX_RUNS];

        Original( kind, all, store );
        Emit( kind ? "original-nth" : "original", all );
        for ( k = 0; numRuns > 1 && k < numRuns; k++ )
        {
            memset( order, 0, sizeof( order ) );
            order[k] = all[k];
            snprintf( label, sizeof( label ), "run%d-original%s", k + 1, kind ? "-nth" : "" );
            Emit( label, order );
        }
    }
    if ( matched )
    {
        return !numGiven;
    }
    for ( kind = 0; kind < NUM_ORDERS; kind++ )
    {
        for ( k = 0; k < numRuns; k++ )
        {
            Order( &run[k], kind, order[k] = store[k] );
        }
        Emit( orderName[kind], order );
    }
    for ( k = 0; numRuns > 1 && k < numRuns; k++ )
    {
        memset( order, 0, sizeof( order ) );
        for ( kind = 0; kind < NUM_ORDERS; kind++ )
        {
            Order( &run[k], kind, order[k] = store[k] );
            snprintf( label, sizeof( label ), "run%d-%s", k + 1, orderName[kind] );
            Emit( label, order );
        }
    }
    for ( size = MAX_DECLS; size > 1; size-- )
    {
        for ( longest = 0; longest < numRuns; longest++ )
        {
            if ( run[longest].num != size )
            {
                continue;
            }
            memset( order, 0, sizeof( order ) );
            order[longest] = store[longest];
            for ( pass = 0; pass < 2; pass++ )
            {
                for ( i = 0; i < size; i++ )
                {
                    int n = 0;

                    for ( k = 0; k < size; k++ )
                    {
                        if ( k != i )
                        {
                            store[longest][n++ + !pass] = k;
                        }
                    }
                    store[longest][pass ? size - 1 : 0] = i;
                    snprintf( label, sizeof( label ), "%s-%s%s", pass ? "last" : "first", run[longest].decl[i].name,
                              longest ? "-inner" : "" );
                    Emit( label, order );
                }
            }
        }
    }
    return 0;
}
