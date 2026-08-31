#ifndef _DOLPHIN_OS_OSRESET
#define _DOLPHIN_OS_OSRESET

#include <dolphin/types.h>

typedef BOOL (*OSResetFunction)(BOOL final);

typedef struct OSResetFunctionInfo {
    OSResetFunction func;
    u32 priority;
    struct OSResetFunctionInfo* next;
    struct OSResetFunctionInfo* prev;
} OSResetFunctionInfo;

typedef struct OSResetQueue {
    OSResetFunctionInfo* head;
    OSResetFunctionInfo* tail;
} OSResetQueue;

void OSRegisterResetFunction(OSResetFunctionInfo* info);

#define OS_RESET_PRIO_MEM 127 /* real SDK value, verbatim (pikmin2 OS/OSReset.h) */

/* real SDK values, verbatim (pikmin2 OS/OSReset.h) */
#define OS_RESET_RESTART 0
#define OS_RESET_HOTRESET 1
#define OS_RESET_SHUTDOWN 2

void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu);
u32 OSGetResetCode(void);
BOOL __OSCallResetFunctions(BOOL final);
void __OSDoHotReset(s32 code);
void __OSReboot(u32 resetCode, u32 bootDol); /* real signature (pikmin2 OS/OSReset.h) */

#endif
