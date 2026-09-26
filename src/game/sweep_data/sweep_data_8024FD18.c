#include <dolphin/types.h>
#include "game/CardWorkerThread.h"

/* MaybeCardWorkerThreadMain's switch jump table. */
struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
    void* p8;
    void* p9;
    void* p10;
} jumptable_8024FD18 = {
    (void*)((u8*)MaybeCardWorkerThreadMain + 0x394),
    (void*)((u8*)MaybeCardWorkerThreadMain + 0xA0),
    (void*)((u8*)MaybeCardWorkerThreadMain + 0x174),
    (void*)((u8*)MaybeCardWorkerThreadMain + 0x19C),
    (void*)((u8*)MaybeCardWorkerThreadMain + 0x1E8),
    (void*)((u8*)MaybeCardWorkerThreadMain + 0x1FC),
    (void*)((u8*)MaybeCardWorkerThreadMain + 0x2C0),
    (void*)((u8*)MaybeCardWorkerThreadMain + 0x328),
    (void*)((u8*)MaybeCardWorkerThreadMain + 0x374),
    (void*)((u8*)MaybeCardWorkerThreadMain + 0x38C)
};

