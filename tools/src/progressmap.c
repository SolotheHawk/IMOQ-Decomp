/*
 * progressmap.c -- the README's progress image: a map of each game's code, as an SVG on stdout.
 *
 *   progressmap TITLE FUNCTIONS.TSV STATUS.TSV NOTE [TITLE FUNCTIONS.TSV STATUS.TSV NOTE]...
 *
 * One panel per game. Every function is a rectangle whose area is its size in bytes. The functions of a code unit sit
 * together in a unit's rectangle, the units of the game (source/), the engine (system/) and the header-only inline
 * copies in their own regions: a treemap, laid out with the squarified algorithm. STATUS.TSV has a row per compiled
 * function: unit, symbol, MATCH or another word, and the overlay if the row is for one overlay's copy alone (`port`;
 * `report` leaves it out). Green: it matches. Blue: compiled, but it differs. Grey: the source doesn't have it.
 * Each game's totals go to stderr in the line `report` prints, so that `progress` can check that they agree.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define W        1100.0
#define TOP      70.0            /* the title and the legend */
#define PANELW   531.0
#define HEAD     56.0            /* a panel's title and bar */
#define MAPH     330.0
#define GAP      14.0
#define MAXFN    8000

typedef struct { double x, y, w, h; } Rect;
typedef struct { double v; int id; } Item;
typedef struct { char *unit, *sym, *ovl; char st; } Row;
typedef struct { char *unit, *sym, *ovl; int size; char st; } Fn;
typedef struct { char *name; int region, first, n; double bytes, matched; } Unit;

static const char *regionName[3] = { "game", "engine", "inline" };

static void *Xalloc( size_t n )
{
    void *p = calloc( 1, n );
    if ( !p )
    {
        fprintf( stderr, "progressmap: out of memory\n" );
        exit( 1 );
    }
    return p;
}

static char *Dup( const char *s )
{
    return strcpy( Xalloc( strlen( s ) + 1 ), s );
}

static int ByUnitSym( const void *a, const void *b )
{
    const Row *x = a, *y = b;
    int c = strcmp( x->unit, y->unit );
    return c ? c : strcmp( x->sym, y->sym );
}

static int BySym( const void *a, const void *b )
{
    return strcmp( ( (const Row *)a )->sym, ( (const Row *)b )->sym );
}

static int FnByUnit( const void *a, const void *b )
{
    return strcmp( ( (const Fn *)a )->unit, ( (const Fn *)b )->unit );
}

static int ItemDesc( const void *a, const void *b )
{
    double d = ( (const Item *)b )->v - ( (const Item *)a )->v;
    return d > 0 ? 1 : d < 0 ? -1 : 0;
}

// squarified treemap: items sorted by size, descending; out[item id] is its rectangle inside r
static void Squarify( const Item *it, int n, Rect r, Rect *out )
{
    double total = 0, scale;
    int i = 0, j, k;

    for ( k = 0; k < n; k++ )
    {
        total += it[k].v;
    }
    scale = total > 0 ? r.w * r.h / total : 0;
    while ( i < n )
    {
        double s = r.w < r.h ? r.w : r.h, sum = 0, worst = 1e300;

        if ( r.w < 1e-6 || r.h < 1e-6 )
        {
            for ( ; i < n; i++ )
            {
                out[it[i].id] = ( Rect ){ r.x, r.y, 0, 0 };
            }
            break;
        }
        for ( j = i; j < n; j++ )
        {
            double a = it[j].v * scale, ns = sum + a, mx = it[i].v * scale;
            double r1 = s * s * mx / ( ns * ns ), r2 = ns * ns / ( s * s * a );
            double nw = r1 > r2 ? r1 : r2;
            if ( j > i && nw > worst )
            {
                break;
            }
            sum = ns;
            worst = nw;
        }
        if ( r.w >= r.h )
        {
            double sw = sum / r.h, y = r.y;
            for ( k = i; k < j; k++ )
            {
                double hh = it[k].v * scale / sw;
                out[it[k].id] = ( Rect ){ r.x, y, sw, hh };
                y += hh;
            }
            r.x += sw;
            r.w -= sw;
        }
        else
        {
            double sh = sum / r.w, x = r.x;
            for ( k = i; k < j; k++ )
            {
                double ww = it[k].v * scale / sh;
                out[it[k].id] = ( Rect ){ x, r.y, ww, sh };
                x += ww;
            }
            r.y += sh;
            r.h -= sh;
        }
        i = j;
    }
}

static int Region( const char *unit )
{
    size_t n = strlen( unit );
    if ( n > 2 && unit[n - 2] == '.' && unit[n - 1] == 'h' )
    {
        return 2;
    }
    return !strncmp( unit, "source/", 7 ) ? 0 : !strncmp( unit, "system/", 7 ) ? 1 : 2;
}

static const char *Commas( double v )
{
    static char buf[4][32];
    static int n;
    char raw[32], *o = buf[n = ( n + 1 ) & 3];
    int len = snprintf( raw, sizeof raw, "%.0f", v ), i;

    for ( i = 0; i < len; i++ )
    {
        *o++ = raw[i];
        if ( ( len - i ) % 3 == 1 && i < len - 1 )
        {
            *o++ = ',';
        }
    }
    *o = 0;
    return buf[n];
}

static int Fields( char *line, char **c, int max )
{
    int n = 0;
    line[strcspn( line, "\r\n" )] = 0;
    while ( n < max )
    {
        c[n++] = line;
        if ( !( line = strchr( line, '\t' ) ) )
        {
            break;
        }
        *line++ = 0;
    }
    return n;
}

// the functions of a game, each with its status, sorted by unit
static int Load( const char *functions, const char *status, Fn **out )
{
    char line[1024], *c[8];
    Row *rows = Xalloc( 20000 * sizeof( Row ) ), *bysym;
    Fn *fn = Xalloc( MAXFN * sizeof( Fn ) );
    int nrows = 0, nfn = 0, i, n;
    FILE *f;

    if ( !( f = fopen( status, "r" ) ) )
    {
        perror( status );
        exit( 1 );
    }
    while ( fgets( line, sizeof line, f ) && nrows < 20000 )
    {
        if ( ( n = Fields( line, c, 8 ) ) >= 3 )
        {
            rows[nrows++] = ( Row ){ Dup( c[0] ), Dup( c[1] ), n > 3 ? Dup( c[3] ) : 0, !strcmp( c[2], "MATCH" ) ? 'm' : 's' };
        }
    }
    fclose( f );
    qsort( rows, nrows, sizeof( Row ), ByUnitSym );
    bysym = Xalloc( ( nrows + 1 ) * sizeof( Row ) );
    memcpy( bysym, rows, nrows * sizeof( Row ) );
    qsort( bysym, nrows, sizeof( Row ), BySym );

    if ( !( f = fopen( functions, "r" ) ) )
    {
        perror( functions );
        exit( 1 );
    }
    while ( fgets( line, sizeof line, f ) && nfn < MAXFN )
    {
        if ( Fields( line, c, 8 ) >= 7 && ( !strcmp( c[4], "game" ) || !strcmp( c[4], "inline" ) ) )
        {
            fn[nfn++] = ( Fn ){ Dup( c[3] ), Dup( c[6] ), Dup( c[0] ), atoi( c[2] ), 'n' };
        }
    }
    fclose( f );
    qsort( fn, nfn, sizeof( Fn ), FnByUnit );

    for ( i = 0; i < nfn; i++ )
    {
        Row key = { fn[i].unit, fn[i].sym, 0, 0 }, *r = bsearch( &key, rows, nrows, sizeof( Row ), ByUnitSym );
        int j, row;

        // rows for one overlay's copy: the one of this function's overlay
        if ( r && r->ovl )
        {
            while ( r > rows && !ByUnitSym( r - 1, &key ) )
            {
                r--;
            }
            while ( r < rows + nrows && !ByUnitSym( r, &key ) && strcmp( r->ovl, fn[i].ovl ) )
            {
                r++;
            }
            if ( r == rows + nrows || ByUnitSym( r, &key ) )
            {
                r = 0;
            }
        }
        /* filed under a header, or a merged inline copy, which exists once per overlay that expands it: this
           overlay's copy is matched when a unit of the same overlay has a row for it */
        for ( row = 0; !r && Region( fn[i].unit ) == 2 && row < nrows; row++ )
        {
            if ( strcmp( bysym[row].sym, fn[i].sym ) || bysym[row].ovl )
            {
                continue;
            }
            for ( j = 0; j < nfn && strcmp( fn[j].unit, bysym[row].unit ); j++ )
            {
            }
            if ( j < nfn && !strcmp( fn[j].ovl, fn[i].ovl ) )
            {
                r = &bysym[row];
            }
        }
        if ( r )
        {
            fn[i].st = r->st;
        }
    }
    *out = fn;
    return nfn;
}

// one unit's functions; boxes of one status are one path, which keeps the file small
static void DrawUnit( const Unit *un, const Fn *fn, Rect c )
{
    static Item fi[MAXFN];
    static Rect fr[MAXFN];
    Rect in = { c.x + .7, c.y + .7, c.w - 1.4, c.h - 1.4 };
    const char *st = "msn", *b;
    char label[80];
    int j, pass;

    if ( in.w <= 0.3 || in.h <= 0.3 )
    {
        return;
    }
    for ( j = 0; j < un->n; j++ )
    {
        fi[j] = ( Item ){ fn[un->first + j].size, j };
    }
    qsort( fi, un->n, sizeof( Item ), ItemDesc );
    Squarify( fi, un->n, in, fr );
    for ( ; *st; st++ )
    {
        int any = 0;
        for ( j = 0; j < un->n; j++ )
        {
            Rect q = fr[fi[j].id];
            if ( fn[un->first + fi[j].id].st != *st || q.w <= 0.1 || q.h <= 0.1 )
            {
                continue;
            }
            printf( "%sM%.1f %.1fh%.1fv%.1fh-%.1fz", any++ ? "" : "<path d=\"", q.x, q.y, q.w, q.h, q.w );
        }
        if ( any )
        {
            printf( "\" class=\"f %c\"/>\n", *st );
        }
    }
    // a label on the big units: the name and how much of it matches
    b = strrchr( un->name, '/' );
    snprintf( label, sizeof label, "%s", !strcmp( un->name, "?" ) ? "others" : b ? b + 1 : un->name );
    label[strcspn( label, "." )] = 0;
    if ( c.w > 10 + 5.3 * strlen( label ) && c.w > 34 && c.h > 26 )
    {
        // drawn twice: a dark outline, then the text over it (no reliance on paint-order)
        for ( pass = 0; pass < 2; pass++ )
        {
            printf( "<text x=\"%.1f\" y=\"%.1f\" class=\"%s\">%s</text><text x=\"%.1f\" y=\"%.1f\" class=\"%s\">%.0f%%</text>\n",
                    c.x + 4, c.y + 12, pass ? "k" : "kb", label, c.x + 4, c.y + 23, pass ? "k" : "kb", 100 * un->matched / un->bytes );
        }
    }
}

// one game: its title and totals, a bar of its code bytes, the map
static void Panel( const char *title, const char *note, const Fn *fn, int nfn, double x, double y )
{
    Unit *un = Xalloc( ( nfn + 1 ) * sizeof( Unit ) );
    Item ri[3], *ui = Xalloc( ( nfn + 1 ) * sizeof( Item ) );
    Rect rr[3], *ur = Xalloc( ( nfn + 1 ) * sizeof( Rect ) );
    double fm = 0, bm = 0, bt = 0, rb[3] = { 0 }, bar;
    int nun = 0, i, r, k;

    for ( i = 0; i < nfn; i++ )
    {
        if ( !nun || strcmp( un[nun - 1].name, fn[i].unit ) )
        {
            un[nun].name = fn[i].unit;
            un[nun].region = Region( fn[i].unit );
            un[nun++].first = i;
        }
        un[nun - 1].n++;
        un[nun - 1].bytes += fn[i].size;
        if ( fn[i].st == 'm' )
        {
            un[nun - 1].matched += fn[i].size;
            fm++;
            bm += fn[i].size;
        }
        bt += fn[i].size;
    }
    fprintf( stderr, "matched under the rules: %.0f of %d functions (%.2f%%), %.0f bytes (%.2f%%)\n", fm, nfn, 100 * fm / nfn, bm,
             100 * bm / bt );

    printf( "<text x=\"%.0f\" y=\"%.0f\" class=\"l\">%s</text><text x=\"%.0f\" y=\"%.0f\" class=\"r\">%.*f%% of the code</text>\n", x, y + 14, title,
            x + PANELW, y + 14, bm == bt ? 0 : 1, 100 * bm / bt );
    bar = PANELW * bm / bt;
    printf( "<rect x=\"%.0f\" y=\"%.0f\" width=\"%.0f\" height=\"9\" rx=\"4.5\" class=\"n\"/><rect x=\"%.0f\" y=\"%.0f\" width=\"%.1f\" height=\"9\" rx=\"4.5\" class=\"m\"/>\n",
            x, y + 21, PANELW, x, y + 21, bar < 9 ? 9 : bar );
    printf( "<text x=\"%.0f\" y=\"%.0f\" class=\"d\">%s of %s functions</text><text x=\"%.0f\" y=\"%.0f\" class=\"d\" text-anchor=\"end\">%s</text>\n", x, y + 45,
            Commas( fm ), Commas( nfn ), x + PANELW, y + 45, note );

    for ( k = 0; k < nun; k++ )
    {
        rb[un[k].region] += un[k].bytes;
    }
    for ( r = 0; r < 3; r++ )
    {
        ri[r] = ( Item ){ rb[r], r };
    }
    qsort( ri, 3, sizeof( Item ), ItemDesc );
    Squarify( ri, ri[2].v > 0 ? 3 : 2, ( Rect ){ x, y + HEAD, PANELW, MAPH }, rr );
    for ( r = 0; r < 3; r++ )
    {
        Rect q = rr[r];
        double rm = 0;
        int nu = 0;

        if ( rb[r] <= 0 )
        {
            continue;
        }
        for ( k = 0; k < nun; k++ )
        {
            if ( un[k].region == r )
            {
                ui[nu++] = ( Item ){ un[k].bytes, k };
                rm += un[k].matched;
            }
        }
        if ( q.w > 60 )
        {
            printf( "<text x=\"%.1f\" y=\"%.1f\" class=\"rg\">%s %.0f%%</text>\n", q.x + 2, q.y + 11, regionName[r], 100 * rm / rb[r] );
        }
        else if ( q.w > 34 )
        {
            printf( "<text x=\"%.1f\" y=\"%.1f\" class=\"rg\">%s</text>\n", q.x + 2, q.y + 11, regionName[r] );
        }
        qsort( ui, nu, sizeof( Item ), ItemDesc );
        Squarify( ui, nu, ( Rect ){ q.x, q.y + 15, q.w - 2, q.h - 15 }, ur );
        for ( k = 0; k < nu; k++ )
        {
            DrawUnit( &un[ui[k].id], fn, ur[ui[k].id] );
        }
    }
}

int main( int argc, char **argv )
{
    static const struct { const char *c, *t; } key[3] = { { "m", "matches the retail game" }, { "s", "in our source, but differs" }, { "n", "not in our source, or not compiled yet" } };
    int games = ( argc - 1 ) / 4, i;
    double h = TOP + ( ( games + 1 ) / 2 ) * ( HEAD + MAPH + GAP ), x = 12;

    if ( games < 1 || ( argc - 1 ) % 4 )
    {
        fprintf( stderr, "usage: progressmap TITLE functions.tsv status.tsv NOTE...\n" );
        return 2;
    }
    printf( "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%.0f\" height=\"%.0f\" viewBox=\"0 0 %.0f %.0f\" "
            "role=\"img\" aria-label=\"Map of the decompilation's progress, game by game\">\n", W, h, W, h );
    printf( "<style>text{font-family:-apple-system,Segoe UI,Helvetica,Arial,sans-serif}"
            ".t{font-size:17px;font-weight:600;fill:#e6e8ee}.l{font-size:14px;font-weight:600;fill:#e6e8ee}"
            ".r{font-size:13px;font-weight:600;fill:#e6e8ee;text-anchor:end}.d{font-size:11px;fill:#9aa1b2}"
            ".rg{font-size:10px;font-weight:600;fill:#9aa1b2;letter-spacing:.4px}"
            ".k,.kb{font-size:9.5px;fill:#e6e8ee}.kb{stroke:#14161b;stroke-width:2.5px;stroke-linejoin:round}"
            ".m{fill:#4cc38a}.s{fill:#5d6f99}.n{fill:#3a3e49}.f{stroke:#14161b;stroke-width:.35}</style>\n" );
    printf( "<rect width=\"%.0f\" height=\"%.0f\" rx=\"10\" fill=\"#22252d\"/>\n", W, h );
    printf( "<text x=\"12\" y=\"28\" class=\"t\">The .hack// series: map of the code</text>\n" );
    for ( i = 0; i < 3; i++ )
    {
        printf( "<rect x=\"%.0f\" y=\"43\" width=\"10\" height=\"10\" rx=\"2\" class=\"%s\"/><text x=\"%.0f\" y=\"52\" class=\"d\">%s</text>\n", x, key[i].c, x + 15, key[i].t );
        x += 15 + 5.6 * strlen( key[i].t ) + 20;
    }
    printf( "<text x=\"%.0f\" y=\"52\" class=\"d\" text-anchor=\"end\">each box is a function, sized by its bytes</text>\n", W - 12 );
    for ( i = 0; i < games; i++ )
    {
        char **a = argv + 1 + i * 4;
        Fn *fn;
        int nfn = Load( a[1], a[2], &fn );
        Panel( a[0], a[3], fn, nfn, 12 + ( i % 2 ) * ( PANELW + GAP ), TOP + ( i / 2 ) * ( HEAD + MAPH + GAP ) );
    }
    printf( "</svg>\n" );
    return 0;
}
