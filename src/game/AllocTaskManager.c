#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/AllocTaskManager.h"

/* Real global (.sbss, 4 bytes) - the task manager singleton. AllocTask
 * (game/AllocTask.c) reads +0x40 as maxSlots and +0x44+ as a maxSlots-
 * entry pointer array of task-object slots, confirming this function is
 * that manager's one-time allocator/initializer. */
extern void *lbl_8029C888;

/**
 * @note Address: 0x801364B8
 * @note Size: 0x8C
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation once the
 * real memset(ptr, 0, size) argument order is fixed - m2c mis-inferred
 * it as memset(0, size)). Allocates the task manager: a `count*4+0x44`-
 * byte block via GameHeapAlloc (an 0x44-byte header - 8 zeroed s32
 * fields at +0x20..+0x3C, NOW CONFIRMED 2026-09-04 as 8 fixed "current
 * task" slots set by MaybeSetTaskManagerSlot and read by
 * MaybeGetTaskManagerSlotId (see game/SetTaskManagerSlot.c) - a
 * separate mechanism from AllocTask's own variable-length pooled array
 * - plus the slot count at +0x40 - followed by
 * `count` NULL-initialized task-slot pointers), zeroes it, and stores
 * `count` at +0x40. Unconditionally (even on allocation failure) stores
 * the result into the singleton lbl_8029C888. Sole caller is
 * game/InitActorManager.c (`InitActorManager(0x50)`, was fn_800AD8F8
 * at 0x800AD994) - its own return value is discarded there (unlike
 * every other AllocCounted*Array sibling that call sets up), matching
 * this function's own singleton-global storage instead.
 */
void *MaybeAllocTaskManager(s32 count) {
    s32 size = count * 4 + 0x44;
    void *buf = GameHeapAlloc(size);

    if (buf != NULL) {
        memset(buf, 0, size);
        *(s32 *) ((u8 *) buf + 0x40) = count;
        *(s32 *) ((u8 *) buf + 0x20) = 0;
        *(s32 *) ((u8 *) buf + 0x24) = 0;
        *(s32 *) ((u8 *) buf + 0x28) = 0;
        *(s32 *) ((u8 *) buf + 0x2C) = 0;
        *(s32 *) ((u8 *) buf + 0x30) = 0;
        *(s32 *) ((u8 *) buf + 0x34) = 0;
        *(s32 *) ((u8 *) buf + 0x38) = 0;
        *(s32 *) ((u8 *) buf + 0x3C) = 0;
    }
    lbl_8029C888 = buf;
    return buf;
}
