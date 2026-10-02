#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/game.h"
#include "game/SetActorExtraDataByteAsTevColor0.h"
#include "game/SetActorStateAndForward.h"
#include "game/StartHitReaction.h"
#include "game/StartActorEvent.h"
#include "game/Actor.h"
#include "game/SharedConstants.h"

/**
 * @note Address: 0x8005AE28
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
 *
 * `ctx` is a real `Actor *` (game/Actor.h). Plausible counterpart to
 * FinishHitReaction (game/FinishHitReaction.c): same extra-data
 * sub-struct, same g_scene->{0x44,0x48} access shape, and the same
 * StartActorEvent(g_scene->0x44, ctx->unk18, ctx, N) dispatch (N=1 here vs
 * Finish's N=2), suggesting a Start/Finish event pair. Field offsets touched
 * here (0x1C/0x20/0x22/0x24/0x2C) do not overlap with the ones Finish touches
 * (0x26/0x28/0x40), consistent with a constructor initializing state a
 * destructor doesn't need to clear - but this pairing is a plausible
 * hypothesis, not confirmed. Real extra-data struct/field names and
 * SetActorStateAndForward/StartActorEvent's own semantics are still unconfirmed.
 *
 * Sets sub->0x20 = 1, sub->0x24 = kHitReactionTimerZero (a real 0.0f .sdata2
 * constant address lbl_8029DB5C - declared as `extern const f32` with a
 * descriptive name rather than a bare non-const `extern f32 lbl_8029DB5C`,
 * which avoids a load-scheduling change; the missing `const` is what causes
 * MWCC to reschedule the load). If `ctx->flags` bit 0x800000 is set,
 * dispatches via StartActorEvent and stores its result into sub->0x2C. Always
 * sets sub->0x1C = source (arg1), calls SetActorStateAndForward(source, -1, 1),
 * then ORs bit 0x1 into sub->0x22.
 */
void StartHitReaction(Actor *ctx, Actor *source) {
    void *sub = ctx->extraData;

    *(u8 *) ((u8 *) sub + 0x20) = 1;
    *(f32 *) ((u8 *) sub + 0x24) = kHitReactionTimerZero;
    if (ctx->flags & 0x800000) {
        *(s32 *) ((u8 *) sub + 0x2C) = StartActorEvent(
            (s32) g_scene->eventRecords,
            ctx->unk18,
            ctx, 1);
    }
    *(Actor **) ((u8 *) sub + 0x1C) = source;
    SetActorStateAndForward(source, -1, 1);
    *(u16 *) ((u8 *) sub + 0x22) |= 1;
}
