#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/game.h"
#include "game/SetActorStateAndForward.h"
#include "game/fn_80134D70.h"
#include "game/Actor.h"
extern const f32 kHitReactionTimerZero;

/**
 * @note Address: 0x8005AE28
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Sets RenderOptionCode RENDER_OPTION_TEV_COLOR0_ALIAS (0x3C, "direct
 * shorthand for RENDER_OPTION_TEV_COLOR0 - writes tevColorCache[0]",
 * see include/game/RenderPipelineState.h) from the actor's own
 * extra-data +0x21 byte. Always returns 1.
 */
s32 SetActorExtraDataByteAsTevColor0(void *actor) {
    void *extraData = ((Actor *) actor)->extraData;
    SetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, *(u8 *) ((u8 *) extraData + 0x21));
    return 1;
}

/**
 * @note Address: 0x8005AE5C
 * @note Size: 0x8C
 * @note Match: 100%
 *
 * `ctx` is a real `Actor *` (game/Actor.h). Plausible counterpart to
 * MaybeFinishHitReaction (game/FinishHitReaction.c): same extra-data
 * sub-struct, same g_actorManager->{0x44,0x48} access shape,
 * and the same fn_80134D70(g_actorManager->0x44, ctx->unk18, ctx, N)
 * dispatch (N=1 here vs Finish's N=2), suggesting a Start/Finish event
 * pair. Field offsets touched here (0x1C/0x20/0x22/0x24/0x2C) do not
 * overlap with the ones Finish touches (0x26/0x28/0x40), consistent
 * with a constructor initializing state a destructor doesn't need to
 * clear - but this pairing is a plausible hypothesis, not confirmed.
 * Real extra-data struct/field names and SetActorStateAndForward/
 * fn_80134D70's own semantics are still unconfirmed.
 *
 * Sets sub->0x20 = 1, sub->0x24 = kHitReactionTimerZero (a real 0.0f
 * .sdata2 constant, .data address lbl_8029DB5C - declared as `extern
 * const f32` with a descriptive name rather than a bare non-const
 * `extern f32 lbl_8029DB5C`, which is what gives zero load-scheduling
 * change and TRUE 100%; the missing `const` is what causes MWCC to
 * reschedule the load). If `ctx->flags` bit 0x800000 is set, dispatches
 * via fn_80134D70 and stores its result into
 * sub->0x2C. Always sets sub->0x1C = kind (arg1), calls
 * SetActorStateAndForward(kind, -1, 1), then ORs bit 0x1 into sub->0x22.
 */
void MaybeStartHitReaction(Actor *ctx, s32 kind) {
    void *sub = ctx->extraData;

    *(u8 *) ((u8 *) sub + 0x20) = 1;
    *(f32 *) ((u8 *) sub + 0x24) = kHitReactionTimerZero;
    if (ctx->flags & 0x800000) {
        *(s32 *) ((u8 *) sub + 0x2C) = fn_80134D70(
            (s32) g_actorManager->eventRecords,
            ctx->unk18,
            ctx, 1);
    }
    *(s32 *) ((u8 *) sub + 0x1C) = kind;
    SetActorStateAndForward(kind, -1, 1);
    *(u16 *) ((u8 *) sub + 0x22) |= 1;
}
