#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/MaybeDrawScrollingNameBannerPair.h"
#include "game/Message.h"
#include "game/DrawQuad.h"
#include "game/DrawEngineFlush.h"
#include "game/BindTextRenderState.h"
#include "game/GetLanguage.h"
#include "game/fn_800063B4.h"
#include "game/sweep/IsScaleRecordActive.h"
#include "game/fn_8009A59C.h"
#include "game/fn_800A5C34.h"
#include "game/fn_801397D0.h"
#include "game/ScaleRecord.h"
#include "game/fn_800A1BE0.h"
#include "game/GameStates_3.h"

extern u8 lbl_80173040[0x1F0]; /* real declaration, game/sweep_data/sweep_data_8016F3C0.c */
extern u8 lbl_80173230[0x150]; /* real neighbor .data object immediately after lbl_80173040 (game/sweep_data/sweep_data_8016F3C0.c) - this function's own per-rank s16 whole/fraction pair lives at this object's own +0x108, see this file's own top comment */
extern void *lbl_801661D0[30]; /* game/GameStates_3.c (rejoined out of the old sweep_data_80164714.c), 5 entries per language x 6 languages */
extern void *g_characterNameTable[6]; /* game/sweep_data/sweep_data_801696EC.c: one 20-entry per-language name-roster pointer per language */
extern f32 lbl_8029BDA0; /* real base for fn_801397D0's own sda21-addressed table arg (passed as an SDA-relative literal, not a real address-of) */
extern f32 lbl_8029EC08, lbl_8029EC0C, lbl_8029EC10, lbl_8029EC14, lbl_8029EC18;
extern f32 lbl_8029EC1C, lbl_8029EC20, lbl_8029EC24, lbl_8029EC28;
extern f32 lbl_8029EC2C, lbl_8029EC30, lbl_8029EC34, lbl_8029EC38;


/**
 * @note Address: 0x800A0318
 * @note Size: 0x444
 * @note Match: 64.75% (fuzzy)
 *
 * Called from LevelStateUpdate.c's own `ctx[0] == 8` draw case. Per the
 * data-side investigation already recorded in game/sweep_data/
 * sweep_data_80143640.c's own top comment: this draws an animated,
 * per-language SCROLLING NAME BANNER for 2 on-screen entities at once
 * (2 separate `GetLanguage()` -> `g_characterNameTable[lang][idx]` lookups,
 * each feeding its own `fn_8009A59C` scrolling-text draw call) - consistent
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
 * fields via `fn_800A5C34`/`DrawFloatUvRectQuad` depending on whether the +0x40
 * phase progress is still ramping. A 2nd phase (+0x50 progress) blends a
 * quad's rect (`lbl_80173040+0x1C0..0x1D4`) via 2 hermite-eased weights
 * from the still-undecompiled `fn_801397D0` (see game/HermiteBasis.c's own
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
 * fixed versus m2c's own raw output: (1) the FIRST `fn_801397D0` call site
 * passes a real 4th float argument (`f1`) that m2c missed entirely - it's
 * not freshly loaded, it's the SAME register still holding the +0x50
 * phase-progress value from the comparison 3 instructions earlier (the
 * same "value already in the right register" pattern documented elsewhere
 * in this project, e.g. game/fn_80088198.c); (2) `sp2C` (the 2nd Hermite
 * weight m2c referenced but never assigned) is `fn_801397D0`'s own 2nd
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
void MaybeDrawScrollingNameBannerPair(void *ctx) {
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
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeFlushChannelState();
    DrawQuad((TexturedRect *) lbl_80173040, 1);

    BindTextTexture(*(s32 *) (widget + 0x14));
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeFlushChannelState();

    /* BUG FIX: retail defers this read to right here (confirmed via
     * disasm: `lbz r25, 0x28(r31)` appears only after the 2 texture-bind/
     * quad blocks above, not at function entry) - kept live in a callee-
     * saved register (r25) for the rest of the function from this point
     * on, not read at the top before the null check. */
    rank2 = g_levelTransitionParams.players[1].id;

    progress = lbl_8029EC08 * *(f32 *) (widget + 0x40);
    if (progress < lbl_8029EC0C) {
        ratio = lbl_8029EC10 - (progress / lbl_8029EC0C);
        fn_800A5C34(lbl_80173040 + 0x10 + (g_levelTransitionParams.players[0].id * 0x18), lbl_8029EC10, lbl_8029EC14 * ratio);
        fn_800A5C34(lbl_80173040 + 0x10 + (rank2 * 0x18), lbl_8029EC10, lbl_8029EC18 * ratio);
    } else {
        DrawFloatUvRectQuad((FloatUvRect *) (lbl_80173040 + 0x10) + g_levelTransitionParams.players[0].id, lbl_8029EC10);
        DrawFloatUvRectQuad((FloatUvRect *) (lbl_80173040 + 0x10) + rank2, lbl_8029EC10);
    }

    progress = lbl_8029EC08 * *(f32 *) (widget + 0x50);
    if (progress > lbl_8029EC1C) {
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

        if (progress < lbl_8029EC20) {
            f32 weights[2];
            fn_801397D0(&lbl_8029BDA0, 6, weights, progress);
            if (weights[0] < lbl_8029EC24 || weights[1] < lbl_8029EC24) {
                /* real early-out: retail skips BindTextTexture/
                 * MaybeFlushChannelState/DrawFloatUvRectQuad entirely here, it
                 * does NOT fall through to an "unblended draw" - a real
                 * control-flow bug in the first m2c-derived draft, fixed. */
                skip = TRUE;
            } else {
                f32 x0 = *(f32 *) &box[0];
                f32 y0 = *(f32 *) &box[1];
                f32 x1 = *(f32 *) &box[2];
                f32 y1 = *(f32 *) &box[3];
                f32 midX = lbl_8029EC28 * (x0 + x1);
                f32 midY = lbl_8029EC28 * (y0 + y1);
                *(f32 *) &box[0] = (weights[0] * (x0 - midX)) + midX;
                *(f32 *) &box[2] = (weights[0] * (x1 - midX)) + midX;
                *(f32 *) &box[1] = (weights[1] * (y0 - midY)) + midY;
                *(f32 *) &box[3] = (weights[1] * (y1 - midY)) + midY;
            }
        }
        if (!skip) {
            BindTextTexture(*(s32 *) (widget + 0x20));
            MaybeFlushChannelState();
            DrawFloatUvRectQuad((FloatUvRect *) box, lbl_8029EC10);
        }
    }

    progress = lbl_8029EC08 * *(f32 *) (widget + 0x60);
    if (progress > lbl_8029EC1C) {
        /* pair[0]/pair[1] is a SEPARATE local 2-float struct (real value,
         * real constant) passed BY POINTER as fn_8009A59C's own 1st arg -
         * NOT the `weights` output of fn_801397D0 (a first-cut bug, fixed;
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
        MaybeBindTextRenderState();
        fn_801397D0(&lbl_8029BDA0, 6, weights, progress);

        aHalf = *(s16 *) (lbl_80173230 + 0x108 + rank1 * 4);
        bHalf = *(s16 *) (lbl_80173230 + 0x10A + rank1 * 4);
        sum = aHalf + bHalf;
        pair[0] = (f32) sum;
        pair[1] = lbl_8029EC2C;
        lang = GetLanguage(sum);
        aHalf = *(s16 *) (lbl_80173230 + 0x108 + rank1 * 4);
        fn_8009A59C(pair, *(s32 *) ((u8 *) g_characterNameTable[lang] + rank1 * 4), -1, lang,
                    lbl_8029EC30 * weights[0], (f32) aHalf, lbl_8029EC34, lbl_8029EC38);

        aHalf = *(s16 *) (lbl_80173230 + 0x108 + rank2 * 4);
        bHalf = *(s16 *) (lbl_80173230 + 0x10A + rank2 * 4);
        sum = aHalf + bHalf;
        pair[0] = (f32) sum;
        pair[1] = lbl_8029EC2C;
        lang = GetLanguage(sum);
        aHalf = *(s16 *) (lbl_80173230 + 0x108 + rank2 * 4);
        fn_8009A59C(pair, *(s32 *) ((u8 *) g_characterNameTable[lang] + rank2 * 4), -1, lang,
                    lbl_8029EC30 * weights[0], (f32) aHalf, lbl_8029EC34, lbl_8029EC38);
    }

    if (IsScaleRecordActive(*(ScaleRecord **) (c + 0x85F4)) != 0) {
        s32 idx = fn_800063B4();
        s32 lang1 = GetLanguage(idx);
        /* lbl_80166248 is a per-language byte table read as [lang][5-byte row]:
         * GetLanguage ignores its arg and returns g_gameSettings.language (0-5),
         * and fn_800063B4() is a small column selector (0-4, from g_levelData's
         * byte @+0x85f0). This picks the idx-th byte of the current language's
         * 5-byte row. The u32[44] (176-byte) declaration is a m2c default - the
         * 5-byte row stride is misaligned with the 4-byte u32 boundary, so only
         * the first 30 bytes ([6][5]) are consumed here; the trailing float-like
         * words are not read by this access. */
        u8 byteVal = *((u8 *) &lbl_80166248 + lang1 * 5 + idx);
        s32 lang2 = GetLanguage(0); /* real 2nd GetLanguage() call's arg is a leftover register value - the header confirms its own arg is genuinely unused, so this is semantically equivalent */
        fn_800A1BE0(*(ScaleRecord **) (c + 0x85F4), widget + 0x24,
                    (s32) lbl_801661D0[lang2 * 5 + idx], byteVal, lbl_8029EC10);
    }
}
