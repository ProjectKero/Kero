#ifndef _DOLPHIN_OS_OSRESET
#define _DOLPHIN_OS_OSRESET

#include <dolphin/types.h>

/* Everything in this file is a verbatim real-SDK match against pikmin2's
 * OS/OSReset.h (byte-identical SDK build, see kero_pikmin2_sdk_match
 * memory). */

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

#define OS_RESET_PRIO_MEM 127

#define OS_RESET_RESTART 0
#define OS_RESET_HOTRESET 1
#define OS_RESET_SHUTDOWN 2

void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu);
u32 OSGetResetCode(void);
BOOL __OSCallResetFunctions(BOOL final);
void __OSDoHotReset(s32 code);
void __OSReboot(u32 resetCode, u32 bootDol);

#endif
