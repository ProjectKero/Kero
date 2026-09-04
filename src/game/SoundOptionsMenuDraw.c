#include <dolphin/types.h>
#include "game/GameSettings.h"
#include "game/OptionsMenu.h"
#include "game/Message.h"
#include "game/UIMessageUpdate.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawGradientQuad.h"
#include "game/DrawQuad.h"

typedef struct TexturedRect {
    s16 x0, y0, x1, y1;
    s16 u0, v0, u1, v1;
} TexturedRect;

/* Real signature confirmed via game/DrawTiledScrollBackground.c's own
 * landed body - no header exists yet for it (this is its first real
 * caller found project-wide), so re-declared locally like every other
 * file-local dependency in this cluster. */
extern void MaybeDrawTiledScrollBackground(TexturedRect *uv, s16 depth, s32 span, s32 tileW, s32 tileH);

/* g_hubTransitionHandlers (.data:0x80166658, size 0x1D0, see
 * game/HubTransition.c/game/LanguageSelectMenuDraw.c) is immediately
 * followed by a SEPARATE, much bigger real symbol (`lbl_80166828`, size
 * 0x3CC - see game/DrawBootSplashBackground.c's own comment). Every
 * offset this function uses (0x1E0 upward) actually lands inside THAT
 * blob, not g_hubTransitionHandlers itself (0x1E0 - 0x1D0 = 0x10, and the
 * highest offset touched here, 0x598, is 0x3C8 into lbl_80166828 - just
 * inside its declared 0x3CC size, with zero overflow, a real confirming
 * boundary check). Kept addressed via g_hubTransitionHandlers + a raw
 * offset anyway (m2c's own raw resolution, not independently corrected
 * yet) since this function isn't byte-matched and either base compiles to
 * the identical final address - flagged here so a future pass rebases
 * these onto lbl_80166828 + (offset-0x1D0) directly. This confirms
 * lbl_80166828 is a single large shared UI TexturedRect atlas used by
 * MaybeDrawBootSplashBackground (entry 0), MaybeDrawSoundOptionsMenu
 * (this function, entries starting at +0x10), and presumably other
 * hub-phase draw routines not yet found. */
extern u8 g_hubTransitionHandlers[0x1D0 + 0x3CC];

/* Per-language 4-row help-text table, CONFIRMED via a direct read of the
 * actual retail DOL bytes (resolving each u32 as a .rodata string pointer,
 * not guessed from code shape): each row is {messageTextPtr, sliderLabelPtr
 * or 0}. The 4 rows are, in `menuState->cursor` order: row 0 = the
 * Stereo/Mono toggle's help text (2nd field always 0 - no slider), row 1 =
 * BGM-volume help text (2nd field = a shared "Low <arrows> High"-style
 * slider-label string), row 2 = SFX-volume help text (2nd field = the SAME
 * slider-label pointer as row 1 - confirmed byte-identical address, not
 * just similar text), row 3 = Rumble On/Off help text (2nd field always 0).
 * This also corrects the array's own declared size: was wrongly `[5][2]`
 * (40 bytes) - the real retail stride between consecutive per-language
 * tables is 0x20 (32 bytes = 4 rows), confirmed by reading all 5 language
 * blocks back-to-back as one contiguous 0xA0-byte region with zero gaps or
 * overlaps. `menuState->cursor` only ever reaches 0-3 in practice (4 real
 * menu rows), so the old oversized declaration never caused a visible
 * runtime defect, just an inaccurate documented shape.
 * `g_gameSettings.language` selects which of these 5 tables to read
 * (values 1-5, matching this project's confirmed EFIGS language order -
 * English/Spanish/French/German/Italian, confirmed by reading each row 0
 * string's actual language: "Switch between Stereo and Mono" / "Elegir
 * entre mono y estereo" / "Controler entre stereo/mono" / "Stereo/Mono
 * waehlen" / "Scegli stereo o mono" (accents omitted here, plain-ASCII
 * transliteration only - the real retail strings do use accented
 * characters); language 0 reads none of them,
 * matching MaybeHubTransitionEntry's own default-language bootstrap
 * writing 1, never 0). */
extern u32 lbl_80169E70[4][2]; /* English */
extern u32 lbl_80169E90[4][2]; /* Spanish */
extern u32 lbl_80169EB0[4][2]; /* French */
extern u32 lbl_80169ED0[4][2]; /* German */
extern u32 lbl_80169EF0[4][2]; /* Italian */

extern f32 lbl_8029CBD0; /* shared X position for the 2-line help text below */
extern f32 lbl_8029CBD4; /* line-1 Y position */
extern f32 lbl_8029CBDC; /* line-2 Y position */
extern f32 g_menuCursorScaleMax; /* shared "highlighted" animation target, see game/LanguageSelectMenu.c's own comment */

/* Real names/signatures confirmed via game/DrawOffsetQuad.c's own landed
 * bodies - both were previously declared with a bogus, unused 4th
 * "selectMask" argument (this file's own `((a-b)|(b-a))>>31` equality-mask
 * idiom is still real and still feeds the 3rd "offset" argument at every
 * call site below; it's the extra trailing arg that direct disasm shows
 * the real functions never read). DrawQuadOffsetY offsets the rect's y0/y1
 * only; DrawQuadOffsetX offsets x0/x1 only - both leave u/v untouched. */
extern void DrawQuadOffsetY(TexturedRect *rect, s32 depth, s32 offset);
extern void DrawQuadOffsetX(TexturedRect *rect, s32 depth, s32 offset);
/* fn_800A5A48 (same address, 0x800A5A48, as the already-landed DrawQuad)
 * was m2c's initial 3-arg guess (rect/depth/selectMask) for what turned
 * out to be plain DrawQuad's confirmed 2-arg shape at every call site
 * here - a spurious trailing selection-mask register left live from the
 * preceding computation, the same dead-register class fixed above for
 * DrawQuadOffsetY/DrawQuadOffsetX and below for
 * MaybeDrawFullscreenGradientQuad's calls. No standalone declaration
 * needed; game/DrawQuad.h's real prototype is used directly instead. */
/* Real name/signature confirmed via game/DrawOffsetQuad.c's own landed
 * body - offsets the rect's position by (x,y), u/v untouched. Used here
 * for the Controller Type row's 6 small per-choice decoration icons. */
extern void DrawQuadOffsetXY(TexturedRect *rect, s32 depth, s16 x, s16 y);
/* Real name/signature confirmed via game/DrawTextGlyphs.c's own landed
 * body - a float-coordinate LayoutText-based text draw. The "constant
 * 0x12" 3rd argument both call sites below pass is a genuinely dead
 * argument (retail clobbers it before ever reading it) - dropped here to
 * match the real 5-argument (color, text, x, y, scale) shape. */
extern void DrawTextGlyphs(u32 color, char *text, f32 x, f32 y, f32 scale);

/**
 * @note Address: 0x80022DEC
 * @note Size: 0x718
 *
 * Real Options-menu DRAW routine, paired with the already-landed input
 * handler MaybeUpdateSoundOptionsMenu (game/OptionsMenu.c - see that
 * file's own header comment for the full reachability writeup). Confirmed
 * via a clean m2c decompile (tools/m2c) run directly against the retail
 * DOL's raw disasm - zero decompilation errors, every callee already a
 * real, previously-landed function except the 4 new ones declared above,
 * all now independently landed too - DrawQuadOffsetY/DrawQuadOffsetX/
 * DrawQuadOffsetXY (game/DrawOffsetQuad.c) and DrawTextGlyphs (game/
 * DrawTextGlyphs.c) - the apparent 5th, fn_800A5A48, turned out to be an
 * m2c mis-guess for the already-landed DrawQuad - see that declaration
 * block's own comment above.
 *
 * Draws, in order: the shared gradient background + Options-menu texture
 * (via `item`'s own +0x98 texture-cache-index field - see
 * game/OptionsMenu.h's own writeup connecting this to
 * MaybeHubTransitionEntry's title%s.cat load), a scrolling tiled
 * background pattern, the 5 row-highlight boxes (Sound/BGM/SE/toggle/
 * Controller Type - `menuState->cursor` selects which one), the BGM/SE
 * volume sliders (2-choice highlight per menuState->cursor == 1/2), the
 * Stereo/Mono 2-button row, the toggle row, and the Controller Type
 * 3-button row - all using the same "compute a -1/0 selection mask via
 * `((a-b)|(b-a))>>31`, feed it as a signed array-index bias" idiom
 * throughout (kept verbatim below, not rewritten as if/switch, per this
 * project's own established rule against changing a confirmed retail
 * bit-trick shape without evidence - see kero_undecompiled_leads memory's
 * "switch is not equivalent to ternary" gotcha, same class of risk). If
 * `menuState->cursor == 4` (Controller Type row), draws 6 extra decoration
 * quads instead of the per-language help text; otherwise looks up a
 * 2-line help string for the current row from one of 5 per-language
 * tables (g_gameSettings.language selects English/Spanish/French/German/
 * Italian) and draws up to 2 lines via DrawTextGlyphs.
 *
 * NonMatching, real logic/call-order/globals confirmed via m2c against
 * ground-truth disasm; several call sites needed real-signature
 * correction from m2c's raw guess (MaybeDrawFullscreenGradientQuad's own
 * confirmed 2-arg shape - m2c merged 2 extra dead/reused registers into a
 * bogus 4-arg guess; DrawQuad's own confirmed 2-arg shape - m2c attached
 * spurious trailing selection-mask registers left live from the
 * immediately preceding computation at several call sites, the same
 * dead-register class this project has hit many times before). Not yet
 * raw_bytes_match-diffed.
 */
void MaybeDrawSoundOptionsMenu(OptionsMenuState *menuState) {
    u8 *atlas = g_hubTransitionHandlers + 0x1E0;
    s32 i;
    s32 offset;
    u32 helpLine0;
    u32 helpLine1;

    MaybeDrawFullscreenGradientQuad(0xA1D8E1FF, 0x33A5CBFF);
    BindTextTexture(menuState->bgTextureCacheIndex);
    MaybeSetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeFlushChannelState();

    MaybeDrawTiledScrollBackground((TexturedRect *) atlas, 1, menuState->scrollPhase, 0x80, 0x40);
    DrawQuad((TexturedRect *) (atlas + 0x10), 1);

    offset = 0;
    for (i = 0; i < 5; i++) {
        u8 cursor = menuState->cursor;
        s32 selectMask = (s32) ~((cursor - i) | (i - cursor)) >> 0x1F;
        DrawQuadOffsetY((TexturedRect *) (atlas + (selectMask + 0x25) * 0x10), 0x708, offset);
        offset += 0x30;
    }

    DrawQuad((TexturedRect *) (atlas + 0x40), 0x640);
    DrawQuad((TexturedRect *) (atlas + 0x50), 0x640);
    DrawQuad((TexturedRect *) (atlas + 0x60), 0x640);
    DrawQuad((TexturedRect *) (atlas + 0x70), 0x640);
    DrawQuad((TexturedRect *) (atlas + 0x80), 0x640);

    {
        s32 stereoMono = menuState->stereoMono;
        s32 isSet = (s32) (-(s32) stereoMono | stereoMono) >> 0x1F;
        s32 isClear = -((menuState->stereoMono == 0) & 1);
        DrawQuadOffsetX((TexturedRect *) (atlas + (isSet + 0x27) * 0x10), 0x708, 0);
        DrawQuadOffsetX((TexturedRect *) (atlas + (isClear + 0x27) * 0x10), 0x708, 0x80);
        DrawQuad((TexturedRect *) (atlas + (isSet + 0xE) * 0x10), 0x640);
        DrawQuad((TexturedRect *) (atlas + (isClear + 0x10) * 0x10), 0x640);
    }

    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeFlushChannelState();

    {
        u8 cursor = menuState->cursor;
        s32 isRow1 = (s32) ~((cursor - 1) | (1 - cursor)) >> 0x1F;
        DrawQuad((TexturedRect *) (atlas + (isRow1 + 0xA) * 0x10), 0x708);
    }
    {
        u8 cursor = menuState->cursor;
        s32 isRow2 = (s32) ~((cursor - 2) | (2 - cursor)) >> 0x1F;
        DrawQuad((TexturedRect *) (atlas + (isRow2 + 0xC) * 0x10), 0x708);
    }

    offset = 0;
    for (i = 0; i < 4; i++) {
        u8 bgmVolume = menuState->bgmVolume;
        u8 seVolume = menuState->seVolume;
        s32 bgmMask = (s32) ~((i - bgmVolume) | (bgmVolume - i)) >> 0x1F;
        s32 seMask = (s32) ~((i - seVolume) | (seVolume - i)) >> 0x1F;
        DrawQuadOffsetX((TexturedRect *) (atlas + (bgmMask + 0x12) * 0x10), 0x640, offset);
        DrawQuadOffsetX((TexturedRect *) (atlas + (seMask + 0x14) * 0x10), 0x640, offset);
        offset += 0x43;
    }

    {
        s32 toggle28 = menuState->toggle28;
        s32 isSet = (s32) (-(s32) toggle28 | toggle28) >> 0x1F;
        s32 isClear = -((menuState->toggle28 == 0) & 1);
        DrawQuadOffsetX((TexturedRect *) (atlas + (isSet + 0x29) * 0x10), 0x708, 0);
        DrawQuadOffsetX((TexturedRect *) (atlas + (isClear + 0x29) * 0x10), 0x708, 0x80);
        DrawQuad((TexturedRect *) (atlas + (isSet + 0x16) * 0x10), 0x640);
        DrawQuad((TexturedRect *) (atlas + (isClear + 0x18) * 0x10), 0x640);
    }

    {
        u8 controllerType = menuState->controllerType;
        s32 isA = -((controllerType == 0) & 1);
        s32 isB = (s32) ~((controllerType - 1) | (1 - controllerType)) >> 0x1F;
        s32 isC = (s32) ~((controllerType - 2) | (2 - controllerType)) >> 0x1F;

        DrawQuadOffsetX((TexturedRect *) (atlas + (isA + 0x2B) * 0x10), 0x708, 0);
        DrawQuadOffsetX((TexturedRect *) (atlas + (isB + 0x2B) * 0x10), 0x708, 0x56);
        DrawQuadOffsetX((TexturedRect *) (atlas + (isC + 0x2B) * 0x10), 0x708, 0xAC);
        DrawQuad((TexturedRect *) (atlas + (isA + 0x1A) * 0x10), 0x708);
        DrawQuad((TexturedRect *) (atlas + (isB + 0x1C) * 0x10), 0x708);
        DrawQuad((TexturedRect *) (atlas + (isC + 0x1E) * 0x10), 0x708);
    }

    DrawQuad((TexturedRect *) (atlas + 0x2C0), 0x708);
    DrawQuad((TexturedRect *) (atlas + 0x2D0), 0x708);
    DrawQuad((TexturedRect *) (atlas + 0x220), 0x708);
    DrawQuad((TexturedRect *) (atlas + 0x230), 0x708);

    if (menuState->cursor == 4) {
        /* Controller Type row: draw 6 small per-choice decoration quads
         * (icons?) instead of the per-language help text below. */
        u8 *iconIndices = atlas + 0x570 + menuState->controllerType * 6;
        s16 *positions = (s16 *) (atlas + 0x584);

        DrawQuad((TexturedRect *) (atlas + 0x2E0), 0x640);
        DrawQuad((TexturedRect *) (atlas + 0x2F0), 0x640);
        DrawQuad((TexturedRect *) (atlas + 0x300), 0x640);

        for (i = 0; i < 6; i++) {
            DrawQuadOffsetXY((TexturedRect *) (atlas + 0x4F0 + iconIndices[i] * 0x10), 0x640,
                positions[i * 2], positions[i * 2 + 1]);
        }
        return;
    }

    helpLine0 = 0;
    helpLine1 = 0;
    SetFontAtlas(0);

    switch (g_gameSettings.language) {
    case 1:
        helpLine0 = lbl_80169E70[menuState->cursor][0];
        helpLine1 = lbl_80169E70[menuState->cursor][1];
        break;
    case 2:
        helpLine0 = lbl_80169E90[menuState->cursor][0];
        helpLine1 = lbl_80169E90[menuState->cursor][1];
        break;
    case 3:
        helpLine0 = lbl_80169EB0[menuState->cursor][0];
        helpLine1 = lbl_80169EB0[menuState->cursor][1];
        break;
    case 4:
        helpLine0 = lbl_80169ED0[menuState->cursor][0];
        helpLine1 = lbl_80169ED0[menuState->cursor][1];
        break;
    case 5:
        helpLine0 = lbl_80169EF0[menuState->cursor][0];
        helpLine1 = lbl_80169EF0[menuState->cursor][1];
        break;
    }

    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);

    if (helpLine0 != 0) {
        DrawTextGlyphs(0x1E6173FF, (char *) helpLine0, lbl_8029CBD0, lbl_8029CBD4, g_menuCursorScaleMax);
    }
    if (helpLine1 != 0) {
        DrawTextGlyphs(0x1E6173FF, (char *) helpLine1, lbl_8029CBD0, lbl_8029CBDC, g_menuCursorScaleMax);
    }
}
