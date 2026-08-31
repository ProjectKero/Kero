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

void OSRegisterResetFunction(OSResetFunctionInfo* info);
void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu);
u32 OSGetResetCode(void);

#endif
