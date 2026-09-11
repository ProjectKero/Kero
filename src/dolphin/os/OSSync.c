#include <dolphin/types.h>
#include <dolphin/os/OSCache.h>
#include <string.h>
#include "dolphin/os/__OSSystemCallVectorEnd.h"
#include "dolphin/os/__OSSystemCallVectorStart.h"

#define OS_SYS_CALL_HANDLER ((void *)0x80000C00)
#define OS_HANDLER_SLOT_SIZE 0x100


void __OSInitSystemCall(void) {
    void *handler = OS_SYS_CALL_HANDLER;
    memcpy(handler, __OSSystemCallVectorStart, (u32)__OSSystemCallVectorEnd - (u32)__OSSystemCallVectorStart);

    DCFlushRangeNoSync(handler, OS_HANDLER_SLOT_SIZE);
    asm {
        sync
    }
    ICInvalidateRange(handler, OS_HANDLER_SLOT_SIZE);
}
