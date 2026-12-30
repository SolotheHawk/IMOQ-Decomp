// sysdebug.cpp -- debug menu items: plain, on/off, push button, selector, menu and submenu

#include "system/sysdebug.h"
#include "system/system.h"
#include "system/font.h"

/*
================
ccPrtChunkName
================
*/
void ccPrtChunkName( ccChunkIndex * )
{
}

/*
================
ccSysMenuItem::MenuFunc
================
*/
int ccSysMenuItem::MenuFunc()
{
    switch ( status )
    {
    case 0:
        SetFontRGB( font, ccSpriteColorTable[7] );
        break;
    case 1:
        SetFontRGB( font, ccSpriteColorTable[2] );
        break;
    case 2:
        SetFontRGB( font, ccSpriteColorTable[2] );
        break;
    }
    SetFontPos( font, x, y );
    font->MakePacketStr( name, 0 );
    return 0;
}

/*
================
ccSysMenuItemOnOff::MenuFunc
================
*/
int ccSysMenuItemOnOff::MenuFunc()
{
    switch ( status )
    {
    case 0:
        SetFontRGB( font, ccSpriteColorTable[7] );
        break;
    case 1:
        SetFontRGB( font, ccSpriteColorTable[2] );
        break;
    case 2:
        SetFontRGB( font, ccSpriteColorTable[2] );
        break;
    }
    SetFontPos( font, x, y );
    font->MakePacketStr( name, 0 );
    font->MakePacketStr( (char *)( sw ? ":ON" : ":OFF" ), 0 );   // MakePacketStr takes char *
    if ( event & 0x2020 )
    {
        sw = ( sw + 1 ) & 1;
    }
    return 0;
}

/*
================
ccSysMenuItemPush::MenuFunc
================
*/
int ccSysMenuItemPush::MenuFunc()
{
    switch ( status )
    {
    case 0:
        SetFontRGB( font, ccSpriteColorTable[7] );
        break;
    case 1:
        SetFontRGB( font, ccSpriteColorTable[2] );
        break;
    case 2:
        SetFontRGB( font, ccSpriteColorTable[2] );
        break;
    }
    SetFontPos( font, x, y );
    font->MakePacketStr( name, 0 );
    if ( event & 0x20 )
    {
        if ( func )
        {
            ( (void (*)( ccSysMenuItemPush * ))func )( this );
        }
        resetEvent = 0x800;
    }
    return 0;
}

/*
================
ccSysMenuItemSel::MenuFunc
================
*/
int ccSysMenuItemSel::MenuFunc()
{
    switch ( status )
    {
    case 0:
        SetFontRGB( font, ccSpriteColorTable[7] );
        break;
    case 1:
        SetFontRGB( font, ccSpriteColorTable[2] );
        break;
    case 2:
        SetFontRGB( font, ccSpriteColorTable[2] );
        break;
    }
    SetFontPos( font, x, y );
    font->MakePacketStr( name, 0 );
    if ( swmes )
    {
        font->MakePacketStr( swmes[sw], 0 );
        if ( event & 0x2020 )
        {
            sw = ( sw + 1 ) % swnum;
        }
        if ( ( event & 0x800 ) && func )
        {
            ( (void (*)( ccSysMenuItemSel * ))func )( this );
        }
    }
    return 0;
}

/*
================
ccSysMenu::ItemsFunc
================
*/
// invented name: runs the items under the menu, one line below the other from
// (ix, iy), the chosen one with the menu's events; neither MenuFunc records a
// local, so their loop is an inline function's
inline int ccSysMenu::ItemsFunc( short ix, short iy )
{
    int ret;
    int i;
    ccSysMenuItem *item;

    item = root;
    ret = 0;
    for ( i = 0; item; i++ )
    {
        item->x = ix;
        item->y = iy;
        if ( i == activeItem )
        {
            // retail clears the upper half of event's register here (dsll32, dsrl32), which only a 64-bit mask does
            item->event = event & 0xffffffffUL;
            item->status = 1;
        }
        else
        {
            item->event = 0;
            item->status = 0;
        }
        ret |= item->MenuFunc();
        item = item->next;
        iy += 12;
    }
    return ret;
}

/*
================
ccSysMenu::MenuFunc
================
*/
int ccSysMenu::MenuFunc()
{
    if ( event & 0x5000 )
    {
        event &= ~0x2020;
    }
    if ( ItemsFunc( x, y ) == 0 && !( event & 0xa860 ) )
    {
        if ( event & 0x1000 )
        {
            activeItem--;
            if ( activeItem < 0 )
            {
                activeItem = itemMax - 1;
            }
        }
        if ( event & 0x4000 )
        {
            activeItem++;
            if ( activeItem > itemMax - 1 )
            {
                activeItem = 0;
            }
        }
    }
    return 0;
}

/*
================
ccSysSubMenu::MenuFunc
================
*/
int ccSysSubMenu::MenuFunc()
{
    switch ( status )
    {
    case 0:
        SetFontRGB( font, ccSpriteColorTable[7] );
        break;
    case 1:
        SetFontRGB( font, ccSpriteColorTable[2] );
        break;
    case 2:
        SetFontRGB( font, ccSpriteColorTable[2] );
        break;
    }
    SetFontPos( font, x, y );
    font->MakePacketStr( name, 0 );
    SetFontPos( font, x + 72, y );
    font->MakePacketStr( ">", 0 );
    if ( flag == 0 )
    {
        if ( event & 0x2020 )
        {
            flag = 1;
            if ( event & 0x800 )
            {
                goto cancel;
            }
        }
        return 0;
    }
    if ( ItemsFunc( x + 80, y ) == 0 )
    {
        if ( event & 0x800 )
        {
cancel:
            flag = 0;
            activeItem = 0;
            return 0;
        }
        else if ( event & 0x1000 )
        {
            activeItem--;
            if ( activeItem < 0 )
            {
                activeItem = itemMax - 1;
            }
        }
        else if ( event & 0x4000 )
        {
            activeItem++;
            if ( activeItem > itemMax - 1 )
            {
                activeItem = 0;
            }
        }
        else if ( event & 0x8000 )
        {
            flag = 0;
        }
    }
    return 1;
}

