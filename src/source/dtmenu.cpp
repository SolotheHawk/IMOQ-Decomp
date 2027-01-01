// dtmenu.cpp -- the option and save menu of the title screen and the desktop (ccDtMenu), the in-game menu's counterpart
//
// Retail was compiled from this file without debug info, so the file's name is invented and no locals are recorded: they
// are ccMenuCtrl's (menu.cpp), whose functions these repeat.

#include "source/evmng.h"
#include "source/mother.h"
#include "source/message.h"
#include "source/menumsg.h"
#include "source/mcard.h"
#include "source/filelib.h"
#include "source/camera.h"
#include "source/opening.h"
#include "source/sndlib.h"
#include "system/libccs2.h"
#include "system/fade.h"
#include "system/font.h"
#include "system/syslayer.h"
#include "system/system.h"
#include "system/sysview.h"
#include "system/thread.h"

// pad bits (invented names, after the SCE pad's)
#define PAD_START   0x0800
#define PAD_UP      0x1000
#define PAD_RIGHT   0x2000
#define PAD_DOWN    0x4000
#define PAD_LEFT    0x8000

// the menus: display type, width, height, then the menus its entries open
static short defOptionMenu[10] = { 7, 9, 7, 2, 3, 4, 5, 10, 11, 6 };
static short defTitleOptionMenu[9] = { 5, 9, 6, 2, 3, 4, 5, 10, 11 };
static short defNothingMenu[3] = { 4, 0, 0 };
static short defDialogMenu[5] = { 11, 6, 2, -1, -1 };

static ccMenuElement dtMenuElementData[DTMENU_NUM + 1] = {
    { "Options", "OPTION", defOptionMenu },
    { "Options", 0, defTitleOptionMenu },
    { "Controller", 0, defNothingMenu },
    { "Vibrate", 0, defNothingMenu },
    { "Adjust Screen", 0, defNothingMenu },
    { "Sound", 0, defNothingMenu },
    { "Title Screen", 0, defDialogMenu },
    { "\x83t\x83" "F\x81[\x83h", 0, defNothingMenu },
    { "\x83Z\x81[\x83u\x91I\x91\xf0", 0, defDialogMenu },
    { "\x83Z\x81[\x83u", 0, defNothingMenu },
    { "Voiceover", 0, defNothingMenu },
    { "Movie Text", 0, defNothingMenu },
    { 0, 0, defNothingMenu },
};

static ccFileList flContMenu = { 5, "XCONTROL.CCS" };

// invented names, after menu.cpp's: the buttons with their sounds, which differ on the title screen
static inline int ccPushButton()
{
    if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        if ( game->GetStatus() != 1 )
        {
            ccSeOn( 19 );
        }
        else
        {
            ccSeOn( 7 );
        }
        return saveData->assignPADcancel;
    }
    if ( ccSys->pad[0].push & saveData->assignPADok )
    {
        if ( game->GetStatus() != 1 )
        {
            ccSeOn( 18 );
        }
        else
        {
            ccSeOn( 4 );
        }
        return saveData->assignPADok;
    }
    return 0;
}

static inline int ccPushCancel()
{
    if ( ccSys->pad[0].push & saveData->assignPADcancel )
    {
        if ( game->GetStatus() != 1 )
        {
            ccSeOn( 19 );
        }
        else
        {
            ccSeOn( 7 );
        }
        return saveData->assignPADcancel;
    }
    return 0;
}

static inline int ccPushOK()
{
    if ( ccSys->pad[0].push & saveData->assignPADok )
    {
        if ( game->GetStatus() != 1 )
        {
            ccSeOn( 18 );
        }
        else
        {
            ccSeOn( 4 );
        }
        return saveData->assignPADok;
    }
    return 0;
}

// invented name: three help lines shown for a moment (retail evaluates the third line first)
static inline void ccDispHelp( char *m0, char *m1, char *m2 )
{
    ccMsg->DispInfo( m0, m1, m2, 0 );
}

/*
================
ccThDtMenuDelete
================
*/
static void ccThDtMenuDelete( void *m )
{
    delete (ccDtMenu *)m;
    dtMenu = 0;
}

/*
================
ccThDtMenuDeleteInstant
================
*/
static void ccThDtMenuDeleteInstant( void *m )
{
    if ( ( (ccDtMenu *)m )->still )
    {
        ( (ccDtMenu *)m )->StillOff();
    }
}

/*
================
ccDtMenu::ccDtMenu
================
*/
ccDtMenu::ccDtMenu()
{
    menu = -1;
    menuNext = -1;
    menuStatus = 0;
    proccess = 0;
    waitCount = 0;
    externFlag = 0;
    openReqNum = -1;
    still = 0;
    alpha = 0;
    noiz = 0;
    fade = -1;
    forbid = 0;
    dispFlag = 1;
    menuLayer = new ccLayer( 242, 0 );
    ccLayer::active = menuLayer;
    menuLayer->SetViewFrameDesktop( 0.0f, 0.0f, 512.0f, 384.0f );
    ccInitMenuWindow( menuLayer );
    menuWindow = new ccMenuWindow;
    menuWindow->SetPrim( 192, 0 );
    menuWindow->SetLayer( menuLayer );
    menuWindowA = new ccSprite;
    menuWindowA->SetPrim( 48, 0 );
    menuWindowA->CopyTex( menuWin );
    menuWindowA->SetLayer( menuLayer );
    menuWindowA->SetBlend( 1 );
    menuKanji = new ccKanji( 3, 24 );
    menuKanji->SetLayer( menuLayer );
    for ( int i = 0; i < 4; i++ )
    {
        settingKanji[i] = new ccKanji( 3, 32 );
        settingKanji[i]->SetLayer( menuLayer );
    }
    menuFont = new ccFont;
    menuFont->SetPrim( 320, 0 );
    menuFont->CopyTex( fontTex );
    menuFont->SetLayer( menuLayer );
    menuFade = new ccScFade;
    menuFade->SetLayer( menuLayer );
    menuMask = new ccSprite;
    menuMask->SetPrim( 64, 0 );
    menuMask->SetLayer( menuLayer );
    menuNoiz = new ccNoiz;
    ccMsg = new ccMessage;
    ccMsg->layer = menuLayer;
    InitMenuList();
}

/*
================
ccDtMenu::~ccDtMenu
================
*/
ccDtMenu::~ccDtMenu()
{
    delete ccMsg;
    delete menuNoiz;
    delete menuMask;
    delete menuFade;
    delete menuFont;
    for ( int i = 0; i < 4; i++ )
    {
        delete settingKanji[i];
    }
    delete menuKanji;
    delete menuWindowA;
    delete menuWindow;
    delete menuWin;
    delete menuLayer;
}

/*
================
ccDtMenu::InitMenuList
================
*/
void ccDtMenu::InitMenuList()
{
    int i;

    for ( i = 0; i < DTMENU_NUM + 1; i++ )
    {
        menuListDt[i].Init( &dtMenuElementData[i] );
    }
}

/*
================
ccDtMenu::Disp
================
*/
void ccDtMenu::Disp()
{
    ccMenuList *ml;
    int i;
    int x;
    int y;
    int w;

    ml = &menuListDt[menu];
    font = menuFont;
    switch ( menuStatus )
    {
    case 0:
        alpha = 0;
        break;
    case 1:
        alpha += 12;
        if ( alpha >= 128 )
        {
            alpha = 128;
            menuStatus = 2;
        }
        break;
    case 2:
        alpha = 128;
        break;
    case 3:
        alpha -= 14;
        if ( alpha <= 0 )
        {
            alpha = 0;
            menuStatus = 0;
        }
        break;
    }
    menuWindow->SetAlpha( alpha );
    menuWindow->SetType( 1 );
    if ( exceptionDisp )
    {
        ExceptionDisp();
    }
    if ( alpha )
    {
        switch ( ml->disp )
        {
        case 4:
            break;
        case 5:
            x = 193;
            y = 152;
            if ( game->GetStatus() == 1 )
            {
                y += 12;
            }
            w = ml->x;
            break;
        case 7:
            x = 193;
            y = 152;
            w = ml->x;
            menuWindow->SetPos( 179.0f, 136.0f );
            menuWindow->DispSquare( ml->x, ml->y, ccListTitle( ml ) );
            break;
        case 11:
            x = 214;
            y = 264;
            w = ml->x;
            menuWindow->SetPos( 200.0f, 248.0f );
            menuWindow->DispSquare( ml->x, ml->y, 0 );
            break;
        }
        if ( ml->disp != 4 )
        {
            menuKanji->SetClm( 16, 0, 0, 1 );
            for ( i = 0; i < ml->y; i++ )
            {
                SetSpriteColor( menuKanji, 7 );
                if ( ml->select == i )
                {
                    if ( ml->disp != 5 )
                    {
                        menuWindow->DispSelectCursol( x - 14, y + i * 20, w, ml->select, alpha, 3 );
                    }
                    if ( game->GetStatus() == 1 )
                    {
                        SetSpriteColor( menuKanji, 20 );
                    }
                }
                menuKanji->SetAlpha( alpha );
                if ( game->GetStatus() == 1 )
                {
                    menuKanji->SetPos( x, y + i * 24 );
                }
                else if ( ml->disp == 10 )
                {
                    menuKanji->SetPos( x + 14, y + i * 20 );
                }
                else
                {
                    menuKanji->SetPos( x, y + i * 20 );
                }
                menuKanji->MakePacket( i, 1 );
            }
        }
    }
    ccMsg->Disp();
    menuKanji->SendPacket();
    for ( i = 0; i < 4; i++ )
    {
        settingKanji[i]->SendPacket();
    }
    menuFont->SendPacket();
    menuWindowA->SendPacket();
    menuWindow->SendPacket();
    menuMask->SendPacket();
    menuWin->Trans();
    menuFade->SendPacket();
    menuNoiz->Draw();
    font = fontDef;
}

/*
================
ccDtMenu::ExceptionDisp
================
*/
void ccDtMenu::ExceptionDisp()
{
    switch ( menu )
    {
    case 2:
        ControllerMenuDisp();
        break;
    case 3:
        VibrationMenuDisp();
        break;
    case 4:
        ScreenMenuDisp();
        break;
    case 5:
        SoundMenuDisp();
        break;
    case 9:
        SaveMenuDisp();
        break;
    case 10:
        VoiceMenuDisp();
        break;
    case 11:
        StrwinMenuDisp();
        break;
    }
}

/*
================
ccDtMenu::StillOff
================
*/
void ccDtMenu::StillOff()
{
    still = 0;
    fontOnFlip();
    menuLayer->OnFlipExcept();
}

inline void ccDtMenu::StillOn()
{
    still = 1;
    fontOffFlip();
    menuLayer->OffFlipExcept();
    DecFlipFlag( menuNoiz->noizLayer );
    DecFlipFlag( &ccSys->stillLayer );
    DecFlipFlag( game->layer );
}

/*
================
ccDtMenu::OpenMenu
================
*/
void ccDtMenu::OpenMenu( short t )
{
    openReqNum = -1;
    menuNext = t;
    menu = t;
    menuListDt[menu].prev = -1;
    menuStatus = 1;
    proccess = 0;
    waitCount = 0;
    if ( game->GetStatus() != 1 )
    {
        if ( still == 0 )
        {
            ccSleepAllThread();
            StillOn();
        }
        if ( menu != 7 )
        {
            ccSeOn( 16 );
        }
    }
    menuWindow->InitCursol( 0 );
    externFlag = 0;
}

inline void ccDtMenu::CloseMenu()
{
    menuNext = -1;
    menuStatus = 3;
    if ( still == 1 )
    {
        ccWakeAllThread();
        Disp();
        ccBreathThread( 1 );
        StillOff();
    }
}

inline void ccDtMenu::ReturnMenu()
{
    menuNext = menuListDt[menu].prev;
    menuStatus = 3;
    proccess = 0;
    waitCount = 0;
    menuWindow->InitCursol( 1 );
}

inline void ccDtMenu::ChangeMenu( int m )
{
    menuNext = m;
    if ( m != -1 )
    {
        menuListDt[menuNext].prev = menu;
        proccess = 0;
        waitCount = 0;
    }
    menuStatus = 3;
}

inline void ccDtMenu::ChangeStatus( int n )
{
    if ( n == DTMENU_NUM )
    {
        if ( menuStatus == 0 )
        {
            menu = menuNext;
            if ( menu != -1 )
            {
                menuStatus = 1;
            }
        }
        menuWindow->InitCursol( 1 );
    }
}

inline void ccDtMenu::ExtractChoices()
{
    short *data;
    char *str;
    short num;
    int i;
    ccMenuList *ml;

    str = (char *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( str + 192 );
    ml = &menuListDt[menu];
    data = ml->data;
    num = ml->y;

    str[0] = 0;
    for ( i = 0; i < num; i++ )
    {
        ccMenuList *item = &menuListDt[*data++];
        char *name = item->element->str;
        ccKanjiStrcat( str, name, 16 );
    }
    menuKanji->Extract( str );
    ccSys->spadAdrs = (unsigned int)str;
}

/*
================
ccDtMenu::CheckMenuType
================
*/
int ccDtMenu::CheckMenuType()
{
    int n = menu;

    if ( n != menuNext )
    {
        n = DTMENU_NUM;
    }
    return n;
}

/*
================
ccDtMenu::Select
================
*/
void ccDtMenu::Select( int pn, int lim )
{
    ccMenuList *ml;

    ml = &menuListDt[menu];
    if ( ml->y > 0 )
    {
        if ( ccSys->pad[0].repeat & PAD_UP )
        {
            ml->select--;
            ccSeOn( 17 );
        }
        else if ( ccSys->pad[0].repeat & PAD_DOWN )
        {
            ml->select++;
            ccSeOn( 17 );
        }
        if ( ml->select < 0 )
        {
            if ( lim & 2 )
            {
                ml->select = 0;
            }
            else
            {
                ml->select = ml->y - 1;
            }
        }
        else if ( ml->select >= ml->y )
        {
            if ( lim & 2 )
            {
                ml->select = ml->y - 1;
            }
            else
            {
                ml->select = 0;
            }
        }
    }
}

/*
================
ccDtMenu::SelectXY
================
*/
void ccDtMenu::SelectXY( int x0, int x1, int y0, int y1, int lim, int xs, int ys )
{
    ccMenuList *ml;

    ml = &menuListDt[menu];
    if ( ccSys->pad[0].repeat & PAD_DOWN )
    {
        ccSeOn( 17 );
        ml->sy += ys;
        if ( y1 < ml->sy )
        {
            if ( lim & 2 )
            {
                ml->sy = y1;
            }
            else
            {
                ml->sy = y0;
            }
        }
    }
    else if ( ccSys->pad[0].repeat & PAD_UP )
    {
        ccSeOn( 17 );
        ml->sy -= ys;
        if ( ml->sy < y0 )
        {
            if ( lim & 2 )
            {
                ml->sy = y0;
            }
            else
            {
                ml->sy = y1;
            }
        }
    }
    if ( ccSys->pad[0].repeat & PAD_RIGHT )
    {
        ccSeOn( 17 );
        ml->sx += xs;
        if ( x1 < ml->sx )
        {
            if ( lim & 1 )
            {
                ml->sx = x1;
            }
            else
            {
                ml->sx = x0;
            }
        }
    }
    else if ( ccSys->pad[0].repeat & PAD_LEFT )
    {
        ccSeOn( 17 );
        ml->sx -= xs;
        if ( ml->sx < x0 )
        {
            if ( lim & 1 )
            {
                ml->sx = x0;
            }
            else
            {
                ml->sx = x1;
            }
        }
    }
}

/*
================
ccThDtMenu
================
*/
void ccThDtMenu( void *data )
{
    ccTscb *tscb;
    int n;

    tscb = (ccTscb *)data;
    tscb->SetName( "DT MENU" );
    tscb->mask |= 2;
    dtMenu = new ccDtMenu;
    tscb->SetDelete( ccThDtMenuDelete, dtMenu );
    tscb->SetDeleteI( ccThDtMenuDeleteInstant, dtMenu );
    while ( 1 )
    {
        tscb->Breath( 1 );
        n = dtMenu->openReqNum;
        if ( n >= 0 )
        {
            dtMenu->OpenMenu( n );
        }
        dtMenu->ChangeStatus( dtMenu->CheckMenuType() );
        switch ( dtMenu->CheckMenuType() )
        {
        case -1:
            if ( game->enableReset && game->GetStatus() != 1 && ( ccSys->pad[0].push & PAD_START ) && !dtMenu->forbid )
            {
                if ( eventMng->CheckOperate( 11, 0 ) && eventMng->CheckOperate( 28, 0 ) )
                {
                    dtMenu->OpenMenu( 0 );
                }
            }
            break;
        case 0:
            dtMenu->SystemMenu();
            break;
        case 1:
            dtMenu->SystemMenu();
            break;
        case 2:
            dtMenu->ControllerMenu();
            break;
        case 3:
            dtMenu->VibrationMenu();
            break;
        case 4:
            dtMenu->ScreenMenu();
            break;
        case 5:
            dtMenu->SoundMenu();
            break;
        case 6:
            dtMenu->ResetMenu();
            break;
        case 10:
            dtMenu->VoiceMenu();
            break;
        case 11:
            dtMenu->StrwinMenu();
            break;
        case 7:
            dtMenu->FadeMenu();
            break;
        case 8:
            dtMenu->SaveSelMenu();
            break;
        case 9:
            dtMenu->SaveMenu();
            break;
        case DTMENU_NUM:
            break;
        }
        if ( dtMenu->dispFlag )
        {
            dtMenu->Disp();
        }
    }
}

/*
================
ccDtMenu::SystemMenu
================
*/
void ccDtMenu::SystemMenu()
{
    ccMenuList *ml;
    int i;

    ml = &menuListDt[menu];
    switch ( proccess )
    {
    case 0:
        ExtractChoices();
        if ( game->GetStatus() != 1 )
        {
            if ( fade == -1 )
            {
                fade = menuFade->EntryFade( 6, 0, 0x60000000, 0.0f, 0.0f, 512.0f, 448.0f );
            }
        }
        else
        {
            fade = -1;
        }
        if ( ml->select >= ml->y )
        {
            ml->select = ml->y - 1;
        }
        if ( ml->select < 0 )
        {
            ml->select = 0;
        }
        proccess++;
        break;
    case 1:
        Select( 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuWindow->InitCursol( 1 );
            if ( fade != -1 )
            {
                menuFade->ContinueFade( fade, 6, 0 );
                proccess++;
            }
            else
            {
                CloseMenu();
            }
        }
        else if ( i == saveData->assignPADok )
        {
            menuWindow->InitCursol( 1 );
            ChangeMenu( ccGetMenuData( &menuListDt[menu] ) );
        }
        break;
    case 2:
        if ( !menuFade->CheckFade( fade ) )
        {
            menuFade->DeleteFade( fade );
            fade = -1;
            CloseMenu();
        }
        break;
    }
}

/*
================
ccDtMenu::ControllerMenu
================
*/
static void ccThControllerMenu( ccTscb *tscb );

void ccDtMenu::ControllerMenu()
{
    ccMenuList *ml;
    char *str;
    int i;

    ml = &menuListDt[menu];
    switch ( proccess )
    {
    case 0:
        exceptionDisp = 0;
        menuStatus = 3;
        ExtractKanji( ctrlMenuStr );
        ml->select = ccGetCamType( saveData );
        ml->index = ml->select;
        ml->x = 6;
        ml->y = 4;
        proccess++;
        break;
    case 1:
        tscb = ccStartThread( ccThControllerMenu, 34, 2048 );
        tscb->SetParam( 0, 1 );
        while ( 1 )
        {
            if ( !tscb->GetParam( 0 ) )
            {
                ccDeleteThread( tscb );
                break;
            }
            Disp();
            ccBreathThread( 1 );
        }
        ccStream::GetCCSAdrs( "xcontrol" );
        menuMask->SetTex( "xcontrol", "TEX_xcontrol", 1 );
        menuStatus = 1;
        exceptionDisp = 1;
        str = ctrlMenuHelp[ml->index];
        ccChangeHelp( ccKanjiStrSeparate( str, 0 ), ccKanjiStrSeparate( str, 1 ) );
        ccMsg->SetPos( 39.0f, 444.0f );
        proccess++;
        break;
    case 2:
        Select( 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuWindow->InitCursol( 1 );
            ccMsg->Close();
            menuStatus = 3;
            proccess++;
        }
        else if ( i == saveData->assignPADok )
        {
            menuWindow->InitCursol( 1 );
            ml->index = ml->select;
            ccSetCamType( saveData, ml->select );
            setCameraCtrlType( ml->select );
            str = ctrlMenuHelp[ml->index];
            ccChangeHelp( ccKanjiStrSeparate( str, 0 ), ccKanjiStrSeparate( str, 1 ) );
            ccMsg->SetPos( 39.0f, 444.0f );
        }
        break;
    case 3:
        if ( menuStatus == 0 )
        {
            exceptionDisp = 0;
            Disp();
            ccBreathThread( 1 );
            Disp();
            ccBreathThread( 1 );
            ccFileListDeleteOne( &flContMenu );
            ReturnMenu();
        }
        break;
    }
}

/*
================
ccThControllerMenu
================
*/
static void ccThControllerMenu( ccTscb *tscb )
{
    tscb->mask |= 2;
    tscb->SetName( "CONTROLLER LOAD" );
    ccLoadFLAddOne( &flContMenu );
    tscb->param[0] = 0;
    for ( ;; )
    {
        tscb->Breath( 1 );
    }
}

/*
================
ccDtMenu::ControllerMenuDisp
================
*/
void ccDtMenu::ControllerMenuDisp()
{
    ccMenuList *ml;
    int sn;
    float x;
    float y;
    int i;

    ml = &menuListDt[menu];
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    x = 39.0f;
    y = 56.0f;
    menuWindow->SetPos( x, y );
    menuWindow->DispSquare( ml->x, ml->y, ccListTitle( ml ) );
    menuKanji->SetClm( 16, 0, 0, 1 );
    y += 16.0f;
    for ( i = 0; i < ml->y; i++ )
    {
        if ( game->GetStatus() == 1 )
        {
            if ( ml->select == i )
            {
                SetSpriteColor( menuKanji, 20 );
            }
            else
            {
                SetSpriteColor( menuKanji, 7 );
            }
        }
        else
        {
            if ( ml->select == i )
            {
                menuWindow->DispSelectCursol( x, y + i * 20, ml->x,
                                              ml->select, alpha, 3 );
            }
            if ( ml->index == i )
            {
                SetSpriteColor( menuKanji, 6 );
            }
            else
            {
                SetSpriteColor( menuKanji, 7 );
            }
        }
        menuKanji->SetAlpha( alpha );
        menuKanji->SetPos( 53.0f, y + i * 20 );
        menuKanji->MakePacket( i, 1 );
    }
    x = 88.0f;
    y = 168.0f;
    SetSpriteColor( menuMask, 7 );
    menuMask->SetAlpha( alpha );
    menuMask->SetSource( 0, 0, 1 );
    menuMask->SetSrcSize( 256, 128 );
    menuMask->SetDrawSize( 256.0f, 128.0f );
    menuMask->SetPos( x, y );
    menuMask->MakePacket( 0, 1 );
    x = 320.0f;
    y = 128.0f;
    SetSpriteColor( menuWindow, 0 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetType( 1 );
    menuWindow->SetPos( x, y );
    menuWindow->DispSquare( 9, 4, 0 );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    settingKanji[0]->Extract( ctrlMenuStrBtn );
    settingKanji[0]->SetClm( 16, 0, 0, 1 );
    SetSpriteColor( settingKanji[0], 7 );
    settingKanji[0]->SetAlpha( alpha );
    menuWindow->SetType( 2 );
    x += 6.0f;
    y += 16.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 17, 1 );
    settingKanji[0]->SetPos( x + 16.0f, y );
    settingKanji[0]->MakePacket( 0, 1 );
    y += 20.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 18, 1 );
    settingKanji[0]->SetPos( x + 16.0f, y );
    settingKanji[0]->MakePacket( 1, 1 );
    y += 20.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 16, 1 );
    settingKanji[0]->SetPos( x + 16.0f, y );
    settingKanji[0]->MakePacket( 3, 1 );
    y += 20.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 19, 1 );
    settingKanji[0]->SetPos( x + 16.0f, y );
    settingKanji[0]->MakePacket( 2, 1 );
    x = 179.0f;
    y = 300.0f;
    SetSpriteColor( menuWindow, 0 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetType( 1 );
    menuWindow->SetPos( x, y );
    menuWindow->DispSquare( 10, 2, 0 );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetType( 2 );
    menuWindow->SetType( 2 );
    x += 8.0f;
    y += 13.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 8, 1 );
    settingKanji[0]->SetPos( x + 22.0f, y - 6.0f );
    settingKanji[0]->MakePacket( 4, 1 );
    menuWindow->SetSource( 112, 236, 1 );
    menuWindow->SetSrcSize( 39, 12 );
    menuWindow->SetDrawSize( 39.0f, 12.0f );
    menuWindow->SetPos( x + 6.0f, y + 10.0f );
    menuWindow->MakePacket( 0, 1 );
    menuWindow->SetType( 2 );
    y += 27.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 9, 1 );
    settingKanji[0]->SetPos( x + 22.0f, y - 6.0f );
    settingKanji[0]->MakePacket( 5, 1 );
    menuWindow->SetSource( 64, 236, 1 );
    menuWindow->SetSrcSize( 48, 12 );
    menuWindow->SetDrawSize( 48.0f, 12.0f );
    menuWindow->SetPos( x + 6.0f, y + 10.0f );
    menuWindow->MakePacket( 0, 1 );
    x = 39.0f;
    y = 300.0f;
    SetSpriteColor( menuWindow, 0 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetType( 1 );
    menuWindow->SetPos( x, y );
    menuWindow->DispSquare( 8, 2, 0 );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    settingKanji[1]->Extract( ctrlMenuStrMov );
    settingKanji[1]->SetClm( 16, 0, 0, 1 );
    SetSpriteColor( settingKanji[1], 7 );
    settingKanji[1]->SetAlpha( alpha );
    menuWindow->SetType( 3 );
    x += 8.0f;
    y += 16.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 0, 1 );
    x += 24.0f;
    settingKanji[1]->SetPos( x, y );
    settingKanji[1]->MakePacket( 0, 1 );
    y += 20.0f;
    settingKanji[1]->SetPos( x, y );
    settingKanji[1]->MakePacket( 1, 1 );
    settingKanji[2]->Extract( ctrlMenuStrCam );
    settingKanji[2]->SetClm( 16, 0, 0, 1 );
    SetSpriteColor( settingKanji[2], 7 );
    settingKanji[2]->SetAlpha( alpha );
    x = 347.0f;
    y = 300.0f;
    menuWindow->SetType( 1 );
    menuWindow->SetPos( x, y );
    menuWindow->DispSquare( 7, 2, 0 );
    menuWindow->SetType( 3 );
    x += 12.0f;
    y += 16.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 1, 1 );
    x += 24.0f;
    sn = ccGetCamType( saveData );
    switch ( sn )
    {
    case 0:
    case 1:
        settingKanji[2]->SetPos( x, y );
        settingKanji[2]->MakePacket( 0, 1 );
        y += 20.0f;
        settingKanji[2]->SetPos( x, y );
        settingKanji[2]->MakePacket( 1, 1 );
        break;
    case 2:
    case 3:
        y += 10.0f;
        settingKanji[2]->SetPos( x, y );
        settingKanji[2]->MakePacket( 2, 1 );
        break;
    }
    x = 165.0f;
    y = 56.0f;
    menuWindow->SetType( 1 );
    menuWindow->SetPos( x, y );
    menuWindow->DispSquare( 20, 2, 0 );
    menuWindow->SetType( 2 );
    x += 14.0f;
    y += 16.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 32, 1 );
    menuWindow->MakePacket( 33, 1 );
    settingKanji[2]->SetPos( x + 32.0f, y );
    sn = ccGetCamType( saveData );
    switch ( sn )
    {
    case 0:
    case 1:
        settingKanji[2]->MakePacket( 2, 1 );
        break;
    case 2:
    case 3:
        settingKanji[2]->MakePacket( 4, 1 );
        break;
    }
    y += 20.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 34, 1 );
    menuWindow->MakePacket( 35, 1 );
    settingKanji[2]->SetPos( x + 32.0f, y );
    sn = ccGetCamType( saveData );
    switch ( sn )
    {
    case 0:
    case 1:
        settingKanji[2]->MakePacket( 3, 1 );
        break;
    case 2:
    case 3:
        settingKanji[2]->MakePacket( 3, 1 );
        break;
    }
    x = 323.0f;
    y = 56.0f;
    y += 16.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 36, 1 );
    menuWindow->MakePacket( 37, 1 );
    sn = ccGetCamType( saveData );
    switch ( sn )
    {
    case 0:
    case 1:
#if GAME >= 2
        settingKanji[2]->SetPos( 375.0f, y );
#else
        settingKanji[2]->SetPos( 369.0f, y );
#endif
        settingKanji[2]->MakePacket( 2, 1 );
        break;
    case 2:
    case 3:
        settingKanji[2]->SetPos( 355.0f, y );
        settingKanji[2]->MakePacket( 0, 1 );
        break;
    }
    y += 20.0f;
    menuWindow->SetPos( x, y );
    menuWindow->MakePacket( 38, 1 );
    menuWindow->MakePacket( 39, 1 );
    settingKanji[2]->SetPos( 355.0f, y );
    sn = ccGetCamType( saveData );
    switch ( sn )
    {
    case 0:
    case 1:
        settingKanji[2]->MakePacket( 4, 1 );
        break;
    case 2:
    case 3:
        settingKanji[2]->MakePacket( 1, 1 );
        break;
    }
    menuWindow->SetType( 1 );
    sn = ccGetCamType( saveData );
    switch ( sn )
    {
    case 0:
        x = 165.0f;
        y = 60.0f;
        SetSpriteCtrl( menuWindow, 0x20, 1 );
        menuWindow->SetPos( x, y );
        menuWindow->MakePacket( 14, 1 );
        menuWindow->SetPos( 165.0f, 76.0f );
        menuWindow->MakePacket( 32, 1 );
        SetSpriteCtrl( menuWindow, 0x20, 0 );
        x = 355.0f;
        y = 60.0f;
        menuWindow->SetPos( x, y );
        menuWindow->MakePacket( 14, 1 );
        menuWindow->SetPos( 355.0f, 76.0f );
        menuWindow->MakePacket( 32, 1 );
        break;
    case 1:
        x = 165.0f;
        y = 56.0f;
        SetSpriteCtrl( menuWindow, 0x40, 1 );
        SetSpriteCtrl( menuWindow, 0x20, 1 );
        menuWindow->SetPos( x, y );
        menuWindow->MakePacket( 32, 1 );
        menuWindow->SetPos( 165.0f, 72.0f );
        menuWindow->MakePacket( 14, 1 );
        SetSpriteCtrl( menuWindow, 0x20, 0 );
        x = 355.0f;
        y = 56.0f;
        menuWindow->SetPos( x, y );
        menuWindow->MakePacket( 32, 1 );
        menuWindow->SetPos( 355.0f, 72.0f );
        menuWindow->MakePacket( 14, 1 );
        SetSpriteCtrl( menuWindow, 0x40, 0 );
        break;
    case 2:
        x = 345.0f;
        y = 290.0f;
        SetSpriteCtrl( menuWindow, 0x20, 1 );
        menuWindow->SetPos( x, y );
        menuWindow->MakePacket( 14, 1 );
        menuWindow->SetPos( 345.0f, 306.0f );
        menuWindow->MakePacket( 32, 1 );
        SetSpriteCtrl( menuWindow, 0x20, 0 );
        x = 375.0f;
        y = 290.0f;
        menuWindow->SetPos( x, y );
        menuWindow->MakePacket( 14, 1 );
        menuWindow->SetPos( 375.0f, 306.0f );
        menuWindow->MakePacket( 32, 1 );
        break;
    case 3:
        x = 345.0f;
        y = 286.0f;
        SetSpriteCtrl( menuWindow, 0x40, 1 );
        SetSpriteCtrl( menuWindow, 0x20, 1 );
        menuWindow->SetPos( x, y );
        menuWindow->MakePacket( 32, 1 );
        menuWindow->SetPos( 345.0f, 302.0f );
        menuWindow->MakePacket( 14, 1 );
        SetSpriteCtrl( menuWindow, 0x20, 0 );
        x = 375.0f;
        y = 286.0f;
        menuWindow->SetPos( x, y );
        menuWindow->MakePacket( 32, 1 );
        menuWindow->SetPos( 375.0f, 302.0f );
        menuWindow->MakePacket( 14, 1 );
        SetSpriteCtrl( menuWindow, 0x40, 0 );
        break;
    }
}

/*
================
ccDtMenu::VibrationMenu
================
*/
void ccDtMenu::VibrationMenu()
{
    ccMenuList *ml;
    char *str;
    int i;

    ml = &menuListDt[menu];
    switch ( proccess )
    {
    case 0:
        ExtractKanji( dialogOnOff );
        ml->select = saveData->vibration ? 0 : 1;
        ml->x = 6;
        ml->y = 2;
        if ( saveData->vibration )
        {
            str = ccKanjiStrSeparate( vibrationMenuInfo[0], 0 );
        }
        else
        {
            str = ccKanjiStrSeparate( vibrationMenuInfo[1], 0 );
        }
        ccMsg->OpenInfo( str, 0, 0, 0, -1, -1 );
        exceptionDisp = 1;
        proccess++;
    case 1:
        Select( 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            menuWindow->InitCursol( 1 );
            ccMsg->Close();
            ReturnMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            menuWindow->InitCursol( 1 );
            if ( ml->select == 0 )
            {
                saveData->vibration = 1;
                ccPad::actuaterSw = 1;
                ccSys->pad[0].SetActuater( 1, 160, 200 );
                str = ccKanjiStrSeparate( vibrationMenuInfo[0], 0 );
            }
            else
            {
                saveData->vibration = 0;
                ccPad::actuaterSw = 0;
                str = ccKanjiStrSeparate( vibrationMenuInfo[1], 0 );
            }
            ccMsg->ChangeInfo( str, 0, 0, 0, -1, -1 );
            menuWindow->InitCursol( 1 );
        }
        break;
    }
}

/*
================
ccDtMenu::VibrationMenuDisp
================
*/
void ccDtMenu::VibrationMenuDisp()
{
    ccMenuList *ml;
    int n0;
    int n1;
    int n2;
    int i;

    ml = &menuListDt[menu];
    n0 = 200;
    n1 = 248;
    n2 = ml->x;
    menuWindow->SetPos( n0, n1 );
    menuWindow->DispSquare( ml->x, ml->y, 0 );
    n0 += 14;
    n1 += 16;
    menuKanji->SetClm( 16, 0, 0, 1 );
    for ( i = 0; i < ml->y; i++ )
    {
        if ( game->GetStatus() == 1 )
        {
            if ( ml->select == i )
            {
                SetSpriteColor( menuKanji, 20 );
            }
            else
            {
                SetSpriteColor( menuKanji, 7 );
            }
        }
        else
        {
            if ( ml->select == i )
            {
                menuWindow->DispSelectCursol( n0 - 14, n1 + i * 20, n2, ml->select, alpha, 3 );
            }
            if ( i == 0 )
            {
                if ( saveData->vibration )
                {
                    SetSpriteColor( menuKanji, 6 );
                }
                else
                {
                    SetSpriteColor( menuKanji, 7 );
                }
            }
            else
            {
                if ( !saveData->vibration )
                {
                    SetSpriteColor( menuKanji, 6 );
                }
                else
                {
                    SetSpriteColor( menuKanji, 7 );
                }
            }
        }
        menuKanji->SetAlpha( alpha );
        menuKanji->SetPos( n0, n1 + i * 20 );
        menuKanji->MakePacket( i, 1 );
    }
}

/*
================
ccDtMenu::ScreenMenu
================
*/
void ccDtMenu::ScreenMenu()
{
    ccMenuList *ml;
    int i;

    ml = &menuListDt[menu];
    switch ( proccess )
    {
    case 0:
        ml->sx = saveData->screenX + 48;
        ml->sy = saveData->screenY + 16;
        exceptionDisp = 1;
        waitCount = 0;
        proccess++;
        break;
    case 1:
        waitCount++;
        waitCount %= 60;
        SelectXY( 0, 96, 0, 32, 3, 3, 1 );
        ccSys->SetDisplayOffset( ml->sx - 48, ml->sy - 16 );
        ccSetScreenPos( saveData, ml->sx - 48, ml->sy - 16 );
        i = ccPushCancel();
        if ( i == saveData->assignPADcancel )
        {
            ReturnMenu();
        }
        break;
    }
}

/*
================
ccDtMenu::ScreenMenuDisp
================
*/
void ccDtMenu::ScreenMenuDisp()
{
    ccMenuList *ml;
    int a;
    float x;
    float y;

    ml = &menuListDt[menu];
    menuWindow->SetType( 1 );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    menuWindow->SetPos( 200.0f, 188.0f );
    menuWindow->DispSquare( 6, 2, 0 );
    font = menuFont;
    SetFontColor( font, 7 );
    font->SetType( 1 );
    font->ctrl |= 0x10;
    font->SetAlpha( alpha );
    font->SetPos( 216.0f, 204.0f );
    ccMakeFontStr( "X :" );
    font->MakeSignedNum( 3, ml->sx / 3 - 16 );
    font->SetPos( 216.0f, 224.0f );
    ccMakeFontStr( "Y :" );
    font->MakeSignedNum( 3, ml->sy - 16 );
    font = fontDef;
    SetSpriteColor( menuWindowA, 10 );
    a = waitCount;
    if ( a > 30 )
    {
        a = 60 - a;
    }
    a = ( a << 7 ) / 15;
    a += 16;
    if ( a > alpha )
    {
        a = alpha;
    }
    menuWindowA->SetAlpha( a );
    menuWindowA->SetTexel( 84, 129 );
    menuWindowA->SetSrcSize( 1, 1 );
    menuWindowA->SetCenter( 0.0f, 0.0f );
    menuWindowA->SetDrawSize( 10.0f, 80.0f );
    menuWindowA->SetPos( 0.0f, 0.0f );
    menuWindowA->MakePacket( 0, 1 );
    menuWindowA->SetDrawSize( 70.0f, 10.0f );
    menuWindowA->SetPos( 10.0f, 0.0f );
    menuWindowA->MakePacket( 0, 1 );
    x = 0.0f;
    y = 368.0f;
    menuWindowA->SetDrawSize( 10.0f, 80.0f );
    menuWindowA->SetPos( x, y );
    menuWindowA->MakePacket( 0, 1 );
    menuWindowA->SetDrawSize( 70.0f, 10.0f );
    menuWindowA->SetPos( 10.0f, 438.0f );
    menuWindowA->MakePacket( 0, 1 );
    x = 502.0f;
    y = 0.0f;
    menuWindowA->SetDrawSize( 10.0f, 80.0f );
    menuWindowA->SetPos( x, y );
    menuWindowA->MakePacket( 0, 1 );
    menuWindowA->SetDrawSize( 70.0f, 10.0f );
    menuWindowA->SetPos( 432.0f, 0.0f );
    menuWindowA->MakePacket( 0, 1 );
    x = 502.0f;
    y = 368.0f;
    menuWindowA->SetDrawSize( 10.0f, 80.0f );
    menuWindowA->SetPos( x, y );
    menuWindowA->MakePacket( 0, 1 );
    menuWindowA->SetDrawSize( 70.0f, 10.0f );
    menuWindowA->SetPos( 432.0f, 438.0f );
    menuWindowA->MakePacket( 0, 1 );
    x = 251.0f;
    y = 112.0f;
    menuWindowA->SetDrawSize( 10.0f, 48.0f );
    menuWindowA->SetPos( x, y );
    menuWindowA->MakePacket( 0, 1 );
    x = 251.0f;
    y = 288.0f;
    menuWindowA->SetDrawSize( 10.0f, 48.0f );
    menuWindowA->SetPos( x, y );
    menuWindowA->MakePacket( 0, 1 );
    x = 128.0f;
    y = 219.0f;
    menuWindowA->SetDrawSize( 48.0f, 10.0f );
    menuWindowA->SetPos( x, y );
    menuWindowA->MakePacket( 0, 1 );
    x = 336.0f;
    y = 219.0f;
    menuWindowA->SetDrawSize( 48.0f, 10.0f );
    menuWindowA->SetPos( x, y );
    menuWindowA->MakePacket( 0, 1 );
}

/*
================
ccDtMenu::SoundMenu
================
*/
void ccDtMenu::SoundMenu()
{
    ccMenuList *ml;
    int sel;
    int m;
    int i;

    ml = &menuListDt[menu];
    switch ( proccess )
    {
    case 0:
        exceptionDisp = 1;
        ml->y = 4;
        temp[0] = saveData->mainVol * 32 / 256;
        temp[1] = saveData->bgmVol * 32 / 256;
        temp[2] = saveData->seVol * 32 / 256;
        temp[3] = saveData->output;
        proccess++;
        break;
    case 1:
        Select( 0, 0 );
        sel = 0;
        m = ccSys->pad[0].repeat;
        if ( m & PAD_LEFT )
        {
            i = ml->select;
            if ( temp[i] > 0 )
            {
                temp[i]--;
                if ( temp[ml->select] < 0 )
                {
                    temp[ml->select] = 0;
                }
                ccSeOn( 17 );
                sel++;
            }
            else
            {
                temp[i] = 0;
            }
        }
        else if ( m & PAD_RIGHT )
        {
            m = 0;
            switch ( ml->select )
            {
            case 0:
                m = 32;
                break;
            case 1:
                m = 32;
                break;
            case 2:
                m = 32;
                break;
            case 3:
                m = 1;
                break;
            }
            if ( temp[ml->select] < m )
            {
                temp[ml->select]++;
                ccSeOn( 17 );
                sel++;
            }
            else
            {
                temp[ml->select] = m;
            }
        }
        i = ccPushCancel();
        if ( i == saveData->assignPADcancel )
        {
            menuWindow->InitCursol( 1 );
            ReturnMenu();
        }
        if ( sel )
        {
            saveData->mainVol = temp[0] * 256 / 32;
            saveData->bgmVol = temp[1] * 256 / 32;
            saveData->seVol = temp[2] * 256 / 32;
            saveData->output = temp[3];
            saveData->SetSoundEnv();
        }
        break;
    }
}

/*
================
ccDtMenu::SoundMenuDisp
================
*/
void ccDtMenu::SoundMenuDisp()
{
    ccMenuList *ml;
    float n0;
    float n1;

    ml = &menuListDt[menu];
    menuWindow->SetType( 1 );
    SetSpriteColor( menuWindow, 7 );
    menuWindow->SetAlpha( alpha );
    n0 = 152.0f;
    n1 = 96.0f;
    menuWindow->SetPos( n0, n1 );
    menuWindow->DispSquare( 12, 10, 0 );
    n0 += 14.0f;
    menuKanji->Extract( soundMenuStr );
    menuKanji->SetClm( 16, 0, 0, 1 );
    n1 += 20.0f;
    menuWindow->SetPos( 12.0f + n0, 16.0f + n1 );
    menuWindow->DispSlideBar( 8, temp[0], 32 );
    menuKanji->SetPos( n0, n1 );
    SetSpriteColor( menuKanji, 7 );
    if ( ml->select == 0 )
    {
        if ( game->GetStatus() != 1 )
        {
            menuWindow->DispSelectCursol( n0 - 14.0f, n1, 12, ml->select, alpha, 3 );
        }
        else
        {
            SetSpriteColor( menuKanji, 20 );
        }
    }
    menuKanji->SetAlpha( alpha );
    menuKanji->MakePacket( 0, 1 );
    n1 += 50.0f;
    menuWindow->SetPos( 12.0f + n0, 16.0f + n1 );
    menuWindow->DispSlideBar( 8, temp[1], 32 );
    menuKanji->SetPos( n0, n1 );
    SetSpriteColor( menuKanji, 7 );
    if ( ml->select == 1 )
    {
        if ( game->GetStatus() != 1 )
        {
            menuWindow->DispSelectCursol( n0 - 14.0f, n1, 12, ml->select, alpha, 3 );
        }
        else
        {
            SetSpriteColor( menuKanji, 20 );
        }
    }
    menuKanji->SetAlpha( alpha );
    menuKanji->MakePacket( 1, 1 );
    n1 += 50.0f;
    menuWindow->SetPos( 12.0f + n0, 16.0f + n1 );
    menuWindow->DispSlideBar( 8, temp[2], 32 );
    menuKanji->SetPos( n0, n1 );
    SetSpriteColor( menuKanji, 7 );
    if ( ml->select == 2 )
    {
        if ( game->GetStatus() != 1 )
        {
            menuWindow->DispSelectCursol( n0 - 14.0f, n1, 12, ml->select, alpha, 3 );
        }
        else
        {
            SetSpriteColor( menuKanji, 20 );
        }
    }
    menuKanji->SetAlpha( alpha );
    menuKanji->MakePacket( 2, 1 );
    n1 += 48.0f;
    menuKanji->SetPos( n0, n1 );
    SetSpriteColor( menuKanji, 7 );
    if ( ml->select == 3 )
    {
        if ( game->GetStatus() == 1 )
        {
            SetSpriteColor( menuKanji, 20 );
        }
    }
    menuKanji->SetAlpha( alpha );
    menuKanji->MakePacket( 3, 1 );
    if ( saveData->output == 0 )
    {
        SetSpriteColor( menuKanji, 22 );
        if ( ml->select == 3 )
        {
            if ( game->GetStatus() != 1 )
            {
                menuWindow->DispSelectCursol( 12.0f + n0 - 14.0f, 16.0f + n1, 4, ml->select + saveData->output, alpha,
                                              3 );
            }
        }
    }
    else
    {
        SetSpriteColor( menuKanji, 16 );
    }
    menuKanji->SetAlpha( alpha );
    menuKanji->SetPos( 12.0f + n0, 16.0f + n1 );
    menuKanji->MakePacket( 4, 1 );
    if ( saveData->output == 1 )
    {
        SetSpriteColor( menuKanji, 22 );
        if ( ml->select == 3 )
        {
            if ( game->GetStatus() != 1 )
            {
                menuWindow->DispSelectCursol( 72.0f + ( 12.0f + n0 ) - 14.0f, 16.0f + n1, 4,
                                              ml->select + saveData->output, alpha, 3 );
            }
        }
    }
    else
    {
        SetSpriteColor( menuKanji, 16 );
    }
    menuKanji->SetAlpha( alpha );
    menuKanji->SetPos( 72.0f + ( 12.0f + n0 ), 16.0f + n1 );
    menuKanji->MakePacket( 5, 1 );
}

/*
================
ccDtMenu::ResetMenu
================
*/
void ccDtMenu::ResetMenu()
{
    ccMenuList *ml;
    int i;

    ml = &menuListDt[menu];
    switch ( proccess )
    {
    case 0:
        ExtractKanji( dialogDefault );
        ml->select = 1;
        waitCount = 0;
        ccOpenInfo( resetMenuInfo[0], 0 );
        proccess++;
        break;
    case 1:
        Select( 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            if ( ml->select == 1 )
            {
                ReturnMenu();
            }
            else
            {
                menuStatus = 3;
                proccess++;
            }
        }
        else if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        break;
    case 2:
        if ( menuStatus == 0 )
        {
            menuStatus = 1;
            ccOpenInfo( ccKanjiStrSeparate( resetMenuInfo[1], 0 ), ccKanjiStrSeparate( resetMenuInfo[1], 1 ) );
            ml->select = 1;
            waitCount = 0;
            proccess++;
        }
        break;
    case 3:
        Select( 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADok )
        {
            ccMsg->Close();
            if ( ml->select == 1 )
            {
                ReturnMenu();
            }
            else
            {
                game->ChangeRequest( 1, 7 );
                proccess++;
            }
        }
        else if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        break;
    }
}

/*
================
ccDtMenu::FadeMenu
================
*/
void ccDtMenu::FadeMenu()
{
    switch ( proccess )
    {
    case 0:
        if ( fade == -1 )
        {
            fade = menuFade->EntryFade( 6, 0, 0x60000000, 0.0f, 0.0f, 512.0f, 448.0f );
        }
        menuStatus = 0;
        proccess++;
        break;
    case 1:
        if ( externFlag )
        {
#if GAME >= 2
            menuFade->ContinueFade( fade, 10, 0 );
#else
            menuFade->ContinueFade( fade, 6, 0 );
#endif
            proccess++;
        }
        break;
    case 2:
        if ( !menuFade->CheckFade( fade ) )
        {
            menuFade->DeleteFade( fade );
            fade = -1;
            CloseMenu();
        }
        break;
    }
}

/*
================
ccDtMenu::SaveSelMenu
================
*/
void ccDtMenu::SaveSelMenu()
{
    ccMenuList *ml;
    char *str;
    int i;
    int n;

    ml = &menuListDt[menu];
    switch ( proccess )
    {
    case 0:
        ExtractKanji( dialogDefault );
        ml->select = 0;
        proccess++;
        break;
    case 1:
        Select( 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADok )
        {
            if ( ml->select == 1 )
            {
                CloseMenu();
            }
            else
            {
                ChangeMenu( 9 );
                menuWindow->InitCursol( 1 );
            }
        }
        else if ( i == saveData->assignPADcancel )
        {
            CloseMenu();
        }
        break;
    }
    n = volumeNum - 1;
    if ( n < 0 )
    {
        n = 0;
    }
    str = clearFlagStr[n];
    ccDispHelp( ccKanjiStrSeparate( str, 0 ), ccKanjiStrSeparate( str, 1 ), ccKanjiStrSeparate( str, 2 ) );
}

/*
================
ccDtMenu::SaveMenu
================
*/
void ccDtMenu::SaveMenu()
{
    ccMenuList *ml;
    int i;

    ml = &menuListDt[menu];
    switch ( proccess )
    {
    case 0:
        saveSys->StartReq( 3 );
        menuStatus = 0;
        ml->disp = 4;
        ml->index = saveSys->GetPort();
        ml->page = saveSys->GetFileNum();
        ml->select = ml->index;
        ml->sx = 4;
        waitCount = 0;
        proccess++;
    case 1:
        if ( menuStatus == 0 && waitCount == 0 )
        {
            exceptionDisp = 1;
            menuStatus = 1;
            ml->disp = 4;
            ml->x = 11;
            ml->y = 2;
            saveSys->SlotSelectReq();
            menuWindow->InitCursol( 1 );
            proccess++;
        }
        break;
    case 2:
        ml->select = ml->index;
        Select( 0, 0 );
        ml->index = ml->select;
        i = ccPushButton();
        if ( i == saveData->assignPADok )
        {
            menuWindow->InitCursol( 1 );
            saveSys->LoadInfoReq( ml->index );
            menuStatus = 3;
            ml->select = 0;
            waitCount = 10;
            proccess++;
        }
        else if ( i == saveData->assignPADcancel )
        {
            menuWindow->InitCursol( 1 );
            proccess = 100;
        }
        break;
    case 3:
        if ( saveSys->result == 1 )
        {
            proccess++;
        }
        break;
    case 4:
        if ( menuStatus == 0 && waitCount == 0 )
        {
            exceptionDisp = 0;
            ml->disp = 4;
            ml->x = 24;
            ml->y = 12;
            ml->select = ml->page;
            menuWindow->InitCursol( 1 );
            saveSys->SaveSelectReq();
            proccess++;
        }
        break;
    case 5:
        if ( saveSys->result == 25 )
        {
            exceptionDisp = 2;
            menuStatus = 1;
            ml->select = ml->page;
            Select( 0, 0 );
            ml->page = ml->select;
            i = ccPushButton();
            if ( i == saveData->assignPADok )
            {
                menuWindow->InitCursol( 1 );
                saveSys->SaveDataReq( ml->page );
                menuStatus = 3;
                ml->select = 0;
                waitCount = 10;
                proccess++;
            }
            else if ( i == saveData->assignPADcancel )
            {
                menuWindow->InitCursol( 1 );
                menuStatus = 3;
                waitCount = 10;
                proccess = 1;
            }
        }
        break;
    case 6:
        if ( saveSys->result == 1 )
        {
            proccess++;
        }
        break;
    case 7:
        if ( waitCount == 0 )
        {
            if ( saveSys->result == 1 )
            {
                proccess = 4;
            }
        }
        break;
    case 100:
        saveSys->EndReq();
        menuStatus = 3;
        proccess++;
        break;
    case 101:
        if ( menuStatus == 0 )
        {
            exceptionDisp = 0;
            CloseMenu();
        }
        break;
    }
    if ( waitCount > 0 )
    {
        waitCount--;
    }
    else
    {
        waitCount = 0;
    }
    if ( proccess < 100 )
    {
        int pn;
        int pns;

        pn = saveSys->GetResult();
        pns = pn & 0xfff;
        if ( pns == 0 )
        {
            if ( proccess != 1 )
            {
                saveSys->NextProccess( 0 );
                menuStatus = 3;
                waitCount = 10;
                proccess = 1;
            }
        }
        if ( pns == 2 )
        {
            saveSys->LoadInfoReq( ml->index );
        }
        if ( pns == 28 )
        {
            if ( pn != ml->sx )
            {
                ccSeOn( 74 );
                waitCount = 10;
            }
        }
        else if ( pns == 38 )
        {
            if ( pn != ml->sx )
            {
                ccSeOn( 74 );
                waitCount = 10;
            }
        }
        else if ( pns == 34 )
        {
            if ( pn != ml->sx )
            {
                ccSeOn( 74 );
                waitCount = 10;
            }
        }
        pns = pn & 0x3000;
        if ( pn & 0x3000 )
        {
            if ( menuStatus != 0 && menuStatus != 3 )
            {
                menuStatus = 3;
                waitCount = 10;
            }
            if ( waitCount == 0 )
            {
                if ( ccPushOK() )
                {
                    saveSys->NextProccess( 0 );
                    waitCount = 10;
                    ccMsg->SetCursol( 0 );
                }
            }
        }
        if ( pn & 0x8000 )
        {
            if ( menuStatus == 0 && waitCount == 0 )
            {
                exceptionDisp = 0;
                menuStatus = 1;
                ml->disp = 11;
                ml->x = 6;
                ml->y = 2;
                ml->select = 1;
                menuWindow->InitCursol( 1 );
                ExtractKanji( dialogDefault );
            }
            if ( waitCount == 0 )
            {
                int i;

                Select( 0, 0 );
                i = ccPushButton();
                if ( i == saveData->assignPADok )
                {
                    saveSys->NextProccess( 1 - ml->select );
                    menuStatus = 3;
                    waitCount = 10;
                }
                else if ( i == saveData->assignPADcancel )
                {
                    saveSys->NextProccess( 0 );
                    menuStatus = 3;
                    waitCount = 10;
                }
            }
        }
        ml->sx = pn;
        if ( waitCount == 0 )
        {
            char *str = saveSys->GetMessage( pn );
            if ( str )
            {
                if ( pn & 0x1b000 )
                {
                    char *str0 = ccKanjiStrSeparate( str, 0 );
                    char *str1 = ccKanjiStrSeparate( str, 1 );
                    char *str2 = ccKanjiStrSeparate( str, 2 );
                    char *str3 = ccKanjiStrSeparate( str, 3 );
                    if ( !*str0 )
                    {
                        str0 = 0;
                    }
                    if ( !*str1 )
                    {
                        str1 = 0;
                    }
                    if ( !*str2 )
                    {
                        str2 = 0;
                    }
                    if ( !*str3 )
                    {
                        str3 = 0;
                    }
                    ccMsg->DispInfo( str0, str1, str2, str3 );
                    if ( pns )
                    {
                        ccMsg->SetCursol( 1 );
                    }
                    else if ( !( pn & 0x8000 ) )
                    {
                        ccMsg->SetCursol( 3 );
                    }
                }
                else if ( menuStatus )
                {
                    ccMsgData m;

                    m.emode = 256;
                    m.str[0] = 0;
                    m.str[1] = ccKanjiStrSeparate( str, 0 );
                    m.str[2] = ccKanjiStrSeparate( str, 1 );
                    m.str[3] = ccKanjiStrSeparate( str, 2 );
                    ccMsg->DispMsg( &m, 0 );
                }
            }
        }
    }
}

/*
================
ccDtMenu::SaveMenuDisp
================
*/
void ccDtMenu::SaveMenuDisp()
{
    ccMenuList *ml;
    int i;
    char str[177];
    int n0;
    int n1;
    int sk;
    ccSaveDataInfo *info;
    int pt;
    int hour;
    int minute;
    int sec;

    ml = &menuListDt[menu];
    switch ( exceptionDisp )
    {
    case 1:
        menuKanji->Extract( recordMenuStr );
        menuKanji->SetClm( 16, 0, 0, 1 );
        menuWindow->SetType( 1 );
        SetSpriteColor( menuWindow, 7 );
        menuWindow->SetAlpha( alpha );
        menuWindow->SetPos( 179.0f, 136.0f );
        menuWindow->DispSquare( ml->x, ml->y, 0 );
        for ( i = 0; i < ml->y; i++ )
        {
            if ( ml->index == i )
            {
                menuWindow->DispSelectCursol( 179.0f, i * 20 + 152, 11, ml->index, alpha, 3 );
            }
            SetSpriteColor( menuKanji, 7 );
            menuKanji->SetAlpha( alpha );
            menuKanji->SetPos( 193.0f, i * 20 + 152 );
            menuKanji->MakePacket( 4, 1 );
            menuKanji->SetPos( 289.0f, i * 20 + 152 );
            menuKanji->MakePacket( i, 1 );
        }
        break;
    case 2:
        n0 = 256 - ( ml->x + 2 ) * 14 / 2;
        menuWindow->SetType( 1 );
        SetSpriteColor( menuWindow, 7 );
        menuWindow->SetAlpha( alpha );
        menuWindow->SetPos( n0, 80.0f );
        menuWindow->DispSquare( ml->x, ml->y, 0 );
        font->SetType( 1 );
        font->ctrl &= ~0x10;
        sk = 0;
        for ( i = 0; i < 12; i++ )
        {
            if ( i % 8 == 0 )
            {
                str[0] = 0;
                settingKanji[sk]->SetClm( 16, 0, 0, 1 );
            }
            n1 = i % 8;
            if ( ml->page == i )
            {
                menuWindow->DispSelectCursol( n0, i * 20 + 96, ml->x, ml->page, alpha, 3 );
            }
            info = saveSys->GetInfo( i );
            if ( info->clearFlag >= volumeNum )
            {
                SetSpriteColor( settingKanji[sk], 6 );
                SetFontColor( font, 6 );
            }
            else if ( info->parodyFlag )
            {
                SetSpriteColor( settingKanji[sk], 18 );
                SetFontColor( font, 18 );
            }
            else
            {
                SetSpriteColor( settingKanji[sk], 7 );
                SetFontColor( font, 7 );
            }
            settingKanji[sk]->SetAlpha( alpha );
            font->SetAlpha( alpha );
            font->SetPos( n0 + 14, i * 20 + 96 );
            font->MakeNum( 0, 2, i + 1 );
            ccMakeFontStr( ":" );
            if ( info->status )
            {
                ccKanjiStrcat( str, info->name, 16 );
                settingKanji[sk]->SetPos( n0 + 56, i * 20 + 96 );
                settingKanji[sk]->MakePacket( n1, 1 );
                font->SetPos( n0 + 182, i * 20 + 96 );
                ccMakeFontStr( "LV" );
                if ( info->level < 10 )
                {
                    font->MakeNum( 0, 1, info->level );
                }
                else
                {
                    font->MakeNum( 0, 2, info->level );
                }
                font->SetPos( n0 + 238, i * 20 + 96 );
                if ( info->playtime < 215999940 )
                {
                    pt = info->playtime;
                    hour = pt / 216000;
                    pt -= hour * 216000;
                    minute = pt / 3600;
                    pt -= minute * 3600;
                    sec = pt / 60;
                    if ( minute < 10 )
                    {
                        minute += 100;
                    }
                    if ( sec < 10 )
                    {
                        sec += 100;
                    }
                    font->MakeNum( 0, 3, hour );
                    ccMakeFontStr( ":" );
                    font->MakeNum( 0, 2, minute );
                    ccMakeFontStr( ":" );
                    font->MakeNum( 0, 2, sec );
                }
                else
                {
                    ccMakeFontStr( "999:59:59" );
                }
            }
            else
            {
                ccKanjiStrcat( str, recordMenuStr + 32, 16 );
                settingKanji[sk]->SetPos( n0 + 56, i * 20 + 96 );
                settingKanji[sk]->MakePacket( n1, 1 );
            }
            if ( n1 == 7 )
            {
                settingKanji[sk]->Extract( str );
                sk++;
            }
        }
        if ( i % 8 )
        {
            settingKanji[sk]->Extract( str );
        }
        break;
    }
}

/*
================
ccDtMenu::VoiceMenu
================
*/
void ccDtMenu::VoiceMenu()
{
    ccMenuList *ml;
    char *str;
    int i;

    ml = &menuListDt[menu];
    switch ( proccess )
    {
    case 0:
        ExtractKanji( dialogVoice );
        ml->select = saveData->voice == 1 ? 0 : 1;
        ml->x = 6;
        ml->y = 2;
        if ( saveData->voice == 1 )
        {
            str = ccKanjiStrSeparate( voiceMenuInfo[0], 0 );
        }
        else
        {
            str = ccKanjiStrSeparate( voiceMenuInfo[1], 0 );
        }
        ccMsg->OpenInfo( str, 0, 0, 0, -1, -1 );
        exceptionDisp = 1;
        proccess++;
    case 1:
        Select( 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            if ( ml->select == 0 )
            {
                saveData->voice = 1;
                str = ccKanjiStrSeparate( voiceMenuInfo[0], 0 );
            }
            else
            {
                saveData->voice = 0;
                str = ccKanjiStrSeparate( voiceMenuInfo[1], 0 );
            }
            ccMsg->ChangeInfo( str, 0, 0, 0, -1, -1 );
            menuWindow->InitCursol( 1 );
        }
        break;
    }
}

/*
================
ccDtMenu::VoiceMenuDisp
================
*/
void ccDtMenu::VoiceMenuDisp()
{
    ccMenuList *ml;
    int n0;
    int n1;
    int n2;
    int i;

    ml = &menuListDt[menu];
    n0 = 200;
    n1 = 248;
    n2 = ml->x;
    menuWindow->SetPos( n0, n1 );
    menuWindow->DispSquare( ml->x, ml->y, 0 );
    n0 += 14;
    n1 += 16;
    menuKanji->SetClm( 16, 0, 0, 1 );
    for ( i = 0; i < ml->y; i++ )
    {
        if ( game->GetStatus() == 1 )
        {
            if ( ml->select == i )
            {
                SetSpriteColor( menuKanji, 20 );
            }
            else
            {
                SetSpriteColor( menuKanji, 7 );
            }
        }
        else
        {
            if ( ml->select == i )
            {
                menuWindow->DispSelectCursol( n0 - 14, n1 + i * 20, n2, ml->select, alpha, 3 );
            }
            if ( i == 0 )
            {
                if ( saveData->voice == 1 )
                {
                    SetSpriteColor( menuKanji, 6 );
                }
                else
                {
                    SetSpriteColor( menuKanji, 7 );
                }
            }
            else
            {
                if ( !saveData->voice )
                {
                    SetSpriteColor( menuKanji, 6 );
                }
                else
                {
                    SetSpriteColor( menuKanji, 7 );
                }
            }
        }
        menuKanji->SetAlpha( alpha );
        menuKanji->SetPos( n0, n1 + i * 20 );
        menuKanji->MakePacket( i, 1 );
    }
}

/*
================
ccDtMenu::StrwinMenu
================
*/
void ccDtMenu::StrwinMenu()
{
    ccMenuList *ml;
    char *str;
    int i;

    ml = &menuListDt[menu];
    switch ( proccess )
    {
    case 0:
        ExtractKanji( dialogOnOff );
        ml->select = saveData->strWinMode ? 0 : 1;
        ml->x = 6;
        ml->y = 2;
        if ( saveData->strWinMode )
        {
            str = ccKanjiStrSeparate( strwinMenuInfo[0], 0 );
        }
        else
        {
            str = ccKanjiStrSeparate( strwinMenuInfo[1], 0 );
        }
        ccMsg->OpenInfo( str, 0, 0, 0, -1, -1 );
        exceptionDisp = 1;
        proccess++;
    case 1:
        Select( 0, 0 );
        i = ccPushButton();
        if ( i == saveData->assignPADcancel )
        {
            ccMsg->Close();
            ReturnMenu();
        }
        else if ( i == saveData->assignPADok )
        {
            if ( ml->select == 0 )
            {
                saveData->strWinMode = 1;
                str = ccKanjiStrSeparate( strwinMenuInfo[0], 0 );
            }
            else
            {
                saveData->strWinMode = 0;
                str = ccKanjiStrSeparate( strwinMenuInfo[1], 0 );
            }
            ccMsg->ChangeInfo( str, 0, 0, 0, -1, -1 );
            menuWindow->InitCursol( 1 );
        }
        break;
    }
}

/*
================
ccDtMenu::StrwinMenuDisp
================
*/
void ccDtMenu::StrwinMenuDisp()
{
    ccMenuList *ml;
    int n0;
    int n1;
    int n2;
    int i;

    ml = &menuListDt[menu];
    n0 = 200;
    n1 = 248;
    n2 = ml->x;
    menuWindow->SetPos( n0, n1 );
    menuWindow->DispSquare( ml->x, ml->y, 0 );
    n0 += 14;
    n1 += 16;
    menuKanji->SetClm( 16, 0, 0, 1 );
    for ( i = 0; i < ml->y; i++ )
    {
        if ( game->GetStatus() == 1 )
        {
            if ( ml->select == i )
            {
                SetSpriteColor( menuKanji, 20 );
            }
            else
            {
                SetSpriteColor( menuKanji, 7 );
            }
        }
        else
        {
            if ( ml->select == i )
            {
                menuWindow->DispSelectCursol( n0 - 14, n1 + i * 20, n2, ml->select, alpha, 3 );
            }
            if ( i == 0 )
            {
                if ( saveData->strWinMode )
                {
                    SetSpriteColor( menuKanji, 6 );
                }
                else
                {
                    SetSpriteColor( menuKanji, 7 );
                }
            }
            else
            {
                if ( !saveData->strWinMode )
                {
                    SetSpriteColor( menuKanji, 6 );
                }
                else
                {
                    SetSpriteColor( menuKanji, 7 );
                }
            }
        }
        menuKanji->SetAlpha( alpha );
        menuKanji->SetPos( n0, n1 + i * 20 );
        menuKanji->MakePacket( i, 1 );
    }
}

