#include <dolphin/types.h>
#include "game/GameSettings.h"
#include "game/OptionsMenu.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawGradientQuad.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawTextGlyphs.h"
#include "game/DrawTiledScrollBackground.h"

/* Real signature confirmed via game/DrawTiledScrollBackground.c's own
 * landed body - no header exists yet for it (this is its first real
 * caller found project-wide), so re-declared locally like every other
 * file-local dependency in this cluster. */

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
/* Real name/signature confirmed via game/DrawTextGlyphs.c's own landed
 * body - a float-coordinate LayoutText-based text draw. The "constant
 * 0x12" 3rd argument both call sites below pass is a genuinely dead
 * argument (retail clobbers it before ever reading it) - dropped here to
 * match the real 5-argument (color, text, x, y, scale) shape. */

/**
 * @note Address: 0x80022DEC
 * @note Size: 0x718
 * @note Match: 77.24% (fuzzy)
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
 * dead-register class this project has hit many times before).
 *
 * UPDATED - first real byte-level (raw_bytes_match/diff_symbol) pass done.
 * Call sequence is now confirmed 100% correct (all 50 `bl` targets, in
 * order, byte-for-byte identical relocations vs retail - verified via a
 * direct relocation-table walk, not just objdiff-cli's display). 3 real
 * bugs found and fixed:
 * (1) OptionsMenuState.scrollPhase was s16, compiling to `lha`; retail's
 *     real load is `lhz` (zero-extend) - now u16 (see include/game/
 *     OptionsMenu.h), matching HubItem.scrollPhase's already-correct type.
 * (2) The controller-icon block's iconIndices/positions/icon-quad-base
 *     offsets (0x570/0x584/0x4F0) were wrongly modeled as relative to
 *     `atlas` (g_hubTransitionHandlers+0x1E0); retail computes them
 *     straight off the raw g_hubTransitionHandlers base instead - the old
 *     atlas-relative math would have read 0x1E0 bytes past where retail
 *     actually reads, silently past this array's own documented 0x59C-byte
 *     bound. Fixed.
 * (3) Both DrawTextGlyphs call sites were missing a dead-but-materialized
 *     6th "styleId" argument (retail still loads `li r5, 0x12` before the
 *     call even though the callee never reads it) - restored via a
 *     6-argument function-pointer cast so the real prototype elsewhere
 *     stays accurate.
 *
 * One real structural fix landed: removed the single function-wide
 * `atlas` local (was cached in a register across the whole function and
 * all its calls); every site now recomputes `g_hubTransitionHandlers +
 * 0x1E0 + N` from a plain cached `hubBase` pointer, matching retail's own
 * per-call-site `addi r3,r31,0x1e0` + `addi r3,r3,N` shape instead of
 * folding straight to one `addi`.
 *
 * UPDATED (fresh ground-truth pass, 2026-09-06) - found and fixed a 2nd,
 * bigger real structural bug missed by the earlier pass: retail re-reads
 * each `u8` state field (stereoMono/toggle28/controllerType/bgmVolume/
 * seVolume) via a FRESH load and recomputes the FULL selection-mask
 * expression immediately before EACH individual use, rather than caching
 * the field or its derived isSet/isClear/mask value into a local reused
 * across 2-6 draw calls - the "don't cache a field, retail re-reads it
 * fresh before every use" pattern (see kero_register_tiebreak_playbook).
 * Confirmed by ground-truth disasm showing a repeated `lbz` immediately
 * before every use in the stereoMono/toggle28/controllerType blocks (2-6
 * uses each) and, in the BGM/SE volume loop, retail computing+using the
 * BGM mask and calling DrawQuadOffsetX BEFORE it even reads seVolume for
 * the 2nd call (not both fields hoisted to the loop top). Removing all the
 * cached `stereoMono`/`isSet`/`isClear`/`toggle28`/`controllerType`/`isA`/
 * `isB`/`isC`/`bgmVolume`/`seVolume`/`bgmMask`/`seMask` locals and inlining
 * a fresh `menuState->field` read into each use site directly: fuzzy match
 * 66.3% -> 76.8%, raw compiled size 0x66c -> 0x700 (retail 0x718, was 172
 * bytes short, now only 24). This also dropped the function's live
 * register count enough that the prologue/epilogue now compile with 4
 * individual `stw`/`lwz` (matching retail byte-for-byte), not the earlier
 * 5-register `stmw`/`lmw` - confirming the earlier "not reproducible in a
 * smaller test file" prologue gap was a genuine downstream symptom of this
 * same over-caching bug, not a separate unfixable optimizer-budget effect.
 *
 * UPDATED (permuter-guided, 2026-09-06): a `-j 8 --best-only --stop-on-zero`
 * permuter run against the 76.8% state found a real, verifiable win via the
 * "shared pointer helper" structural lever (see
 * kero_register_tiebreak_playbook) - wrapping `hubBase + 0x1E0` in a
 * `static inline AtlasBase(u8 *hubBase)` helper and calling THAT everywhere
 * instead of repeating the raw expression measurably changes MWCC's
 * register coloring even though `-inline auto` fully inlines it either way.
 * The permuter itself found this for only 1 call site; broadening it to
 * ALL 34 `hubBase + 0x1E0` call sites in this function and re-verifying via
 * rawdiff/report.json (not just the permuter's own difflib score, per
 * kero_permuter_diff_must_be_exact) confirmed a real, if modest, further
 * win: 76.8% -> 77.2% fuzzy, real diff count 402 -> 399, size unchanged
 * (0x700).
 *
 * Remaining gap (raw_bytes_match: still NOT identical, ~400 raw word
 * diffs but now almost entirely pure register-renumbering - the control
 * flow, call order, and instruction COUNT per block are identical, only
 * WHICH saved register holds `menuState` (r30 in retail, r28 here) and a
 * couple of sibling locals differs, cascading into every field access):
 * for a handful of the remaining address computations (the ones with NO
 * runtime-computed mask, e.g. plain `AtlasBase(hubBase) + 0x40`, and the
 * controller-icon block's 3 fixed quads/base), MWCC still folds them into a
 * single immediate the same way in every isolated/small-scale compile test
 * tried, while retail's real function keeps them as two separate adds -
 * confirmed NOT reproducible in a small test file (see
 * kero_register_tiebreak_playbook's documented boundary case). Separately,
 * confirmed via an isolated single-function test (`nortest.c`, kept only
 * as an investigation artifact, not landed) that the `~((a-b)|(b-a))>>31`
 * idiom compiles to a 2-instruction `or`+self-`nor` here, never retail's
 * single 2-operand `nor rd,ra,rb` - every variant tried (operand-order
 * swap, named temps in either declaration order, De Morgan's form) still
 * produced `or`+`nor`; only an idiom using a literal unary negation
 * (`d | -d`) produced a fused `nor`, but that emits PPC's `neg` opcode
 * instead of retail's real two independent `subf`s, so it would NOT
 * byte-match either - genuinely unresolved, not just unchased. The
 * permuter run continued past this finding (5000+ iterations, best score
 * 12825 -> ~11600, nowhere near 0) without discovering the full r28/r30
 * register-role swap - that residual appears to be a genuine whole-function
 * register-allocation characteristic, not reachable via single-statement
 * perturbation.
 */
static inline u8 *AtlasBase(u8 *hubBase) {
    return hubBase + 0x1E0;
}

void MaybeDrawSoundOptionsMenu(OptionsMenuState *menuState) {
    u8 *hubBase = g_hubTransitionHandlers;
    s32 i;
    s32 offset;
    u32 helpLine0;
    u32 helpLine1;

    MaybeDrawFullscreenGradientQuad(0xA1D8E1FF, 0x33A5CBFF);
    BindTextTexture(menuState->bgTextureCacheIndex);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeFlushChannelState();

    DrawTiledScrollBackground((TexturedRect *) (AtlasBase(hubBase)), 1, menuState->scrollPhase, 0x80, 0x40);
    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + 0x10), 1);

    offset = 0;
    for (i = 0; i < 5; i++) {
        u8 cursor = menuState->cursor;
        s32 selectMask = (s32) ~((cursor - i) | (i - cursor)) >> 0x1F;
        DrawQuadOffsetY((TexturedRect *) (AtlasBase(hubBase) + (selectMask + 0x25) * 0x10), 0x708, offset);
        offset += 0x30;
    }

    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + 0x40), 0x640);
    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + 0x50), 0x640);
    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + 0x60), 0x640);
    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + 0x70), 0x640);
    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + 0x80), 0x640);

    /* CONFIRMED via ground-truth disasm: retail re-reads menuState->stereoMono
     * fresh (a new lbz) and recomputes the FULL isSet/isClear mask expression
     * before EACH of the 4 uses below, rather than caching stereoMono or its
     * derived mask into a local reused across all 4 - the classic "don't
     * cache a field, retail re-reads it fresh before every use" pattern (see
     * kero_register_tiebreak_playbook). Written inline, no cached locals, to
     * match. */
    DrawQuadOffsetX((TexturedRect *) (AtlasBase(hubBase) + ((((s32) (-(s32) menuState->stereoMono | menuState->stereoMono)) >> 0x1F) + 0x27) * 0x10), 0x708, 0);
    DrawQuadOffsetX((TexturedRect *) (AtlasBase(hubBase) + (-((menuState->stereoMono == 0) & 1) + 0x27) * 0x10), 0x708, 0x80);
    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + ((((s32) (-(s32) menuState->stereoMono | menuState->stereoMono)) >> 0x1F) + 0xE) * 0x10), 0x640);
    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + (-((menuState->stereoMono == 0) & 1) + 0x10) * 0x10), 0x640);

    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeFlushChannelState();

    {
        u8 cursor = menuState->cursor;
        s32 isRow1 = (s32) ~((cursor - 1) | (1 - cursor)) >> 0x1F;
        DrawQuad((TexturedRect *) (AtlasBase(hubBase) + (isRow1 + 0xA) * 0x10), 0x708);
    }
    {
        u8 cursor = menuState->cursor;
        s32 isRow2 = (s32) ~((cursor - 2) | (2 - cursor)) >> 0x1F;
        DrawQuad((TexturedRect *) (AtlasBase(hubBase) + (isRow2 + 0xC) * 0x10), 0x708);
    }

    /* CONFIRMED via ground-truth disasm: retail computes+uses the bgmVolume
     * mask, THEN (only afterward) freshly re-reads menuState->seVolume and
     * computes the seVolume mask - it does NOT hoist both u8 fields to the
     * top of the loop body and compute both masks before either DrawQuadOffsetX
     * call, as a "cache both fields up front" rewrite would. No cached
     * bgmVolume/seVolume/bgmMask/seMask locals, to match. */
    offset = 0;
    for (i = 0; i < 4; i++) {
        DrawQuadOffsetX((TexturedRect *) (AtlasBase(hubBase) + (((s32) ~((i - menuState->bgmVolume) | (menuState->bgmVolume - i)) >> 0x1F) + 0x12) * 0x10), 0x640, offset);
        DrawQuadOffsetX((TexturedRect *) (AtlasBase(hubBase) + (((s32) ~((i - menuState->seVolume) | (menuState->seVolume - i)) >> 0x1F) + 0x14) * 0x10), 0x640, offset);
        offset += 0x43;
    }

    /* Same re-read-fresh-per-use pattern as the stereoMono block above,
     * confirmed via ground-truth disasm - no cached toggle28/isSet/isClear
     * locals. */
    DrawQuadOffsetX((TexturedRect *) (AtlasBase(hubBase) + ((((s32) (-(s32) menuState->toggle28 | menuState->toggle28)) >> 0x1F) + 0x29) * 0x10), 0x708, 0);
    DrawQuadOffsetX((TexturedRect *) (AtlasBase(hubBase) + (-((menuState->toggle28 == 0) & 1) + 0x29) * 0x10), 0x708, 0x80);
    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + ((((s32) (-(s32) menuState->toggle28 | menuState->toggle28)) >> 0x1F) + 0x16) * 0x10), 0x640);
    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + (-((menuState->toggle28 == 0) & 1) + 0x18) * 0x10), 0x640);

    /* Same re-read-fresh-per-use pattern, confirmed via ground-truth disasm:
     * retail re-reads menuState->controllerType (a fresh lbz) and
     * recomputes the full isA/isB/isC mask expression before EACH of the 6
     * uses below - no cached controllerType/isA/isB/isC locals. */
    DrawQuadOffsetX((TexturedRect *) (AtlasBase(hubBase) + (-((menuState->controllerType == 0) & 1) + 0x2B) * 0x10), 0x708, 0);
    DrawQuadOffsetX((TexturedRect *) (AtlasBase(hubBase) + (((s32) ~((menuState->controllerType - 1) | (1 - menuState->controllerType)) >> 0x1F) + 0x2B) * 0x10), 0x708, 0x56);
    DrawQuadOffsetX((TexturedRect *) (AtlasBase(hubBase) + (((s32) ~((menuState->controllerType - 2) | (2 - menuState->controllerType)) >> 0x1F) + 0x2B) * 0x10), 0x708, 0xAC);
    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + (-((menuState->controllerType == 0) & 1) + 0x1A) * 0x10), 0x708);
    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + (((s32) ~((menuState->controllerType - 1) | (1 - menuState->controllerType)) >> 0x1F) + 0x1C) * 0x10), 0x708);
    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + (((s32) ~((menuState->controllerType - 2) | (2 - menuState->controllerType)) >> 0x1F) + 0x1E) * 0x10), 0x708);

    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + 0x2C0), 0x708);
    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + 0x2D0), 0x708);
    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + 0x220), 0x708);
    DrawQuad((TexturedRect *) (AtlasBase(hubBase) + 0x230), 0x708);

    if (menuState->cursor == 4) {
        /* Controller Type row: draw 6 small per-choice decoration quads
         * (icons?) instead of the per-language help text below. CONFIRMED
         * via a real byte-level diff pass that iconIndices/positions/the
         * icon quad base below are relative to plain g_hubTransitionHandlers
         * itself, NOT to the +0x1E0 "atlas" base every other offset in this
         * function uses (retail computes these 3 via `addi rX, r31, N`
         * straight off the raw base register, never adding 0x1E0 first) -
         * the previous atlas-relative guess would have overflowed this
         * array's own documented 0x59C-byte bound (see extern declaration
         * comment above), a real prior bug this pass fixed. */
        u8 *iconIndices = hubBase + 0x570 + menuState->controllerType * 6;
        s16 *positions = (s16 *) (hubBase + 0x584);

        DrawQuad((TexturedRect *) (AtlasBase(hubBase) + 0x2E0), 0x640);
        DrawQuad((TexturedRect *) (AtlasBase(hubBase) + 0x2F0), 0x640);
        DrawQuad((TexturedRect *) (AtlasBase(hubBase) + 0x300), 0x640);

        for (i = 0; i < 6; i++) {
            DrawQuadOffsetXY((TexturedRect *) (hubBase + 0x4F0 + iconIndices[i] * 0x10), 0x640,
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

    /* Retail's own compiled call sites here still load a dead 6th "styleId"
     * literal (always 0x12) into r5 before calling, even though
     * DrawTextGlyphs's own real, landed 5-argument body (game/
     * DrawTextGlyphs.c, TRUE 100%) never reads a 6th argument - confirmed
     * via a direct byte-level diff pass. Called through a 6-argument
     * function-pointer cast (rather than widening the real prototype,
     * which stays accurate everywhere else it's declared) so this dead
     * load is reproduced byte-for-byte; same class of retail-keeps-a-
     * dead-argument-materialized bug as elsewhere in this project. */
    if (helpLine0 != 0) {
        ((void (*)(u32, char *, f32, f32, f32, s32)) DrawTextGlyphs)(
            0x1E6173FF, (char *) helpLine0, lbl_8029CBD0, lbl_8029CBD4, g_menuCursorScaleMax, 0x12);
    }
    if (helpLine1 != 0) {
        ((void (*)(u32, char *, f32, f32, f32, s32)) DrawTextGlyphs)(
            0x1E6173FF, (char *) helpLine1, lbl_8029CBD0, lbl_8029CBDC, g_menuCursorScaleMax, 0x12);
    }
}
