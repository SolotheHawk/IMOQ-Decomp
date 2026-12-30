/*
 * variants SOURCE SYMBOL SPEC OUTDIR -- write one copy of a unit per variant (tools/scripts/variants compiles them)
 *
 * SPEC holds the variants. Each starts with a line `@@ NAME` and holds one or more replacements:
 *
 *      @@ minutes-first
 *      <<<<
 *      the text to replace, whole lines or part of one
 *      ====
 *      its replacement
 *      >>>>
 *
 * The old text must occur exactly once in SYMBOL's parked block (#ifdef NON_MATCHING // ADDR SYMBOL ... #endif), or in
 * its definition when it isn't parked, or, if it isn't there, exactly once in the unit. `<<<< include/source/x.h`
 * replaces in that header instead (up to 8 of them in one variant): its copy goes to OUTDIR/NAME/include/, which the
 * script puts before include/ on the search path. A replacement sees the ones before it. Text matches exactly, indentation included.
 *
 * `@@ *` first: its replacements go into every variant after it (and are no variant themselves).
 * A line `...` alone in the old text stands for any lines up to the text after it, and each such line in the new text
 * puts back what the one of the same number stood for: a long block needs only its first and last lines.
 * `<<<< all` replaces every occurrence in that block or definition (`<<<< all include/...`: in that header).
 *
 * Two short forms. A line `OLD ==> NEW` outside such a section replaces part of a line (both sides exactly as written,
 * the leading blanks included). `<<<< above`, a text and `>>>>`, with no `====`, puts the text before the
 * function's banner: a helper to try.
 *
 * SYMBOL `-`: SOURCE is any file, and every text is looked for in the whole of it (tools/scripts/probe).
 *
 * Writes OUTDIR/NAME.cpp and prints each NAME. Exit 2 with a message naming the variant when a text isn't found.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define MAX_VARIANTS 24
#define MAX_HEADERS 8     /* changed by one variant */

static void Die( const char *name, const char *msg, const char *arg )
{
    fprintf( stderr, "variants: %s%s%s%s\n", name ? name : "", name ? ": " : "", msg, arg ? arg : "" );
    exit( 2 );
}

static char *Slurp( const char *path )
{
    FILE *f = fopen( path, "rb" );
    char *b;
    long n;

    if ( !f )
    {
        Die( NULL, "can't read ", path );
    }
    fseek( f, 0, SEEK_END );
    n = ftell( f );
    rewind( f );
    b = malloc( n + 1 );
    if ( fread( b, 1, n, f ) != (size_t)n )
    {
        Die( NULL, "short read: ", path );
    }
    b[n] = 0;
    fclose( f );
    return b;
}

static void Spill( const char *path, const char *text )
{
    char dir[1024];
    FILE *f;
    char *p;

    snprintf( dir, sizeof dir, "%s", path );
    for ( p = dir + 1; ( p = strchr( p, '/' ) ); p++ )
    {
        *p = 0;
        mkdir( dir, 0777 );
        *p = '/';
    }
    if ( !( f = fopen( path, "wb" ) ) || fputs( text, f ) < 0 || fclose( f ) )
    {
        Die( NULL, "can't write ", path );
    }
}

/* the parked block of SYMBOL: its first character and the one past its #endif */
static int Block( const char *text, const char *sym, const char **lo, const char **hi )
{
    const char *p = text;
    size_t n = strlen( sym );

    while ( ( p = strstr( p, "#ifdef NON_MATCHING // " ) ) )
    {
        const char *s = strchr( p + 23, ' ' );
        if ( s && !strncmp( s + 1, sym, n ) && !isalnum( (unsigned char)s[1 + n] ) && s[1 + n] != '_' )
        {
            *lo = p;
            *hi = strstr( p, "\n#endif" );
            return *hi != NULL;
        }
        p++;
    }
    return 0;
}

/* how many parameters a mangled list has (after its F), -1 for a form not read here (function pointers, arrays) */
static int Mangled( const char *s )
{
    int n = 0;

    if ( !strcmp( s, "v" ) )
    {
        return 0;
    }
    while ( *s )
    {
        char *end;

        s += strspn( s, "PRCUSV" );
        if ( isdigit( (unsigned char)*s ) )
        {
            long len = strtol( s, &end, 10 );
            if ( strlen( end ) < (size_t)len )
            {
                return -1;
            }
            s = end + len;
        }
        else if ( *s && strchr( "bcsilxfdewv", *s ) )
        {
            s++;
        }
        else
        {
            return -1;
        }
        n++;
    }
    return n;
}

/* does the list written from P on, up to END, name every class of a mangled one? */
static int Names( const char *mangled, const char *p, const char *end )
{
    while ( *( mangled += strcspn( mangled, "123456789" ) ) )
    {
        char name[128], *rest;
        long len = strtol( mangled, &rest, 10 );
        const char *at;

        if ( len >= (long)sizeof name || strlen( rest ) < (size_t)len )
        {
            return 0;
        }
        snprintf( name, sizeof name, "%.*s", (int)len, rest );
        at = strstr( p, name );
        if ( !at || at >= end )
        {
            return 0;
        }
        mangled = rest + len;
    }
    return 1;
}

/* the parameters written between the parentheses that open at P */
static int Written( const char *p )
{
    int n = 1, depth = 0;
    const char *q = p + 1;

    q += strspn( q, " \n" );
    if ( *q == ')' || ( !strncmp( q, "void", 4 ) && q[4 + strspn( q + 4, " " )] == ')' ) )
    {
        return 0;
    }
    for ( ; *p; p++ )
    {
        depth += ( *p == '(' ) - ( *p == ')' );
        if ( !depth )
        {
            break;
        }
        n += *p == ',' && depth == 1;
    }
    return n;
}

/* the definition of a function that isn't parked, found by the name SYMBOL mangles (Execute__7ccEvent...): the only one at
   the start of a line (of overloaded ones, the only one with as many parameters
   and the same classes), from there to its closing brace */
static int Defined( const char *text, const char *sym, const char **lo, const char **hi )
{
    char name[256], cls[128] = "", head[400];
    const char *u = sym + 1, *p, *e;
    int n = 0, len, dtor = !strncmp( sym, "__dt__", 6 ), params = -1, fits = 0;
    const char *all[2] = { NULL, NULL }, *list = "";

    while ( ( u = strstr( u, "__" ) ) && !isdigit( (unsigned char)u[2] ) && u[2] != 'F' && u[2] != 'C' )
    {
        u++;
    }
    if ( !u || sscanf( u + 2 + ( u[2] == 'C' ), "%d%n", &len, &n ) != 1 )
    {
        len = n = 0;
    }
    if ( n && len < (int)sizeof cls )
    {
        snprintf( cls, sizeof cls, "%.*s", len, u + 2 + ( u[2] == 'C' ) + n );
    }
    if ( u )
    {
        const char *f = u + 2 + ( u[2] == 'C' ) + n + len;
        f += *f == 'C';
        if ( *f == 'F' )
        {
            list = f + 1;
            params = Mangled( list );
        }
    }
    snprintf( name, sizeof name, "%.*s", u ? (int)( u - sym ) : 255, sym );
    if ( cls[0] && ( dtor || !strcmp( name, "__ct" ) ) )
    {
        snprintf( name, sizeof name, "%s%s", dtor ? "~" : "", cls );
    }
    snprintf( head, sizeof head, "%s%s%s(", cls, cls[0] ? "::" : "", name );
    n = 0;
    for ( p = text; ( p = strstr( p, head ) ); p++ )
    {
        const char *b = p;

        while ( b > text && b[-1] != '\n' )
        {
            b--;
        }
        if ( p > b && ( isalnum( (unsigned char)p[-1] ) || strchr( "_:~", p[-1] ) ) )
        {
            continue;
        }
        e = strpbrk( p, "{;" );
        if ( isspace( (unsigned char)*b ) || strchr( "/#*", *b ) || !e || *e != '{' || !strstr( e, "\n}" ) )
        {
            continue;
        }
        *lo = b;
        *hi = strstr( e, "\n}" ) + 2;
        n++;
        if ( params >= 0 && Written( p + strlen( head ) - 1 ) == params && Names( list, p, e ) )
        {
            all[0] = *lo;
            all[1] = *hi;
            fits++;
        }
    }
    if ( n > 1 && fits == 1 )
    {
        *lo = all[0];
        *hi = all[1];
        n = 1;
    }
    return n == 1;
}

/* SYMBOL's text: its parked block, else its definition */
static int Extent( const char *text, const char *sym, const char **lo, const char **hi )
{
    return Block( text, sym, lo, hi ) || Defined( text, sym, lo, hi );
}

/* the lines a text stands at, for one that isn't unique */
static void Several( const char *name, const char *text, const char *lo, const char *hi, const char *old )
{
    const char *p, *q = text;
    int line = 1, shown = 0;

    fprintf( stderr, "variants: %s: text occurs more than once (`<<<< all` replaces every one), at lines", name );
    for ( p = lo; ( p = strstr( p, old ) ) && p + strlen( old ) <= hi && shown < 8; p++, shown++ )
    {
        for ( ; q < p; q++ )
        {
            line += *q == '\n';
        }
        fprintf( stderr, " %d", line );
    }
    fprintf( stderr, ": %.*s\n", (int)strcspn( old, "\n" ), old );
    exit( 2 );
}

/* where a helper of the function at LO goes: before the function's banner, if one ends right above the block */
static const char *AboveBanner( const char *text, const char *lo )
{
    const char *p;

    if ( lo - text < 4 || strncmp( lo - 3, "*/\n", 3 ) )
    {
        return lo;
    }
    for ( p = lo - 4; p > text; p-- )
    {
        if ( !strncmp( p, "/*\n", 3 ) )
        {
            return p;
        }
        if ( !strncmp( p, "*/", 2 ) )
        {
            break;
        }
    }
    return lo;
}

/* the only occurrence of OLD in [lo, hi); *n counts them */
static const char *Only( const char *lo, const char *hi, const char *old, int *n )
{
    const char *p = lo, *at = NULL;

    *n = 0;
    while ( ( p = strstr( p, old ) ) && p + strlen( old ) <= hi )
    {
        at = at ? at : p;
        ++*n;
        p++;
    }
    return at;
}

/* where the text OLD, read as "piece, ..., piece", stands: pieces are cut at lines holding only `...`. The first piece
   must occur once; each next one is the first occurrence after the one before. SKIP gets what each gap stood for */
#define MAX_GAPS 8
#define GAP "\n...\n"

static const char *Gapped( const char *lo, const char *hi, char *old, int *n, const char **end, char **skip, int *gaps )
{
    char *piece = old, *next = strstr( old, GAP );
    const char *at, *q;

    *gaps = 0;
    if ( next )
    {
        *next = 0;
    }
    at = Only( lo, hi, piece, n );
    if ( next )
    {
        *next = '\n';
    }
    if ( *n != 1 )
    {
        return at;
    }
    q = at + ( next ? next - old : (long)strlen( old ) );
    while ( next )
    {
        const char *e;
        size_t len;

        piece = next + strlen( GAP );
        next = strstr( piece, GAP );
        len = next ? (size_t)( next - piece ) : strlen( piece );
        for ( e = q; e + len + 1 <= hi && ( *e != '\n' || strncmp( e + 1, piece, len ) ); e++ )
        {
        }
        if ( e + len + 1 > hi || *gaps == MAX_GAPS )
        {
            *n = 0;
            return NULL;
        }
        skip[*gaps] = e > q ? strndup( q + 1, e - q - 1 ) : strdup( "" );
        ++*gaps;
        q = e + 1 + len;
    }
    *end = q;
    return at;
}

/* NEW with its k-th `...` line replaced by the k-th gap's text */
static char *Fill( const char *name, const char *new, char **skip, int gaps )
{
    size_t n = strlen( new ) + 1;
    char *out;
    int i, k = 0;

    for ( i = 0; i < gaps; i++ )
    {
        n += strlen( skip[i] );
    }
    out = calloc( n, 1 );
    while ( *new )
    {
        const char *nl = strchr( new, '\n' );
        size_t len = nl ? (size_t)( nl - new ) : strlen( new );

        if ( gaps && len == 3 && !strncmp( new, "...", 3 ) )
        {
            if ( k == gaps )
            {
                Die( name, "more `...` lines in the new text than in the old", NULL );
            }
            strcat( out, skip[k++] );
        }
        else
        {
            strncat( out, new, len );
        }
        if ( !nl )
        {
            break;
        }
        strcat( out, "\n" );
        new = nl + 1;
    }
    return out;
}

/* a text that isn't found: the line of it where the best try stops agreeing, which is where to look */
static void NotFound( const char *name, const char *lo, const char *hi, const char *old )
{
    const char *p, *bad = old;
    size_t best = 0, k;
    char line[256];

    for ( p = lo; p < hi; p++ )
    {
        for ( k = 0; p + k < hi && old[k] && p[k] == old[k]; k++ )
        {
        }
        if ( k > best )
        {
            best = k;
        }
    }
    for ( p = old; p < old + best; p++ )
    {
        if ( *p == '\n' )
        {
            bad = p + 1;
        }
    }
    snprintf( line, sizeof line, "%.*s", (int)strcspn( bad, "\n" ), bad );
    fprintf( stderr, "variants: %s: text not found; the closest place differs in or after its line: %s\n", name, line );
    exit( 2 );
}

/* the text between the line after *p and the line that is exactly MARK (or starts with it); *p moves past it */
static char *Part( char **p, const char *mark, const char *name )
{
    char *b = *p, *e = b;

    while ( *e )
    {
        char *nl = strchr( e, '\n' );
        if ( !strncmp( e, mark, 4 ) && ( e[4] == '\n' || e[4] == '\r' || !e[4] ) )
        {
            char *t = strndup( b, e - b );
            size_t n = strlen( t );
            if ( n && t[n - 1] == '\n' )
            {
                t[n - 1] = 0;
            }
            *p = nl ? nl + 1 : e + strlen( e );
            return t;
        }
        if ( !nl )
        {
            break;
        }
        e = nl + 1;
    }
    Die( name, "no line ", mark );
    return NULL;
}

int main( int argc, char **argv )
{
    char *spec, *unit, *p, *text = NULL, *header[MAX_HEADERS], *common[MAX_HEADERS];
    char name[64] = "", hpath[MAX_HEADERS][512], path[1024];
    int count = 0, headers = 0, commons = 0, shared = 0, h;
    char *arrow;

    if ( argc != 5 )
    {
        Die( NULL, "usage: variants SOURCE SYMBOL SPEC OUTDIR", NULL );
    }
    unit = Slurp( argv[1] );
    spec = Slurp( argv[3] );
    for ( p = spec;; )
    {
        char *nl = strchr( p, '\n' );
        int end = !*p;

        /* the arrow of this line, with or without a text after it (none: the old text goes) */
        arrow = strstr( p, " ==>" );
        if ( arrow && ( ( nl && arrow > nl ) || ( arrow[4] && !strchr( " \r\n", arrow[4] ) ) ) )
        {
            arrow = NULL;
        }
        if ( end || !strncmp( p, "@@ ", 3 ) )
        {
            if ( text && shared )
            {
                /* the shared replacements: what every later variant starts from */
                unit = text;
                commons = headers;
                memcpy( common, header, sizeof common );
            }
            else if ( text )
            {
                snprintf( path, sizeof path, "%s/%s.cpp", argv[4], name );
                Spill( path, text );
                for ( h = 0; h < headers; h++ )
                {
                    snprintf( path, sizeof path, "%s/%s/%s", argv[4], name, hpath[h] );
                    Spill( path, header[h] );
                }
                printf( "%s\n", name );
            }
            if ( end )
            {
                break;
            }
            shared = p[3] == '*';
            if ( shared && count )
            {
                Die( NULL, "`@@ *` comes before the first variant", NULL );
            }
            if ( shared )
            {
                strcpy( name, "*" );
            }
            else if ( ++count > MAX_VARIANTS )
            {
                Die( NULL, "more than 24 variants in one batch", NULL );
            }
            if ( !shared && sscanf( p + 3, "%60[A-Za-z0-9_.-]", name ) != 1 )
            {
                Die( NULL, "a variant's name is letters, digits, _ . or -", NULL );
            }
            text = strdup( unit );
            headers = commons;
            memcpy( header, common, sizeof header );
        }
        else if ( !strncmp( p, "<<<< above", 10 ) && strchr( " \r\n", p[10] ) )
        {
            const char *lo, *hi, *at;
            char *add, *out;

            if ( !text )
            {
                Die( NULL, "a replacement before the first `@@ NAME`", NULL );
            }
            if ( !Extent( text, argv[2], &lo, &hi ) )
            {
                Die( name, "`<<<< above`: the function's definition isn't found", NULL );
            }
            p = nl ? nl + 1 : p + strlen( p );
            add = Part( &p, ">>>>", name );
            at = AboveBanner( text, lo );
            out = malloc( strlen( text ) + strlen( add ) + 3 );
            sprintf( out, "%.*s%s\n\n%s", (int)( at - text ), text, add, at );
            text = out;
            continue;
        }
        else if ( !strncmp( p, "<<<<", 4 ) || arrow )
        {
            char file[512] = "", **buf = &text, *old, *new, *out, *skip[MAX_GAPS];
            const char *at = NULL, *lo = NULL, *hi = NULL, *till = NULL;
            int n = 0, gaps = 0, all, block;

            if ( !text )
            {
                Die( NULL, "a replacement before the first `@@ NAME`", NULL );
            }
            if ( strncmp( p, "<<<<", 4 ) )
            {
                all = 0;
                old = strndup( p, arrow - p );
                arrow += arrow[4] == ' ' ? 5 : 4;
                new = strndup( arrow, strcspn( arrow, "\r\n" ) );
                p = nl ? nl + 1 : p + strlen( p );
            }
            else
            {
                all = !strncmp( p + 4, " all", 4 ) && strchr( " \r\n", p[8] );
                sscanf( p + ( all ? 8 : 4 ), "%*[ ]%511[^\r\n]", file );
                p = nl ? nl + 1 : p + strlen( p );
                old = Part( &p, "====", name );
                new = Part( &p, ">>>>", name );
            }
            if ( !*old )
            {
                Die( name, "empty text to replace", NULL );
            }
            if ( file[0] )
            {
                if ( strncmp( file, "include/", 8 ) || strstr( file, ".." ) )
                {
                    Die( name, "a header is a path under include/, not ", file );
                }
                for ( h = 0; h < headers && strcmp( hpath[h], file ); h++ )
                {
                }
                if ( h == MAX_HEADERS )
                {
                    Die( name, "more than 8 headers in one variant", NULL );
                }
                if ( h == headers )
                {
                    strcpy( hpath[h], file );
                    header[headers++] = Slurp( file );
                }
                buf = &header[h];
            }
            block = !file[0] && Extent( text, argv[2], &lo, &hi );
            if ( all )
            {
                const char *q;
                char *t;

                if ( !file[0] && !block )
                {
                    Die( name, "`<<<< all`: the function's definition isn't found", NULL );
                }
                if ( !block )
                {
                    lo = *buf;
                    hi = lo + strlen( lo );
                }
                if ( !Only( lo, hi, old, &n ) )
                {
                    NotFound( name, lo, hi, old );
                }
                out = t = malloc( strlen( *buf ) + n * strlen( new ) + 1 );
                memcpy( t, *buf, lo - *buf );
                t += lo - *buf;
                while ( ( q = strstr( lo, old ) ) && q + strlen( old ) <= hi )
                {
                    memcpy( t, lo, q - lo );
                    t = stpcpy( t + ( q - lo ), new );
                    lo = q + strlen( old );
                }
                strcpy( t, lo );
                *buf = out;
                continue;
            }
            if ( block )
            {
                at = Gapped( lo, hi, old, &n, &till, skip, &gaps );
                if ( n > 1 && !strstr( old, GAP ) )
                {
                    Several( name, *buf, lo, hi, old );
                }
            }
            if ( !n )
            {
                at = Gapped( *buf, *buf + strlen( *buf ), old, &n, &till, skip, &gaps );
            }
            if ( n > 1 && !strstr( old, GAP ) )
            {
                Several( name, *buf, *buf, *buf + strlen( *buf ), old );
            }
            if ( n > 1 )
            {
                Die( name, "text occurs more than once: ", old );
            }
            if ( !n )
            {
                NotFound( name, block ? lo : *buf, block ? hi : *buf + strlen( *buf ), old );
            }
            new = Fill( name, new, skip, gaps );
            out = malloc( strlen( *buf ) + strlen( new ) + 1 );
            memcpy( out, *buf, at - *buf );
            strcpy( out + ( at - *buf ), new );
            strcat( out, till );
            *buf = out;
            continue;
        }
        else if ( text && strspn( p, " \t\r" ) != strcspn( p, "\n" ) )
        {
            /* skipped, it would leave the source as it was, and the variant would seem to match */
            Die( name, "neither a replacement nor a variant's name: ", strndup( p, strcspn( p, "\n" ) ) );
        }
        p = nl ? nl + 1 : p + strlen( p );
    }
    if ( !count )
    {
        Die( NULL, shared ? "`@@ *` alone: its replacements need a variant (`@@ NAME`) to go into" : "no `@@ NAME` line in the SPEC", NULL );
    }
    return 0;
}
