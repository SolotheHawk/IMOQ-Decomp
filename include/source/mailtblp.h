// mailtblp.h -- declarations shared by this module

#ifndef MAILTBLP_H
#define MAILTBLP_H

#include "source/desktop.h"

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
#if GAME >= 2
extern ccReMailData ReMailp[364];
#else
extern ccReMailData ReMailp[294];
#endif
extern ccMailData MailTblp[];

#endif // MAILTBLP_H
