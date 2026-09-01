#ifndef _DOLPHIN_DB
#define _DOLPHIN_DB

#include <dolphin/types.h>
#include <dolphin/AmcExi2Stubs.h>

#define ExceptionHookDestination 0x80000048
#define IsDebuggerPresent 0x80000040

typedef struct DBInterface {
    u8 filler0[4];
    u32 unk4;
} DBInterface;

void DBInit(void);
void DBInitComm(vu8** arg0, AmcEXICallback callback); /* real body not yet ported */
void DBInitInterrupts(void); /* real body not yet ported */
u32 DBQueryData(void); /* real body not yet ported */
BOOL DBRead(void* dst, u32 size); /* real body not yet ported */
BOOL DBWrite(const void* src, u32 size); /* real body not yet ported */
void DBOpen(void); /* real body not yet ported */
void DBClose(void); /* real body not yet ported */
void DBPrintf(const char* format, ...);

/* __DBIsExceptionMarked isn't in pikmin2's own db.h - real name/signature
 * already landed and confirmed via callers in OS.c. */
s32 __DBIsExceptionMarked(u8 a);

#endif
