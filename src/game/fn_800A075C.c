#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"

/* Real 4-arg call shape confirmed via this call site's own disasm - same
 * shadowed-header situation game/HubTransitionEntry.c's own top comment
 * already documents for this exact function (the canonical 3-arg header
 * only reflects the callee's own body, which never reads r5; every real
 * caller still passes it). */
extern void MaybeFlushMessageTextureCacheEntry(void *entry, void *srcPtr, s32 size, s32 flags);
extern void MaybeDestroyWorkerThread(void *ctx);
extern s32 MaybeIsWorkerThreadRunning(s32 handle); /* real 1-arg signature confirmed via this call site - no established header elsewhere in this project yet */
extern void fn_8000D050(void *ctx);                /* real 1-arg signature confirmed via this call site - not yet independently decompiled */

extern s8 g_frameTimeNeedsReset;

/**
 * @note Address: 0x800A075C
 * @note Size: 0x114
 *
 * `lbl_80164760+0x14`'s own state 9 - Champion mode's per-turn "message
 * texture cache teardown" state (called `(ctx)`, no `pad`/`dt`).
 *
 * State 0 (first call): allocates a fresh 0x68-byte cache-entry block
 * (`ctx->5EC`, zeroed) and flushes a texture cache entry region derived
 * from `ctx->5F0`'s own `+4`/`+8` fields into it via
 * `MaybeFlushMessageTextureCacheEntry`; on allocation failure, frees
 * `ctx->5F0` instead and returns 0xA (done/error). On success, advances
 * to state 1 and falls through to the shared "stay" return (-1).
 *
 * State 1: polls `MaybeIsWorkerThreadRunning(ctx->2B8)` - while still
 * running, stays (-1); once it stops, tears the whole thing down
 * (`MaybeDestroyWorkerThread(ctx)`, `fn_8000D050(ctx)`, frees both
 * `ctx->5EC` and `ctx->5F0`, clears `ctx->5F0`, sets
 * `g_frameTimeNeedsReset`) and returns 0xA.
 *
 * Any other state value: stays (-1) - a plain default case, not a
 * fallthrough quirk (confirmed via disasm, matches m2c's own reading
 * here exactly).
 *
 * Confirmed via m2c (clean output, no M2C_ERROR spots) + full ground-
 * truth disasm cross-check - the only real correction needed was
 * `MaybeFlushMessageTextureCacheEntry`'s true 4-arg call shape (m2c
 * guessed a 3-arg call dropping the live `size` register, consistent
 * with this project's own already-documented "canonical header reflects
 * the callee, not every real caller" situation for this exact function -
 * see game/HubTransitionEntry.c's own top comment).
 *
 * NonMatching, 91.4% fuzzy match (280 bytes vs retail's real 276) -
 * fixed a real register-caching gap (retail re-reads `ctx->5EC` fresh
 * from memory after the allocation store instead of keeping the
 * `GameHeapAlloc` result live across it). Remaining gap: state 0's own
 * fallthrough into the shared "stay" (`-1`) return materializes that
 * value redundantly right after state 0's own body instead of deferring
 * to the one shared return point case 1 also uses - tried an if/else
 * restructure (2 variants, both regressed to worse diff counts/wrong
 * physical case ordering), reverted to this switch shape. Not chased
 * further.
 */
s32 fn_800A075C(void *ctx_) {
    u8 *ctx = (u8 *) ctx_;

    switch (ctx[2]) {
    case 0: {
        u8 *src = *(u8 **) (ctx + 0x5F0);
        void *entry;

        ctx[0xE] = 0;
        *(void **) (ctx + 0x5EC) = GameHeapAlloc(0x68);
        entry = *(void **) (ctx + 0x5EC);

        if (entry == NULL) {
            GameHeapFree(*(void **) (ctx + 0x5F0));
            *(void **) (ctx + 0x5F0) = NULL;
            return 0xA;
        }

        memset(entry, 0, 0x68);
        {
            s32 offset = *(s32 *) (src + 4);
            MaybeFlushMessageTextureCacheEntry(entry, src + offset, *(s32 *) (src + 8) - offset, 0);
        }
        ctx[2] = 1;
    }
        /* fallthrough - shared "stay" return below */
    default:
        return -1;

    case 1:
        if (MaybeIsWorkerThreadRunning(*(s32 *) (ctx + 0x2B8)) == 0) {
            MaybeDestroyWorkerThread(ctx);
            fn_8000D050(ctx);
            GameHeapFree(*(void **) (ctx + 0x5EC));
            GameHeapFree(*(void **) (ctx + 0x5F0));
            *(void **) (ctx + 0x5F0) = NULL;
            g_frameTimeNeedsReset = 1;
            return 0xA;
        }
        return -1;
    }
}
