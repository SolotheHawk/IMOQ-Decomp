// thread.h -- declarations shared by this module
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef THREAD_H
#define THREAD_H

#include "sdk/eekernel.h"

class ccTscb;
void ccFree( void *adrs );                       // sysmem.cpp

class ccTscb
{   // size 0x54
public:
    ccTscb( int s );
    // frees the thread: its deletion stands on one line of ccThControl in retail, the four calls expanded there
    ~ccTscb()
    {
        TerminateThread( tid );
        DeleteThread( tid );
        ccFree( stack );
    }
    void Breath( int cnt );
    // invented names: the next block of the list (retail's records of tscb show the call; SetLink's arguments load before
    // the block)
    ccTscb *GetLink() { return link; }
    void SetLink( ccTscb *next ) { link = next; }
    // invented name: counts a pending deletion on, and tells whether there is one (one line of ccThControl in retail)
    int StepDelete()
    {
        if ( del )
        {
            del++;
        }
        return del;
    }
    // invented name: stores a thread parameter (acces.cpp; retail loads the value before the thread)
    void SetParam( int n, int v ) { param[n] = v; }
    // invented name: names the thread, as SetParam sets a parameter (retail loads the thread before the name)
    void SetName( char *n ) { name = n; }
    // invented name: a thread parameter, SetParam's counterpart (strdemo.cpp's demo threads; read directly, the
    // stream they run on takes another register)
    int GetParam( int n ) { return param[n]; }
    void GoThread( void (*func)(void *), int pri );
    // invented names: a thread's two deletion handlers and their objects (menu.cpp, ccThBossEffect)
    void SetDelete( void ( *f )( void * ), void *m ) { func = f; tmng = m; }
    void SetDeleteI( void ( *f )( void * ), void *m ) { funcI = f; tmngI = m; }

    void (*entry)(void *);                       // 0x00
    short tid;                                   // 0x04
    short priority;                              // 0x06
    volatile short sleep;                        // 0x08  // volatile: retail rereads it between the test and the decrement (ccWakeThread) and again in ccSleepNoSleepThread
    char sr;                                     // 0x0a
    char del;                                    // 0x0b
    int size;                                    // 0x0c
    int mask;                                    // 0x10
    int param[8];                                // 0x14
    ccTscb *link;                                // 0x34
    char *name;                                  // 0x38
    void *tmng;                                  // 0x3c
    void (*func)(void *);                        // 0x40
    void *tmngI;                                 // 0x44
    void (*funcI)(void *);                       // 0x48
    char *stack;                                 // 0x4c
    short t0count;                               // 0x50
    unsigned char stackOverFlag;                 // 0x52
};

extern ccTscb *tscbCtrl;     // thread.cpp
extern int mainTid;          // thread.cpp

struct ThreadParam
{   // size 0x30
    int status;                                  // 0x00
    void *entry;                                 // 0x04
    void *stack;                                 // 0x08
    int stackSize;                               // 0x0c
    void *gpReg;                                 // 0x10
    int initPriority;                            // 0x14
    int currentPriority;                         // 0x18
    unsigned int attr;                           // 0x1c
    unsigned int option;                         // 0x20
    int waitType;                                // 0x24
    int waitId;                                  // 0x28
    int wakeupCount;                             // 0x2c
};
void ccSleepThread( ccTscb *tscb );
void ccThControl( void * );
void ccWakeThread( ccTscb *tscb );
ccTscb *ccStartThread( void (*func)(void *), int pri, int size );
// invented overload: a thread function mostly takes its ccTscb (the debug info gives their types), the kernel's a void *. Retail
// records the block such a call returns as set from an inline function, and a plainly typed one's (ccFileListLoad, ccThDemo) not
inline ccTscb *ccStartThread( void (*func)( ccTscb * ), int pri, int size )
{
    return ccStartThread( (void (*)( void * ))func, pri, size );
}
void ccSleepAllThread();
void ccInitThread();
void ccDeleteAllThread();
void ccDeleteThread( ccTscb *tscb );
ccTscb *ccCheckThreadMovingName( char *n );
void ccThEndProcess( void * );
void ccBreathThread( int cnt );
ccTscb *ccCheckThreadMoving( int tid );
void ccWakeAllThread();
void ccSleepNoSleepThread( int mask, int compel );

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern char *noname;

#endif // THREAD_H
