#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/fn_80088198.h"
#include "game/fn_80131F4C.h"
#include "game/fn_80140244.h"
#include "game/SetChannelMtx.h"
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/RenderPipelineState.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"
#include "game/Message.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/AlignedMtx44.h"
#include "game/fn_80088300.h"
#include "game/AllocTask.h"

/* Same 0x18 record shape as FloatUvRect: 4 f32 screen-space corners +
 * 8 trailing bytes that DrawFloatUvRectQuad reads as s16 UV halfwords
 * (the defining TU, game/sweep_data/sweep_data_8016A5F8.c, still keeps
 * them opaque bytes - its initializer values are implausible as f32s,
 * consistent with s16 UVs). */
extern FloatUvRect lbl_8016D930[5];
extern f32 lbl_8029E628;

struct fn_80088300_TableEntry {
    void (*callback)(void);  /* called with no explicit args via ctr */
    s32 (*tick)(void *, f32);
    s32 userData;
};
extern struct fn_80088300_TableEntry lbl_8016D9A8[];

/**
 * @note Address: 0x80088198
 * @note Size: 0x168
 * @note Match: 100% (fuzzy)
 *
 * Called from LevelStateUpdate.c's own per-other-player visibility loop
 * as `fn_80088198(ctx, player->field0x24, j)` - once per OTHER
 * active/visible player whose actor object has its own +0x10 bit 0x40
 * set.
 *
 * Builds a channel matrix (`fn_80131F4C(1, mtx)`/`fn_80140244(mtx)`):
 * row 3 (mtx[3][0..2]) is set to `lbl_8029E628` before `fn_80140244`,
 * then OVERWRITTEN with `actorObj`'s own +0x38/+0x3C/+0x40 float triple
 * (a Vec3, almost certainly that player's position) afterward - i.e.
 * the matrix's translation row ends up holding the target player's
 * real position. Binds a text-cache texture from `ctx+0x4CC`, sets up
 * a fixed additive-blend 1-stage TEV state, then calls the landed
 * `DrawFloatUvRectQuad` twice against `lbl_8016D930`'s own
 * 5-entry, 0x18-stride record array - once at index 0 unconditionally,
 * once at index `playerIndex+1` (this function's own 3rd arg) - both
 * times passing the same `lbl_8029E628` value as the 2nd (f32)
 * argument. Reading this as "draw an other-player indicator/marker
 * quad positioned at that player, using a per-player-slot styling
 * record" is the leading guess, not confirmed, so the fn_ name is
 * kept.
 */
void fn_80088198(void *ctx, void *actorObj, s32 playerIndex) {
    AlignedMtx44 mtx;
    u8 *a = (u8 *) actorObj;

    fn_80131F4C(1, mtx.m);
    mtx.m[3][0] = lbl_8029E628;
    mtx.m[3][1] = lbl_8029E628;
    mtx.m[3][2] = lbl_8029E628;
    fn_80140244(mtx.m);
    mtx.m[3][0] = *(f32 *) (a + 0x38);
    mtx.m[3][1] = *(f32 *) (a + 0x3C);
    mtx.m[3][2] = *(f32 *) (a + 0x40);
    SetChannelMtx(0, mtx.m);

    BindTextTexture(*(s32 *) ((u8 *) ctx + 0x4CC));
    MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4U);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5U);
    SetTevOrder(0, 0, 0, 0xFF);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeFlushChannelState();

    DrawFloatUvRectQuad(&lbl_8016D930[0], lbl_8029E628);
    DrawFloatUvRectQuad(&lbl_8016D930[playerIndex + 1], lbl_8029E628);
}

/**
 * @note Address: 0x80088300
 * @note Size: 0x88
 * @note Match: 93.82% (fuzzy)
 *
 * NonMatching: pure register-allocation tiebreak on the fnptr fetch's
 * result register (3/35-instruction residual), accepted as honest.
 *
 * `a` is dead (retail's own body overwrites r3 before ever reading
 * it). Looks up `lbl_8016D9A8[b]`, calls `AllocTask(c, d,
 * entry->tick, entry->userData, 0x70)`, stores `e` into the returned
 * task's own +0x0 field, then invokes `entry->callback()` (a plain
 * 0-arg function pointer, only if non-NULL) before returning the
 * AllocTask result. Was previously unclaimed; no real caller (direct
 * `bl` or function-pointer table, nor a literal address reference)
 * found via static analysis - may be reached via a still-unidentified
 * indirect call, or genuinely dead code kept in the retail binary.
 */
void *fn_80088300(s32 a, s32 b, s32 c, s32 d, s32 e) {
    void *task = AllocTask(c, (void *) d, lbl_8016D9A8[b].tick, lbl_8016D9A8[b].userData, 0x70);

    *(s32 *) task = e;

    if (lbl_8016D9A8[b].callback != NULL) {
        lbl_8016D9A8[b].callback();
    }

    return task;
}
