#include <dolphin/types.h>
#include "game/Message.h"
#include "game/LayoutTextLine.h"
#include "game/RenderPipelineState.h"
#include "game/MessageChannelParams.h"
#include "game/DrawEngineFlush.h"
#include "game/TevStageSetters.h"
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/MaybeInitTextRenderState.h"
#include "game/MaybeUpdateTextScrollTimer.h"

extern FontAtlasContext *g_activeFontAtlas;

/* Real per-message queue entry this cluster's `msgTablePtr` field walks:
 * a flat array of fixed 0xC-byte records (no explicit link pointer - the
 * "next" record is simply `this + 1`). `startTick`==9999 is the real
 * end-of-queue sentinel; otherwise `startTick`/`endTick` are the elapsed-
 * tick window (against TextWindowState.elapsedTicks below) during which
 * this entry's line(s) should be laid out and drawn. `line2` is NULL for
 * a single-line entry. Confirmed via MaybeUpdateTextScrollTimer's own
 * disasm (0x0/0x2/0x4/0x8 reads, `+0xC` advance-to-next-entry store). */
typedef struct TextScrollEntry {
    u16 startTick;
    u16 endTick;
    u8 *line1;
    u8 *line2;
} TextScrollEntry;

/* Real 0x334-byte text-window state object - the SAME struct
 * game/CreateTextWindow.c's own (locally-declared, not shared)
 * TextWindowState allocates/zeroes and stores its `a`/`b`/`c`/`d` box
 * args and `msgTablePtr` into; this is a fuller field breakdown of that
 * same object, derived from this cluster's own disasm (offsets and total
 * size both independently confirmed - the 2 GlyphMetric[64]+DrawGlyphParams
 * regions below account for the object's full real size with zero
 * unexplained padding anywhere).
 *
 * `a`/`c` are the 2 lines' own Y draw positions, `b`/`d` are the 2 lines'
 * own box widths (used only to compute their per-line horizontal
 * centering offset, `line1CenterOffset`/`line2CenterOffset` below) -
 * confirmed via MaybeUpdateTextScrollTimer's `(boxWidth - measuredWidth)
 * / 2` computation and this cluster's own MaybeDrawGlyphQuads argument
 * order (fx=centerOffset, fy=a/c). */
typedef struct TextWindowState {
    FontAtlasContext *atlas;         /* 0x0: same object SetTextWindowBuffer's `*arg0 = SetFontAtlas(...)` writes here */
    s32 elapsedTicks;                /* 0x4: snapshot of frameCopyPendingPtr's own +0x8 tick field, refreshed every MaybeUpdateTextScrollTimer call */
    TextScrollEntry *msgTablePtr;    /* 0x8: cursor into the active message's TextScrollEntry queue - same field CreateTextWindow.c's own msgTablePtr initializes from lbl_802572A0 */
    u16 a;                           /* 0xC: line 1's Y draw position */
    u16 c;                           /* 0xE: line 2's Y draw position */
    u16 b;                           /* 0x10: line 1's box width (centering only) */
    u16 d;                           /* 0x12: line 2's box width (centering only) */
    s16 line1GlyphCount;             /* 0x14: LayoutTextLine's return value for line 1; also doubles as a "already laid out" latch */
    s16 line1CenterOffset;           /* 0x16: (b - measuredWidth) / 2 */
    GlyphMetric line1Glyphs[64];     /* 0x18 */
    DrawGlyphParams line1Params;     /* 0x198 */
    s16 line2GlyphCount;             /* 0x1A4 */
    s16 line2CenterOffset;           /* 0x1A6 */
    GlyphMetric line2Glyphs[64];     /* 0x1A8 */
    DrawGlyphParams line2Params;     /* 0x328, ends 0x334 */
} TextWindowState;

extern f32 lbl_8029F744; /* real z-depth-like constant this cluster passes as MaybeDrawGlyphQuads's own `fc` arg - same role as Message.c's own internal lbl_8029F3E0, different value */

/**
 * @note Address: 0x800CE8A0
 * @note Size: 0x1CC
 * @note Match: 85.98% (fuzzy)
 *
 * Binds the window's own font atlas (also making it the active atlas via
 * g_activeFontAtlas, matching DrawTextLine's own BindTextTexture(
 * g_activeFontAtlas->textureId) convention), sets up the alpha-compare/
 * blend RenderOption block and TEV channel/stage state this cluster's
 * text draws share, then draws each of the window's up-to-2 lines
 * (MaybeUpdateTextScrollTimer's own real output) via MaybeDrawGlyphQuads,
 * skipping a line whose glyph count is still 0 (not laid out this frame,
 * or a single-line message).
 *
 * NonMatching, 91/115 words identical (raw_bytes_match): both `(f32)`
 * s16->float conversions' own magic double bias constant compiles to
 * MWCC's own anonymous per-compile literal (`@12`/`@14` here) rather
 * than landing on retail's own real data symbols (lbl_8029F748 for the
 * signed conversions, matching MaybeUpdateTextScrollTimer's own use of
 * the exact same real constant) - the same accepted "anonymous compiler-
 * internal counter can't be forced to match from C source" residual
 * class already documented elsewhere in this project (MSL/printf_2.c,
 * game/DispatchNodeListByKind.c, TRK_MINNOW_DOLPHIN/.../msghndlr.c).
 */
void MaybeInitTextRenderState(s32 *textWindowArg) {
    TextWindowState *textWindow = (TextWindowState *) textWindowArg;

    BindTextTexture(-1);
    g_activeFontAtlas = textWindow->atlas;
    BindTextTexture((s32) textWindow->atlas->textureId);

    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 1);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 8);

    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, 2);
    SetChannelParams(0, 8, 1);
    SetChannelParams(2, 8, 1);
    SetTevOrder(0, 0, 0, 4);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);

    if (textWindow->line1GlyphCount > 0) {
        MaybeDrawGlyphQuads(textWindow->line1GlyphCount, textWindow->line1Glyphs, &textWindow->line1Params, -1,
                             (f32) textWindow->line1CenterOffset, (f32) textWindow->a, lbl_8029F744);
    }
    if (textWindow->line2GlyphCount > 0) {
        MaybeDrawGlyphQuads(textWindow->line2GlyphCount, textWindow->line2Glyphs, &textWindow->line2Params, -1,
                             (f32) textWindow->line2CenterOffset, (f32) textWindow->c, lbl_8029F744);
    }
}

/**
 * @note Address: 0x800CEA6C
 * @note Size: 0x188
 * @note Match: 83.92% (fuzzy)
 *
 * Drives a text window's message queue against a shared elapsed-tick
 * clock (`frameCopyPendingPtr`'s own +0x8 field, resnapshotted into
 * `elapsedTicks` every call). While `elapsedTicks < entry->startTick`,
 * both line counts are cleared and the entry isn't advanced (not time
 * yet). Once `elapsedTicks >= startTick`: if `elapsedTicks >=
 * entry->endTick` too (this entry's own display window has already
 * elapsed), `msgTablePtr` is advanced to the next fixed-size entry
 * (`this + 1`) and both counts cleared; otherwise, and only once
 * (line1GlyphCount/line2GlyphCount double as a "don't redo it" latch,
 * both 0 whenever a fresh entry hasn't been laid out yet), lays out the
 * entry's 1-2 lines via LayoutTextLine. `startTick`==9999 is a real
 * end-of-queue sentinel (both counts cleared, entry not advanced).
 *
 * NonMatching, 38/98 words identical (raw_bytes_match), all one root
 * cause: retail places the `elapsedTicks >= endTick` advance-block
 * out-of-line (a far branch past the whole "already laid out"/layout
 * tail, matching the `cror`-free single `bf lt` encoding), while this
 * compile places it inline right after the comparison (needing an extra
 * `cror eq,gt,eq` to synthesize the same `>=` test for a near branch,
 * +2 real words vs retail's 392-byte size) - tried both `<`/`>=`
 * spellings of the same condition, byte-identical result either way,
 * so this is a genuine block-placement choice MWCC makes on its own,
 * not reachable from source - same accepted class as
 * HubTransitionUpdate.c's own documented DrawOptionsBackground guard.
 * Downstream of that one placement choice, every register number
 * referencing the message-entry pointer/cached box-width shifts by one
 * (r29/r30 here vs retail's r30/r29) - a pure consequence of the extra
 * live range, not an independent bug.
 */
void MaybeUpdateTextScrollTimer(s32 *textWindowArg, s32 *frameCopyPendingPtr) {
    TextWindowState *textWindow = (TextWindowState *) textWindowArg;
    TextScrollEntry *entry = textWindow->msgTablePtr;
    s32 boxWidth;
    s32 width1;
    s32 width2;

    if (entry == NULL) {
        return;
    }

    textWindow->elapsedTicks = frameCopyPendingPtr[2];

    if (entry->startTick == 9999) {
        textWindow->line2GlyphCount = 0;
        textWindow->line1GlyphCount = 0;
        return;
    }

    if ((f32) textWindow->elapsedTicks < (f32) entry->startTick) {
        textWindow->line2GlyphCount = 0;
        textWindow->line1GlyphCount = 0;
        return;
    }

    if ((f32) textWindow->elapsedTicks >= (f32) entry->endTick) {
        textWindow->msgTablePtr = (TextScrollEntry *) ((u8 *) entry + 0xC);
        textWindow->line2GlyphCount = 0;
        textWindow->line1GlyphCount = 0;
        return;
    }

    if (textWindow->line1GlyphCount != 0 || textWindow->line2GlyphCount != 0) {
        return;
    }

    g_activeFontAtlas = textWindow->atlas;

    boxWidth = textWindow->b;
    textWindow->line1GlyphCount = (s16) LayoutTextLine(entry->line1, textWindow->line1Glyphs, &textWindow->line1Params, &width1);
    textWindow->line1CenterOffset = (s16) ((boxWidth - width1) / 2);

    if (entry->line2 != NULL) {
        boxWidth = textWindow->d;
        textWindow->line2GlyphCount = (s16) LayoutTextLine(entry->line2, textWindow->line2Glyphs, &textWindow->line2Params, &width2);
        textWindow->line2CenterOffset = (s16) ((boxWidth - width2) / 2);
    }
}
