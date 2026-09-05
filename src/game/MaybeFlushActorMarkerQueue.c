#include <dolphin/types.h>
#include "game/GetMessageTexCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/fn_8012F588.h"
#include "game/DrawEngineFlush.h"

extern void *g_actorManager;
extern u8 lbl_8029A810[0x1420];
extern f32 lbl_8029ED20;

/* Real signatures unconfirmed - each one's arg count/type is derived
 * directly from this function's own call sites, same convention as
 * every other first-time-decompile file in this project. */
extern s32 fn_800B9AEC(s32 slot);
extern void fn_800B9AAC(s32 slot);
extern void MaybeDrawActorMarkerGeometry(void *vertexBuf, void *node, f32 scale);
/* No shared header (game/GetIndirectArrayField0x8.c's own definition
 * is the only prior use, and it doesn't declare one either) - same
 * local-extern convention as every other undeclared-in-a-header
 * callee in this project. */
extern s32 MaybeGetIndirectArrayField0x8(s32 index);

/**
 * @note Address: 0x800ADFC4
 * @note Size: 0x1C0
 *
 * First-time decompile (m2c + hand-disasm). Address-contiguous gap
 * right after game/MaybeDrawActorMarkerGeometry.c, previously wrongly swept into
 * game/InitActorManager.c's own claimed range at 0% match.
 *
 * Takes `queue` = g_actorManager->0x64 (the fn_800AE208-allocated
 * descriptor block) - confirmed via field cross-reference: this
 * function's own `queue->unk8` lazy -1 sentinel and `queue->unk50`
 * reset-to-0 are the exact same fields game/ResetIndexedArraySlot.c's
 * own MaybeResetIndexedArraySlot already resets on that object, and
 * both of this function's own 2 confirmed `bl` callers (elfutil.py
 * find_bl_callers) load `r3 = *(mgr + 0x64)` immediately before the
 * call, same as game/DispatchNodeListByKind.c's own `a->0x64` uses.
 *
 * If `queue->unk50` (current queued-node count) is nonzero:
 * 1. Lazily allocates an IndexedElementArray at +0x4C the first time
 *    it's needed (`fn_8012F588(4, 0x200, 0x100)` - the same allocator
 *    game/LevelStateUpdate.c's own `trail` local already calls with
 *    identical args; freed via MaybeFreeIndexedElementArray inside
 *    MaybeResetIndexedArraySlot).
 * 2. Ensures message-texture resource slot 7 is loaded
 *    (`fn_800B9AEC(7)`/`fn_800B9AAC(7)` - the same "is loaded / kick
 *    off the load" pair already confirmed for that array's own +4
 *    field via game/GetIndirectArrayField0x8.c's own
 *    MaybeGetIndirectArrayField0x8).
 * 3. The first time `queue->unk8` (s16) is still negative (the
 *    fn_800AE208-stamped -1 sentinel), resolves and caches a
 *    message-texture-cache slot index into it via
 *    `GetMessageTexCacheSlot(RenderState.messageTexCacheBase,
 *    MaybeGetIndirectArrayField0x8(7))`.
 * 4. Resets an embedded render-pipeline sub-struct at +0x28 via
 *    `fn_8013069C`.
 * 5. Walks the up-to-0x40-entry node-pointer queue at +0x58
 *    (populated by game/MaybeQueueActorMarkerNode.c, drained but not
 *    shrunk here - `queue->unk50` isn't reset, matching retail
 *    exactly) computing a per-node `scale` float:
 *    - kind==4: `node->unk74->unk80`.
 *    - kind==3 or 12, and `node->unk10 & 3` >= 2: an indexed lookup
 *      into g_actorManager->0x4C's word array
 *      (`((SomeType*)wordArray[node->unk14])->unk1c`).
 *    - kind==3 or 12, and `node->unk10 & 3` < 2: `max(p1.x-p0.x,
 *      p1.y-p0.y, w1-w0) * lbl_8029ED20` from the node's own +0x20/
 *      +0x28/+0x2c/+0x34 float fields (real field meaning
 *      unconfirmed - hand-translated as an asm island, see below).
 *    - any other kind: `scale` is left at its prior value (retail's
 *      own real register reuse - matches an uninitialized read on
 *      the very first queue entry too).
 *    then forwards `(queue->unk4C, node, scale)` to
 *    game/MaybeDrawActorMarkerGeometry.c's own MaybeDrawActorMarkerGeometry.
 *
 * NonMatching: 75/? raw_bytes_match diffs (was 82 before 2 real fixes -
 * a genuine `switch` on `kind` instead of an if/else chain, matching
 * case 3/12 before case 4 in source order the way m2c's own control-
 * flow reconstruction originally showed; and reproducing the mask's
 * dead-but-really-compiled `>= 4` compare via `goto` instead of
 * simplifying it away). Control flow, callees, and field offsets are
 * confirmed correct via m2c + disasm cross-check. Two accepted
 * residual classes remain, both register-choice ties rather than
 * logic gaps:
 * 1. `queue->unk4C`'s cached base pointer and the loop's own `walk`
 *    pointer land in r29 here vs retail's r30 (and vice versa) - a
 *    kero_register_tiebreak_playbook-class tie, tried swapping the
 *    `walk`/`i` and `base`/`idx` local declaration order with no
 *    effect; not chased further.
 * 2. The `kind==3/12` "max of 3 deltas" branch mixes real paired-
 *    single Vec2 subtraction (adjacent fields) with 2 plain scalar
 *    float subtractions that just happen to also be encoded as
 *    `psq_l ..., 1, qr0` (single-element paired-single loads, same
 *    GQR0 as the real Vec2 pairs, not an actual quantized format) -
 *    hand-translated as an asm island per this project's own
 *    ps_math_asm_blocks convention. The dx/dw pair lands in the
 *    opposite f-registers from retail (f1/f2 swapped) despite trying
 *    several `register f32 ps_N` declaration-order permutations - the
 *    82->75 fix above is the closest found; not chased further.
 * Left as accepted, documented residuals, same class as
 * game/InitActorManager.c's own.
 */
void MaybeFlushActorMarkerQueue(void *queue) {
    u8 *ctx = (u8 *) queue;
    f32 scale;

    if (*(s32 *) (ctx + 0x50) != 0) {
        s32 i;
        u8 *walk;

        if (*(void **) (ctx + 0x4C) == NULL) {
            *(void **) (ctx + 0x4C) = fn_8012F588(4, 0x200, 0x100);
        }

        if (fn_800B9AEC(7) == 0) {
            fn_800B9AAC(7);
        }

        if (*(s16 *) (ctx + 8) < 0) {
            void *base = ((RenderState *) lbl_8029A810)->messageTexCacheBase;
            s32 idx = MaybeGetIndirectArrayField0x8(7);
            u8 *slot = (u8 *) GetMessageTexCacheSlot(base, idx);
            u8 *sub = *(u8 **) (slot + 0x20);
            *(s16 *) (ctx + 8) = *(s16 *) (sub + 8);
        }

        fn_8013069C(ctx + 0x28);

        walk = ctx;
        for (i = 0; i < *(s32 *) (ctx + 0x50); i++) {
            u8 *node = *(u8 **) (walk + 0x58);
            u8 kind = node[0x16];

            switch (kind) {
            case 3:
            case 0xC: {
                /* Real disasm masks to 2 bits then tests `>= 4` (always
                 * false - dead, but genuinely compiled by retail, so
                 * kept via `goto` to reproduce the same 3-compare shape
                 * instead of the simplified `>= 2` a human would write)
                 * before testing `>= 2`. */
                s32 mask = *(s32 *) (node + 0x10) & 3;
                if (mask >= 4) {
                    goto distanceCalc;
                }
                if (mask >= 2) {
                    u16 idx2 = *(u16 *) (node + 0x14);
                    void *elem = *(void **) (*(u8 **) ((u8 *) g_actorManager + 0x4C) + idx2 * 8 + 8);
                    scale = *(f32 *) ((u8 *) elem + 0x1C);
                } else {
distanceCalc: {
                    /* Real Vec2 subtraction (p1-p0, node+0x2c minus
                     * node+0x20) genuinely compiles to ps_sub; the 2
                     * plain scalar subtractions (node+0x34 minus
                     * node+0x28) happen to be encoded with the same
                     * GQR0 "single" paired-single form in retail
                     * (W=1, not an actual quantized/scaled format -
                     * just MWCC scheduling a scalar float op on the
                     * PS pipeline). Kept as an asm island mirroring
                     * retail's own stack temporaries rather than
                     * reproduced from unassisted C, which compiled
                     * this block with a different instruction shape. */
                    f32 tmp[3]; /* [0]=dx, [1]=dy, [2]=dw */
                    register u8 *nodeReg = node;
                    register f32 *tmpReg = tmp;
                    register f32 ps_0, ps_2, ps_1;
#ifdef __MWERKS__ // clang-format off
                    asm {
                        psq_l ps_2, 0x2c(nodeReg), 0, 0
                        psq_l ps_0, 0x20(nodeReg), 0, 0
                        psq_l ps_1, 0x34(nodeReg), 1, 0
                        ps_sub ps_2, ps_2, ps_0
                        psq_l ps_0, 0x28(nodeReg), 1, 0
                        ps_sub ps_1, ps_1, ps_0
                        psq_st ps_2, 0(tmpReg), 0, 0
                        psq_st ps_1, 8(tmpReg), 1, 0
                    }
#endif // clang-format on
                    if (tmp[0] <= tmp[1]) {
                        scale = tmp[1];
                    } else {
                        scale = tmp[0];
                    }
                    if (scale < tmp[2]) {
                        scale = tmp[2];
                    }
                    scale *= lbl_8029ED20;
                }
                }
                break;
            }
            case 4:
                scale = *(f32 *) (*(u8 **) (node + 0x74) + 0x80);
                break;
            }

            MaybeDrawActorMarkerGeometry(*(void **) (ctx + 0x4C), node, scale);
            walk += 4;
        }
    }
}
