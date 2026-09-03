#include <dolphin/types.h>
#include "game/game.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/LanguageMenu.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawGradientQuad.h"

/* Fundamental UI quad primitive, see game/DrawQuad.c. */
typedef struct TexturedRect {
    s16 x0, y0, x1, y1;
    s16 u0, v0, u1, v1;
} TexturedRect;
extern void DrawColoredQuad(TexturedRect *rect, s16 depth, u8 r, u8 g, u8 b, u8 a);

extern s32 DrawText(u8 *text, s32 colorArg, void *unused, f32 scale, f32 centerX, f32 y);

/* g_languagePreviewStrings: real EFIGS preview-sentence table, .data:0x8016A340
 * (see game/LanguageSelectMenu.c/game/DrawText.c's own comments - only
 * slots 0/1 are ever reachable from this shipped build's selector). */
extern u8 *g_languagePreviewStrings[5];

extern f32 g_menuCursorScaleMax;

/* Shared message/UI GX-state blob (.bss/.data:0x8029A810, 0x1420 bytes,
 * already used this way by MaybeSetChannelParams/RenderEngine.c - see
 * those files' own comments). This function reaches into 2 sub-regions
 * whose exact field layout isn't independently confirmed yet: a small
 * struct at +0x1D0 (dereferenced twice more, ending in a single byte
 * write) and a 10-entry array of unidentified purpose passed to
 * fn_8013069C. */
extern u8 lbl_8029A810[0x1420];
/* real 1-arg signature CONFIRMED via ground-truth disasm of both this
 * function's own 2 call sites (0x80023574/0x8002357C) and the callee's own
 * body (game/DrawEngineFlush.c's landed fn_8013069C, real address
 * 0x8013069C): the callee only ever reads r3 (`list`) - internally doing
 * `mr r4,r3` itself for its own use - and neither real call site here
 * loads r4 with anything meaningful before the `bl`; the first call's r4
 * is just `sub` left over from the immediately-preceding unrelated
 * `stb r0,5(r4)` write, and the second call doesn't touch r4 at all. What
 * was previously guessed as a real 2nd argument is dead-register noise,
 * the same K&R-dead-register shape this project has hit before (see
 * kero_no_kr_functions memory) - not a real parameter. */
extern void fn_8013069C(void *list);

/* Real render-state-reset-and-draw primitive, landed in
 * game/DrawGradientQuad.c - see that file's own comment. Declared in
 * game/DrawGradientQuad.h. */

/* Real text-specific render-state prep, landed in
 * game/BindTextRenderState.c - see that file's own comment. */
extern void MaybeBindTextRenderState(void);

/* g_hubTransitionHandlers: already-landed 10-entry function-pointer table
 * (see game/HubTransition.c) at .data:0x80166658, but its real declared
 * size (0x1D0, confirmed via symbols.txt) is much larger than the 0x28-byte
 * handler array alone - this function reaches into the SAME symbol's later
 * bytes (offsets 0x110-0x1C0) as a run of TexturedRect entries (real
 * relocations confirmed via disasm, not m2c guessing - see this file's own
 * investigation notes).
 *
 * CONFIRMED via direct DOL byte read (base 0x80166658, offsets 0x110-0x1C0,
 * 11 consecutive 16-byte entries decoded as 8 big-endian s16 each): every
 * entry decodes as sane {x0,y0,x1,y1} screen coordinates (e.g. 0x110 =
 * {202,46,442,94}, well within a 640x480 frame) followed by {u0,v0,u1,v1}
 * texture coords in a 0-16384 fixed-point range (16384 = 1.0, e.g. 8192 =
 * 0.5, 4096 = 0.25) - this exactly matches the already-declared
 * TexturedRect{s16 x0,y0,x1,y1,u0,v0,u1,v1} layout byte-for-byte, so the
 * sub-layout guess is fully confirmed, not just plausible. The 2 bgRects
 * entries (0x110/0x120) share the identical {202,46,442,94} position and
 * differ only in their U half (0-7680 vs 7680-15360 of a shared atlas
 * strip), consistent with an overlaid highlight-crossfade rather than 2
 * side-by-side boxes. Real per-offset NAMES (which specific quad each of
 * the 11 entries is) still aren't independently confirmed beyond what the
 * call sites below already establish. Byte offsets from the blob's base
 * kept as the addressing scheme, matching real disasm. */
extern u8 g_hubTransitionHandlers[0x1D0];

extern f32 lbl_8029CBE8;
extern f32 lbl_8029CBEC;
extern f32 lbl_8029CBF0;
extern f32 lbl_8029CBF4;
extern f32 lbl_8029CBF8;

/**
 * @note Address: 0x80023504
 * @note Size: 0x2E4
 *
 * Real GX draw routine for the boot sequence's 2-way highlight-toggle menu
 * widget (see game/LanguageSelectMenu.c's UpdateLanguageSelectMenu, which
 * shares this same struct shape) - draws 2 background boxes with an
 * animated highlight color driven by the menu state's per-choice scale
 * values (offsets 4/8), a 3rd "selection indicator" quad (all-white while
 * `cursor` is the -1 not-yet-set sentinel, otherwise white with an
 * animated alpha on the selected side), 3 decoration quads, and - once a
 * choice is highlighted - a live preview of that language's sample string
 * via g_languagePreviewStrings[cursor]. Named by analogy to the
 * immediately-preceding, similarly-shaped MaybeDrawSoundOptionsMenu (real
 * address 0x80022DEC, ends exactly where this one starts - not yet landed
 * itself). `menuState`'s offset-4/8/0x18/1 fields match
 * UpdateLanguageSelectMenu's own struct exactly (this is very likely the
 * SAME 2-choice-highlight widget shared by other boot-sequence screens
 * too, not language-select-exclusive - not independently confirmed).
 *
 * NOT YET BYTE-MATCHED: fn_8013069C and the exact g_hubTransitionHandlers/
 * lbl_8029A810 sub-layouts are reconstructed from m2c's inference rather
 * than independent disasm confirmation - DrawColoredQuad's r/g/b/a args in
 * particular were reconstructed from a single merged m2c value (0xFF/0xFF/
 * 0xFF/computed, matching an "opaque white box, animated alpha" reading of
 * the visual behavior) since m2c collapsed the 4 separate byte-arg
 * registers into one expression, a known m2c call-arg-merging artifact
 * this project has hit before. MaybeDrawFullscreenGradientQuad and
 * MaybeBindTextRenderState (both called below) ARE independently disasm-
 * confirmed - see their own files.
 */
void MaybeDrawLanguageSelectMenu(void *renderCtx, LanguageMenuState *menuState) {
    s8 cursor = (s8) menuState->cursor;
    u8 *blobPtr;
    u8 *sub;
    TexturedRect *bgRects;
    TexturedRect *choiceRects;
    s32 i;

    MaybeDrawFullscreenGradientQuad(0xFF, 0xFF);
    BindTextTexture(*(s32 *) ((u8 *) renderCtx + 8));

    blobPtr = *(u8 **) (lbl_8029A810 + 0x1D0); /* RenderState.drawItemList (include/game/UIMessageUpdate.h) - kept as a raw cast here since, unlike that struct's other users, this function genuinely dereferences it as a pointer (the struct field is deliberately s32 there) */
    sub = *(u8 **) (blobPtr + 0x20);
    sub[5] = 0;
    fn_8013069C(NULL);
    fn_8013069C(blobPtr);

    MaybeSetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    MaybeSetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    MaybeSetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    MaybeSetChannelParams(0, 9, 0, 1);
    MaybeSetChannelParams(2, 9, 0, 1);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
    MaybeFlushChannelState();

    bgRects = (TexturedRect *) (g_hubTransitionHandlers + 0x110);
    choiceRects = (TexturedRect *) (g_hubTransitionHandlers + 0x170);

    for (i = 0; i < 2; i++) {
        f32 scale = (&menuState->scale0)[i];

        DrawColoredQuad(&bgRects[i], 0x64, 0xFF, 0xFF, 0xFF, (u8) (s32) (lbl_8029CBE8 * scale));
        DrawColoredQuad(&choiceRects[i], 0x64, 0xFF, 0xFF, 0xFF, (u8) (s32) ((lbl_8029CBF0 * scale) + lbl_8029CBEC));

        if (cursor == -1) {
            DrawColoredQuad((TexturedRect *) (g_hubTransitionHandlers + 0x130 + i * 0x20), 1, 0xFF, 0xFF, 0xFF, 0xFF);
        } else {
            u8 alpha = 0xFF;
            if (i == cursor) {
                alpha = (u8) (s32) (lbl_8029CBE8 * menuState->highlightScale);
            }
            DrawColoredQuad((TexturedRect *) (g_hubTransitionHandlers + 0x130 + ((2 * i + (i != cursor)) * 0x10)), 1, 0xFF, 0xFF, 0xFF, alpha);
        }
    }

    DrawColoredQuad((TexturedRect *) (g_hubTransitionHandlers + 0x190), 0x64, 0xFF, 0xFF, 0xFF, 0xFF);
    DrawColoredQuad((TexturedRect *) (g_hubTransitionHandlers + 0x1A0), 0x64, 0xFF, 0xFF, 0xFF, 0xFF);
    DrawColoredQuad((TexturedRect *) (g_hubTransitionHandlers + 0x1B0), 0x64, 0xFF, 0xFF, 0xFF, 0xFF);

    if (cursor != -1) {
        SetFontAtlas(0);
        MaybeBindTextRenderState();
        DrawText(g_languagePreviewStrings[cursor], 0xFFFF, g_languagePreviewStrings, g_menuCursorScaleMax, lbl_8029CBF4, lbl_8029CBF8);
    }
}
