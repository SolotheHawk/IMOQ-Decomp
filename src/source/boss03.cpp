// boss03.cpp -- ccBoss03: the third phase boss (leaf and laser)

#include "source/boss03.h"
#include "source/bosscam.h"
#include "source/bosseff.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/effect.h"
#include "source/enesub.h"
#include "source/effect2.h"
#include "source/efftblB.h"
#include "source/evmng.h"
#include "source/gamectrl.h"
#include "source/menu.h"
#include "source/particle.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/font.h"
#include "system/libccs2.h"
#include "system/syshelper.h"
#include "system/sysdrawenv.h"
#include "system/system.h"
#include "system/thread.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/*
================
ccThBoss03Delete
================
*/
static void ccThBoss03Delete( void *bs )
{
    delete (ccBoss03 *)bs;
}

/*
================
ccThBoss03
================
*/
void ccThBoss03( ccTscb *tscb )
{
    ccBoss03 *bs;

    tscb->SetName( "BOSS03" );
    bs = new ccBoss03;
    tscb->SetDelete( ccThBoss03Delete, bs );
    tscb->param[1] = (int)bs;
    do
    {
        tscb->Breath( 1 );
#if GAME >= 2
        font->SetType( 0 );
#endif
        bs->Main();
    } while ( !bs->CheckExit() );
    tscb->param[0] = 1;
    while ( 1 )
    {
        tscb->Breath( 1 );
    }
}

#if GAME >= 2
ccBoss03 *ccBoss03::s_boss;
#endif

#if GAME >= 2
static int boss03EpitaphActTbl[28] =
{
    3, 2, 30, 10, 3, 2, 30, 4,
    2, 30, 1, 2, 30, 3, 2, 30,
    14, 6, 1500, 2, 30, 4, 2, 30,
    1, 2, 30, -1,
};
#else
static int boss03EpitaphActTbl[30] =
{
    3, 2, 30, 10, 3, 2, 30, 4,
    2, 30, 1, 2, 30, 3, 2, 30,
    9, 3, 250, 6, 1500, 2, 30, 4,
    2, 30, 1, 2, 30, -1,
};
#endif

static char *Boss03SlaveAnmTbl[24] =
{
    "ANM_ex31atc0", 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, "ANM_ex31atc0",
    0, 0, 0, 0,
};

static char *Boss03AnmTbl[32] =
{
    "ANM_ex31nut0", 0, 0, 0,
    "ANM_ex31atc3", 0, 0, 0,
    0, 0, 0, 0,
    "ANM_ex3xnut0", "ANM_ex3xatc0", "ANM_ex3xdea0", 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, "ANM_ex31atc2", "ANM_ex31grow", 0,
    0, 0, 0, 0,
};

/*
================
ccBoss03::_ClearLeafHold
================
*/
// invented name: clears the hold flag of every leaf (retail expands it into Main)
inline void ccBoss03::_ClearLeafHold()
{
    ccBoss03Leaf *slv;
    int i;

    slv = GetLeaves();
    for ( i = 0; i < 12; i++ )
    {
        slv->condition.hold = 0;
        slv++;
    }
}

/*
================
ccBoss03::_EntryLeaf
================
*/
// invented name: orders the first leaf that has not dropped yet, and returns its slave id (-1: none)
inline int ccBoss03::_EntryLeaf( int on )
{
    ccBoss03Leaf *slv;
    int i;
    int id;

    id = -1;
    slv = GetLeaves();
    for ( i = 0; i < slaveNum[0]; i++ )
    {
        if ( !slv->m_bDrop )
        {
            slv->m_actCnt = 0;
            slv->OffExit();
            slv->Order( on );
            id = slv->CheckSlaveID();
            break;
        }
        slv++;
    }
    return id;
}

// invented name: pauses a particle generator
static inline void ccPauseParticle( ccParticleGenerator *g )
{
    g->pauseFlag = 1;
}

// invented name: selects a particle generator's texture
static inline void ccSetParticleTexMod( ccParticleGenerator *g, short t )
{
    g->pTexMod = t;
}

// invented name: resumes a particle generator
static inline void ccResumeParticle( ccParticleGenerator *g )
{
    g->pauseFlag = 0;
}

// invented name: starts the count down to the leaf's explosion
inline void ccBoss03Leaf::StartCountDown()
{
    SetBlinkTime( 30 );
    m_expCntr = 450;
    m_expAlpha = 0;
    m_expBaseAlpha = 0;
    m_expAlphaSpd = 100.0f / m_expCntr;
    m_actCnt = 0;
    m_bPrepareExplode = 0;
    m_expScale = 1.0f;
    m_expScaleSpd = 1.0f / m_expCntr;
    SetBlinkTime( 30 );
    ChangeAction( 22, 3, 4 );
}

// invented name: what a leaf's explosion does to the boss
inline void ccBoss03::OnLeafExplode()
{
    if ( CheckActNum() != 27 )
    {
        m_fPrevRise = pos[2];
        if ( CheckActNum() == 4 )
        {
            m_bPrepareExplodeAll = 1;
        }
        else if ( stop || condition.hold )
        {
            m_bPrepareExplodeAll = 1;
        }
        else
        {
            m_bExplosion = 1;
            moveSpd = 0;
            ChangeAction( 27, 3, 4 );
            m_bPrepareExplodeAll = 0;
        }
    }
}

inline void ccLeafMark::Pause()
{
    if ( m_bInitAtOnce )
    {
        m_forbid = 1;
        ccPauseParticle( m_gpSmoke );
        ccPauseParticle( m_gpSmoke2 );
    }
}

inline void ccLeafMark::Resume()
{
    if ( m_bInitAtOnce )
    {
        m_forbid = 0;
        ccResumeParticle( m_gpSmoke );
        ccResumeParticle( m_gpSmoke2 );
    }
}

// invented name: shifts a leaf sideways in player space (the side by its slave
// ID) and stores the shifted player-space position in posP
static inline void _ShiftLeafPos( ccBoss *ch )
{
    float tposP[4];
    float offset[4];
    float dist;

    ccVu0ClearVector( offset );
    if ( ch->CheckSlaveID() & 1 )
    {
        dist = 137.6f;
    }
    else
    {
        dist = -137.6f;
    }
    offset[0] = dist * cosf( ch->dirc[2] );
    offset[1] = dist * sinf( ch->dirc[2] );
    ccTransPosW2P( tposP, ch->pos );
    sceVu0AddVector( tposP, tposP, offset );
    ccTransPosP2W( ch->pos, tposP );
    sceVu0CopyVector( ch->posP, tposP );
}

// invented name: the world position of an object (retail inlines it where a boss reads one)
static inline void _GetObjPos( ccObj *ob, float *p )
{
    ob->SetLWMatrix();
    sceVu0CopyVector( p, ob->lwMatrix[3] );
}

/*
================
ccBoss03::_OrderDroppedLeaves
================
*/
// invented name: orders every leaf that has dropped and is still in play
inline void ccBoss03::_OrderDroppedLeaves( int on )
{
    ccBoss03Leaf *slv;
    int i;

    slv = GetLeaves();
    for ( i = 0; i < 12; i++ )
    {
        if ( slv->m_bDrop && !slv->CheckExit() )
        {
            slv->Order( on );
        }
        slv++;
    }
}

/*
================
ccBoss03::_CountDroppedLeaves
================
*/
// invented name: counts the leaves that have dropped
inline int ccBoss03::_CountDroppedLeaves( ccBoss03Leaf *slv )
{
    int i;
    int n;

    for ( i = 0, n = 0; i < 12; i++ )
    {
        if ( slv->m_bDrop )
        {
            n++;
        }
        slv++;
    }
    return n;
}

/*
================
ccBoss03::ccBoss03
================
*/
ccBoss03::ccBoss03()
{
    ccBoss03Leaf *slv;
    int i;

    SetBaseParam( ccGetBossParam( 2 ), &param );
    actAnmTbl = Boss03AnmTbl;
    OffExit();
    OnDraw();
    OnBodyHit();
    OnCheatHP();
    _CopyPos( plw.pw );
    _CopyDirc( plw.pw );
    pos[1] -= 500.0f;
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = base->width;
    bodyHit.height = base->height;
    bodyHit.type = base->type;
    bodyHit.SetHitSW( bodyHitSW );
    ccsc = ccStream::GetCCSAdrs( "x31" );
    clump = 0;
    m_clumpx = 0;
    m_clumpw = 0;
    anm = new ccAnm;
    m_anmw = new ccAnm;
    m_actCnt = 0;
    m_growInterval = 0;
    m_bEpitaph = 0;
    m_camID = 1;
    m_bDropping = 0;
    m_laserFlash = -1;
    m_breserveLaser = 0;
    m_bExplosion = 0;
    m_bPrepareExplodeAll = 0;
    m_bHighDrive = 0;
    m_bLaserOnece = 0;
    m_laserCount = 0;
    memset( m_atkCount, 0, sizeof( m_atkCount ) );
    m_atkWait = abs( ccRand() & 31 );
    SetStopTime( 0 );
    m_dmgCount = 100;
    m_bReserveLeafDrop = 0;
#if GAME >= 2
    unk_5272c = 0;
#endif
    m_explodeLeafNum = 0;
    m_leafGrowSE = -1;
#if GAME >= 2
    unk_52720 = 0;
    unk_52724 = 0;
    unk_52728 = -1;
    s_boss = this;
#endif
    m_bNoLeaf = 0;
    ccBoss03Leaf::cmn_ccsc = ccscEff;
    slaveNum[0] = 12;
    slaveCtrl[0] = new ccBoss03Leaf[12];
    slv = (ccBoss03Leaf *)slaveCtrl[0];
    for ( i = 0; i < 12; i++ )
    {
        slv->SetMaster( this, i );
        slv++;
    }
    ccEntryCmnd( this );
    ChangeAction( 0, 3, 4 );
    ENTRYAFTERIMAGE_T ai;
    ENTRYAFTERIMAGE_T *t;

    ai.color = 0xffffff;
    ai.colorAlpha = 100.0f;
    ai.colorSpd = 0;
    ai.maxFrame = 60.0f;
    ai.transparency = 0.5f;
    ai.transSpd = ( ai.transparency - 1.0f ) / ai.maxFrame;
    memcpy( &m_aiLaser, &ai, sizeof( ai ) );
    t = &m_eai;
    t->maxFrame = 20.0f;
    t->color = -1;
    t->colorAlpha = 100.0f;
    t->colorSpd = 0;
    t->transparency = 1.0f;
    t->transSpd = -0.05f;
    InitBossEffect( 64 );
    InitCenterPos();
    InitStageEffect();
    InitAfterImage( anm, 5 );
    ccStartBossBlur( bossBlur );
    ccSetBossBlurColor( bossBlur, 0x48808080 );
    ccSetBossBlurScale( bossBlur, 1.01f );
    m_blurRad = 0;
    m_blurScale = 1.005f;
    SetPatternTbl( boss03EpitaphActTbl );
    m_bReserveLeafDrop = 1;
}

/*
================
ccBoss03::~ccBoss03
================
*/
ccBoss03::~ccBoss03()
{
#if GAME >= 2
    s_boss = 0;
#endif
    delete anm;
    delete m_anmw;
    delete[] GetLeaves();
}

/*
================
ccBoss03::CalcCamera
================
*/
void ccBoss03::CalcCamera()
{
    float vecPos[4];

    if ( m_camID == 3 )
    {
        float rad;

        rad = 5.759587f + dirc[2];
        switch ( actNum )
        {
        case 27:
        {
            float mat[4][4];
            float vec[4];
            float vecView[4];

            if ( rad > PI )
            {
                rad -= PI * 2;
            }
            if ( rad < -PI )
            {
                rad += PI * 2;
            }
            vec[0] = -pos[0];
            vec[1] = -pos[1];
            vec[2] = -pos[2];
            vec[3] = 1.0f;
            sceVu0UnitMatrix( mat );
            sceVu0TransMatrix( mat, mat, vec );
            sceVu0RotMatrixY( mat, mat, 0.2617994f );
            sceVu0RotMatrixZ( mat, mat, rad );
            sceVu0TransMatrix( mat, mat, pos );
            sceVu0CopyVector( vecPos, pos );
            sceVu0CopyVector( vecView, pos );
            vecPos[0] += 1.0f;
            vecPos[1] += 1.0f;
            vecPos[2] += 1500.0f;
            sceVu0ApplyMatrix( vecPos, mat, vecPos );
            cameraSetPos( vecPos, 3 );
            cameraSetView( vecView, 3 );
            break;
        }
        {
            float cp[4];
            float cv[4];
            float offset[4];
            float mat[4][4];

        case 28:
        {
            ccVu0ClearVector( offset );
            sceVu0UnitMatrix( mat );
            offset[0] = 2000.0f;
            sceVu0RotMatrixZ( mat, mat, -PI / 2 );
            sceVu0RotMatrixZ( mat, mat, targetDirc );
            sceVu0ApplyMatrix( offset, mat, offset );
            sceVu0AddVector( cp, pos, offset );
            cp[2] = 100.0f;
            sceVu0CopyVector( cv, pos );
            cameraSetPos( cp, 3 );
            cameraSetView( cv, 3 );
            break;
        }
        case 25:
            if ( actProccess == 0 )
            {
                dirc[2] = centerDirc;
                sceVu0UnitMatrix( mat );
                sceVu0RotMatrixZ( mat, mat, dirc[2] );
                sceVu0CopyVector( vecPos, pos );
                vecPos[0] += 0.1f;
                vecPos[1] -= 1000.0f;
                vecPos[2] = 50.0f;
                sceVu0SubVector( vecPos, vecPos, pos );
                sceVu0ApplyMatrix( vecPos, mat, vecPos );
                sceVu0AddVector( vecPos, vecPos, pos );
                cameraSetPos( vecPos, 3 );
                cameraSetView( pos, 3 );
            }
            else if ( actProccess == 2 )
            {
                ccChar *pc;
                float vecView[4];
                int r;
                float dr;
                float vt[4];

                if ( anm->frameNow < 135 && actCount++ == 15 )
                {
                    actCount = 0;
                }
                else if ( anm->frameNow == 135 )
                {
                    sceVu0CopyVector( m_vecPrevLaser, pos );
                    pc = cmndPcRoot;
                    sceVu0CopyVector( vecPos, pc->pos );
                    pos[0] = vecPos[0];
                    pos[1] = vecPos[1];
                    ccSetDirc( &dirc[2], centerDirc, 256 );
                    m_camID = 3;
                    sceVu0UnitMatrix( mat );
                    sceVu0RotMatrixZ( mat, mat, dirc[2] );
                    sceVu0CopyVector( vecPos, pos );
                    vecPos[0] += 0.1f;
                    vecPos[1] -= 1000.0f;
                    vecPos[2] = 50.0f;
                    sceVu0SubVector( vecPos, vecPos, pos );
                    sceVu0ApplyMatrix( vecPos, mat, vecPos );
                    sceVu0AddVector( vecPos, vecPos, pos );
                    cameraSetPos( vecPos, 3 );
                    sceVu0CopyVector( vecView, pos );
                    vecView[2] = 10.0f;
                    cameraSetView( vecView, 3 );
                    m_camCount = 0;
                    m_laserFlash = scFadeDef->EntryFlash3( 80, 80, 20, 0x80e0ffff );
                }
                r = ccRand();
                if ( anm->frameNow >= 150 )
                {
                    m_camCount++;
                    dr = ccRandF();
                    if ( dr < -PI )
                    {
                        dr += PI * 2;
                    }
                    if ( dr > PI )
                    {
                        dr -= PI * 2;
                    }
                    sceVu0CopyVector( vt, pos );
                    vt[2] = 10.0f;
                    vt[2] += sinf( dr ) * 100.0f;
                    cameraSetView( vt, 3 );
                }
            }
            break;
        }
        }
    }
}

/*
================
ccBoss03::SetupLaserShock
================
*/
void ccBoss03::SetupLaserShock()
{
    ccObj *obj;
    ccBoss03Leaf *leaf = (ccBoss03Leaf *)slaveCtrl[0];
    ccBoss03LaserShock *shock = m_laserShock;
    ccSubstSearchResult res( 64 );
    ccChunkIndex *idx;
    char *c;
    int index;
    int len;
    int i;
    int li;
    if ( actNum != 25 )
    {
        return;
    }
    anm->GetSubstAdrs( "OBJ_ex31les*", &res );
    for ( i = 0; i < res.num; i++ )
    {
        obj = (ccObj *)res.tbl[i].adrs;
        idx = obj->index;
        len = strlen( idx->name );
        c = &idx->name[len - 2];
        if ( c[0] == '0' && c[1] == '0' )
        {
            index = 0;
        }
        else if ( c[0] == '0' && c[1] == '5' )
        {
            index = 1;
        }
        else if ( c[0] == '1' && c[1] == '0' )
        {
            index = 2;
        }
        else if ( c[0] == '1' && c[1] == '5' )
        {
            index = 3;
        }
        else if ( c[0] == '2' && c[1] == '0' )
        {
            index = 4;
        }
        else if ( c[0] == '2' && c[1] == '5' )
        {
            index = 5;
        }
        else if ( c[0] == '3' && c[1] == '0' )
        {
            index = 6;
        }
        else if ( c[0] == '3' && c[1] == '5' )
        {
            index = 7;
        }
        else if ( c[0] == '4' && c[1] == '0' )
        {
            index = 8;
        }
        else if ( c[0] == '4' && c[1] == '5' )
        {
            index = 9;
        }
        else if ( c[0] == '5' && c[1] == '0' )
        {
            index = 10;
        }
        else if ( c[0] == '5' && c[1] == '5' )
        {
            index = 11;
        }
        else
        {
            index = -1;
        }
        if ( index != -1 )
        {
            li = index & 1;
            shock[index].Init( obj, leaf[li ? index - 1 : index + 1].m_objLeaf, index );
        }
    }
    m_shockIdx = 0;

}

#if GAME >= 2
/*
================
ccBoss03::Move

ccBoss::Move, counting the frames on end that the body has been pushed out.
================
*/
void ccBoss03::Move()
{
    float spd;

    ccTransPosW2P( posP, pos );
    spd = GetMoveSpd();
    if ( spd != 0.0f )
    {
        posP[0] += spd * sinf( moveDirc );
        posP[1] -= spd * cosf( moveDirc );
    }
    sceVu0AddVector( posP, posP, moveVector );
    ccTransPosP2W( pos, posP );
    bodyHit.SetHitSW( bodyHitSW );
    if ( bodyHitSW )
    {
        sceVu0CopyVector( bodyHit.pos, pos );
        if ( bodyHit.CollisionDetection() )
        {
            bodyHit.offset[2] = 0;
            sceVu0AddVector( pos, pos, bodyHit.offset );
            sceVu0AddVector( posP, posP, bodyHit.offset );
            sceVu0CopyVector( bodyHit.pos, pos );
            unk_52724++;
        }
        else
        {
            unk_52724 = 0;
        }
    }
    else
    {
        unk_52724 = 0;
    }
}
#endif

/*
================
ccBoss03::Main
================
*/
void ccBoss03::Main()
{
    switch ( actNum )
    {
    case 0:
    case 12:
    case 22:
    case 21:
    case 29:
        m_atkWait--;
        if ( m_atkWait < 0 )
        {
            m_atkWait = 0;
        }
        break;
    }
    ccBoss::Main();
    CalcCamera();
    condition.hold = 0;
    _ClearLeafHold();
#if GAME >= 2
    if ( lockPlayer )
    {
        if ( ccGetBossParam( this )->PPcount > 0 )
        {
            ccGetBossParam( this )->PPcount++;
        }
    }
#endif
}

/*
================
ccBoss03::Affect
================
*/
void ccBoss03::Affect()
{
    short mhp;
    short hp;
    short p0;

    mhp = GetMaxHP();
    hp = HP;
    p0 = GetAffectParam( 0 );
#if GAME >= 2
    if ( affectType != 21 && ( lockPlayer || actForbid == 2 ) )
    {
        return;
    }
#else
    if ( !lockPlayer )
#endif
    {
        switch ( affectType )
        {
        case 13:
            ChangeAction( 11, 2, 4 );
            affectType = 0;
#if GAME < 2
            HP = 4500;
            maxHP = 4500;
            ccSetBossPP( (ccBossParam *)personality, -1 );
            ccSetBossPPcount( (ccBossParam *)personality, 0 );
#endif
            if ( m_leafGrowSE != -1 )
            {
                ccSeOffLoop( 230, m_leafGrowSE );
            }
            break;
#if GAME >= 2
        case 21:
            HP = 4500;
            maxHP = 4500;
            ccSetBossPP( (ccBossParam *)personality, -1 );
            anm->frameSpd = 256;
            ccSetBossPPcount( (ccBossParam *)personality, 0 );
            break;
#endif
        case 1:
        case 3:
#if GAME >= 2
            if ( checkPartyAnnihilation() || compulsionGameOver )
            {
                break;
            }
            _DispDamage( p0 );
#else
            ccEntryFlyFontNum( 2, p0, pos, 1.4f, 1.5f, -20 );
#endif
            if ( p0 >= 0 )
            {
                DispHitMark( affectPerson );
                if ( cheatHP )
                {
                    hp -= p0 / 10;
                    if ( hp < mhp / 2 )
                    {
                        hp = mhp / 2;
                    }
                }
                else
                {
                    hp -= p0;
                }
                if ( hp < 1 )
                {
                    hp = 0;
#if GAME >= 2
                    ccClearSpcCondition();
#endif
                    ClearCondition();
                    ChangeAction( 14, 2, 4 );
                }
                else if ( affectType == 1 )
                {
                    ChangeAction( ccGetDmgActNum(), 0, 4 );
                }
                HP = hp;
            }
            if ( !CheckEpitaph() && !m_bHighDrive )
            {
                if ( ( hp = GetPP() ) >= GetMaxPP() >> 1 )
                {
                    m_breserveLaser = 1;
                    m_bHighDrive = 1;
                }
            }
            break;
        default:
            ccBoss::Affect();
            break;
        }
    }
}
#if GAME >= 2
/*
================
ccBoss03::PreDrawAfterImageCB
================
*/
void ccBoss03::PreDrawAfterImageCB( ccAnm *anm )
{
    if ( s_boss )
    {
        s_boss->PreDrawAfterImage( anm );
    }
}

/*
================
ccBoss03::PreDrawAfterImage

Hides the dropped leaves and their lights in an after-image of the boss.
================
*/
void ccBoss03::PreDrawAfterImage( ccAnm *anm )
{
    ccBoss03Leaf *leaf;
    int i;
    ccObj *obj;

    if ( !CheckEpitaph() && actNum != 26 )
    {
        leaf = (ccBoss03Leaf *)slaveCtrl[0];
        if ( leaf->m_objLeaf )
        {
            for ( i = 0; i < 12; i++ )
            {
                if ( leaf->m_bDrop )
                {
                    obj = (ccObj *)anm->GetSubst( leaf->m_objLeaf->index->name );
                    obj->SetTransparency( 0.0f );
                }
                leaf++;
            }
        }
        leaf = (ccBoss03Leaf *)slaveCtrl[0];
        if ( leaf->m_objLight )
        {
            for ( i = 0; i < 12; i++ )
            {
                if ( leaf->m_bDrop )
                {
                    obj = (ccObj *)anm->GetSubst( leaf->m_objLight->index->name );
                    obj->SetTransparency( 0.0f );
                }
                leaf++;
            }
        }
    }
}
#endif

/*
================
ccBoss03::CheckEpitaph
================
*/
int ccBoss03::CheckEpitaph()
{
    return m_bEpitaph;
}

/*
================
ccBoss03::Action
================
*/
void ccBoss03::Action()
{
}

/*
================
ccBoss03::Think
================
*/
void ccBoss03::Think()
{
    switch ( actNum )
    {
    case 0:
        OnThinkNeutral();
        break;
    case 1:
        OnThinkDmg0();
        break;
    case 2:
        OnThinkDmg0();
        break;
    case 7:
        OnThinkDash();
        break;
    case 20:
        OnThinkLeafDrop();
        break;
    case 23:
        OnThinkLeafCountDown();
        break;
    case 4:
        OnThinkWave();
        break;
    case 25:
        OnThinkLaser();
        break;
    case 12:
        OnThinkEpitaph();
        break;
    case 14:
        OnThinkDie();
        break;
    case 26:
        OnThinkLeafGrow();
        break;
    case 21:
        OnThinkWander();
        break;
    case 27:
        OnThinkRise();
        break;
    case 28:
        OnThinkFall();
        break;
    case 22:
        OnThinkStop();
        break;
    case 16:
        OnThinkEscape();
        break;
    case 29:
        OnThinkReturn();
        break;
    case 30:
        OnThinkDestroyLeaf();
        break;
    case 31:
        OnThinkNeedle();
        break;
    case 5:
        OnThinkDataDrainAtk();
        break;
    case 18:
        OnThinkChase();
        break;
    case 11:
        OnThinkDataDrain();
        break;
    case 13:
        OnThinkEpitaphWave();
        break;
#if GAME >= 2
    case 8:
        OnThinkTransfer();
        break;
    case 9:
        OnThinkMagic();
        break;
#endif
    }
}

/*
================
ccBoss03::Slave
================
*/
void ccBoss03::Slave()
{
    int i;
    ccBoss03Leaf *slv;
    int sn;

    for ( i = 0; i < 4; i++ )
    {
        if ( slaveNum[i] )
        {
            slv = (ccBoss03Leaf *)slaveCtrl[i];
            for ( sn = 0; sn < slaveNum[i]; sn++ )
            {
                if ( !slv->CheckExit() )
                {
                    slv->OnDraw();
                }
                slv->Main();
                slv++;
            }
        }
    }
}

/*
================
ccBoss03::ExecPatternIndex
================
*/
// invented name: a search range no distance reaches
static const float BOSS03_ANY_DIST = 999999.0f;

int ccBoss03::ExecPatternIndex( int *tbl, int _index )
{
    int index;
    int action;

    index = _index;
    action = tbl[index++];
    if ( action == -1 )
    {
        index = 1;
        _index = index;
        action = tbl[0];
    }
    patNum = action;
    switch ( action )
    {
#if GAME >= 2
    case 14:
        ChangeAction( 9, 3, 4 );
        break;
#endif
    case 2:
        SetStopTime( tbl[index++] );
        ChangeAction( 12, 3, 4 );
        break;
    case 1:
        if ( CheckEpitaph() )
        {
            ChangeAction( 13, 3, 4 );
        }
        else
        {
            ChangeAction( 4, 3, 4 );
        }
        break;
    case 9:
    case 11:
    case 10:
    {
        // the debug info records it; nothing reads it
        ccChar *target = 0;
        int id;

        if ( action == 9 || action == 10 )
        {
            targetChar = SelectTarget( patTbl[index++], BOSS03_ANY_DIST );
        }
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            targetChar = SelectTarget( 3, 999999.0f );
            if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
            {
                ExecPattern( 2, 30, 0, 0 );
                return _index;
            }
        }
        CalcTargetInfo();
        if ( action == 10 )
        {
            int s[3] = { 157, 158, 160 };

            id = s[abs( ccRand() % 3 )];
        }
        else
        {
            id = patTbl[index++];
            // a choice on the action whose value nothing uses (retail branches and
            // does nothing in either arm)
            action == 9 ? 1 : 0;
        }
        ccItemSkillCompel( this, targetChar, id, 1 );
        ExecPattern( 2, -2, 0, 0 );
        break;
    }
    default:
        index = ccBoss::ExecPatternIndex( tbl, _index );
        break;
    }
    return index;
}

/*
================
ccBoss03::ChangeAction
================
*/
void ccBoss03::ChangeAction( short n, short forbid, int af )
{
    int chg;

    chg = 0;
    switch ( forbid )
    {
    case 0:
        if ( !actForbid )
        {
            chg = 1;
        }
        break;
    case 1:
        actForbid = 0;
        chg = 1;
        break;
    case 2:
        actForbid = forbid;
        chg = 1;
        break;
    case 3:
        actForbid = forbid;
        chg = 1;
        break;
    }
    if ( chg )
    {
        actNum = n;
        actProccess = 0;
        actCount = 0;
        if ( af && actNum != 25 && actAnmTbl[actNum] )
        {
            anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( actAnmTbl[actNum] ), 0 );
            if ( !CheckEpitaph() )
            {
                SetupLeafObjPtr();
            }
            if ( actNum == 0 )
            {
                m_bIsNeutralAnm = 1;
            }
            else if ( actNum == 12 )
            {
                if ( m_bUseAfterImage )
                {
                    InitAfterImage( anm, m_aiMngr.GetMaxAfterImgs() );
                }
            }
            else
            {
                m_bIsNeutralAnm = 0;
            }
        }
    }
}

/*
================
ccBoss03::SetupLeafObjPtr
================
*/
void ccBoss03::SetupLeafObjPtr()
{
    ccSubstSearchResult res( 64 );
    ccSubstSearchResult res2( 64 );
    ccSubstSearchResult res3( 64 );
    ccBoss03Leaf *leaf;
    ccBoss03Leaf *slv;
    int i;
    int leafidx;

    slv = (ccBoss03Leaf *)slaveCtrl[0];
    if ( slv )
    {
        anm->GetSubstAdrs( "EXT_ex31leaf*", &res );
        anm->GetSubstAdrs( "OBJ_ex31ligh", &res2 );
        anm->GetSubstAdrs( "OBJ_ex31les*", &res3 );
        if ( res.num == 0 )
        {
            for ( i = 0; i < 12; i++ )
            {
                slv[i].m_objLeaf = 0;
            }
        }
        else
        {
            for ( i = 0; i < 12; i++ )
            {
                leafidx = _GetLeafIndex( &res.tbl[i] );
                slv[leafidx].m_objLeaf = (ccObj *)res.tbl[i].adrs;
                leaf = &slv[leafidx];
                leaf->m_objLight = (ccObj *)res2.tbl[i].adrs;
            }
        }
        if ( res2.num == 0 )
        {
            for ( i = 0; i < 12; i++ )
            {
                slv[i].m_objLight = 0;
            }
        }
        else
        {
            for ( i = 0; i < 12; i++ )
            {
                leafidx = _GetLeafIndex( &res.tbl[i] );
                slv[leafidx].m_objLight = (ccObj *)res2.tbl[i].adrs;
            }
        }
    }
}


/*
================
ccBoss03::_GetLeafIndex
================
*/
int ccBoss03::_GetLeafIndex( ccSubstSearchTbl *tbl )
{
    char *name;
    char *c;
    int len;
    ccChunkIndex *index;

    switch ( tbl->ccstag )
    {
    case 0x900:
        index = ( (ccClump *)tbl->adrs )->index;
        break;
    case 0x100:
        index = ( (ccObj *)tbl->adrs )->index;
        break;
    case 0x800:
        index = ( (ccCam *)tbl->adrs )->index;
        break;
    case 0x200:
        index = ( (ccMaterial *)tbl->adrs )->chunk->index;
        break;
    case 0xb00:
        // RULE-EXCEPTION: R17, PROVISIONAL-STATEMENT: ccBoss03::_GetLeafIndex (AGENTS.md; to be revisited)
        // retail keeps this case's jump, so the block (a hit model has no index) held a statement without code; which
        // one isn't known. A value given to name, replaced below, fits
        name = 0;
        break;
    case 0xe00:
        index = ( (ccEffObj *)tbl->adrs )->index;
        break;
    case 0xd00:
        index = ( (ccPart *)tbl->adrs )->index;
        break;
    default:
        index = 0;
        break;
    }
    name = index->name;
    len = strlen( name );
    if ( len < 2 )
    {
        return -1;
    }
    c = &name[len - 2];
    if ( c[0] == 'a' && c[1] == 'f' )
    {
        return 0;
    }
    if ( c[0] == '0' && c[1] == '1' )
    {
        return 1;
    }
    if ( c[0] == '0' && c[1] == '2' )
    {
        return 2;
    }
    if ( c[0] == '0' && c[1] == '3' )
    {
        return 3;
    }
    if ( c[0] == '0' && c[1] == '4' )
    {
        return 4;
    }
    if ( c[0] == '0' && c[1] == '5' )
    {
        return 5;
    }
    if ( c[0] == '0' && c[1] == '6' )
    {
        return 6;
    }
    if ( c[0] == '0' && c[1] == '7' )
    {
        return 7;
    }
    if ( c[0] == '0' && c[1] == '8' )
    {
        return 8;
    }
    if ( c[0] == '0' && c[1] == '9' )
    {
        return 9;
    }
    if ( c[0] == '1' && c[1] == '0' )
    {
        return 10;
    }
    if ( c[0] == '1' && c[1] == '1' )
    {
        return 11;
    }
    return -1;
}

#if GAME < 2
/*
================
ccBoss03::OnFireEnd
================
*/
void ccBoss03::OnFireEnd()
{
    ccBoss03Leaf *leaf;
    int i;
    ccSkillParam *srcParam;
    ccSkillParam newParam;
    int expNum;

    leaf = (ccBoss03Leaf *)slaveCtrl[0];
    for ( i = 0; i < 12; i++ )
    {
        if ( leaf->m_bDrop && leaf->CheckExit() == 0 )
        {
            return;
        }
        leaf++;
    }
    m_bExplosion = 0;
    ChangeAction( 28, 3, 4 );
    srcParam = ccGetBossSkillParam( 10 );
    newParam = *srcParam;
    expNum = m_explodeLeafNum;
    newParam.atk = expNum * 300 / 7;
    ccBossSkillDamage( this, targetPos, &newParam );
    ccSetBossBlurColor( bossBlur, 0x48808080 );
}
#endif


/*
================
ccBoss03::PreDrawAnm
================
*/
void ccBoss03::PreDrawAnm()
{
    switch ( actNum )
    {
    case 26:
#if GAME >= 2
        anmStatus = anm->AnimateForward();
#else
        if ( IsGrowTime() )
        {
            anmStatus = anm->AnimateForward();
            m_growInterval = 3;
        }
#endif
        anm->SetMatrix_PosRotZYX( pos, dirc );
        anm->SetLocalTp( 1.0f );
        break;
    case 25:
        if ( actProccess != 1 )
        {
            anmStatus = anm->AnimateForward();
            anm->SetMatrix_PosRotZYX( pos, dirc );
        }
        if ( actProccess == 2 )
        {
            ccBoss03LaserShock *shock;
            int i;
            int cnt;

            shock = m_laserShock;
            if ( anm->frameNow >= 100 )
            {
                cnt = ( anm->frameNow - 100 ) / 15 * 2;
                if ( cnt > 11 )
                {
                    cnt = 11;
                }
                for ( i = 0; i < cnt + 1; i++ )
                {
                    shock->SetDirc( dirc );
                    shock->Draw();
                    shock++;
                }
            }
        }
        break;
    default:
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotZYX( pos, dirc );
        break;
    }
    if ( CheckEpitaph() == 0 && actNum != 26 )
    {
        ccBoss03Leaf *leaf;

        leaf = (ccBoss03Leaf *)slaveCtrl[0];
        if ( leaf->m_objLeaf )
        {
            int i;

            for ( i = 0; i < 12; i++ )
            {
                if ( leaf->m_bDrop )
                {
                    leaf->m_objLeaf->SetTransparency( 0.0f );
                }
                leaf++;
            }
        }
        leaf = (ccBoss03Leaf *)slaveCtrl[0];
        if ( leaf->m_objLight )
        {
            int i;

            for ( i = 0; i < 12; i++ )
            {
                if ( leaf->m_bDrop )
                {
                    leaf->m_objLight->SetTransparency( 0.0f );
                }
                leaf++;
            }
        }
    }
}


/*
================
ccBoss03::OnExitLeaf
================
*/
void ccBoss03::OnExitLeaf()
{
    int i;
    ccBoss03Leaf *leaf;
    int act;

    leaf = (ccBoss03Leaf *)slaveCtrl[0];
    act = CheckActNum();
    if ( act == 27 || act == 28 )
    {
        return;
    }
    for ( i = 0; i < 12; i++ )
    {
        if ( !leaf->m_bDrop || !leaf->CheckExit() )
        {
            return;
        }
        leaf++;
    }
#if GAME >= 2
    unk_5272c = 1;
    if ( actNum == 30 )
    {
        ChangeAction( 0, 3, 4 );
    }
#else
    leaf = (ccBoss03Leaf *)slaveCtrl[0];
    for ( i = 0; i < 12; i++ )
    {
        leaf->m_bDrop = 0;
        leaf++;
    }
    ChangeAction( 26, 3, 4 );
#endif
    m_bNoLeaf = 0;
}


/*
================
ccBoss03::OnThinkNeutral
================
*/
void ccBoss03::OnThinkNeutral()
{
    ccBoss03Leaf *leaf;
    int i;

    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    ccSetDirc( &dirc[2], targetDirc, 256 );
    if ( actCount++ == 0 )
    {
        m_atkWait = abs( ccRand() & 0x3d );
    }
    moveSpd = 0;
    targetChar = SelectTarget( 0, 999999.0f );
    if ( targetChar == 0 )
    {
        if ( m_bPrepareExplodeAll )
        {
            leaf = (ccBoss03Leaf *)slaveCtrl[0];
            for ( i = 0; i < 12; i++ )
            {
                leaf[i].Order( 27 );
            }
        }
        return;
    }
    CalcTargetInfo();
    if ( m_dmgCount == 0 )
    {
        ChangeAction( 31, 3, 4 );
        m_dmgCount = ( ccRand() & 0x1f ) + 50;
    }
#if GAME >= 2
    else if ( unk_5272c )
    {
        unk_5272c = 0;
        ChangeAction( 26, 3, 4 );
    }
#endif
    else if ( m_bPrepareExplodeAll )
    {
        ChangeAction( 27, 3, 4 );
        m_bPrepareExplodeAll = 0;
    }
    else if ( m_bDropping )
    {
        ChangeAction( 20, 3, 4 );
    }
    else if ( m_breserveLaser )
    {
        if ( _CountDroppedLeaves( GetLeaves() ) == 0 )
        {
            if ( m_bHighDrive && m_laserCount > 0 )
            {
                ChangeAction( 5, 3, 4 );
                m_laserCount = 0;
                m_breserveLaser = 0;
                m_bReserveLeafDrop = 1;
            }
            else
            {
                ChangeAction( 25, 3, 4 );
                m_breserveLaser = 0;
                m_bReserveLeafDrop = 1;
                m_laserCount++;
            }
        }
        else
        {
            ChangeAction( 30, 3, 4 );
        }
    }
    else if ( m_bReserveLeafDrop )
    {
        if ( _CountDroppedLeaves( GetLeaves() ) == 12 )
        {
            if ( GetPP() > GetMaxPP() >> 2 )
            {
                m_breserveLaser = 1;
            }
            else
            {
                m_bReserveLeafDrop = 1;
            }
            ChangeAction( 26, 3, 4 );
        }
        else
        {
            m_bReserveLeafDrop = 0;
            ChangeAction( 20, 3, 4 );
        }
    }
    else
    {
        m_bReserveLeafDrop = 1;
        ChangeAction( 20, 3, 4 );
    }
}


/*
================
ccBoss03::OnThinkEpitaph
================
*/
void ccBoss03::OnThinkEpitaph()
{
    int count;

    count = actCount++;
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    ccSetDirc( &dirc[2], targetDirc, 256 );
    if ( m_stopTime > 0 )
    {
        if ( m_stopCounter++ <= m_stopTime )
        {
            return;
        }
        m_stopTime = 0;
    }
    else if ( m_stopTime == -1 )
    {
        return;
    }
    else if ( m_stopTime == -2 )
    {
        if ( skillID != 0 )
        {
            return;
        }
        m_stopTime = 0;
    }
    targetChar = SelectTarget( 0, 999999.0f );
    if ( ccCheckTarget( targetChar ) )
    {
        CalcTargetInfo();
        ChangeNextPattern();
    }
}

/*
================
ccBoss03::OnThinkDataDrain
================
*/
void ccBoss03::OnThinkDataDrain()
{
    ccBoss03Leaf *leaf;
    int i;

    cheatHP = 0;
    m_bEpitaph = 1;
    ChangeAction( 12, 3, 4 );
    moveSpd = 0;
    leaf = (ccBoss03Leaf *)slaveCtrl[0];
    for ( i = 0; i < 12; i++ )
    {
        leaf->Order( 27 );
        leaf++;
    }
}

/*
================
ccBoss03::OnThinkChase
================
*/
void ccBoss03::OnThinkChase()
{
    int cnt;

    cnt = actCount++;
    switch ( actProccess )
    {
    case 0:
        SpdUp( 150.0f, 150.0f );
        _EraseCmndTarget();
        m_animateChase.SetFade( GetTransparency(), 0.5f, 15.0f );
        ccSeOn3D( 229, pos );
        actProccess++;
        break;
    case 1:
        if ( ( cnt & 3 ) == 3 )
        {
            EntryAfterImage( &m_eai );
            if ( cnt == 6 )
            {
                ccSeOn3D( 57, pos );
            }
        }
        if ( ccCheckTarget( targetChar ) )
        {
            moveDirc = targetDirc;
            if ( targetDist < 150.0f )
            {
                ChangeNextPattern();
                goto chaseEnd;
            }
        }
        else
        {
            targetChar = SelectTarget( 0, 999999.0f );
            if ( !ccCheckTarget( targetChar ) )
            {
                ExecPattern( 2, -1, 0, 0 );
                goto chaseEnd;
            }
            CalcTargetInfo();
        }
        if ( cnt >= 120 )
        {
            actProccess++;
        }
        dirc[2] = moveDirc;
        m_animateChase.AnimateFade();
        setTransparency = m_animateChase.m_transparency;
        break;
    case 2:
    chaseEnd:
        setTransparency = 1.0f;
        _EntryCmndTarget();
        break;
    }
}

/*
================
ccBoss03::OnThinkEpitaphWave
================
*/
void ccBoss03::OnThinkEpitaphWave()
{
    int aws;

    switch ( actProccess )
    {
    case 0:
        m_anmw->SetAnm( (ccAnmChunk *)ccscEff->GetChunk( "ANM_xx11wave" ), 0 );
        actProccess++;
        ccSeOn3D( 223, pos );
        break;
    case 1:
        if ( actCount++ == 60 )
        {
            ccBossSkillDamage( this, pos, 12 );
        }
        if ( anm->frameNow == 30 )
        {
            ccSeOn3D( 224, pos );
        }
        if ( actCount >= 35 )
        {
            if ( actCount == 36 )
            {
                ccBossEffWaveShockCreate( pos, dirc, 1.0f );
                scFadeDef->EntryFlash( 15, 0x80e0ffff );
            }
#if GAME >= 2
            if ( checkCameraShakeRange( pos ) )
            {
                cameraShake( 2, 2, 3, 2 );
            }
#endif
            aws = m_anmw->AnimateForward();
            m_anmw->frameSpd = 512;
            m_anmw->SetMatrix_PosRotZYX( pos, dirc );
            DrawParts( m_anmw, 0 );
            if ( aws && anmStatus )
            {
                ChangeAction( 12, 3, 4 );
            }
        }
        break;
    }
    SpdDown( 0, 5.0f );
}

/*
================
ccBoss03::OnThinkDataDrainAtk
================
*/
void ccBoss03::OnThinkDataDrainAtk()
{
    int pn;

    switch ( actProccess )
    {
    case 0:
        targetChar = SelectTarget( 0, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            ChangeAction( 0, 3, 4 );
        }
        else
        {
            CalcTargetInfo();
            LockPlayer( 0 );
            pn = ccPartyManager.CheckMemberID( targetChar->base->id );
            ccRequestBossStream( ccMenu, 46, 1 << pn );
            actProccess++;
        }
        break;
    case 1:
        if ( ccMenu->CheckMenuType() == -1 )
        {
            if ( ccCheckTarget( targetChar ) )
            {
                targetChar->EntryAffect( this, 13, 0, 0, 0 );
            }
            UnlockPlayer();
            ChangeAction( 0, 3, 4 );
        }
        break;
    }
}

#if GAME >= 2
/*
================
ccBoss03MagicCamera
================
*/
// invented name: puts the camera at offset (rotated by d) from the view point
// and switches to it (retail inlines it into OnThinkMagic; compare
// ccBoss07::OnMagicCamera)
static inline void ccBoss03MagicCamera( float *vp, float *d, float *offset )
{
    float mat[4][4];
    float cp[4];
    float op[4];
    float vpP[4];
    float cpP[4];

    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixZ( mat, mat, -1.5707964f );
    sceVu0RotMatrixX( mat, mat, d[0] );
    sceVu0RotMatrixY( mat, mat, d[1] );
    sceVu0RotMatrixZ( mat, mat, d[2] );
    sceVu0ApplyMatrix( op, mat, offset );
    ccTransPosW2P( vpP, vp );
    sceVu0AddVector( cpP, op, vpP );
    ccTransPosP2W( cp, cpP );
    changeCamera( 3 );
    cameraSetPos( cp, 3 );
    cameraSetView( vp, 3 );
}

/*
================
ccBoss03::OnThinkMagic
================
*/
void ccBoss03::OnThinkMagic()
{
    int cnt;
    float vp[4];
    float d[4];
    float offset[4];
    float height;

    cnt = actCount++;
    switch ( actProccess )
    {
    case 0:
        targetChar = SelectTarget( 0, 999999.0f );
        if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
        {
            ExecPattern( 2, -1, 0, 0 );
        }
        else
        {
            CalcTargetInfo();
            unk_52728 = BeginStageEffect( 0x64000000, 15, 15, 3000 );
            LockPlayer( 1 );
            _EraseCmndTarget();
            height = 200.0f;
            sceVu0CopyVector( vp, targetPos );
            vp[2] = height;
            ccVu0ClearVector( d );
            d[2] = targetDirc;
            ccVu0ClearVector( offset );
            offset[0] = 1000.0f;
            ccBoss03MagicCamera( vp, d, offset );
            actProccess++;
        }
        break;
    case 1:
        if ( cnt == 15 )
        {
            ccItemSkillRequest( this, targetChar, 250, 1 );
            actCount = 0;
            actProccess++;
        }
        break;
    case 2:
        if ( cnt == 90 )
        {
            EndStageEffect( unk_52728, 0x64000000, 15 );
            actCount = 0;
            actProccess++;
        }
        break;
    case 3:
        if ( cnt == 15 )
        {
            _EntryCmndTarget();
            UnlockPlayer();
            changeCamera( 1 );
            ChangeNextPattern();
        }
        break;
    }
}
#endif

/*
================
ccBoss03::OnThinkNeedle
================
*/
void ccBoss03::OnThinkNeedle()
{
    float npos[4];
    float nposP[4];
    float mr[4][4];
    float ep[4];
    float epr[4];
    float pr[4];
    float tpos[4];
    float v = 0.0f; // the debug info records v and vr; nothing reads them
    float vr = 0.0f;

    sceVu0UnitMatrix( mr );
    npos[0] = 0;
    npos[1] = -465.0f;
    npos[2] = 200.0f;
    npos[3] = 1.0f;
    sceVu0TransMatrix( mr, mr, npos );
    sceVu0RotMatrixZ( mr, mr, dirc[2] );
    sceVu0TransMatrix( mr, mr, posP );
    ccVu0ClearVector( nposP );
    sceVu0ApplyMatrix( nposP, mr, nposP );
    ccTransPosP2W( npos, nposP );
    switch ( actProccess )
    {
    case 0:
        if ( ccCheckTarget( targetChar ) == 0 )
        {
            targetChar = SelectTarget( 0, 999999.0f );
            if ( !targetChar )
            {
                ChangeAction( 0, 3, 0 );
                return;
            }
        }
        actProccess++;
        break;
    case 1:
        if ( actCount++ > 20 )
        {
            sceVu0CopyVector( tpos, targetPos );
            sceVu0CopyVector( ep, tpos );
            ccVu0ClearVector( pr );
            ccVu0ClearVector( epr );
            epr[0] = 500.0f;
            ccBossEffNeedleCreate( npos, 0, 50.0f, 0.3f, 128, 3, 15, 15 );
            actProccess++;
            actCount = 0;
        }
        break;
    case 2:
        if ( actCount++ == 2 )
        {
            ccBossSkillDamage( this, npos, 11 );
        }
        if ( actCount >= 35 )
        {
            ChangeAction( 0, 3, 4 );
        }
        break;
    }
}

/*
================
ccBoss03::OnThinkDie
================
*/
void ccBoss03::OnThinkDie()
{
#if GAME < 2
    int fadeEnd;

#endif
    switch ( actProccess )
    {
    case 0:
        ccDeleteCmnd( this );
        moveSpd = 0;
        ccVu0ClearVector( moveVector );
        m_effDead = BeginDeadEffect( 2500.0f, 2500.0f );
#if GAME < 2
        m_animateDead.SetFade( 1.0f, 0, 30.0f );
#endif
        actProccess++;
        break;
    case 1:
        if ( m_effDead )
        {
            if ( !m_effDead->m_bEnabled )
            {
                m_effDead = 0;
                actProccess++;
#if GAME >= 2
                OnExit();
#endif
            }
        }
        break;
    case 2:
#if GAME < 2
        setTransparency = transparency = m_animateDead.m_transparency;
        fadeEnd = m_animateDead.AnimateFade();
        if ( fadeEnd )
        {
            OnExit();
        }
#endif
        break;
    }
}

/*
================
ccBoss03::OnThinkReturn
================
*/
void ccBoss03::OnThinkReturn()
{
    SpdUp( 10.0f, 10.0f );
    if ( stop || condition.hold )
    {
        moveSpd = 0;
    }
    else
    {
        if ( !IsValidArea( posP ) )
        {
            moveDirc = centerDirc;
        }
        else if ( centerDist <= 100.0f )
        {
            SetStopTime( 0 );
            ChangeAction( 22, 3, 4 );
        }
        ccSetDirc( &dirc[2], moveDirc, 256 );
    }
}

/*
================
ccBoss03::OnThinkStop
================
*/
// invented name: whether a countdown is still running (retail's two tests of the stop time load the halfword of
// the int member, as for a short parameter; the countdown itself loads the word)
static inline bool ccIsTimeLeft( short time )
{
    return time != 0;
}

// invented name: one step of a countdown (retail has its test and its step on one line, right after the test above)
static inline void ccCountDown( int &time )
{
    if ( time )
    {
        time--;
    }
}

void ccBoss03::OnThinkStop()
{
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    if ( ccIsTimeLeft( m_stopTime ) )
    {
        ccCountDown( m_stopTime );
    }
    if ( !ccIsTimeLeft( m_stopTime ) && anm->frameNow == 0 )
    {
        if ( CheckEpitaph() )
        {
            ChangeAction( 12, 3, 4 );
        }
        else
        {
            ChangeAction( 0, 3, 4 );
        }
        SetStopTime( 0 );
    }
}

/*
================
ccBoss03::OnThinkWander
================
*/
void ccBoss03::OnThinkWander()
{
    SpdUp( 10.0f, 10.0f );
    if ( stop || condition.hold )
    {
        moveSpd = 0;
        return;
    }
    if ( !IsValidArea( posP ) )
    {
        if ( !CheckEpitaph() )
        {
            ChangeAction( 29, 3, 4 );
            return;
        }
    }
    else
    {
        if ( actCount++ == 0 )
        {
            moveDirc = centerDirc + ccRandF();
            if ( moveDirc < -PI )
            {
                moveDirc += PI * 2;
            }
            if ( moveDirc > PI )
            {
                moveDirc -= PI * 2;
            }
            actProccess = ( ccRand() & 31 ) + 90;
        }
        if ( actCount >= actProccess )
        {
            moveSpd = 0;
            if ( !CheckEpitaph() )
            {
                SetStopTime( 0 );
                ChangeAction( 22, 3, 4 );
                return;
            }
        }
        else
        {
            ccSetDirc( &dirc[2], moveDirc, 256 );
            return;
        }
    }
    ChangeNextPattern();
}

/*
================
ccBoss03::OnThinkDash
================
*/
void ccBoss03::OnThinkDash()
{
    float tpP[4];

    SpdUp( 50.0f, 50.0f );
    switch ( actProccess )
    {
    case 0:
        _EraseCmndTarget();
        actProccess++;
        ccSeOn3D( 229, pos );
    case 1:
        if ( ( actCount & 3 ) == 3 )
        {
            EntryAfterImage( &m_eai );
            if ( actCount == 6 )
            {
                ccSeOn3D( 57, pos );
            }
        }
        if ( actCount > 120 )
        {
            actProccess++;
        }
        else
        {
            sceVu0CopyVector( tpP, dashPos );
            ccTransPosW2P( tpP, tpP );
            moveDirc = ccGetDirc( posP, tpP );
            if ( ccGetDist( posP, tpP ) < 100.0f )
            {
                actProccess++;
            }
            dirc[2] = moveDirc;
            actCount++;
        }
        break;
    case 2:
        _EntryCmndTarget();
        ChangeNextPattern();
        setTransparency = 1.0f;
        break;
    }
}

/*
================
ccBoss03::OnThinkEscape
================
*/
void ccBoss03::OnThinkEscape()
{
    int cnt;
    float d;

    cnt = actCount++;
    if ( cnt > 120 )
    {
        _EntryCmndTarget();
        ChangeNextPattern();
        return;
    }
    moveSpd = 30.0f;
    if ( stop || condition.hold )
    {
        moveSpd = 0;
        return;
    }
    if ( cnt == 0 )
    {
        moveDirc = centerDirc + ccRandF( PI );
        actDirc[0] = moveDirc;
        actDirc[2] = moveDirc;
        if ( moveDirc > PI )
        {
            moveDirc -= PI * 2;
        }
        else if ( moveDirc < -PI )
        {
            moveDirc += PI * 2;
        }
        sceVu0CopyVector( actPos, pos );
    }
    if ( ( cnt & 31 ) == 31 )
    {
        actProccess ^= 1;
        if ( actProccess )
        {
            d = PI / 6 + actDirc[2];
        }
        else
        {
            d = actDirc[2] - PI / 6;
        }
        if ( d > PI )
        {
            d -= PI * 2;
        }
        else if ( d < -PI )
        {
            d += PI * 2;
        }
        actDirc[0] = d;
    }
    ccSetDirc( &moveDirc, dirc[0], 512 );
    if ( !IsValidArea( posP ) )
    {
        ChangeNextPattern();
    }
    else
    {
        dirc[2] = moveDirc;
    }
}

/*
================
ccBoss03::OnThinkWave
================
*/
void ccBoss03::OnThinkWave()
{
    int aws;

    switch ( actProccess )
    {
    case 0:
        if ( actCount++ == 0 )
        {
            ccSeOn3D( 223, pos );
        }
        else if ( actCount == 30 )
        {
            ccSeOn3D( 224, pos );
        }
        if ( actCount == 35 )
        {
            m_anmw->SetAnm( ccscEff, "ANM_xx11wave", 0 );
            actCount = 0;
            actProccess++;
            scFadeDef->EntryFlash( 15, 0x80e0ffff );
            ccBossEffWaveShockCreate( pos, dirc, 1.0f );
        }
        break;
    case 1:
        if ( actCount++ == 25 )
        {
            ccBossSkillDamage( this, pos, 12 );
        }
#if GAME >= 2
        if ( checkCameraShakeRange( pos ) )
        {
            cameraShake( 2, 2, 3, 2 );
        }
#endif
        m_anmw->frameSpd = 512;
        aws = m_anmw->AnimateForward();
        m_anmw->SetMatrix_PosRotZYX( pos, dirc );
        worldman->SetActiveLayer( 3 );
        m_anmw->Draw();
        worldman->SetActiveLayer( 5 );
        if ( anmStatus && aws )
        {
            ChangeAction( 0, 3, 4 );
        }
        break;
    }
    SpdDown( 0, 5.0f );
}

#if GAME >= 2
/*
================
ccBoss03::OnThinkTransfer

Runs across the field to the far side, leaving after-images without the
dropped leaves.
================
*/
void ccBoss03::OnThinkTransfer()
{
    float p[4];

    dirc[2] = moveDirc;
    switch ( actProccess )
    {
    case 0:
        _EraseCmndTarget();
        OffBodyHit();
        moveDirc = centerDirc;
        moveSpd = 100.0f;
        sceVu0CopyVector( actPos, pos );
        SetPreDrawAfterImageCB( PreDrawAfterImageCB );
        actProccess++;
        break;
    case 1:
        if ( !( actCount++ & 3 ) )
        {
            EntryAfterImage( 0 );
        }
        ccTransPosW2P( p, actPos );
        if ( ccGetDist( p, posP ) > 1500.0f )
        {
            actProccess++;
        }
        break;
    case 2:
        _EntryCmndTarget();
        OnBodyHit();
        if ( unk_52720 )
        {
            unk_52720 = 0;
        }
        SetPreDrawAfterImageCB( 0 );
        if ( CheckEpitaph() )
        {
            ChangeAction( 12, 3, 4 );
        }
        else
        {
            ChangeAction( 0, 3, 4 );
        }
        break;
    }
}
#endif

/*
================
ccBoss03::OnThinkLeafDrop
================
*/
void ccBoss03::OnThinkLeafDrop()
{
    int proccess;
    int num;
    int ln;

    SpdUp( 10.0f, 10.0f );
    m_bDropping = 1;
    ccSetDirc( &dirc[2], moveDirc, 256 );
#if GAME >= 2
    if ( unk_52724 >= 90 )
    {
        unk_52720 = 1;
        moveSpd = 0;
        ccVu0ClearVector( moveVector );
        ChangeAction( 8, 3, 4 );
        return;
    }
#endif
    if ( stop || condition.hold )
    {
        moveSpd = 0;
        ccVu0ClearVector( moveVector );
        proccess = actProccess++;
        if ( proccess > 60 )
        {
            ChangeAction( 4, 3, 4 );
            return;
        }
    }
#if GAME >= 2
    if ( centerDist > 1500.0f )
#else
    if ( centerDist > 1490.0f )
#endif
    {
        moveDirc = PI / 2 + centerDirc - PI / 18;
        ccSetDirc( &dirc[2], moveDirc, 256 );
#if GAME >= 2
        if ( !IsValidArea( posP ) )
        {
            unk_52720 = 1;
            moveSpd = 0;
            ccVu0ClearVector( moveVector );
            ChangeAction( 8, 3, 4 );
        }
#endif
        return;
    }
#if GAME >= 2
    if ( centerDist < 1000.0f )
#else
    if ( centerDist < 1480.0f )
#endif
    {
        moveDirc = PI / 2 + centerDirc + PI / 2 * ( 1.0f - centerDist / 1500.0f );
    }
    else
    {
        moveDirc = PI / 2 + centerDirc;
    }
    if ( m_actCnt++ >= 60 )
    {
        m_actCnt = 0;
        ln = _EntryLeaf( 24 );
        num = ln;
        if ( ln == -1 )
        {
            m_actCnt = 0;
            m_bNoLeaf = 1;
            if ( GetPP() > GetMaxPP() >> 2 )
            {
                m_breserveLaser = 1;
            }
            else
            {
                m_bReserveLeafDrop = 1;
            }
            ChangeAction( 0, 3, 4 );
        }
        else if ( abs( num % 6 ) == 0 )
        {
            ChangeAction( 4, 3, 4 );
        }
        else if ( num == 5 )
        {
            int skillID[3] = { 157, 158, 160 };

            targetChar = SelectTarget( 3, 999999.0f );
            if ( ccCheckTarget( targetChar ) && targetChar->condition.dead == 0 )
            {
                ccItemSkillCompel( this, targetChar, skillID[abs( ccRand() % 3 )], 0 );
            }
            ChangeAction( 22, 3, 4 );
        }
    }
}


/*
================
ccBoss03::OnThinkLeafCountDown
================
*/
void ccBoss03::OnThinkLeafCountDown()
{
    if ( m_actCnt++ >= 0 )
    {
        _OrderDroppedLeaves( 25 );
        ChangeAction( 0, 3, 4 );
        m_actCnt = 0;
    }
}

/*
================
ccBoss03::OnThinkLeafGrow
================
*/
void ccBoss03::OnThinkLeafGrow()
{
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    if ( actCount == 1 )
    {
        ccBoss03Leaf *leaf;
        int i;

        SetupLeafObjPtr();
        leaf = (ccBoss03Leaf *)slaveCtrl[0];
        for ( i = 0; i < 12; i++ )
        {
            leaf->Order( 29 );
            leaf++;
        }
        m_leafGrowSE = ccSeOn3DLoop( 230, pos );
    }
    if ( actCount++ == 0 )
    {
#if GAME >= 2
        anm->frameSpd = 51;
#endif
        m_growInterval = 0;
    }
    if ( anmStatus )
    {
        ccBoss03Leaf *leaf;
        int i;

        leaf = (ccBoss03Leaf *)slaveCtrl[0];
        for ( i = 0; i < 12; i++ )
        {
            leaf->Order( 30 );
#if GAME >= 2
            leaf->m_bDrop = 0;
#endif
            leaf++;
        }
        m_bDropping = 0;
        if ( m_leafGrowSE != -1 )
        {
            ccSeOffLoop( 230, m_leafGrowSE );
        }
        m_leafGrowSE = -1;
#if GAME >= 2
        anm->frameSpd = 256;
#endif
        ChangeAction( 0, 3, 4 );
    }
}


/*
================
ccBoss03::OnThinkDmg0
================
*/
void ccBoss03::OnThinkDmg0()
{
}

/*
================
ccBoss03::OnThinkDestroyLeaf
================
*/
void ccBoss03::OnThinkDestroyLeaf()
{
    int i;

    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    if ( anm->frameNow == 0 )
    {
        if ( actCount++ == 0 )
        {
            for ( i = 0; i < 12; i++ )
            {
                _EntryLeaf( 28 );
            }
        }
    }
}

/*
================
ccBoss03::OnThinkLaser
================
*/
void ccBoss03::OnThinkLaser()
{
    ccAnmChunk *ach;
    ccBoss03LaserShock *shock;
    float laserP[4];
    int i;

    switch ( actProccess )
    {
    case 0:
        if ( actCount++ == 0 )
        {
            LockPlayer( 1 );
            _EraseCmndTarget();
#if GAME >= 2
            if ( _g_bossEffManager )
            {
                _g_bossEffManager->OnCinemaMode( 9 );
            }
#endif
            changeCamera( 3 );
            m_camID = 3;
            ccVu0ClearVector( moveVector );
            moveSpd = 0;
            sceVu0CopyVector( m_vecPrevLaser, pos );
            sceVu0CopyVector( m_vecPrevDirc, dirc );
        }
        if ( actCount == 5 )
        {
            ccSeOn( 223 );
        }
        if ( pos[2] >= 1500.0f )
        {
            if ( anm->frameNow == 0 )
            {
                actProccess++;
                actCount = 0;
            }
            moveVector[2] = 0;
        }
        else
        {
            moveVector[2] = 50.0f;
        }
        break;
    case 1:
        if ( actCount++ == 0 )
        {
            ach = (ccAnmChunk *)ccsc->GetChunk( actAnmTbl[actNum] );
            anm->SetAnm( ach, 0 );
            anm->Animate();
            SetupLeafObjPtr();
            SetupLaserShock();
            shock = m_laserShock;
            for ( i = 0; i < 12; i++ )
            {
                _GetObjPos( shock->obj, laserP );
                shock++;
                ccBossEffThunderCreate( laserP );
            }
            ccSeOn( 68 );
        }
        else if ( actCount == 40 )
        {
            actProccess++;
            actCount = 0;
        }
        break;
    case 2:
        if ( anmStatus )
        {
            pos[2] = 0;
            actProccess++;
            actCount = 0;
            sceVu0CopyVector( pos, m_vecPrevLaser );
            sceVu0CopyVector( dirc, m_vecPrevDirc );
            pos[2] = 0;
            moveVector[2] = 0;
        }
        break;
    case 3:
        if ( pos[2] <= 0.0f )
        {
            ccBossSkillDamage( this, targetPos, 9 );
            moveVector[2] = 0;
            pos[2] = 0;
            m_camID = 1;
            changeCamera( 1 );
            UnlockPlayer();
            _EntryCmndTarget();
            ChangeAction( 0, 3, 4 );
#if GAME >= 2
            if ( _g_bossEffManager )
            {
                _g_bossEffManager->OffCinemaMode();
            }
#endif
            actProccess++;
        }
        break;
    }
    if ( actProccess )
    {
        switch ( anm->frameNow )
        {
        case 120:
        case 135:
        case 150:
        case 165:
        case 175:
        case 190:
            ccSeOnNote( 61, 72 );
            break;
        case 127:
        case 142:
        case 157:
        case 172:
        case 187:
        case 202:
            ccSeOnNote( 56, 70 );
            break;
        case 222:
            ccSeOn( 40 );
            break;
        }
    }
}

/*
================
ccBoss03::OnThinkRise
================
*/
void ccBoss03::OnThinkRise()
{
    ccBoss03Leaf *leaf;
    int i;
#if GAME >= 2
    ccSkillParam *srcParam;
    ccSkillParam newParam;
#endif

    switch ( actProccess )
    {
    case 0:
        if ( actCount++ == 0 )
        {
            m_explodeLeafNum = 0;
            ccSetBossBlurColor( bossBlur, 0x60808080 );
            changeCamera( 3 );
            m_camID = 3;
            ccVu0ClearVector( moveVector );
            moveSpd = 0;
            LockPlayer( 1 );
            _EraseCmndTarget();
#if GAME >= 2
            if ( _g_bossEffManager )
            {
                _g_bossEffManager->OnCinemaMode( 10 );
            }
#endif
            ccSeOnNote( 61, 36 );
        }
        moveVector[2] = 250.0f;
        if ( pos[2] >= 5000.0f )
        {
            moveVector[2] = 0;
            actProccess++;
            actCount = 0;
        }
        else if ( pos[2] >= 2000.0f )
        {
            moveVector[2] = 10.0f + ( 5000.0f - pos[2] ) / 6.0f;
        }
        break;
    case 1:
        moveVector[2] = 0;
        if ( actCount++ >= 15 )
        {
            actCount = 0;
            actProccess++;
        }
        break;
    default:
        actCount++;
        if ( actProccess == 2 && actCount >= 5 )
        {
            scFadeDef->EntryFlash2( 60, 60, 0x80e0ffff );
#if GAME >= 2
            leaf = (ccBoss03Leaf *)slaveCtrl[0];
            for ( i = 0; i < 12; i++ )
            {
                if ( leaf->CheckExit() == 0 && leaf->m_bDrop && leaf->m_bExplode == 0 )
                {
                    m_explodeLeafNum++;
                }
                // retail never steps the pointer: the first leaf is counted twelve times
            }
            srcParam = ccGetBossSkillParam( 10 );
            newParam = *srcParam;
            newParam.atk = m_explodeLeafNum * 300 / 7;
            ccBossSkillDamage( this, targetPos, &newParam );
#endif
            actProccess++;
        }
        if ( actCount == 5 )
        {
            actCount = 0;
            leaf = (ccBoss03Leaf *)slaveCtrl[0];
            for ( i = 0; i < 12; i++ )
            {
                if ( leaf->CheckExit() == 0 && leaf->m_bDrop && leaf->m_bExplode == 0 )
                {
                    leaf->Order( 26 );
#if GAME < 2
                    m_explodeLeafNum++;
#endif
                    return;
                }
                leaf++;
            }
        }
        break;
    }
}

/*
================
ccBoss03::OnThinkFall
================
*/
void ccBoss03::OnThinkFall()
{
    ccBoss03Leaf *leaf;
    int i;

    switch ( actProccess )
    {
    case 0:
        moveVector[2] = -50.0f;
        if ( pos[2] <= 0.0f )
        {
            moveVector[2] = 0;
            actProccess++;
            pos[2] = m_fPrevRise;
        }
        break;
    case 1:
        moveVector[2] = 0;
        if ( actCount++ >= 30 )
        {
            actProccess++;
            actCount = 0;
        }
        break;
    case 2:
        changeCamera( 1 );
        m_camID = 1;
        UnlockPlayer();
        _EntryCmndTarget();
        pos[2] = 0;
#if GAME >= 2
        if ( _g_bossEffManager )
        {
            _g_bossEffManager->OffCinemaMode();
        }
#endif
        leaf = GetLeaves();
        if ( _CountDroppedLeaves( leaf ) == 12 )
        {
            for ( i = 0; i < 12; i++ )
            {
                leaf[i].m_bDrop = 0;
            }
#if GAME >= 2
            unk_5272c = 1;
            ChangeAction( 0, 3, 4 );
#else
            ChangeAction( 26, 3, 4 );
#endif
        }
        else
        {
            ChangeAction( 0, 3, 4 );
        }
#if GAME < 2
        actProccess++;
#endif
        break;
    }
}

/*
================
ccBoss03Leaf::ccBoss03Leaf
================
*/
ccBoss03Leaf::ccBoss03Leaf()
{
    ENTRYAFTERIMAGE_T *eai;

    SetBaseParam( ccGetBossParam( 11 ), &param );
    cheatHP = 0;
    actAnmTbl = Boss03SlaveAnmTbl;
    sceVu0CopyVector( bodyHit.pos, pos );
    bodyHit.radius = 300.0f;
    bodyHit.height = 300.0f;
    bodyHit.type = base->type;
    bodyHit.SetHitSW( bodyHitSW );
    ccsc = ccStream::GetCCSAdrs( "x31" );
    clump = new ccClump( (ccClumpChunk *)ccsc->GetChunk( "CMP_ex31leaf" ) );
    anm = new ccAnm;
    anm->ApplyClump( clump, ccsc );
    ChangeAction( 0, 3, 4 );
    m_effExp = 0;
    m_cmpShock = 0;
    m_effExp = new ccEffObj( (ccEffChunk *)ccscEff->GetChunk( "EFF_ex31exp2" ) );
    m_cmpShock = new ccClump( (ccClumpChunk *)ccscEff->GetChunk( "CMP_ex31les2" ) );
    m_bAnmEnd = 0;
    m_actCnt = 0;
    m_bPrepareExplode = 0;
    m_bBlink = 0;
    m_blinkInterval = 0;
    m_bExplode = 0;
    m_charge = 0;
    m_animateBlink.m_scale[2] = 0;
    m_animateBlink.m_scale[1] = 0;
    m_animateBlink.m_scale[0] = 0;
    m_animateBlink.m_transparency = 0;
    m_bDrop = 0;
    eai = &m_eai;
    eai->color = 0x5050ff;
    eai->transparency = 0.5f;
    eai->transSpd = -0.016666668f;
    eai->colorAlpha = 100.0f;
    eai->ss[0] = eai->ss[1] = eai->ss[2] = eai->ss[3] = 1.0f;
    eai->es[0] = 1.0f;
    eai->es[1] = 4.0f;
    eai->es[2] = 2.0f;
    eai->es[3] = 1.0f;
    eai->scaleTime = 30.0f;
    InitAfterImage( anm, 256 );
}

/*
================
ccBoss03Leaf::~ccBoss03Leaf
================
*/
ccBoss03Leaf::~ccBoss03Leaf()
{
    delete anm;
    delete m_effExp;
    delete m_cmpShock;
    delete clump;
}

/*
================
ccBoss03Leaf::Move
================
*/
void ccBoss03Leaf::Move()
{
    float spd;

    ccTransPosW2P( posP, pos );
    spd = GetMoveSpd();
    if ( spd != 0.0f )
    {
        posP[0] += spd * sinf( moveDirc );
        posP[1] -= spd * cosf( moveDirc );
    }
    sceVu0AddVector( posP, posP, moveVector );
    ccTransPosP2W( pos, posP );
    bodyHit.SetHitSW( bodyHitSW );
    if ( bodyHitSW )
    {
        sceVu0CopyVector( bodyHit.pos, pos );
        if ( bodyHit.CollisionDetection() )
        {
            bodyHit.offset[2] = 0;
            sceVu0AddVector( pos, pos, bodyHit.offset );
            sceVu0AddVector( posP, posP, bodyHit.offset );
            sceVu0CopyVector( bodyHit.pos, pos );
        }
    }
}

/*
================
ccBoss03Leaf::Main
================
*/
void ccBoss03Leaf::Main()
{
    if ( !exit )
    {
        CalcReal( 0 );
        CalcTargetInfo();
        if ( stop )
        {
            stopCount++;
            if ( stopCount > 60 )
            {
                stopCount = 0;
                stop = 0;
            }
            moveSpd = 0;
        }
        else
        {
            stopCount = 0;
        }
        Think();
        Action();
        Move();
        if ( drawSW )
        {
            PreDrawAnm();
            Draw();
            DrawAfterImages();
        }
        Slave();
    }
}

/*
================
ccBoss03Leaf::PreDrawAnm
================
*/
void ccBoss03Leaf::PreDrawAnm()
{
    // the debug info records it; nothing reads it
    ccBoss03 *parent = 0;

    switch ( actNum )
    {
    case 19:
        anm->SetLocalTp( 1.0f );
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotZYX( pos, m_vecRot );
        break;
    case 21:
        m_exp.SetMatrix_PosRotZYX( pos, dirc );
        anmStatus = m_exp.Draw();
        break;
    case 14:
        anmStatus = anm->AnimateForward();
        anm->SetLocalTp( 0 );
        break;
    case 23:
        m_transparency -= m_transSpd;
        if ( m_transparency < 0.0f )
        {
            m_transparency = 0.0f;
        }
        setTransparency = transparency = m_transparency;
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotZYX( pos, m_vecRot );
        break;
    default:
        anmStatus = anm->AnimateForward();
        anm->SetMatrix_PosRotZYX( pos, dirc );
        break;
    }
}

/*
================
ccBoss03Leaf::Affect
================
*/
void ccBoss03Leaf::Affect()
{
    short mhp;
    short hp;
    short p0;

#if GAME >= 2
    if ( !lockPlayer && actForbid != 2 )
#else
    if ( !lockPlayer )
#endif
    {
        mhp = GetMaxHP();
        hp = HP;
        p0 = GetAffectParam( 0 );
        switch ( affectType )
        {
        case 1:
        case 3:
#if GAME >= 2
            _DispDamage( p0 );
#else
            ccEntryFlyFontNum( 2, p0, pos, 1.4f, 1.5f, -20 );
#endif
            if ( p0 >= 0 )
            {
                if ( cheatHP )
                {
                    hp -= p0 / 10;
                    if ( hp < mhp / 2 )
                    {
                        hp = mhp / 2;
                    }
                }
                else
                {
                    hp -= p0;
                }
                if ( hp < 1 )
                {
                    hp = 0;
                    ClearCondition();
                    ChangeAction( 14, 2, 4 );
                }
                else if ( affectType == 1 )
                {
                    ChangeAction( ccGetDmgActNum(), 0, 4 );
                }
                HP = hp;
            }
            break;
        default:
            ccBoss::Affect();
            break;
        }
    }
}

/*
================
ccBoss03Leaf::Think
================
*/
void ccBoss03Leaf::Think()
{
    switch ( actNum )
    {
    case 0:
        if ( orderNum )
        {
            sceVu0CopyVector( pos, master->pos );
            sceVu0CopyVector( dirc, master->dirc );
            OnDraw();
            m_actCnt = 0;
            ChangeAction( 19, 3, 4 );
        }
        break;
    case 7:
        if ( actCount++ > 120 )
        {
            OnExit();
            OffDraw();
            ChangeAction( 0, 3, 4 );
        }
        break;
    case 14:
        OnThinkDie();
        break;
    case 19:
        OnThinkDrop();
        break;
    case 21:
        OnThinkFire();
        break;
    case 22:
        OnThinkCountDown();
        break;
    case 23:
        OnThinkDestroy();
        break;
    }
}

/*
================
ccBoss03Leaf::DeadEffect
================
*/
void ccBoss03Leaf::DeadEffect()
{
    ccParticleGenerator *gp;
    ccParticleGeneratorParam *gen;
    ccParticleForceFieldParam *ff;
    float param[4];
    float p[4];

    ccSeOn3DNote( 104, pos, 36 );
    gen = g_leafDeadGen;
    ff = g_leafDeadFF;
    gp = new ccParticleGenerator( gen, ff, 0, 0, 0 );
    sceVu0CopyVector( gp->pos, pos );
    gp->pTexMod = 108;
    startParticleGenerator( gp );
    ccVu0ClearVector( param );
    param[0] = 0.5f;
    param[1] = 1.0f;
    param[3] = 40.0f;
    sceVu0CopyVector( p, pos );
    p[2] += 50.0f;
    ccBossEffAutoSamonRingCreate( p, dirc, param, 195 );
}

/*
================
ccBoss03Leaf::OnThinkDie
================
*/
void ccBoss03Leaf::OnThinkDie()
{
    switch ( actProccess )
    {
    case 0:
        m_exitAlpha = 1.0f;
        actProccess++;
        ccDeleteCmnd( this );
        m_leafMarker.Pause();
        ClearCondition();
        DeadEffect();
        break;
    case 1:
        m_exitAlpha -= 0.033333335f;
        if ( m_exitAlpha < 0.0f )
        {
            m_exitAlpha = 0.0f;
            OnExit();
        }
        setTransparency = transparency = m_exitAlpha;
        break;
    default:
        actProccess = 1;
        break;
    }
}

/*
================
ccBoss03Leaf::Init
================
*/
void ccBoss03Leaf::Init()
{
    float vec[4];

    ccVu0ClearVector( vec );
    _GetObjPos( m_objLeaf, pos );
    pos[2] = 0;
    sceVu0CopyVector( dirc, master->dirc );
    sceVu0CopyVector( m_vecRot, dirc );
    sceVu0UnitMatrix( m_matDrop );
    vec[2] = dirc[2];
    sceVu0RotMatrix( m_matDrop, m_matDrop, vec );
    if ( slaveID & 1 )
    {
        anm->SetAnm( ccsc, "ANM_ex31atc1", 0 );
    }
    else
    {
        anm->SetAnm( ccsc, "ANM_ex31atc0", 0 );
    }
    sceVu0CopyMatrix( m_matLeaf, m_objLeaf->lwMatrix );
    m_bAnmEnd = 0;
    HP = maxHP;
    m_bDrop = 1;
    m_bExplode = 0;
}

/*
================
ccBoss03Leaf::OnThinkDrop
================
*/
void ccBoss03Leaf::OnThinkDrop()
{
    float p[4];

    if ( anmStatus )
    {
        StartCountDown();
        _ShiftLeafPos( this );
        sceVu0CopyVector( bodyHit.pos, pos );
        sceVu0CopyVector( p, pos );
        if ( CheckSlaveID() & 1 )
        {
            anm->SetAnm( ccsc, "ANM_ex31lea1", 0 );
        }
        else
        {
            anm->SetAnm( ccsc, "ANM_ex31lea0", 0 );
        }
        ccEnemyEffDust( p, 30, 4.0f );
        ccSeOn3DNote( 56, pos, 72 );
        m_leafMarker.Resume();
        ccEntryCmnd( this );
    }
}

/*
================
ccBoss03Leaf::OnThinkFire
================
*/
void ccBoss03Leaf::OnThinkFire()
{
#if GAME >= 2
    ccBoss03 *parent;
    int i;
    ccBoss03Leaf *leaf;
#endif

    if ( anmStatus )
    {
        OnExit();
#if GAME >= 2
        // the damage is dealt by ccBoss03::OnThinkRise in this game
        parent = (ccBoss03 *)master;
        leaf = (ccBoss03Leaf *)parent->slaveCtrl[0];
        for ( i = 0; i < 12; i++ )
        {
            if ( leaf->m_bDrop && leaf->CheckExit() == 0 )
            {
                return;
            }
            leaf++;
        }
        parent->m_bExplosion = 0;
        parent->ChangeAction( 28, 3, 4 );
        ccSetBossBlurColor( parent->bossBlur, 0x48808080 );
#else
        ( (ccBoss03 *)master )->OnFireEnd();
#endif
    }
}

/*
================
ccBoss03Leaf::OnThinkCountDown
================
*/
void ccBoss03Leaf::OnThinkCountDown()
{
    ccBoss03 *parent;
    char n;
    float p[4];
    float offset[4];
    int fp[4];
    float mp[4];
    float s[4];

    parent = (ccBoss03 *)master;
#if GAME >= 2
    if ( parent->unk_52720 || checkPartyAnnihilation() || compulsionGameOver )
    {
        return;
    }
#endif
    if ( !m_bPrepareExplode && actCount++ >= 0 )
    {
        if ( CheckBlink() )
        {
            SetBlinkTime( m_expCntr * 30 / 450u );
            if ( m_bBlink )
            {
                n = m_expCntr * 10 / 450 / 2;
                n = 10 - n;
                // nothing reads n: only the test is left in retail, and n is the one
                // local it can have set
                if ( n > 10 )
                {
                    n = 10;
                }
            }
            EntryAfterImageAnm( anm, pos, dirc, &m_eai );
        }
        if ( m_blinkBaseTime )
        {
            m_expAlphaSpd = ( 100.0f - m_expBaseAlpha ) / m_blinkBaseTime;
            m_expScaleSpd = 0.5f / m_blinkBaseTime;
        }
        if ( m_bBlink )
        {
            m_expAlpha -= m_expAlphaSpd;
            m_expScale -= m_expScaleSpd;
        }
        else
        {
            m_expAlpha += m_expAlphaSpd;
            m_expScale += m_expScaleSpd;
        }
        if ( m_expScale < 1.0f )
        {
            m_expScale = 1.0f;
        }
        m_expBaseAlpha += 0.11111111f;
        if ( m_expBaseAlpha > 50.0f )
        {
            m_expBaseAlpha = 50.0f;
        }
        if ( m_expAlpha > 100.0f )
        {
            m_expAlpha = 100.0f;
        }
        else if ( m_expAlpha < m_expBaseAlpha )
        {
            m_expAlpha = m_expBaseAlpha;
        }
        if ( m_expCntr-- == 0 )
        {
            m_expCntr = 0;
            PrepareExplode();
            parent->OnLeafExplode();
            ccDeleteCmnd( this );
        }
    }
    ccVu0ClearVector( offset );
    sceVu0CopyVector( p, pos );
    offset[2] += 100.0f;
    if ( ccCalcTagPos( p, fp, offset ) )
    {
        font->SetType( 1 );
        SetFontColor( font, 7 );
        SetFontPos( font, fp[0], fp[1] );
        font->ctrl |= 0x10;
        font->MakeSignedNum( 2, ( m_expCntr + 29 ) / 30.0f );
    }
    ccVu0ClearVector( offset );
    ccVu0ClearVector( s );
    ccVu0ClearVector( mp );
    sceVu0CopyVector( mp, pos );
    s[2] = 3.0f;
    s[1] = 3.0f;
    s[0] = 3.0f;
    m_leafMarker.m_transparency = m_expAlpha / 100.0f;
    sceVu0CopyVector( m_leafMarker.m_pos, mp );
    sceVu0CopyVector( m_leafMarker.m_scale, s );
    m_leafMarker.Draw();
}

/*
================
ccBoss03Leaf::OnThinkDestroy
================
*/
void ccBoss03Leaf::OnThinkDestroy()
{
    if ( anmStatus )
    {
        OnExit();
    }
}

/*
================
ccBoss03Leaf::OnExit
================
*/
void ccBoss03Leaf::OnExit()
{
    exit = 1;
    ( (ccBoss03 *)master )->_NotifyLeafExit();
    ccDeleteCmnd( this );
    m_bPrepareExplode = 0;
}

/*
================
ccBoss03Leaf::PrepareExplode
================
*/
void ccBoss03Leaf::PrepareExplode()
{
    sceVu0UnitMatrix( m_matScale );
    sceVu0CopyMatrix( m_matExp, m_matScale );
    m_matScale[0][0] = m_matScale[1][1] = m_matScale[2][2] = 1.5f;
    m_bPrepareExplode = 1;
    ccDeleteCmnd( this );
    m_fShockScale = 1.0f;
    m_effExp->Init( (ccEffChunk *)ccscEff->GetChunk( "EFF_ex31exp2" ) );
    m_exp.Init();
    m_leafMarker.Pause();
    ClearCondition();
}

/*
================
ccBoss03Leaf::Order
================
*/
void ccBoss03Leaf::Order( int n )
{
    ccParticleForceFieldParam *ff;
    float lpos[4];

    orderNum = n;
    switch ( n )
    {
    case 24:
        m_actCnt = 0;
        ChangeAction( 19, 3, 4 );
        Init();
        ccSeOn3DNote( 169, pos, 50 );
        m_leafMarker.InitAtOnce();
        sceVu0CopyVector( m_leafMarker.m_pos, pos );
        setTransparency = transparency = 1.0f;
        break;
    case 25:
        StartCountDown();
        break;
    case 26:
        m_actCnt = 0;
        m_bExplode = 1;
        PrepareExplode();
        ChangeAction( 21, 3, 4 );
        ccSeOnNote( 35, 53 );
        ccSeOn( 56 );
        break;
    case 27:
        if ( m_charge && ccCheckParticleGenerator( m_charge ) )
        {
            m_charge->ParticleKill();
            m_charge = 0;
        }
        m_leafMarker.Pause();
        OnExit();
        break;
    case 28:
        Init();
        m_transparency = 1.0f;
        m_transSpd = 1.0f / GetFrameMax( anm );
        ChangeAction( 23, 3, 4 );
        break;
    case 29:
        ff = g_energyChargeForceField;
        if ( m_charge && ccCheckParticleGenerator( m_charge ) )
        {
            m_charge->ParticleKill();
        }
        _GetObjPos( m_objLeaf, lpos );
        m_charge = new ccParticleGenerator( &g_energyChargeGenerator[1], &ff[0], &ff[3], 0, 0 );
#if GAME >= 2
        m_charge->SetDistSW( 0 );
#endif
        sceVu0CopyVector( m_charge->pos, lpos );
        startParticleGenerator( m_charge );
        break;
    case 30:
        if ( m_charge && ccCheckParticleGenerator( m_charge ) )
        {
            m_charge->ParticleKill();
            m_charge = 0;
        }
        break;
    }
}

/*
================
ccBoss03Leaf::ChangeAction
================
*/
void ccBoss03Leaf::ChangeAction( short act, short forbid, int af )
{
    ccBoss::ChangeAction( act, forbid, af );
    if ( af != 0 && actNum == 21 )
    {
        anm->SetAnm( (ccAnmChunk *)ccscEff->GetChunk( "ANM_ex31exp1" ), 0 );
    }
    anmStatus = 0;
}

/*
================
ccBoss03Leaf::CheckBlink
================
*/
int ccBoss03Leaf::CheckBlink()
{
    if ( m_blinkInterval-- <= 0 )
    {
        m_blinkInterval = 0;
        m_bBlink ^= 1;
        return 1;
    }
    return 0;
}

/*
================
ccBoss03Leaf::SetBlinkTime
================
*/
void ccBoss03Leaf::SetBlinkTime( unsigned int t )
{
    m_blinkInterval = t;
    m_blinkBaseTime = t;
}

/*
================
ccBoss03LeafExplode::ccBoss03LeafExplode
================
*/
ccBoss03LeafExplode::ccBoss03LeafExplode()
{
    ccStream *ccs;

    ccs = ccStream::GetCCSAdrs( "xeffect" );
    m_eff = new ccEffObj( (ccEffChunk *)ccs->GetChunk( "EFF_ex31exp2" ) );
    m_exp = new ccObj( (ccObjChunk *)ccs->GetChunk( "OBJ_ex31exp1" ) );
}

/*
================
ccBoss03LeafExplode::~ccBoss03LeafExplode
================
*/
ccBoss03LeafExplode::~ccBoss03LeafExplode()
{
    delete m_eff;
    delete m_exp;
}

/*
================
ccBoss03LeafExplode::Init
================
*/
void ccBoss03LeafExplode::Init()
{
    m_stEff.baseAlpha = 0.8f;
    m_stEff.alpha = m_stEff.baseAlpha;
    m_stEff.alphaSpd = -0.05f;
    m_stEff.scaleMax = 60.0f;
    m_stEff.scaleSpd = 5.0f;
    m_stEff.scale = 0.0f;
    m_stExp = m_stEff;
    m_stExp.alpha = 1.0f;
}

/*
================
ccBoss03LeafExplode::Draw
================
*/
int ccBoss03LeafExplode::Draw()
{
    float mat[4][4];
    float vec[4];

    m_stEff.scale += m_stEff.scaleSpd;
    if ( m_stEff.scale >= m_stEff.scaleMax )
    {
        m_stEff.alpha += m_stEff.alphaSpd;
    }
    if ( m_stEff.alpha > 1.0f )
    {
        m_stEff.alpha = 1.0f;
    }
    else if ( m_stEff.alpha < 0 )
    {
        m_stEff.alpha = 0;
    }
    sceVu0UnitMatrix( mat );
    sceVu0CopyVector( vec, pos );
    vec[2] += 100.0f;
    mat[0][0] = mat[1][1] = mat[2][2] = m_stEff.scale;
    m_eff->eff.transparency = m_stEff.alpha;
    m_eff->eff.scaleX = m_stEff.scale;
    m_eff->eff.scaleY = m_stEff.scale;
    m_eff->SetTransMatrix( vec );
    m_eff->SetLWMatrix();
    m_eff->eff.Draw( m_eff->lwMatrix[3], 0 );
    m_stExp.scale += m_stExp.scaleSpd;
    if ( m_stExp.scale >= m_stExp.scaleMax )
    {
        m_stExp.alpha += m_stExp.alphaSpd;
    }
    if ( m_stExp.alpha > 1.0f )
    {
        m_stExp.alpha = 1.0f;
    }
    else if ( m_stExp.alpha < 0 )
    {
        m_stExp.alpha = 0;
    }
    mat[0][0] = mat[1][1] = mat[2][2] = m_stExp.scale;
    m_exp->SetTransMatrix( pos );
    sceVu0MulMatrix( mat, m_exp->matrix, mat );
    ccSetCoordMatrix( m_exp, mat );
    m_exp->SetTransparency( m_stExp.alpha );
    m_exp->Draw( 1.0f );
    if ( m_stExp.alpha )
    {
        return 0;
    }
    return 1;
}

/*
================
ccBoss03LeafExplode::SetMatrix_PosRotZYX
================
*/
void ccBoss03LeafExplode::SetMatrix_PosRotZYX( float *_pos, float *_rot )
{
    sceVu0CopyVector( pos, _pos );
    sceVu0CopyVector( dirc, _rot );
}

/*
================
ccBoss03LaserShock::ccBoss03LaserShock
================
*/
ccBoss03LaserShock::ccBoss03LaserShock()
{
    m_ccs = ccStream::GetCCSAdrs( "xeffect" );
    obj = 0;
    eff = 0;
    transparency = 1.0f;
    eff = new ccEffObj( (ccEffChunk *)m_ccs->GetChunk( "EFF_ex31les2" ) );
}

/*
================
ccBoss03LaserShock::~ccBoss03LaserShock
================
*/
ccBoss03LaserShock::~ccBoss03LaserShock()
{
    delete eff;
}

/*
================
ccBoss03LaserShock::Init
================
*/
void ccBoss03LaserShock::Init( ccObj *o, ccObj *l, int idx )
{
    m_index = idx;
    obj = o;
    leaf = l;
    transparency = 1.0f;
    obj->GetWorldPos( basePos );
    m_bDraw = 0;
    m_actCount = 0;
}

/*
================
ccBoss03LaserShock::SetDirc
================
*/
void ccBoss03LaserShock::SetDirc( float *d )
{
    sceVu0CopyVector( dirc, d );
}

/*
================
ccBoss03LaserShock::Draw
================
*/
float ccBoss03LaserShock::Draw()
{
    float sp[4];
    float ep[4];
    float lp[4];
    int bdraw;
    float mat[4][4];
    float spd[4];
    float rot[4];
    float v;

    bdraw = 0;
    _GetObjPos( obj, sp );
    _GetObjPos( leaf, lp );
    sceVu0CopyVector( ep, sp );
    ep[2] -= 2000.0f;
    sceVu0SubVector( ep, ep, sp );
    sceVu0RotMatrix( mat, leaf->matrix, dirc );
    sceVu0ApplyMatrix( ep, mat, ep );
    sceVu0AddVector( ep, ep, sp );
    if ( ccHitCheckLM( sp, ep, 0x20000000 ) != -1.0f )
    {
        transparency -= 0.01f;
        if ( transparency < 0 )
        {
            bdraw = 1;
            transparency = 0;
        }
        eff->eff.transparency = transparency;
        eff->eff.scaleX = eff->eff.scaleY = 6.0f;
        eff->SetTransMatrix( ep );
        eff->SetLWMatrix();
        eff->eff.Draw( eff->lwMatrix[3], 0 );
        if ( m_actCount++ == 5 )
        {
            if ( m_index % 3 == 0 )
            {
                v = 45.0f;
                ccVu0ClearVector( rot );
                ccVu0ClearVector( spd );
                spd[2] = 10.0f;
                ccParticleExplode( ep, spd, 5.0f, 1 );
                spd[2] = 15.0f;
                ccParticleExplode( ep, spd, 5.0f, 1 );
                rot[0] = DEG2RAD( -16384 );
                rot[2] = ccRandF( 3.1415927f );
                effSmokeRock( ep, rot, v, 2, 2, -1 );
                m_actCount = 0;
            }
        }
    }
    m_bDraw = bdraw;
    return bdraw;
}

/*
================
ccLeafMark::ccLeafMark
================
*/
ccLeafMark::ccLeafMark()
{
    m_gpSmoke = 0;
    m_gpSmoke2 = 0;
    m_bInitAtOnce = 0;
}

/*
================
ccLeafMark::~ccLeafMark
================
*/
ccLeafMark::~ccLeafMark()
{
    if ( m_gpSmoke && ccCheckParticleGenerator( m_gpSmoke ) )
    {
        ccResumeParticle( m_gpSmoke );
        m_gpSmoke->ParticleKill();
    }
    if ( m_gpSmoke2 && ccCheckParticleGenerator( m_gpSmoke2 ) )
    {
        ccResumeParticle( m_gpSmoke2 );
        m_gpSmoke2->ParticleKill();
    }
}

/*
================
ccLeafMark::Draw
================
*/
void ccLeafMark::Draw()
{
}

/*
================
ccLeafMark::InitAtOnce
================
*/
void ccLeafMark::InitAtOnce()
{
    ccParticleGeneratorParam *gp;
    ccParticleForceFieldParam *ff;

    if ( !m_bInitAtOnce )
    {
        m_bInitAtOnce = 1;
        gp = g_leafMarkerGen;
        ff = g_leafMarkerFF;
        m_gpSmoke = new ccParticleGenerator( gp, ff++, ff, 0, 0 );
        m_gpSmoke->SyncPos( m_pos );
        ccSetParticleTexMod( m_gpSmoke, 102 );
        m_gpSmoke2 = new ccParticleGenerator( gp, ff++, ff, 0, 0 );
        m_gpSmoke2->SetGSync( 1 );
        m_gpSmoke2->SyncPos( m_pos );
        ccSetParticleTexMod( m_gpSmoke2, 102 );
        startParticleGenerator( m_gpSmoke );
        startParticleGenerator( m_gpSmoke2 );
        ccPauseParticle( m_gpSmoke );
        ccPauseParticle( m_gpSmoke2 );
    }
}

