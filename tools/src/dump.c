/*
 * dump.c -- a retail global as a C initializer, read through its type in the debug info
 *
 *   dump ELF NAME [OVERLAY]                   a global, a file static, or a function's static local
 *   dump ELF -a ADDR TYPE [COUNT] [OVERLAY]   COUNT objects of TYPE at an address (hex)
 *   dump ELF -g GAME NAME | -a ADDR ...       the same out of another game of the series (mutation, outbreak, quarantine; run from the
 *                                             repository's root): the bytes and addresses are the game's, the types ELF's. Name the Japanese
 *                                             Vol. 3 as ELF for a type the later games changed. NAME has an address only if a function that
 *                                             matches uses it (`port` works them out). An array has as many elements as our source gives it for
 *                                             that game, if it defines it, else as many as the type: for one that may be longer use -a with a COUNT
 *
 * TYPE is a class, struct, union, enum or typedef the debug info names, or one of: char, s8, u8, short, u16, int,
 * u32, hex, long, u64, float, double, str (a NUL-terminated string), ptr, and any (a string if it is text, else a word as hex and float). OVERLAY (main, gcmn, demo, desktop,
 * toppage) is needed only for an address in the overlays' range (they all load at 0x400800; default gcmn) and for a
 * name several images define.
 * Pointers print as the symbol they point to (`&name+0x10`), a pointer to char as the string: the whole literal, by the size the
 * symbol table gives it, since one can hold several strings, each with its \0. The other games record no sizes: there it ends at the
 * first NUL, and `...` after it says that more follows before the next place a literal can start. Bytes over 0x7f in a string print
 * as \x escapes. Overlay images are read from DATA/ beside the ELF. An object past the end of its image
 * is uninitialized: it says so.
 */
#define DWARF1_NO_MAIN
#include "dwarf1.c"
#include <ctype.h>
#include <glob.h>
#include <strings.h>
#include <unistd.h>

#define NOVL 5
static const char *g_ovl[NOVL] = { "main", "gcmn", "demo", "desktop", "toppage" };
typedef struct { const uint8_t *img; uint32_t base, size; int shndx; } Img;
static Img            g_img[NOVL];
static const uint8_t *g_sym;
static const char    *g_str;
static uint32_t       g_nsym;

/* -g: another game's images and names */
typedef struct { char *name; uint32_t addr, size; int k, ours; } GameName;   /* ours: the size is our compiled object's */
static const char *g_game;
static GameName *g_gname;
static int g_ngname;

static const char *SymName( const uint8_t *s ) { return g_str + rd32( s ); }

static int OvlOfSection( int shndx )
{
    int k;
    for ( k = 0; k < NOVL; k++ ) if ( g_img[k].shndx == shndx ) return k;
    return -1;
}

/* an address seen from image k: an overlay reaches main's memory as well as its own */
static const uint8_t *Bytes( int k, uint32_t addr, uint32_t n )
{
    const Img *m = &g_img[k];
    if ( addr < m->base || addr >= m->base + m->size ) m = &g_img[0];
    if ( addr < m->base || addr - m->base > m->size || n > m->size - ( addr - m->base ) ) return NULL;
    return m->img + ( addr - m->base );
}

static void LoadImages( const char *elf )
{
    uint32_t shoff = rd32( g_elf + 0x20 ), shnum = rd16( g_elf + 0x30 ), i;
    const char *names = (const char *)g_elf + rd32( g_elf + shoff + rd16( g_elf + 0x32 ) * 40 + 16 );
    int k;
    for ( k = 0; k < NOVL; k++ ) g_img[k].shndx = -1;
    for ( i = 0; i < shnum; i++ )
    {
        const uint8_t *sh = g_elf + shoff + i * 40;
        const char *n = names + rd32( sh );
        if ( rd32( sh + 4 ) == 2 )
        {
            g_sym = g_elf + rd32( sh + 16 ); g_nsym = rd32( sh + 20 ) / 16;
            g_str = (const char *)g_elf + rd32( g_elf + shoff + rd32( sh + 24 ) * 40 + 16 );
        }
        for ( k = 0; k < NOVL; k++ )
        {
            size_t l = strlen( g_ovl[k] );
            if ( strncmp( n, g_ovl[k], l ) || strcmp( n + l, k ? ".prg" : "" ) ) continue;
            g_img[k].shndx = i;
            if ( !k ) { g_img[0].img = g_elf + rd32( sh + 16 ); g_img[0].base = rd32( sh + 12 ); g_img[0].size = rd32( sh + 20 ); }
        }
    }
    if ( !g_sym ) die( "no symbol table" );
    for ( k = 1; k < NOVL; k++ )
    {
        char path[512];
        const char *s = strrchr( elf, '/' );
        FILE *f;
        uint8_t *b;
        long size;
        int l = snprintf( path, sizeof path, "%.*sDATA/%s.PRG", s ? (int)( s + 1 - elf ) : 0, elf, g_ovl[k] );
        for ( i = l - 4 - strlen( g_ovl[k] ); path[i]; i++ ) path[i] = toupper( (unsigned char)path[i] );
        if ( !( f = fopen( path, "rb" ) ) ) die( "cannot open an overlay image" );
        fseek( f, 0, SEEK_END ); size = ftell( f ); fseek( f, 0, SEEK_SET );
        b = malloc( size );
        if ( !b || fread( b, 1, size, f ) != (size_t)size ) die( "cannot read an overlay image" );
        fclose( f );
        g_img[k].img = b; g_img[k].base = 0x400800; g_img[k].size = size;
    }
}

static void AddGameName( const char *name, uint32_t addr, uint32_t size, int k, int ours )
{
    static int max;
    if ( g_ngname == max && !( g_gname = realloc( g_gname, ( max = max * 2 + 8192 ) * sizeof( GameName ) ) ) ) die( "out of memory" );
    g_gname[g_ngname].name = strdup( name ); g_gname[g_ngname].addr = addr; g_gname[g_ngname].size = size; g_gname[g_ngname].ours = ours; g_gname[g_ngname++].k = k;
}

static int OvlNamed( const char *s )
{
    int k;
    for ( k = 0; k < NOVL; k++ ) if ( !strcmp( s, g_ovl[k] ) ) return k;
    return -1;
}

static uint8_t *ReadAll( const char *path, uint32_t *size )
{
    FILE *f = fopen( path, "rb" );
    uint8_t *b;
    if ( !f ) { fprintf( stderr, "dump: can't read %s\n", path ); exit( 1 ); }
    fseek( f, 0, SEEK_END ); *size = ftell( f ); rewind( f );
    b = malloc( *size + 1 );
    if ( !b || fread( b, 1, *size, f ) != *size ) die( "cannot read a file" );
    b[*size] = 0;
    fclose( f );
    return b;
}

/* the game's files: a stripped ELF, whose first segment is main, and overlays that say where they load. The names: config/GAME/functions.tsv
   and build/GAME/names.tsv, which `port` writes (NAME[:UNIT]@OVERLAY, address, users, size) */
static void LoadGame( const char *game )
{
    char path[600];
    glob_t gl;
    uint32_t size;
    uint8_t *e, *ph;
    char *l;
    int k;
    snprintf( path, sizeof path, "iso/%s/SLUS_*", game );
    if ( glob( path, 0, NULL, &gl ) || !gl.gl_pathc ) die( "no program in iso/GAME (run from the repository's root)" );
    e = ReadAll( gl.gl_pathv[0], &size );
    ph = e + rd32( e + 0x1c );
    g_img[0].img = e + rd32( ph + 4 ); g_img[0].base = rd32( ph + 8 ); g_img[0].size = rd32( ph + 16 ); g_img[0].shndx = -1;
    for ( k = 1; k < NOVL; k++ )
    {
        char up[16];
        int i;
        for ( i = 0; g_ovl[k][i]; i++ ) up[i] = toupper( (unsigned char)g_ovl[k][i] );
        up[i] = 0;
        snprintf( path, sizeof path, "iso/%s/DATA/%s.PRG", game, up );
        g_img[k].img = ReadAll( path, &g_img[k].size ); g_img[k].base = rd32( g_img[k].img + 8 ); g_img[k].shndx = -1;
    }
    g_game = game;
    snprintf( path, sizeof path, "config/%s/functions.tsv", game );
    for ( l = strtok( (char *)ReadAll( path, &size ), "\n" ); l; l = strtok( NULL, "\n" ) )
    {
        char ov[16], sym[600];
        uint32_t a, n;
        if ( sscanf( l, "%15[^\t]\t%x\t%u\t%*[^\t]\t%*[^\t]\t%*[^\t]\t%599[^\t]", ov, &a, &n, sym ) == 4 && OvlNamed( ov ) >= 0 ) AddGameName( sym, a, n, OvlNamed( ov ), 0 );
    }
    snprintf( path, sizeof path, "build/%s/names.tsv", game );
    if ( access( path, R_OK ) ) { fprintf( stderr, "dump: no %s: run tools/scripts/port %s first\n", path, game ); exit( 1 ); }
    for ( l = strtok( (char *)ReadAll( path, &size ), "\n" ); l; l = strtok( NULL, "\n" ) )
    {
        char key[700], ours[8] = "", *at;
        uint32_t a, n;
        if ( sscanf( l, "%699[^\t]\t%x\t%*d\t%u\t%7s", key, &a, &n, ours ) < 3 || !( at = strrchr( key, '@' ) ) || OvlNamed( at + 1 ) < 0 ) continue;
        *at = 0;
        /* a name that main's data has is seen from every overlay */
        AddGameName( key, a, n, a < g_img[1].base ? 0 : OvlNamed( at + 1 ), !strcmp( ours, "ours" ) );
    }
}

/* the name without its unit */
static int BareLen( const char *n ) { const char *c = strrchr( n, ':' ); return c && strchr( c, '/' ) ? (int)( c - n ) : (int)strlen( n ); }

/* ---------------------------------------------------------------- values */

/* the size of the literal that starts at addr, without the NUL the compiler adds; -1 if the symbol table has none there */
static int LiteralLength( int k, uint32_t addr )
{
    uint32_t i;
    int home = addr >= g_img[k].base && addr < g_img[k].base + g_img[k].size ? k : 0;
    for ( i = 1; !g_game && i < g_nsym; i++ )
    {
        const uint8_t *s = g_sym + i * 16;
        if ( rd32( s + 4 ) == addr && ( s[12] & 0xf ) == 1 && rd16( s + 14 ) == g_img[home].shndx && SymName( s )[0] == '@' ) return rd32( s + 8 ) - 1;
    }
    return -1;
}

static void PrintString( int k, uint32_t addr, uint32_t max )
{
    const uint8_t *p;
    int hex = 0, len = LiteralLength( k, addr );
    putchar( '"' );
    for ( ; ( len >= 0 ? len-- > 0 : max-- > 0 ) && ( p = Bytes( k, addr, 1 ) ) && ( *p || len >= 0 ); addr++ )
    {
        /* \0 would swallow an octal digit after it */
        if ( !*p ) { const uint8_t *q = Bytes( k, addr + 1, 1 ); printf( len > 0 && q && *q >= '0' && *q <= '7' ? "\\0\" \"" : "\\0" ); hex = 0; continue; }
        /* a hex escape swallows the hex digits after it: close the string and open it again */
        if ( hex && isxdigit( *p ) ) printf( "\" \"" );
        hex = 0;
        if ( *p == '"' || *p == '\\' ) printf( "\\%c", *p );
        else if ( *p == '\n' ) printf( "\\n" );
        else if ( *p == '\t' ) printf( "\\t" );
        else if ( *p < 0x20 || *p >= 0x7f ) { printf( "\\x%02x", *p ); hex = 1; }
        else putchar( *p );
    }
    putchar( '"' );
    if ( g_game && max && ( p = Bytes( k, addr, 1 ) ) && !*p )
        for ( addr++; addr & 7; addr++ ) if ( ( p = Bytes( k, addr, 1 ) ) && *p ) { printf( "..." ); break; }
}

/* printable up to its NUL, not empty: ASCII, or Shift-JIS in pairs */
static int IsText( int k, uint32_t addr )
{
    const uint8_t *p;
    uint32_t a;
    for ( a = addr; a - addr < 4096 && ( p = Bytes( k, a, 2 ) ); a++ )
    {
        if ( !*p ) return a > addr;
        if ( ( ( *p >= 0x81 && *p <= 0x9f ) || ( *p >= 0xe0 && *p <= 0xfc ) ) && p[1] >= 0x40 ) { a++; continue; }
        if ( *p >= 0x7f || ( *p < 0x20 && *p != '\n' && *p != '\t' && *p != 0x1b ) ) return 0;
    }
    return 0;
}

static void PrintPointer( int k, uint32_t v, int isChar )
{
    uint32_t i, bv = 0;
    const uint8_t *best = NULL, *p;
    int home;
    if ( !v ) { printf( "0" ); return; }
    if ( g_game && !isChar )
    {
        const GameName *b = NULL;
        for ( i = 0; i < (uint32_t)g_ngname; i++ )
        {
            const GameName *n = &g_gname[i];
            if ( ( n->k && n->k != k ) || n->addr > v || v >= n->addr + ( n->size ? n->size : 1 ) ) continue;
            if ( !b || n->addr > b->addr ) b = n;
        }
        if ( b && v == b->addr ) printf( "&%.*s", BareLen( b->name ), b->name );
        else if ( b ) printf( "&%.*s+0x%x", BareLen( b->name ), b->name, v - b->addr );
        else if ( IsText( k, v ) ) PrintString( k, v, 4096 );
        else printf( "0x%08x", v );
        return;
    }
    if ( isChar && ( p = Bytes( k, v, 1 ) ) ) { PrintString( k, v, 4096 ); return; }
    home = v >= g_img[k].base && v < g_img[k].base + g_img[k].size ? k : v < 0x400800 ? 0 : k;
    for ( i = 1; i < g_nsym; i++ )
    {
        const uint8_t *s = g_sym + i * 16;
        uint32_t a = rd32( s + 4 ), size = rd32( s + 8 );
        int t = s[12] & 0xf;
        if ( ( t != 1 && t != 2 ) || rd16( s + 14 ) != g_img[home].shndx || a > v || v >= a + ( size ? size : 1 ) ) continue;
        if ( !best || a >= bv ) { best = s; bv = a; }
    }
    if ( !best ) printf( "0x%08x", v );
    else if ( v == bv ) printf( "&%s", SymName( best ) );
    else printf( "&%s+0x%x", SymName( best ), v - bv );
}

static void PrintFloat( float f )
{
    char b[48];
    int d;
    for ( d = 1; d < 10; d++ ) { snprintf( b, sizeof b, "%.*g", d, f ); if ( strtof( b, NULL ) == f ) break; }
    printf( "%s%s", b, strpbrk( b, ".en" ) ? "f" : ".0f" );
}

static uint32_t FundSize( uint16_t ft )
{
    switch ( ft )
    {
    case 1: case 2: case 3: case 0x15: return 1;
    case 4: case 5: case 6: return 2;
    case 0xa: case 0xb: case 0xc: case 0xf: case 0x10: case 0x8008: case 0x8108: case 0x8208: return 8;
    case 0xa510: return 16;
    case 0x14: return 0;
    }
    return 4;
}

static void PrintFund( uint16_t ft, const uint8_t *p )
{
    uint64_t q;
    switch ( FundSize( ft ) )
    {
    case 1: printf( "%d", ft == 3 || ft == 0x15 ? p[0] : (int8_t)p[0] ); return;
    case 2: printf( "%d", ft == 6 ? rd16( p ) : (int16_t)rd16( p ) ); return;
    case 16: printf( "0x%08x%08x%08x%08x", rd32( p + 12 ), rd32( p + 8 ), rd32( p + 4 ), rd32( p ) ); return;
    case 8:
        q = rd32( p ) | (uint64_t)rd32( p + 4 ) << 32;
        if ( ft == 0xf || ft == 0x10 ) { double d; memcpy( &d, &q, 8 ); printf( "%.17g", d ); }
        else if ( ft == 0xc || ft == 0x8208 ) printf( "0x%llx", (unsigned long long)q );
        else printf( "%lld", (long long)q );
        return;
    }
    if ( ft == 0xe ) { float f; memcpy( &f, p, 4 ); PrintFloat( f ); }
    else if ( ft == 9 ) printf( rd32( p ) > 0xffff ? "0x%x" : "%u", rd32( p ) );
    else printf( "%d", (int32_t)rd32( p ) );
}

static uint32_t AttrSize( const Attr *a );
static int g_unreadable;

static uint32_t EntrySize( const Entry *t )
{
    Attr a;
    if ( !t ) return 0;
    if ( t->tag == TAG_typedef ) return TypeAttr( t, &a ) ? AttrSize( &a ) : 0;
    if ( t->tag == TAG_pointer_type ) return 4;
    if ( t->tag == TAG_array_type )
    {
        ArrayShape s;
        uint32_t n;
        int k;
        if ( !GetArrayShape( t, &s ) ) return 0;
        for ( n = AttrSize( &s.elem ), k = 0; k < s.ndims; k++ ) n *= s.dims[k];
        return n;
    }
    return U32( t, AT_byte_size, t->tag == TAG_ptr_to_member_type ? 12 : 4 );
}

static uint32_t AttrSize( const Attr *a )
{
    int ptr;
    Entry *t = AttrTarget( a, &ptr );
    if ( ptr ) return 4;
    return t ? EntrySize( t ) : FundSize( AttrFund( a ) );
}

static void PrintAttr( int k, const Attr *a, uint32_t addr, int depth );

static int IsAggregate( const Attr *a )
{
    int ptr;
    Entry *t = AttrTarget( a, &ptr );
    Attr b;
    if ( ptr || !t ) return 0;
    if ( t->tag == TAG_typedef ) return TypeAttr( t, &b ) && IsAggregate( &b );
    return t->tag == TAG_array_type || t->tag == TAG_structure_type || t->tag == TAG_class_type || t->tag == TAG_union_type;
}

/* dimension d of an array: a row of plain values stays on one line, rows of aggregates get a line each */
static void PrintDim( int k, const ArrayShape *s, int d, uint32_t addr, int depth )
{
    uint32_t step = AttrSize( &s->elem );
    int i, agg = d + 1 < s->ndims || IsAggregate( &s->elem );
    for ( i = d + 1; i < s->ndims; i++ ) step *= s->dims[i];
    if ( d + 1 == s->ndims && s->elem.at == AT_fund_type && rd16( s->elem.val ) == 1 )
    {
        /* a char array: a string if it is text, NUL-terminated and zero after that */
        const uint8_t *p = Bytes( k, addr, s->dims[d] );
        int n, text = p != NULL;
        for ( n = 0; text && n < s->dims[d] && p[n]; n++ ) text = p[n] >= 0x20 || p[n] == '\n' || p[n] == '\t';
        if ( n == s->dims[d] ) text = 0;
        for ( i = n; text && i < s->dims[d]; i++ ) text = !p[i];
        if ( text ) { PrintString( k, addr, n ); return; }
    }
    printf( "{" );
    for ( i = 0; i < s->dims[d]; i++ )
    {
        if ( i ) putchar( ',' );
        if ( agg ) printf( "\n%*s/* %d */ ", 4 * ( depth + 1 ), "", i );
        else if ( i && i % 16 == 0 ) printf( "\n%*s", 4 * ( depth + 1 ), "" );
        else putchar( ' ' );
        if ( d + 1 < s->ndims ) PrintDim( k, s, d + 1, addr + i * step, depth + 1 );
        else PrintAttr( k, &s->elem, addr + i * step, depth + 1 );
    }
    if ( agg ) printf( "\n%*s}", 4 * depth, "" ); else printf( " }" );
}

static void PrintEntry( int k, const Entry *t, uint32_t addr, int depth )
{
    const uint8_t *p;
    Attr a;
    Entry *c;
    int n = 0;
    if ( t->tag == TAG_typedef )
    {
        if ( TypeAttr( t, &a ) ) PrintAttr( k, &a, addr, depth ); else printf( "?" );
        return;
    }
    if ( t->tag == TAG_array_type )
    {
        ArrayShape s;
        if ( GetArrayShape( t, &s ) && s.ndims ) PrintDim( k, &s, 0, addr, depth ); else printf( "?" );
        return;
    }
    if ( t->tag == TAG_structure_type || t->tag == TAG_class_type || t->tag == TAG_union_type )
    {
        printf( "{" );
        for ( c = FirstChild( t ); c; c = NextChild( t, c ) )
        {
            uint32_t bits;
            if ( ( c->tag != TAG_member && c->tag != TAG_inheritance ) || !TypeAttr( c, &a ) ) continue;
            printf( n++ ? ", " : " " );
            if ( c->tag == TAG_member && Name( c ) ) printf( "/*%s*/ ", Name( c ) );
            bits = c->tag == TAG_member ? U32( c, AT_bit_size, 0 ) : 0;
            if ( bits )
            {
                /* Metrowerks counts a field's offset from the unit's lowest bit, not from the highest as DWARF 1 has it */
                uint32_t size = U32( c, AT_byte_size, AttrSize( &a ) ), i, off = U32( c, AT_bit_offset, 0 );
                uint64_t v = 0;
                if ( size > 8 || !( p = Bytes( k, addr + MemberOffset( c ), size ) ) ) { printf( "?" ); continue; }
                for ( i = 0; i < size; i++ ) v |= (uint64_t)p[i] << ( 8 * i );
                v >>= off;
                if ( bits < 64 ) v &= ( 1ull << bits ) - 1;
                printf( "%llu", (unsigned long long)v );
            }
            else PrintAttr( k, &a, addr + MemberOffset( c ), depth + 1 );
        }
        printf( " }" );
        return;
    }
    if ( !( p = Bytes( k, addr, EntrySize( t ) ) ) ) { printf( "?" ); g_unreadable = 1; return; }
    if ( t->tag == TAG_enumeration_type )
    {
        uint32_t size = U32( t, AT_byte_size, 4 );
        int32_t v = size == 1 ? (int8_t)p[0] : size == 2 ? (int16_t)rd16( p ) : (int32_t)rd32( p );
        if ( GetAttr( t, AT_element_list, &a ) )
        {
            const uint8_t *q = a.val, *end = a.val + a.len;
            while ( q < end )
            {
                int32_t e = (int32_t)rd32( q );
                e = size == 1 ? (int8_t)e : size == 2 ? (int16_t)e : e;
                if ( e == v ) { printf( "%s", (const char *)q + 4 ); return; }
                q += 4 + strlen( (const char *)q + 4 ) + 1;
            }
        }
        printf( "%d", v );
        return;
    }
    if ( t->tag == TAG_ptr_to_member_type )
    {
        printf( "{ %d, %d, ", (int32_t)rd32( p ), (int32_t)rd32( p + 4 ) );
        PrintPointer( k, rd32( p + 8 ), 0 );
        printf( " }" );
        return;
    }
    PrintPointer( k, rd32( p ), 0 );
}

static void PrintAttr( int k, const Attr *a, uint32_t addr, int depth )
{
    int ptr;
    Entry *t = AttrTarget( a, &ptr );
    const uint8_t *p;
    if ( t && !ptr ) { PrintEntry( k, t, addr, depth ); return; }
    if ( !( p = Bytes( k, addr, ptr ? 4 : FundSize( AttrFund( a ) ) ) ) ) { printf( "?" ); g_unreadable = 1; return; }
    if ( a->at == AT_fund_type ) { PrintFund( rd16( a->val ), p ); return; }
    if ( a->at == AT_mod_fund_type )
    {
        int i, n = 0;
        for ( i = 0; i < (int)a->len - 2; i++ ) n += a->val[i] == 1 || a->val[i] == 2;
        if ( n ) PrintPointer( k, rd32( p ), n == 1 && AttrFund( a ) == 1 );
        else PrintFund( AttrFund( a ), p );
        return;
    }
    PrintPointer( k, rd32( p ), 0 );
}

/* ---------------------------------------------------------------- lookup */

/* the image that defines NAME at ADDR; a function's static local is `name$123` in the symbol table */
static int ImageOf( const char *name, uint32_t addr )
{
    size_t l = strlen( name );
    uint32_t i;
    for ( i = 1; i < g_nsym; i++ )
    {
        const uint8_t *s = g_sym + i * 16;
        const char *n = SymName( s );
        int k;
        if ( rd32( s + 4 ) != addr || strncmp( n, name, l ) || ( n[l] && n[l] != '$' && strncmp( n + l, "__", 2 ) ) ) continue;
        if ( ( k = OvlOfSection( rd16( s + 14 ) ) ) >= 0 ) return k;
    }
    return addr < 0x400800 ? 0 : -1;
}

/* NAME out of the other game: its address from `port`, its type from the debug info's variable of that name */
static int DumpGameName( const char *name, int want )
{
    int i, j, found = 0;
    for ( i = 0; i < g_ngname; i++ )
    {
        const GameName *n = &g_gname[i];
        const Entry *e = NULL;
        const char *unit = n->name + BareLen( n->name );
        char type[512], decl[640];
        Attr loc, a;
        if ( BareLen( n->name ) != (int)strlen( name ) || strncmp( n->name, name, strlen( name ) ) || ( want >= 0 && n->k != want ) ) continue;
        for ( j = 0; j < i && ( g_gname[j].addr != n->addr || g_gname[j].k != n->k || strcmp( g_gname[j].name, n->name ) ); j++ ) ;
        if ( j < i ) continue;
        /* a static of several units: its own unit's variable, if one is named so */
        for ( j = 0; j < g_numEnt; j++ )
        {
            const Entry *v = &g_ent[j], *cu;
            size_t l;
            if ( ( v->tag != TAG_global_variable && v->tag != TAG_local_variable ) || !Name( v ) || strcmp( Name( v ), name ) ) continue;
            if ( !GetAttr( v, AT_location, &loc ) || loc.len != 5 || loc.val[0] != 3 || !TypeAttr( v, &a ) ) continue;
            if ( !e ) e = v;
            cu = CuOf( v );
            if ( !*unit || !Name( cu ) ) continue;
            l = strlen( strrchr( unit, '/' ) + 1 );
            if ( !strncasecmp( BaseName( Name( cu ) ), strrchr( unit, '/' ) + 1, l ) && BaseName( Name( cu ) )[l] == '.' ) { e = v; break; }
        }
        found++;
        printf( "// %s %s %08x%s\n", g_game, g_ovl[n->k], n->addr, unit );
        if ( !e ) { printf( "%s: no variable of this name in the debug info: dump it with -a and a type\n", name ); continue; }
        TypeAttr( e, &a );
        TypeOfAttr( e, type, sizeof type );
        {
            ArrayShape s;
            int ptr;
            uint32_t was = AttrSize( &a );
            const Entry *t = AttrTarget( &a, &ptr );
            if ( n->ours && n->size != was && t && !ptr && t->tag == TAG_array_type && GetArrayShape( t, &s ) && s.ndims && s.dims[0] && !( n->size % ( was / s.dims[0] ) ) )
            {
                printf( "// %u elements in our source for this game, %d in the debug info\n%s = ", n->size / ( was / s.dims[0] ), s.dims[0], name );
                s.dims[0] = n->size / ( was / s.dims[0] );
                PrintDim( n->k, &s, 0, n->addr, 0 );
                printf( ";\n" );
                continue;
            }
            if ( n->ours && n->size != was ) printf( "// %u bytes in our source for this game, %u in the debug info: the type below may be wrong here\n", n->size, was );
        }
        Decl( type, name, decl, sizeof decl );
        if ( !Bytes( n->k, n->addr, AttrSize( &a ) ) ) { printf( "%s;    // uninitialized: not in the image\n", decl ); continue; }
        printf( "%s = ", decl );
        PrintAttr( n->k, &a, n->addr, 0 );
        printf( ";\n" );
    }
    return found;
}

static int DumpName( const char *name, int want )
{
    typedef struct { uint32_t addr; int k; } Seen;
    static Seen seen[256];
    int i, nseen = 0, found = 0;
    for ( i = 0; i < g_numEnt; i++ )
    {
        const Entry *e = &g_ent[i], *cu;
        char type[512], decl[640];
        uint32_t addr;
        Attr loc, a;
        int k, j;
        if ( ( e->tag != TAG_global_variable && e->tag != TAG_local_variable ) || !Name( e ) || strcmp( Name( e ), name ) ) continue;
        if ( !GetAttr( e, AT_location, &loc ) || loc.len != 5 || loc.val[0] != 3 || !TypeAttr( e, &a ) ) continue;
        addr = rd32( loc.val + 1 );
        k = ImageOf( name, addr );
        if ( want >= 0 && k >= 0 && k != want ) continue;
        if ( k < 0 && ( k = want ) < 0 ) { printf( "// %s at %08x: which overlay? name it\n", name, addr ); found++; continue; }
        for ( j = 0; j < nseen && ( seen[j].addr != addr || seen[j].k != k ); j++ ) ;
        if ( j < nseen ) continue;
        if ( nseen < 256 ) { seen[nseen].addr = addr; seen[nseen++].k = k; }
        cu = CuOf( e );
        TypeOfAttr( e, type, sizeof type );
        Decl( type, name, decl, sizeof decl );
        found++;
        printf( "// %s %08x, %u bytes, %s\n", g_ovl[k], addr, AttrSize( &a ), Name( cu ) ? BaseName( Name( cu ) ) : "?" );
        if ( !Bytes( k, addr, AttrSize( &a ) ) ) { printf( "%s;    // uninitialized: not in the image\n", decl ); continue; }
        printf( "%s%s = ", e->tag == TAG_local_variable ? "static " : "", decl );
        PrintAttr( k, &a, addr, 0 );
        printf( ";\n" );
    }
    return found;
}

static void DumpAddr( uint32_t addr, const char *type, int count, int k )
{
    static const struct { const char *name; uint16_t ft; } fund[] = { { "char", 1 }, { "s8", 2 }, { "u8", 3 },
        { "short", 4 }, { "u16", 6 }, { "int", 7 }, { "u32", 9 }, { "long", 0xa }, { "u64", 0xc }, { "float", 0xe },
        { "double", 0xf } };
    const Entry *t = NULL;
    const uint8_t *p;
    int i, j, f = -1, str = !strcmp( type, "str" ), hex = !strcmp( type, "hex" ), any = !strcmp( type, "any" ), ptr = !strcmp( type, "ptr" );
    uint32_t step = 4;
    for ( i = 0; i < (int)( sizeof fund / sizeof *fund ); i++ ) if ( !strcmp( type, fund[i].name ) ) f = i;
    if ( f >= 0 ) step = FundSize( fund[f].ft );
    else if ( !str && !hex && !ptr && !any )
    {
        for ( i = 0; i < g_numEnt && !t; i++ )
        {
            const Entry *e = &g_ent[i];
            if ( ( e->tag == TAG_structure_type || e->tag == TAG_class_type || e->tag == TAG_union_type ||
                   e->tag == TAG_typedef || e->tag == TAG_enumeration_type ) && Name( e ) && !strcmp( Name( e ), type ) ) t = e;
        }
        if ( !t ) die( "no such type" );
        step = EntrySize( t );
    }
    for ( j = 0; j < count; j++ )
    {
        printf( "%s%08x: ", j ? "\n" : "", addr );
        if ( str )
        {
            uint32_t l = 0;
            if ( !Bytes( k, addr, 1 ) ) die( "outside the image" );
            PrintString( k, addr, 4096 );
            while ( ( p = Bytes( k, addr + l, 1 ) ) && *p ) l++;
            addr += l + 1;
            continue;
        }
        if ( !( p = Bytes( k, addr, step ) ) ) die( "outside the image" );
        if ( f >= 0 ) PrintFund( fund[f].ft, p );
        else if ( hex ) printf( "0x%08x", rd32( p ) );
        else if ( any )
        {
            float v;
            memcpy( &v, p, 4 );
            if ( IsText( k, addr ) ) PrintString( k, addr, 4096 );
            else { printf( "0x%08x  ", rd32( p ) ); PrintFloat( v ); }
        }
        else if ( ptr ) PrintPointer( k, rd32( p ), 0 );
        else PrintEntry( k, t, addr, 0 );
        addr += step;
    }
    printf( "\n" );
}

static int OvlArg( const char *s )
{
    int k;
    for ( k = 0; k < NOVL; k++ ) if ( !strcmp( s, g_ovl[k] ) ) return k;
    die( "OVERLAY is main, gcmn, demo, desktop or toppage" );
    return -1;
}

int main( int argc, char **argv )
{
    const char *game = NULL;
    int byAddr;
    if ( argc > 3 && !strcmp( argv[2], "-g" ) ) { game = argv[3]; argv[3] = argv[1]; argv += 2; argc -= 2; }
    byAddr = argc > 2 && !strcmp( argv[2], "-a" );
    if ( argc < ( byAddr ? 5 : 3 ) )
    {
        fprintf( stderr, "usage: dump ELF [-g GAME] NAME [OVERLAY] | dump ELF [-g GAME] -a ADDR TYPE [COUNT] [OVERLAY]\n" );
        return 2;
    }
    LoadElf( argv[1] );
    ParseAll();
    if ( game ) LoadGame( game ); else LoadImages( argv[1] );
    if ( byAddr )
    {
        uint32_t addr = (uint32_t)strtoul( argv[3], NULL, 16 );
        int i = 5, count = 1, k = addr < g_img[1].base ? 0 : 1;
        if ( i < argc && isdigit( (unsigned char)argv[i][0] ) ) count = atoi( argv[i++] );
        if ( i < argc ) k = OvlArg( argv[i] );
        DumpAddr( addr, argv[4], count, k );
    }
    else if ( game && DumpGameName( argv[2], argc > 3 ? OvlArg( argv[3] ) : -1 ) ) ;
    else if ( game ) die( "no function that matches leads to this name: find its address in `DISC=GAME disasm`, then -a" );
    else if ( !DumpName( argv[2], argc > 3 ? OvlArg( argv[3] ) : -1 ) )
        die( "no such variable with an address (an anonymous literal: tools/build/lit; a type at an address: -a)" );
    if ( g_unreadable ) fprintf( stderr, "dump: `?`: outside the image\n" );
    return 0;
}
