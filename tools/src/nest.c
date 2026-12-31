/*
 * nest.c -- splits `if ( a && b )` into two nested ifs (tools/scripts/nestifs)
 *
 *   nest split FILE LINE:K...        the file with each of these conditions split after its Kth operand, on standard output
 *
 *   nest ifs FILE                    a row for every if without an else: its line; the line of the if that holds nothing but it, or 0; the
 *                                    last line of its condition and of its block; the line the block closes on; how many blocks
 *                                    close there one after the other; 1 if an `else if` follows them; how many operands && joins
 *
 * LINE is any line of the condition. An `if` followed by an `else` can't be split, nor one in a macro.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TERMS 32
#define WIDTH     79

typedef struct
{
    const char *head;             /* the first character of the line the if stands on */
    const char *open;             /* its ( */
    const char *close;            /* and ) */
    const char *body;             /* the first character of the line after { */
    const char *end;              /* the first character of the line } stands on */
    const char *next;             /* and of the line after that */
    int indent;
    int terms;
    const char *and[MAX_TERMS];   /* the && after each operand but the last */
} cond_t;

static void Die( const char *msg, const char *arg )
{
    fprintf( stderr, "nest: %s%s\n", msg, arg );
    exit( 2 );
}

static char *Slurp( const char *path )
{
    FILE *f = fopen( path, "rb" );
    char *text;
    long n;

    if ( !f || fseek( f, 0, SEEK_END ) || ( n = ftell( f ) ) < 0 || !( text = malloc( n + 1 ) ) )
    {
        Die( "can't read ", path );
    }
    rewind( f );
    text[fread( text, 1, n, f )] = 0;
    fclose( f );
    return text;
}

/* the character after a string, a character constant or a comment that begins at P; P itself if none does */
static const char *Skip( const char *p )
{
    if ( *p == '"' || *p == '\'' )
    {
        char q = *p++;
        while ( *p && *p != q )
        {
            p += 1 + ( *p == '\\' && p[1] );
        }
        return p + ( *p != 0 );
    }
    if ( p[0] == '/' && p[1] == '/' )
    {
        return p + strcspn( p, "\n" );
    }
    if ( p[0] == '/' && p[1] == '*' )
    {
        const char *e = strstr( p + 2, "*/" );
        return e ? e + 2 : p + strlen( p );
    }
    return p;
}

/* the bracket that closes the one at P */
static const char *Close( const char *p )
{
    int depth = 0;

    while ( *p )
    {
        const char *q = Skip( p );
        if ( q != p )
        {
            p = q;
            continue;
        }
        depth += ( strchr( "([{", *p ) != NULL ) - ( strchr( ")]}", *p ) != NULL );
        if ( !depth )
        {
            return p;
        }
        p++;
    }
    return NULL;
}

static const char *LineStart( const char *text, int line )
{
    for ( ; line > 1 && ( text = strchr( text, '\n' ) ); line-- )
    {
        text++;
    }
    return text;
}

static int LineOf( const char *text, const char *p )
{
    int n = 1;

    for ( ; text < p; text++ )
    {
        n += *text == '\n';
    }
    return n;
}

/* the if whose condition holds LINE; 0 if it isn't one that can be split */
static int Find( const char *text, int line, cond_t *c )
{
    int back;
    const char *p, *q;

    memset( c, 0, sizeof *c );
    for ( back = 0; back < 8 && back < line; back++ )
    {
        p = LineStart( text, line - back );
        if ( !p )
        {
            return 0;
        }
        c->head = p;
        p += c->indent = strspn( p, " " );
        p += strncmp( p, "else if (", 9 ) ? 0 : 5;
        if ( !strncmp( p, "if (", 4 ) )
        {
            c->open = p + 3;
            break;
        }
    }
    if ( !c->open || !( c->close = Close( c->open ) ) || LineOf( text, c->close ) < line )
    {
        return 0;
    }
    /* { and } on lines of their own, as the project writes them */
    p = c->close + 1;
    if ( *p != '\n' || (int)strspn( p + 1, " " ) != c->indent || p[1 + c->indent] != '{' || p[2 + c->indent] != '\n' )
    {
        return 0;
    }
    c->body = p + 3 + c->indent;
    q = Close( p + 1 + c->indent );
    if ( !q || q[1] != '\n' || q[-1 - c->indent] != '\n' )
    {
        return 0;
    }
    c->end = q - c->indent;
    c->next = q + 2;
    if ( !strncmp( c->next + strspn( c->next, " \n" ), "else", 4 ) || memchr( c->body, '\\', c->end - c->body ) )
    {
        return 0;
    }
    c->terms = 1;
    for ( p = c->open + 1; p < c->close; )
    {
        if ( p[0] == '/' && ( p[1] == '/' || p[1] == '*' ) )      /* a comment would move */
        {
            return 0;
        }
        q = Skip( p );
        if ( q == p && strchr( "([", *p ) )
        {
            q = Close( p );
            if ( !q )
            {
                return 0;
            }
        }
        if ( q != p )
        {
            p = q + ( strchr( ")]", *q ) && *q );
            continue;
        }
        if ( ( p[0] == '|' && p[1] == '|' ) || *p == '?' )      /* binds less than &&: one operand */
        {
            c->terms = 1;
            return 1;
        }
        if ( p[0] == '&' && p[1] == '&' )
        {
            if ( c->terms == MAX_TERMS )
            {
                return 0;
            }
            c->and[c->terms++ - 1] = p++;
        }
        p++;
    }
    return 1;
}

/* a condition, from A up to B, on one line where it fits, else broken before && and || that stand outside brackets */
static void Condition( FILE *out, const char *word, const char *a, const char *b, int indent )
{
    char *s = malloc( b - a + 1 ), *w = s, *p, *cut = NULL;
    int column = indent + (int)strlen( word ) + 3, depth = 0;

    for ( ; a < b; a++ )
    {
        if ( isspace( (unsigned char)*a ) )
        {
            if ( w > s && w[-1] != ' ' )
            {
                *w++ = ' ';
            }
        }
        else
        {
            *w++ = *a;
        }
    }
    while ( w > s && w[-1] == ' ' )
    {
        w--;
    }
    *w = 0;
    p = s;
    if ( *p == '(' && Close( p ) == w - 1 )     /* the brackets round a whole operand */
    {
        w[-1] = 0;
        p += 1 + ( p[1] == ' ' );
        w = p + strlen( p );
        while ( w > p && w[-1] == ' ' )
        {
            *--w = 0;
        }
    }
    fprintf( out, "%*s%s ( ", indent, "", word );
    for ( w = p; *w; w++, column++ )
    {
        depth += ( *w == '(' || *w == '[' ) - ( *w == ')' || *w == ']' );
        if ( !depth && w > p && ( !strncmp( w, "&& ", 3 ) || !strncmp( w, "|| ", 3 ) ) )
        {
            cut = w;
        }
        if ( column >= WIDTH - 2 && cut )
        {
            fprintf( out, "%.*s\n%*s", (int)( cut - 1 - p ), p, indent + 5, "" );
            column = indent + 5 + (int)( w - cut );
            p = cut;
            cut = NULL;
        }
    }
    fprintf( out, "%s )\n", p );
    free( s );
}

static int LastFirst( const void *a, const void *b )
{
    return atoi( *(char *const *)b ) - atoi( *(char *const *)a );
}

/* how many blocks close one after the other from C's on; *elseIf: an else if follows them */
static int Braces( const cond_t *c, int *elseIf )
{
    const char *p = c->end;
    int n = 0;

    while ( p[strspn( p, " " )] == '}' && strchr( p, '\n' ) )
    {
        p = strchr( p, '\n' ) + 1;
        n++;
    }
    *elseIf = !strncmp( p + strspn( p, " " ), "else if", 7 );
    return n;
}

int main( int argc, char **argv )
{
    const char *text, *p;
    cond_t c;
    int i;

    if ( argc == 3 && !strcmp( argv[1], "ifs" ) )
    {
        text = Slurp( argv[2] );
        for ( p = text, i = 1; p; p = strchr( p, '\n' ), p += p != NULL, i++ )
        {
            const char *w = p + strspn( p, " " );
            cond_t outer;
            int follows, braces;

            if ( ( !strncmp( w, "if (", 4 ) || !strncmp( w, "else if (", 9 ) ) && Find( text, i, &c ) )
            {
                const char *b = c.head - 1;          /* the outer { and its if, right above */
                int held = 0;

                if ( *w == 'i' && i > 3 && LineStart( text, i - 1 )[c.indent - 4] == '{' && c.indent >= 4 && Find( text, i - 2, &outer )
                     && outer.body == b + 1 && outer.end == c.next )
                {
                    held = LineOf( text, outer.head );
                }
                braces = Braces( &c, &follows );
                printf( "%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n", i, held, LineOf( text, c.close ), LineOf( text, c.end ) - 1, LineOf( text, c.end ), braces, follows, c.terms );
            }
        }
        return 0;
    }
    if ( argc < 4 || strcmp( argv[1], "split" ) )
    {
        Die( "usage: nest split FILE LINE:K... | nest ifs FILE", "" );
    }
    /* from the last to the first: the lines above a split keep their numbers, and a block split in it moves whole */
    qsort( argv + 3, argc - 3, sizeof *argv, LastFirst );
    text = Slurp( argv[2] );
    for ( i = 3; i < argc; i++ )
    {
        int k = strchr( argv[i], ':' ) ? atoi( strchr( argv[i], ':' ) + 1 ) : 0;
        char *made;
        size_t size;
        FILE *out = open_memstream( &made, &size );

        if ( !Find( text, atoi( argv[i] ), &c ) || k < 1 || k >= c.terms )
        {
            Die( "can't split ", argv[i] );
        }
        fwrite( text, 1, c.head - text, out );
        Condition( out, c.head[c.indent] == 'e' ? "else if" : "if", c.open + 1, c.and[k - 1], c.indent );
        fprintf( out, "%*s{\n", c.indent, "" );
        Condition( out, "if", c.and[k - 1] + 2, c.close, c.indent + 4 );
        fprintf( out, "%*s{\n", c.indent + 4, "" );
        for ( p = c.body; p < c.end; )
        {
            int n = strcspn( p, "\n" );
            fprintf( out, "%s%.*s\n", n && *p != '#' ? "    " : "", n, p );
            p += n + 1;
        }
        fprintf( out, "%*s}\n%*s}\n%s", c.indent + 4, "", c.indent, "", c.next );
        fclose( out );
        text = made;
    }
    fputs( text, stdout );
    return 0;
}
