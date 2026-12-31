/*
 * extent.h -- where a function stands in its source: its parked block, or its definition found by its mangled name
 * (variants.c, declspec.c)
 */
#ifndef EXTENT_H
#define EXTENT_H

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

#endif
