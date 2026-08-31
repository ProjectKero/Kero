#ifndef _DOLPHIN_DB
#define _DOLPHIN_DB

#include <dolphin/types.h>

void DBPrintf(char* format, ...);
void DBInit(void);
s32 __DBIsExceptionMarked(u8 a);

#endif
