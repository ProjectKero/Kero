#include <dolphin/types.h>
#include <string.h>
#include "game/AmbientSoundChannel.h"
#include "game/GameHeap.h"
#include "game/ScaleRecord.h"
#include "game/UpdateChampionResultsBannerSequencer.h"
#include "game/IsScaleRecordFinished.h"
#include "game/fn_800A2114.h"
#include "game/WorkerThread.h"
#include "game/fn_800063B4.h"
#include "game/fn_8000D050.h"

/* real 0-arg, s32-returning signature, game/fn_800063B4.c - return value discarded in case 0's own call, used in case 3's own call */
extern void MaybeFlushMessageTextureCacheEntry(void *entry, void *srcPtr, s32 size, s32 flags); /* real 4-arg call shape - see game/HubTransitionEntry.c's own already-documented header caveat for this exact function */

extern s8 g_frameTimeNeedsReset;

extern f32 lbl_8029EC08;
extern f32 lbl_8029EC0C;
extern f32 lbl_8029EC20;
extern f32 lbl_8029EC28;
extern f32 lbl_8029EC48;
extern f32 lbl_8029EC4C;

/**
 * @note Address: 0x800A0870
 * @note Size: 0x2D4
 * @note Match: 72.39%
 *
 * `lbl_80164760+0x14`'s own state 8 - Champion mode's real "results
 * banner" sequencer (called `(ctx, dt)`), dispatched via its own internal
 * 8-entry jump table (`jumptable_80173390`, already a landed data object
 * in game/sweep_data/sweep_data_8016F3C0.c) on `ctx->2`. `ctx->5EC`
 * (cached once at function entry into a local, matching retail's own
 * real register allocation - every sub-state below that touches it reads
 * the SAME cached value, not a fresh reload) is a small 0x68-byte scratch
 * record built in state 0.
 *
 * - State 0: resets `ctx->E`, allocates+zeroes the 0x68-byte scratch
 *   record (freeing `ctx->5F0` and bailing with 0xA on OOM), then copies
 *   4 variable-length regions out of `ctx->5F0`'s own record (byte spans
 *   `[+4,+8)`/`[+8,+0xC)`/`[+0xC,+0x10)`/`[+0x10,+0x14)`) into 4 fixed
 *   offsets of the new scratch record (`+0`/`+0x18`/`+0xC`/`+0x24`, in
 *   that exact non-linear order - confirmed via disasm, not a
 *   transcription slip) via `MaybeFlushMessageTextureCacheEntry`, starts
 *   ambient sound channel 0x10, and advances to state 1.
 * - State 1/2/5: each is a 2-phase "wait out a timer, then track a decay
 *   toward zero until it drops below a threshold" gate on 3 different
 *   scratch-record float fields (`+0x40`/`+0x50`/`+0x60`) - real spring-
 *   decay math (`value = (value + dt) * lbl_8029EC08`, compared against
 *   a per-field threshold), advancing to state 2/3/6 respectively once
 *   its own field settles.
 * - State 3: calls `fn_800063B4()` (0-arg, return value truncated into
 *   `fn_800A2114`'s own `u16` 2nd arg after adding 0x15) then
 *   `fn_800A2114` on the level's own "resolved course handle"
 *   (`ctx->85F4` - same field game/UpdateChampionCompletionPhase.c's own top comment
 *   already documents), advancing to state 4.
 * - State 4: polls `IsScaleRecordFinished(ctx->85F4)` every call; once it returns
 *   non-zero, advances to state 5.
 * - State 6: a 3rd, simpler `+0x70C` timer variant - once it crosses
 *   `lbl_8029EC4C`, advances to state 7.
 * - State 7: the SAME worker-thread teardown shape as
 *   game/TeardownChampionMessageTextureCache.c's own state 1, plus one extra `fn_800A2114`
 *   call (2nd arg literal 0, not the state-3 computation) before
 *   freeing both scratch buffers and returning 0xA.
 *
 * Ground-truth disasm only (m2c can't process this function - its own
 * internal jump table isn't representable as a raw unclaimed-blob data
 * reference since `jumptable_80173390` is already a landed C array).
 * `ctx->5F0`'s own sub-record shape kept as raw offset casts (real field
 * layout not independently confirmed), matching this cluster's
 * convention.
 *
 * NonMatching, 72.4% fuzzy match (our compile 688 bytes vs retail's real
 * 724) - a large first-pass landing, not chased to byte parity. Part of
 * the gap is the already-accepted "anonymous vs named jump table" class
 * documented elsewhere in this project (this function's own `switch`
 * compiles to a fresh private jump table rather than reusing the shared
 * `jumptable_80173390` symbol, even though the case targets are
 * identical); the rest is real register pressure from this function's
 * own size/local-variable count, not chased further given the function's
 * scale.
 */
s32 UpdateChampionResultsBannerSequencer(void *ctx_, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    u8 *scratch = *(u8 **) (ctx + 0x5EC);

    switch (ctx[2]) {
    case 0: {
        u8 *rec = *(u8 **) (ctx + 0x5F0);

        ctx[0xE] = 0;
        fn_800063B4();

        *(void **) (ctx + 0x5EC) = GameHeapAlloc(0x68);
        if (*(void **) (ctx + 0x5EC) == NULL) {
            GameHeapFree(*(void **) (ctx + 0x5F0));
            *(void **) (ctx + 0x5F0) = NULL;
            return 0xA;
        }

        memset(*(void **) (ctx + 0x5EC), 0, 0x68);
        {
            u8 *newRec = *(u8 **) (ctx + 0x5EC);
            s32 a = *(s32 *) (rec + 4);
            s32 b = *(s32 *) (rec + 8);
            s32 c = *(s32 *) (rec + 0xC);
            s32 d = *(s32 *) (rec + 0x10);
            s32 e = *(s32 *) (rec + 0x14);

            MaybeFlushMessageTextureCacheEntry(newRec, rec + a, b - a, 0);
            MaybeFlushMessageTextureCacheEntry(newRec + 0x18, rec + b, c - b, 0x430);
            MaybeFlushMessageTextureCacheEntry(newRec + 0xC, rec + c, d - c, 0x430);
            MaybeFlushMessageTextureCacheEntry(newRec + 0x24, rec + d, e - d, 0x430);
        }

        ctx[2] = 1;
        SetAmbientSoundChannel(0, 0x10);
        break;
    }

    case 1:
        if (*(f32 *) (ctx + 0x70C) >= lbl_8029EC28) {
            f32 v = (*(f32 *) (scratch + 0x40) + dt) * lbl_8029EC08;
            *(f32 *) (scratch + 0x40) = v;
            if (v >= lbl_8029EC0C) {
                ctx[2] = 2;
            }
        } else {
            *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        }
        break;

    case 2: {
        f32 v = (*(f32 *) (scratch + 0x50) + dt) * lbl_8029EC08;
        *(f32 *) (scratch + 0x50) = v;
        if (v >= lbl_8029EC20) {
            ctx[2] = 3;
        }
        break;
    }

    case 3:
        fn_800A2114(*(ScaleRecord **) (ctx + 0x85F4), (u16) (fn_800063B4() + 0x15), 0);
        ctx[2] = (u8) (ctx[2] + 1);
        break;

    case 4:
        if (IsScaleRecordFinished(*(ScaleRecord **) (ctx + 0x85F4)) != 0) {
            ctx[2] = (u8) (ctx[2] + 1);
        }
        break;

    case 5: {
        f32 v = (*(f32 *) (scratch + 0x60) + dt) * lbl_8029EC08;
        *(f32 *) (scratch + 0x60) = v;
        if (v >= lbl_8029EC20) {
            ctx[2] = 6;
            *(f32 *) (ctx + 0x70C) = lbl_8029EC48;
        }
        break;
    }

    case 6:
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) >= lbl_8029EC4C) {
            ctx[2] = 7;
        }
        break;

    case 7:
        if (MaybeIsWorkerThreadRunning((WorkerThreadBlock *) *(s32 *) (ctx + 0x2B8)) == 0) {
            DestroyWorkerThread(ctx);
            fn_8000D050(ctx);
            fn_800A2114(*(ScaleRecord **) (ctx + 0x85F4), 0, 0);
            GameHeapFree(*(void **) (ctx + 0x5EC));
            GameHeapFree(*(void **) (ctx + 0x5F0));
            *(void **) (ctx + 0x5F0) = NULL;
            g_frameTimeNeedsReset = 1;
            return 0xA;
        }
        break;
    }

    return -1;
}
