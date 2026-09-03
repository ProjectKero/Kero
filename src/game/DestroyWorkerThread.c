#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/GameHeap.h"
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
