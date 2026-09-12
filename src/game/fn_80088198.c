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
#include "game/fn_800A5E64.h"

extern struct {
    f32 a, b, c, d;
    u8 rest[8];
} lbl_8016D930[5];
extern f32 lbl_8029E628;

/**
 * @note Address: 0x80088198
 * @note Size: 0x168
 *
 * Called from LevelStateUpdate.c's own per-other-player visibility loop as
 * `fn_80088198(ctx, player->field0x24, j)` - once per OTHER active/visible
 * player whose actor object has its own +0x10 bit 0x40 set. Real 2nd/3rd
 * parameters were previously a wrong 2-arg (ctx, index) guess; fixed here
 * (see this file's own header comment for the ground-truth disasm proof
 * that a 3rd real arg - the actor object pointer already live in r4 from
 * the caller's own visibility check - was silently being dropped).
 *
 * Builds a channel matrix (a real `Mtx44` local, matching the same
 * fn_80131F4C(1, mtx)/fn_80140244(mtx) construction pair as the sibling
 * game/fn_800ABD74.c): row 3 (mtx[3][0..2]) is set to `lbl_8029E628`
 * (shared constant, real value not independently confirmed here) before
 * `fn_80140244`, then OVERWRITTEN with `actorObj`'s own +0x38/+0x3C/+0x40
 * float triple (a Vec3 - almost certainly that player's position, given
 * `actorObj` is a live actor-object pointer) afterward - i.e. the matrix's
 * translation row ends up holding the target player's real position.
 * Binds a text-cache texture from `ctx+0x4CC`, sets up a fixed additive-
 * blend 1-stage TEV state, then calls the still-undecompiled
 * `fn_800A5E64` twice against `lbl_8016D930`'s own 5-entry, 0x18-stride
 * record array (see that array's own real-shape comment in
 * game/sweep_data/sweep_data_8016A5F8.c) - once at index 0 unconditionally,
 * once at index `playerIndex+1` (this function's own 3rd arg) - both times
 * passing the same `lbl_8029E628` value as the 2nd (f32) argument. Reading
 * this as "draw an other-player indicator/marker quad positioned at that
 * player, using a per-player-slot styling record" is the leading guess,
 * not confirmed, so the fn_ name is kept.
 *
 * Confirmed via full ground-truth disasm cross-check
 * (build/GKREB2/asm/auto_01_8008787C_text.s) - m2c itself failed outright
 * on this function (a real, non-trivial stack-frame realignment prologue -
 * `clrlwi`/`subfic`/`stwux` - that its parser doesn't model), so every
 * field offset/call arg here was read directly from the disassembly, not
 * m2c-derived. TRUE 100% (2026-09-10, rawdiff-confirmed IDENTICAL, 93.42%
 * -> 100%): the local `Mtx44 mtx` needed `__attribute__((aligned(16)))`
 * to reproduce that same dynamic-realignment prologue, same fix as
 * game/ActorEventHandlerCluster_80028138.c's own `Mtx44 mtx` locals.
 * 0/90 instruction mismatches, 360 bytes both sides.
 */
void fn_80088198(void *ctx, void *actorObj, s32 playerIndex) {
    Mtx44 mtx __attribute__((aligned(16)));
    u8 *a = (u8 *) actorObj;

    fn_80131F4C(1, mtx);
    mtx[3][0] = lbl_8029E628;
    mtx[3][1] = lbl_8029E628;
    mtx[3][2] = lbl_8029E628;
    fn_80140244(mtx);
    mtx[3][0] = *(f32 *) (a + 0x38);
    mtx[3][1] = *(f32 *) (a + 0x3C);
    mtx[3][2] = *(f32 *) (a + 0x40);
    SetChannelMtx(0, mtx);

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

    fn_800A5E64(&lbl_8016D930[0], lbl_8029E628);
    fn_800A5E64(&lbl_8016D930[playerIndex + 1], lbl_8029E628);
}
