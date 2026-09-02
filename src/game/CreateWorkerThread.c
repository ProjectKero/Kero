#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/GameHeap.h"

extern void *fn_800A0CBC(void *arg);

/**
 * @note Address: 0x800A0C2C
 * @note Size: 0x144
 *
 * Confirmed via ground-truth disasm (matches m2c's translation, modulo
 * the standard heap-block-layout/OSCreateThread argument-cast rewrite).
 * Allocates a single 0x4340-byte GameHeapAlloc block used as both the
 * new OSThread's 0x4000-byte stack (growing down from the block base)
 * and, at +0x4000, the OSThread struct itself; zeroes the whole block,
 * then creates a thread running fn_800A0CBC(arg) at priority 0x11.
 * Frees and returns 0 if OSCreateThread fails. Returns the raw block
 * base pointer (later stored into a context struct's +0x2B8 field by
 * the sole caller at 0x8000D404) so MaybeResumeWorkerThread /
 * MaybeIsWorkerThreadTerminated can recover the OSThread by re-adding
 * 0x4000. Real struct/field names unconfirmed.
 */
void *MaybeCreateWorkerThread(s32 arg) {
    void *block;
    OSThread *thread;

    block = GameHeapAlloc(0x4340);
    if (block != NULL) {
        memset(block, 0, 0x4340);
        thread = (OSThread *) ((u8 *) block + 0x4000);
        if (OSCreateThread(thread, fn_800A0CBC, (void *) arg, thread, 0x4000, 0x11, 1) != 0) {
            return block;
        }
        GameHeapFree(block);
        block = NULL;
    }
    return block;
}
