#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/GameHeap.h"
#include "game/fn_800A0CBC.h"
#include "game/WorkerThread.h"
#include "m2c_macros.h"

/**
 * @note Address: 0x800A0B44
 * @note Size: 0x70
 *
 * TRUE 100% - confirmed via raw_bytes_match (objdiff-cli's side-by-side
 * display shows 4 branch-offset "mismatches" that are display artifacts
 * only, since this .o isn't linked yet). Sits right before the confirmed
 * MaybeIsWorkerThreadRunning/MaybeResumeWorkerThread/MaybeCreateWorkerThread
 * cluster (game/*.c, all ctx+0x2B8 handle-based) - busy-spins on
 * OSIsThreadTerminated(handle+0x4000) until the worker thread has
 * actually terminated, then frees the combined stack+OSThread block via
 * GameHeapFree and clears ctx+0x2B8. Only runs the wait/free at all if
 * ctx+0x2B8 is already non-NULL (a live handle to destroy).
 */
void MaybeDestroyWorkerThread(void *ctx) {
    BOOL notTerminated;
    u32 handle;

    if (M2C_FIELD(ctx, u32 *, 0x2B8) != 0U) {
        do {
            handle = M2C_FIELD(ctx, u32 *, 0x2B8);
            if (handle != 0U) {
                notTerminated = OSIsThreadTerminated((OSThread *) (handle + 0x4000)) == 0;
            } else {
                notTerminated = 0;
            }
        } while (notTerminated != 0);
        GameHeapFree((void *) M2C_FIELD(ctx, u32 *, 0x2B8));
        M2C_FIELD(ctx, u32 *, 0x2B8) = 0U;
    }
}

/**
 * @note Address: 0x800A0BB4
 * @note Size: 0x3C
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly:
 * `return OSIsThreadTerminated(block+0x4000) == 0;`, i.e. TRUE while the
 * thread is still running, FALSE once it has terminated or if the block
 * pointer itself is NULL). Takes the raw heap block base already
 * fetched from ctx's +0x2B8 field (see MaybeCreateWorkerThread /
 * MaybeResumeWorkerThread below); both callers (0x800A080C, 0x800A0ACC)
 * branch past a completion step only while this returns TRUE, i.e. it
 * gates "wait for the worker thread to finish".
 */
BOOL MaybeIsWorkerThreadRunning(u8 *block) {
    if (block != NULL) {
        return OSIsThreadTerminated((OSThread *) (block + 0x4000)) == 0;
    }
    return FALSE;
}

/**
 * @note Address: 0x800A0BF0
 * @note Size: 0x3C
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Recovers the OSThread created by MaybeCreateWorkerThread from ctx's
 * +0x2B8 field (the heap block base) by re-adding 0x4000, and resumes
 * it if the field is non-NULL. Sole caller is at 0x8000D410, right
 * after MaybeCreateWorkerThread's own result is stored into the same
 * field. Real struct/field names unconfirmed.
 */
s32 MaybeResumeWorkerThread(void *ctx) {
    u8 *block;

    block = *(u8 **) ((u8 *) ctx + 0x2B8);
    if (block != NULL) {
        OSResumeThread((OSThread *) (block + 0x4000));
        return 1;
    }
    return 0;
}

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
 * MaybeIsWorkerThreadRunning can recover the OSThread by re-adding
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
