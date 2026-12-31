// mailtbl.h -- declarations shared by this module

#ifndef MAILTBL_H
#define MAILTBL_H

#include "source/desktop.h"

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
#if GAME >= 2
extern ccReMailData ReMail[364];
#else
extern ccReMailData ReMail[294];
#endif
extern ccMailData MailTbl[];

#endif // MAILTBL_H
