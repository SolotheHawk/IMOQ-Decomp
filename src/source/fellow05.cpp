// fellow05.cpp -- fellow 05: its creation, its thread and its removal

#include "source/fellow05.h"
#include "system/thread.h"

static ccFellow05 *fw;  // the fellow ccFellow05Start creates and ccThFellow05Delete deletes

// the fellow's motion names: ccFellow::Initialize takes them as its motion table
static const char *fellowAnimTbl[] =
{
    "ANM_cla1nut0",
    "ANM_cla1nut1",
    "ANM_cla1nut2",
    "ANM_cla1nut3",
    "ANM_cla1nut4",
    "ANM_cla1run0",
    "ANM_cla1wal0",
    "ANM_cla1dmg0",
    "ANM_cla1dmg1",
    "ANM_cla1dwn0",
    "ANM_cla1dwn0",
    "ANM_cla1nut2",
    "ANM_cla1nut2",
    "ANM_cla1nut2",
    "ANM_cla1nut2",
    "ANM_cla1atc0",
    "ANM_cla1atc1",
    "ANM_cla1mag0",
    "ANM_cla1mag1",
    "ANM_cla1ski2",
    "ANM_cla1ski3",
    "ANM_cla1ski4",
};

/*
================
ccThFellow05
================
*/
void ccThFellow05( void *data )
{
    ccTscb *tsm;
    int cmd;

    tsm = (ccTscb *)data;
    cmd = tsm->param[0];
    tsm->SetName( "SPC_05" );
    tsm->SetDelete( ccThFellow05Delete, 0 );
    fw->tptr = tsm;
    while ( 1 )
    {
        tsm->Breath( 1 );
        if ( fw->exitFlag )
        {
            break;
        }
        fw->Main();
    }
    expulsionSpc( fw->SpcListNum );
    ccDeleteThread( tsm );
}

/*
================
ccFellow05Start
================
*/
ccSpcChar *ccFellow05Start( int listNum, int cmd )
{
    ccTscb *fTscb;

    fw = new ccFellow05( listNum );
    fTscb = ccStartThread( ccThFellow05, 50, 4096 );
    fTscb->param[0] = cmd;
    return fw;
}

/*
================
ccThFellow05Delete
================
*/
void ccThFellow05Delete( void * )
{
#if GAME >= 2
    int recall;
#endif
    int num;
    int del;
    int pf;

    num = fw->SpcListNum;
    pf = fw->partyFlag;
#if GAME >= 2
    recall = fw->recallFlag;
#endif
    del = 1;    // inferred from the compare: retail records del, the bytes only show it compared against pf
    delete fw;
    fw = 0;
#if GAME >= 2
    if ( pf != del && !recall )
#else
    if ( pf != del )
#endif
    {
        ccSpcManager.DelSpc( num );
    }
}

/*
================
ccFellow05::ccFellow05
================
*/
ccFellow05::ccFellow05( int listNum )
{
    SetBaseParam( ccGetCharParam( 5 ) );
    SpcListNum = listNum;
    Initialize( (char **)fellowAnimTbl );
}
