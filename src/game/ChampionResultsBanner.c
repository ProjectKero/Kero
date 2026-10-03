#include <dolphin/types.h>
#include "game/CharacterNameTable.h"
#include "game/GameState.h"
#include "game/DrawScrollingNameBannerPair.h"
#include "game/Message.h"
#include "game/DrawQuad.h"
#include "game/DrawEngineFlush.h"
#include "game/BindTextRenderState.h"
#include "game/GetLanguage.h"
#include "game/GetCoursePlanetIndex.h"
#include "game/sweep/IsScaleRecordActive.h"
#include "game/DrawText.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/CurveKey.h"
#include "game/ScaleRecord.h"
#include "game/fn_800A1BE0.h"
#include "game/GameStates_3.h"
#include "game/MainLoop.h"
#include <string.h>
#include "doom/z_zone.h"
#include "game/WorkerThread.h"
#include "game/FinishChampionLevelLoad.h"
#include "game/AmbientSoundChannel.h"
#include "game/UpdateChampionResultsBannerSequencer.h"
#include "game/IsScaleRecordFinished.h"
#include "game/SetScaleRecordType.h"
#include "game/GetEndingStateByte.h"






extern void *lbl_801661D0[30]; /* game/ChampionDraw.c, 5 entries per language x 6 languages */




extern CurveChannel lbl_8029BDA0;








/* real 0-arg, s32-returning signature, game/GetCoursePlanetIndex.c - return value discarded in case 0's own call, used in case 3's own call */
#include "game/FlushMessageTextureCacheEntry.h"







/* CONFLICT: '0.5f' has differing extern prototypes - in DrawScrollingNameBannerPair: 'extern f32 20.0f, 33.0f, 1e-07f, 0.5f;' vs in UpdateChampionResultsBannerSequencer: 'extern f32 0.5f;'. Resolve by hand (this project's convention: demote both to function-local scope). */



u8 lbl_80173040[496] = {
    0x00, 0x00, 0x00, 0xA5, 0x02, 0x80, 0x01, 0x95,
    0x00, 0x00, 0x00, 0x00, 0x28, 0x00, 0x40, 0x00,
    0x42, 0x48, 0x00, 0x00, 0x43, 0x46, 0x00, 0x00,
    0x43, 0x6A, 0x00, 0x00, 0x43, 0xCB, 0x00, 0x00,
    0x0F, 0x80, 0x2D, 0x00, 0x1B, 0x00, 0x3A, 0x00,
    0x43, 0xC1, 0x00, 0x00, 0x43, 0x5D, 0x00, 0x00,
    0x44, 0x1A, 0x80, 0x00, 0x43, 0xCA, 0x80, 0x00,
    0x28, 0x00, 0x2D, 0x00, 0x36, 0x80, 0x38, 0x80,
    0x43, 0xC1, 0x00, 0x00, 0x43, 0x5D, 0x00, 0x00,
    0x44, 0x1A, 0x80, 0x00, 0x43, 0xCA, 0x80, 0x00,
    0x28, 0x00, 0x2D, 0x00, 0x36, 0x80, 0x38, 0x80,
    0x43, 0xC9, 0x80, 0x00, 0x43, 0x35, 0x00, 0x00,
    0x44, 0x0C, 0xC0, 0x00, 0x43, 0xCA, 0x80, 0x00,
    0x20, 0x00, 0x1E, 0x00, 0x2A, 0x00, 0x2C, 0x00,
    0x43, 0xC9, 0x80, 0x00, 0x43, 0x35, 0x00, 0x00,
    0x44, 0x0C, 0xC0, 0x00, 0x43, 0xCA, 0x80, 0x00,
    0x2A, 0x00, 0x1E, 0x00, 0x34, 0x00, 0x2C, 0x00,
    0x43, 0xC7, 0x80, 0x00, 0x43, 0x26, 0x00, 0x00,
    0x44, 0x19, 0xC0, 0x00, 0x43, 0xCB, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x0D, 0x80, 0x0F, 0x00,
    0x43, 0xC7, 0x80, 0x00, 0x43, 0x26, 0x00, 0x00,
    0x44, 0x19, 0xC0, 0x00, 0x43, 0xCB, 0x00, 0x00,
    0x0D, 0x80, 0x00, 0x00, 0x1B, 0x00, 0x0F, 0x00,
    0x43, 0xB0, 0x80, 0x00, 0x43, 0x25, 0x00, 0x00,
    0x44, 0x20, 0x40, 0x00, 0x43, 0xCA, 0x80, 0x00,
    0x1B, 0x00, 0x00, 0x00, 0x2D, 0x00, 0x0F, 0x00,
    0x43, 0xB0, 0x80, 0x00, 0x43, 0x25, 0x00, 0x00,
    0x44, 0x20, 0x40, 0x00, 0x43, 0xCA, 0x80, 0x00,
    0x2D, 0x00, 0x00, 0x00, 0x3F, 0x00, 0x0F, 0x00,
    0x43, 0xC6, 0x00, 0x00, 0x43, 0x86, 0x00, 0x00,
    0x44, 0x0F, 0x00, 0x00, 0x43, 0xCA, 0x00, 0x00,
    0x34, 0x00, 0x1E, 0x00, 0x3F, 0x00, 0x26, 0x80,
    0x43, 0xBF, 0x80, 0x00, 0x43, 0x3C, 0x00, 0x00,
    0x44, 0x1D, 0xC0, 0x00, 0x43, 0xCA, 0x00, 0x00,
    0x00, 0x00, 0x2D, 0x00, 0x0F, 0x80, 0x3A, 0x80,
    0x43, 0xB4, 0x00, 0x00, 0x43, 0x26, 0x00, 0x00,
    0x44, 0x20, 0x00, 0x00, 0x43, 0xCB, 0x00, 0x00,
    0x1F, 0x00, 0x0F, 0x00, 0x30, 0x80, 0x1E, 0x00,
    0x43, 0xB4, 0x00, 0x00, 0x43, 0x26, 0x00, 0x00,
    0x44, 0x20, 0x00, 0x00, 0x43, 0xCB, 0x00, 0x00,
    0x00, 0x00, 0x1E, 0x00, 0x11, 0x80, 0x2D, 0x00,
    0x43, 0xC4, 0x00, 0x00, 0x43, 0x26, 0x00, 0x00,
    0x44, 0x1C, 0x00, 0x00, 0x43, 0xCB, 0x00, 0x00,
    0x11, 0x80, 0x1E, 0x00, 0x20, 0x00, 0x2D, 0x00,
    0x43, 0xC4, 0x00, 0x00, 0x43, 0x26, 0x00, 0x00,
    0x44, 0x1C, 0x00, 0x00, 0x43, 0xCB, 0x00, 0x00,
    0x30, 0x80, 0x0F, 0x00, 0x3F, 0x00, 0x1E, 0x00,
    0x43, 0xBE, 0x00, 0x00, 0x43, 0x27, 0x00, 0x00,
    0x44, 0x1D, 0x00, 0x00, 0x43, 0xCB, 0x80, 0x00,
    0x00, 0x00, 0x0F, 0x00, 0x0F, 0x80, 0x1E, 0x00,
    0x43, 0xBE, 0x00, 0x00, 0x43, 0x27, 0x00, 0x00,
    0x44, 0x1D, 0x00, 0x00, 0x43, 0xCB, 0x80, 0x00,
    0x0F, 0x80, 0x0F, 0x00, 0x1F, 0x00, 0x1E, 0x00,
    0x43, 0xC6, 0x00, 0x00, 0x43, 0x45, 0x00, 0x00,
    0x44, 0x17, 0x00, 0x00, 0x43, 0xCA, 0x80, 0x00,
    0x1B, 0x00, 0x2D, 0x00, 0x28, 0x00, 0x3A, 0x00,
    0x43, 0x5F, 0x00, 0x00, 0x43, 0x90, 0x00, 0x00,
    0x43, 0xBF, 0x80, 0x00, 0x43, 0xD8, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x14, 0x00, 0x40, 0x00,
    0x43, 0x5F, 0x00, 0x00, 0x43, 0x90, 0x00, 0x00,
    0x43, 0xBF, 0x80, 0x00, 0x43, 0xD8, 0x00, 0x00,
    0x14, 0x00, 0x00, 0x00, 0x28, 0x00, 0x40, 0x00,
};

u8 lbl_80173230[336] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x40, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00,
    0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x3F, 0x4C, 0xCC, 0xCD,
    0x3F, 0x4C, 0xCC, 0xCD, 0x3F, 0x80, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x3F, 0x8C, 0xCC, 0xCD, 0x3F, 0x8C, 0xCC, 0xCD,
    0x3F, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x1E, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00,
    0x3F, 0x80, 0x00, 0x00, 0x3F, 0x80, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x21,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x68, 0x00, 0x24, 0x01, 0xEA, 0x00, 0x3F,
    0x01, 0xD6, 0x00, 0x24, 0x01, 0xBE, 0x00, 0x24,
    0x01, 0xBE, 0x00, 0x2D, 0x01, 0xB6, 0x00, 0x24,
    0x01, 0xB6, 0x00, 0x2D, 0x01, 0xF4, 0x00, 0x36,
    0x01, 0xF4, 0x00, 0x3F, 0x01, 0xE8, 0x00, 0x1B,
    0x01, 0x9D, 0x00, 0x51, 0x01, 0xB6, 0x00, 0x36,
    0x01, 0xB6, 0x00, 0x3F, 0x01, 0xB2, 0x00, 0x2D,
    0x01, 0xB2, 0x00, 0x36, 0x01, 0xD0, 0x00, 0x2D,
    0x01, 0xD0, 0x00, 0x36, 0x01, 0xAC, 0x00, 0x51,
};

/* Where DrawBoundTextureQuad draws the bound texture (the whole texture). */
TexturedRect lbl_80173380 = { 64, 176, 576, 304, 0, 0, 16384, 16384 };

/**
 * @note Address: 0x800A0280
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Returns lbl_8029C170's own +1 byte field if non-NULL, else 0.
 */
s32 GetEndingStateByte(void) {
    if (lbl_8029C170 != NULL) {
        return *((u8 *) lbl_8029C170 + 1);
    }
    return 0;
}

/**
 * @note Address: 0x800A029C
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Binds the texture ID stored 8 bytes into a nested struct at ctx+0x5EC, sets
 * up 2 Tev stages (attrs 9 and 0xD, both comp-type 3), flushes the channel
 * state, and draws a fixed quad (lbl_80173380) at depth 1. Only one direct
 * `bl` caller found (0x8000C9C0), reached from a per-substate dispatch (a
 * byte at ctx+0 compared against 8/9/... selecting between several draw
 * paths) inside an unidentified larger function - `ctx`'s real type is
 * unconfirmed, but InitEndingState (0x800A0044) sits immediately before
 * this in the binary, suggesting an ending-screen context.
 */
void DrawBoundTextureQuad(void *ctx) {
    void *sub = *(void **) ((u8 *) ctx + 0x5EC);

    BindTextTexture(*(s32 *) ((u8 *) sub + 8));
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
    DrawQuad(&lbl_80173380, 1);
}

/**
 * @note Address: 0x800A0318
 * @note Size: 0x444
 * @note Match: 69.27% (fuzzy)
 *
 * Called from LevelStateUpdate.c's own `ctx[0] == 8` draw case. Per the
 * data-side investigation already recorded in game/sweep_data/
 * sweep_data_80143640.c's own top comment: this draws an animated,
 * per-language SCROLLING NAME BANNER for 2 on-screen entities at once
 * (2 separate `GetLanguage()` -> `g_characterNameTable[lang][idx]` lookups,
 * each feeding its own `DrawTextScaledAbout` scrolling-text draw call) - consistent
 * with a Champion-mode "vs"/tournament-bracket name display. Kept as
 * `Maybe`-prefixed rather than a bare `fn_` given that existing
 * cross-referenced evidence, but not fully confirmed end-to-end.
 *
 * No-ops unless `ctx+0x5EC` (a widget/record pointer, fields used below:
 * +0x8/+0x14/+0x20/+0x24 texture ids, +0x40/+0x50/+0x60 per-phase progress
 * floats) is non-NULL. Draws 2 quads from `lbl_80173040` (a shared 2-quad
 * template table) via TWO separate TEV setups, then eases 2 "rank" widget
 * positions (`g_levelTransitionParams[4]`/`[0x28]`, the 1st/2nd place
 * player indices) toward `lbl_80173040+0x10`'s own per-slot position
 * fields via `DrawFloatUvRectQuadOffsetX`/`DrawFloatUvRectQuad` depending on whether the +0x40
 * phase progress is still ramping. A 2nd phase (+0x50 progress) blends a
 * quad's rect (`lbl_80173040+0x1C0..0x1D4`) via 2 hermite-eased weights
 * from the still-undecompiled `EvaluateCurveChannel` (see game/HermiteBasis.c's own
 * comment - its sole other caller uses the exact same 4-value Hermite
 * basis internally) before drawing it, or draws it unblended once the
 * ease finishes. A 3rd phase (+0x60 progress) drives the actual 2 scrolling
 * name-banner draws described above, reading a 2-half (whole+fraction)
 * s16 pair from `lbl_80173230+0x108` (a real separate neighboring .data
 * object, not part of `lbl_80173040` itself - see this file's own extern
 * comment) per rank index and converting it with a plain int-to-float cast (retail's own
 * "magic double" bit-trick reproduction of the same conversion, same
 * accepted class of gap as game/ShopMenuGrid.c's own documented one - not
 * hand-transcribed). Finally, if `IsScaleRecordActive(*(ScaleRecord**)(ctx+0x85F4))`
 * (a `ScaleRecord`, see game/ScaleRecord.h and game/ResultsStateUpdate.c's
 * own already-confirmed signature) is active, calls the still-undecompiled
 * `fn_800A1BE0` with a per-language byte/pointer pair from
 * `lbl_80166248`/`lbl_801661D0`.
 *
 * Confirmed via m2c + full ground-truth disasm cross-check
 * (build/GKREB2/asm/auto_01_800A0318_text.s). Two real bugs found and
 * fixed versus m2c's own raw output: (1) the FIRST `EvaluateCurveChannel` call site
 * passes a real 4th float argument (`f1`) that m2c missed entirely - it's
 * not freshly loaded, it's the SAME register still holding the +0x50
 * phase-progress value from the comparison 3 instructions earlier (the
 * same "value already in the right register" pattern documented elsewhere
 * in this project, e.g. game/fn_80088198.c); (2) `sp2C` (the 2nd Hermite
 * weight m2c referenced but never assigned) is `EvaluateCurveChannel`'s own 2nd
 * output float, not a separate uninitialized read. NonMatching, large
 * function - real control flow/field offsets/call arg counts confirmed via
 * disasm, not byte-tuned given the size; the magic-double int-to-float
 * idiom is reproduced as a plain cast rather than hand-transcribed asm -
 * confirmed the SAME already-exhausted gap class as game/FloatSplitUtil.c's
 * own documented one (that file's own writeup: hand-transcribing the real
 * union-based bit-trick reproduces the right INSTRUCTIONS but regresses
 * match because of an unreproduced fp_contract fusion sensitivity - not
 * re-attempted here for the same reason).
 *
 * `rank2 = g_levelTransitionParams[0x28]` is read right after the 2
 * initial texture-bind/quad blocks, not at function entry before the
 * `widget == NULL` early-out - matches retail's own disasm (`lbz r25,
 * 0x28(r31)` only appears there, kept live in a callee-saved register
 * from that point on). The bulk of the remaining gap is a bigger
 * structural difference: retail's real stack frame is 0xB0 bytes vs
 * this compile's 0x80, and retail keeps 7 registers live across the
 * switch (r25-r31) vs this compile's 5 - un-diagnosed additional
 * locals/caching retail does that this source doesn't yet reproduce; a
 * genuine candidate for a dedicated future pass, not chased further
 * here given the function's size.
 */
void DrawScrollingNameBannerPair(void *ctx) {
    u8 *c = (u8 *) ctx;
    u8 *widget = *(u8 **) (c + 0x5EC);
    f32 progress;
    f32 ratio;
    u8 rank2;
    u8 rank1;

    if (widget == NULL) {
        return;
    }

    BindTextTexture(*(s32 *) (widget + 8));
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
    DrawQuad((TexturedRect *) lbl_80173040, 1);

    BindTextTexture(*(s32 *) (widget + 0x14));
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();

    /* BUG FIX: retail defers this read to right here (confirmed via
     * disasm: `lbz r25, 0x28(r31)` appears only after the 2 texture-bind/
     * quad blocks above, not at function entry) - kept live in a callee-
     * saved register (r25) for the rest of the function from this point
     * on, not read at the top before the null check. */
    rank2 = g_levelTransitionParams.players[1].id;

    progress = 30.0f * *(f32 *) (widget + 0x40);
    if (progress < 5.0f) {
        ratio = 1.0f - (progress / 5.0f);
        DrawFloatUvRectQuadOffsetX((FloatUvRect *) (lbl_80173040 + 0x10 + (g_levelTransitionParams.players[0].id * 0x18)), 1.0f, -225.0f * ratio);
        DrawFloatUvRectQuadOffsetX((FloatUvRect *) (lbl_80173040 + 0x10 + (rank2 * 0x18)), 1.0f, 225.0f * ratio);
    } else {
        DrawFloatUvRectQuad((FloatUvRect *) (lbl_80173040 + 0x10) + g_levelTransitionParams.players[0].id, 1.0f);
        DrawFloatUvRectQuad((FloatUvRect *) (lbl_80173040 + 0x10) + rank2, 1.0f);
    }

    progress = 30.0f * *(f32 *) (widget + 0x50);
    if (progress > 20.0f) {
        /* real local 24-byte copy (4 floats + 2 more words, all 6 read
         * unconditionally) - NOT written back to lbl_80173040, only ever
         * used from this local buffer, matching retail's own sp40-sp54
         * stack layout (confirmed via disasm: DrawFloatUvRectQuad below is always
         * called with `&sp40`, never `&lbl_80173040`). */
        u32 box[6];
        BOOL skip = FALSE;
        box[0] = *(u32 *) (lbl_80173040 + 0x1C0);
        box[1] = *(u32 *) (lbl_80173040 + 0x1C4);
        box[2] = *(u32 *) (lbl_80173040 + 0x1C8);
        box[3] = *(u32 *) (lbl_80173040 + 0x1CC);
        box[4] = *(u32 *) (lbl_80173040 + 0x1D0);
        box[5] = *(u32 *) (lbl_80173040 + 0x1D4);

        if (progress < 33.0f) {
            f32 weights[2];
            EvaluateCurveChannel(&lbl_8029BDA0, 6, weights, progress);
            if (weights[0] < 1e-07f || weights[1] < 1e-07f) {
                /* real early-out: retail skips BindTextTexture/
                 * FlushChannelState/DrawFloatUvRectQuad entirely here, it
                 * does NOT fall through to an "unblended draw" - a real
                 * control-flow bug in the first m2c-derived draft, fixed. */
                skip = TRUE;
            } else {
                f32 x0 = *(f32 *) &box[0];
                f32 y0 = *(f32 *) &box[1];
                f32 x1 = *(f32 *) &box[2];
                f32 y1 = *(f32 *) &box[3];
                f32 midX = 0.5f * (x0 + x1);
                f32 midY = 0.5f * (y0 + y1);
                *(f32 *) &box[0] = (weights[0] * (x0 - midX)) + midX;
                *(f32 *) &box[2] = (weights[0] * (x1 - midX)) + midX;
                *(f32 *) &box[1] = (weights[1] * (y0 - midY)) + midY;
                *(f32 *) &box[3] = (weights[1] * (y1 - midY)) + midY;
            }
        }
        if (!skip) {
            BindTextTexture(*(s32 *) (widget + 0x20));
            FlushChannelState();
            DrawFloatUvRectQuad((FloatUvRect *) box, 1.0f);
        }
    }

    progress = 30.0f * *(f32 *) (widget + 0x60);
    if (progress > 20.0f) {
        /* pair[0]/pair[1] is a SEPARATE local 2-float struct (real value,
         * real constant) passed BY POINTER as DrawTextScaledAbout's own 1st arg -
         * NOT the `weights` output of EvaluateCurveChannel (a first-cut bug, fixed;
         * `weights[0]` is only read as a plain scalar into arg5 below). The
         * `aHalf` field is deliberately NOT cached across the
         * GetLanguage() call - retail re-reads it fresh afterward,
         * same "no caching across a call" convention as elsewhere in this
         * project. */
        f32 weights[2];
        f32 pair[2];
        s32 aHalf, bHalf, sum;
        s32 lang;

        rank1 = g_levelTransitionParams.players[0].id;
        SetFontAtlas(0);
        BindTextRenderState();
        EvaluateCurveChannel(&lbl_8029BDA0, 6, weights, progress);

        aHalf = *(s16 *) (lbl_80173230 + 0x108 + rank1 * 4);
        bHalf = *(s16 *) (lbl_80173230 + 0x10A + rank1 * 4);
        sum = aHalf + bHalf;
        pair[0] = (f32) sum;
        pair[1] = 428.0f;
        lang = GetLanguage();
        aHalf = *(s16 *) (lbl_80173230 + 0x108 + rank1 * 4);
        DrawTextScaledAbout(pair, (char *) *(s32 *) ((u8 *) g_characterNameTable[lang] + rank1 * 4), -1,
                    1.2f * weights[0], (f32) aHalf, 418.0f, 18.0f);

        aHalf = *(s16 *) (lbl_80173230 + 0x108 + rank2 * 4);
        bHalf = *(s16 *) (lbl_80173230 + 0x10A + rank2 * 4);
        sum = aHalf + bHalf;
        pair[0] = (f32) sum;
        pair[1] = 428.0f;
        lang = GetLanguage();
        aHalf = *(s16 *) (lbl_80173230 + 0x108 + rank2 * 4);
        DrawTextScaledAbout(pair, (char *) *(s32 *) ((u8 *) g_characterNameTable[lang] + rank2 * 4), -1,
                    1.2f * weights[0], (f32) aHalf, 418.0f, 18.0f);
    }

    if (IsScaleRecordActive(*(ScaleRecord **) (c + 0x85F4)) != 0) {
        s32 idx = GetCoursePlanetIndex();
        s32 lang1 = GetLanguage();
        /* lbl_80166248 is a [6 languages][5-byte row] byte table read as
         * [lang][5-byte row]: GetLanguage returns
         * g_gameSettings.language (0-5), and GetCoursePlanetIndex() is a small column
         * selector (0-4, from g_levelData's byte @+0x85f0). This picks the idx-th
         * byte of the current language's 5-byte row. lbl_80166248 is now a clean
         * u8[32] (the [6][5] table + 2 pad bytes); the trailing float-like words
         * live in the separate u32 lbl_80166268 table (not read here). */
        u8 byteVal = lbl_80166248[lang1 * 5 + idx];
        s32 lang2 = GetLanguage();
        fn_800A1BE0(*(ScaleRecord **) (c + 0x85F4), widget + 0x24,
                    lbl_801661D0[lang2 * 5 + idx], byteVal, 1.0f);
    }
}

/* Real 4-arg call shape confirmed via this call site's own disasm - same
 * shadowed-header situation game/FrontEndEntry.c's own top comment
 * already documents for this exact function (the canonical 3-arg header
 * only reflects the callee's own body, which never reads r5; every real
 * caller still passes it). */
#include "game/FlushMessageTextureCacheEntry.h"
#include "game/ChampionResultsBanner.h"

/* real 1-arg signature confirmed via this call site - not yet independently decompiled */


/**
 * @note Address: 0x800A075C
 * @note Size: 0x114
 * @note Match: 91.38% (fuzzy)
 *
 * `g_championStateHandlers`'s own state 9 - Champion mode's per-turn "message
 * texture cache teardown" state (called `(ctx)`, no `pad`/`dt`).
 *
 * State 0 (first call): allocates a fresh 0x68-byte cache-entry block
 * (`ctx->5EC`, zeroed) and flushes a texture cache entry region derived
 * from `ctx->5F0`'s own `+4`/`+8` fields into it via
 * `FlushTextureCacheEntry`; on allocation failure, frees
 * `ctx->5F0` instead and returns 0xA (done/error). On success, advances
 * to state 1 and falls through to the shared "stay" return (-1).
 *
 * State 1: polls `IsWorkerThreadRunning(ctx->2B8)` - while still
 * running, stays (-1); once it stops, tears the whole thing down
 * (`DestroyWorkerThread(ctx)`, `FinishChampionLevelLoad(ctx)`, frees both
 * `ctx->5EC` and `ctx->5F0`, clears `ctx->5F0`, sets
 * `g_frameTimeNeedsReset`) and returns 0xA.
 *
 * Any other state value: stays (-1) - a plain default case, not a
 * fallthrough quirk (confirmed via disasm, matches m2c's own reading
 * here exactly).
 *
 * Confirmed via m2c (clean output, no M2C_ERROR spots) + full ground-
 * truth disasm cross-check - the only real correction needed was
 * `FlushTextureCacheEntry`'s true 4-arg call shape (m2c
 * guessed a 3-arg call dropping the live `size` register, consistent
 * with this project's own already-documented "canonical header reflects
 * the callee, not every real caller" situation for this exact function -
 * see game/FrontEndEntry.c's own top comment).
 *
 * NonMatching, 91.4% fuzzy match (280 bytes vs retail's real 276) -
 * fixed a real register-caching gap (retail re-reads `ctx->5EC` fresh
 * from memory after the allocation store instead of keeping the
 * `Z_Malloc` result live across it). Remaining gap: state 0's own
 * fallthrough into the shared "stay" (`-1`) return materializes that
 * value redundantly right after state 0's own body instead of deferring
 * to the one shared return point case 1 also uses - tried an if/else
 * restructure (2 variants, both regressed to worse diff counts/wrong
 * physical case ordering), reverted to this switch shape. Not chased
 * further.
 */
s32 TeardownChampionTexBindingCache(void *ctx_) {
    u8 *ctx = (u8 *) ctx_;

    switch (ctx[2]) {
    case 0: {
        u8 *src = *(u8 **) (ctx + 0x5F0);
        void *entry;

        ctx[0xE] = 0;
        *(void **) (ctx + 0x5EC) = Z_Malloc(0x68);
        entry = *(void **) (ctx + 0x5EC);

        if (entry == NULL) {
            Z_Free(*(void **) (ctx + 0x5F0));
            *(void **) (ctx + 0x5F0) = NULL;
            return 0xA;
        }

        memset(entry, 0, 0x68);
        {
            s32 offset = *(s32 *) (src + 4);
            FlushTextureCacheEntry(entry, src + offset, *(s32 *) (src + 8) - offset, 0);
        }
        ctx[2] = 1;
    }
        /* fallthrough - shared "stay" return below */
    default:
        return -1;

    case 1:
        if (IsWorkerThreadRunning((WorkerThreadBlock *) *(s32 *) (ctx + 0x2B8)) == 0) {
            DestroyWorkerThread(ctx);
            FinishChampionLevelLoad(ctx);
            Z_Free(*(void **) (ctx + 0x5EC));
            Z_Free(*(void **) (ctx + 0x5F0));
            *(void **) (ctx + 0x5F0) = NULL;
            g_frameTimeNeedsReset = 1;
            return 0xA;
        }
        return -1;
    }
}

/**
 * @note Address: 0x800A0870
 * @note Size: 0x2D4
 * @note Match: 72.56% (fuzzy)
 *
 * `g_championStateHandlers`'s own state 8 - Champion mode's real "results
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
 *   transcription slip) via `FlushTextureCacheEntry`, starts
 *   ambient sound channel 0x10, and advances to state 1.
 * - State 1/2/5: each is a 2-phase "wait out a timer, then track a decay
 *   toward zero until it drops below a threshold" gate on 3 different
 *   scratch-record float fields (`+0x40`/`+0x50`/`+0x60`) - real spring-
 *   decay math (`value = (value + dt) * 30.0f`, compared against
 *   a per-field threshold), advancing to state 2/3/6 respectively once
 *   its own field settles.
 * - State 3: calls `GetCoursePlanetIndex()` (0-arg, return value truncated into
 *   `SetScaleRecordType`'s own `u16` 2nd arg after adding 0x15) then
 *   `SetScaleRecordType` on the level's own "resolved course handle"
 *   (`ctx->85F4` - same field game/UpdateChampionCompletionPhase.c's own top comment
 *   already documents), advancing to state 4.
 * - State 4: polls `IsScaleRecordFinished(ctx->85F4)` every call; once it returns
 *   non-zero, advances to state 5.
 * - State 6: a 3rd, simpler `+0x70C` timer variant - once it crosses
 *   `1.5f`, advances to state 7.
 * - State 7: the SAME worker-thread teardown shape as
 *   game/TeardownChampionTexBindingCache.c's own state 1, plus one extra `SetScaleRecordType`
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
        GetCoursePlanetIndex();

        *(void **) (ctx + 0x5EC) = Z_Malloc(0x68);
        if (*(void **) (ctx + 0x5EC) == NULL) {
            Z_Free(*(void **) (ctx + 0x5F0));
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

            FlushTextureCacheEntry(newRec, rec + a, b - a, 0);
            FlushTextureCacheEntry(newRec + 0x18, rec + b, c - b, 0x430);
            FlushTextureCacheEntry(newRec + 0xC, rec + c, d - c, 0x430);
            FlushTextureCacheEntry(newRec + 0x24, rec + d, e - d, 0x430);
        }

        ctx[2] = 1;
        SetAmbientSoundChannel(0, 0x10);
        break;
    }

    case 1:
        if (*(f32 *) (ctx + 0x70C) >= 0.5f) {
            f32 v = (*(f32 *) (scratch + 0x40) + dt) * 30.0f;
            *(f32 *) (scratch + 0x40) = v;
            if (v >= 5.0f) {
                ctx[2] = 2;
            }
        } else {
            *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        }
        break;

    case 2: {
        f32 v = (*(f32 *) (scratch + 0x50) + dt) * 30.0f;
        *(f32 *) (scratch + 0x50) = v;
        if (v >= 33.0f) {
            ctx[2] = 3;
        }
        break;
    }

    case 3:
        SetScaleRecordType(*(ScaleRecord **) (ctx + 0x85F4), (u16) (GetCoursePlanetIndex() + 0x15), 0);
        ctx[2] = (u8) (ctx[2] + 1);
        break;

    case 4:
        if (IsScaleRecordFinished(*(ScaleRecord **) (ctx + 0x85F4)) != 0) {
            ctx[2] = (u8) (ctx[2] + 1);
        }
        break;

    case 5: {
        f32 v = (*(f32 *) (scratch + 0x60) + dt) * 30.0f;
        *(f32 *) (scratch + 0x60) = v;
        if (v >= 33.0f) {
            ctx[2] = 6;
            *(f32 *) (ctx + 0x70C) = 0.0f;
        }
        break;
    }

    case 6:
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) >= 1.5f) {
            ctx[2] = 7;
        }
        break;

    case 7:
        if (IsWorkerThreadRunning((WorkerThreadBlock *) *(s32 *) (ctx + 0x2B8)) == 0) {
            DestroyWorkerThread(ctx);
            FinishChampionLevelLoad(ctx);
            SetScaleRecordType(*(ScaleRecord **) (ctx + 0x85F4), 0, 0);
            Z_Free(*(void **) (ctx + 0x5EC));
            Z_Free(*(void **) (ctx + 0x5F0));
            *(void **) (ctx + 0x5F0) = NULL;
            g_frameTimeNeedsReset = 1;
            return 0xA;
        }
        break;
    }

    return -1;
}
