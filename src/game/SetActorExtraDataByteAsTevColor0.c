#include <dolphin/types.h>
#include "game/game.h"
#include "game/fn_80022460.h"
#include "game/fn_80134D70.h"
extern void *g_actorManager;
extern const f32 kHitReactionTimerZero;

/**
 * @note Address: 0x8005AE28
 * @note Size: 0x34
 *
 * Sets RenderOptionCode RENDER_OPTION_TEV_COLOR0_ALIAS (0x3C, "direct
 * shorthand for RENDER_OPTION_TEV_COLOR0 - writes tevColorCache[0]",
 * see include/game/RenderPipelineState.h) from the actor's own extra-data
 * (*(void**)((u8*)actor+0x74)) +0x21 byte. Always returns 1. No
 * decompiled `bl` caller found yet. True 100%. Graduated out of the
 * sweep pile.
 */
s32 MaybeSetActorExtraDataByteAsTevColor0(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, *(u8 *) ((u8 *) extraData + 0x21));
    return 1;
}

/**
 * @note Address: 0x8005AE5C
 * @note Size: 0x8C
 *
 * Plausible counterpart to MaybeFinishHitReaction (game/FinishHitReaction.c):
 * same ctx->0x74 sub-struct, same g_actorManager->{0x44,0x48} access shape,
 * and the same fn_80134D70(g_actorManager->0x44, ctx->0x18, ctx, N) dispatch
 * (N=1 here vs Finish's N=2), suggesting a Start/Finish event pair. Field
 * offsets touched here (0x1C/0x20/0x22/0x24/0x2C) do not overlap with the
 * ones Finish touches (0x26/0x28/0x40), consistent with a constructor
 * initializing state a destructor doesn't need to clear - but this pairing
 * is a plausible hypothesis, not confirmed. Real struct/field names and
 * fn_80022460/fn_80134D70's own semantics are still unconfirmed.
 *
 * Sets sub->0x20 = 1, sub->0x24 = kHitReactionTimerZero (a real 0.0f
 * .sdata2 constant, was lbl_8029DB5C - CORRECTED: an earlier pass here
 * declared it as plain `extern f32 lbl_8029DB5C` and found the load
 * rescheduled 6 instructions later than a bare 0.0f literal, concluding
 * the anonymous-vs-named relocation gap had to be accepted; re-tried with
 * this project's actual established convention for a pooled read-only
 * constant - `extern const f32`, plus a real descriptive name instead of
 * the raw `lbl_` address - and it closes clean with ZERO scheduling
 * change, TRUE 100% via rawdiff. The missing `const` qualifier was the
 * real cause of the earlier false "strictly worse" conclusion, not some
 * inherent conflict - always try the full real convention, not just a
 * bare `extern`, before accepting an anonymous-vs-named gap as permanent).
 * If ctx->0x10 bit 0x800000 is set, dispatches via fn_80134D70 and stores
 * its result into
 * sub->0x2C. Always sets sub->0x1C = kind (arg1), calls
 * fn_80022460(kind, -1, 1), then ORs bit 0x1 into sub->0x22.
 */
void MaybeStartHitReaction(void *ctx, s32 kind) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(u8 *) ((u8 *) sub + 0x20) = 1;
    *(f32 *) ((u8 *) sub + 0x24) = kHitReactionTimerZero;
    if (*(s32 *) ((u8 *) ctx + 0x10) & 0x800000) {
        *(s32 *) ((u8 *) sub + 0x2C) = fn_80134D70(
            *(s32 *) ((u8 *) g_actorManager + 0x44),
            *(s16 *) ((u8 *) ctx + 0x18),
            ctx, 1);
    }
    *(s32 *) ((u8 *) sub + 0x1C) = kind;
    fn_80022460(kind, -1, 1);
    *(u16 *) ((u8 *) sub + 0x22) |= 1;
}
