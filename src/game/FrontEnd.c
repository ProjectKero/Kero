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
#include "game/HubTransitionHandlers.h"
#include "game/game.h"
#include "game/MessageChannelParams.h"
#include "game/LanguageMenu.h"
#include "game/TextureCacheEntry.h"
#include "game/BindTextRenderState.h"
#include "game/DrawText.h"
#include "game/LanguagePreviewStrings.h"
#include "game/GetLanguage.h"
#include "m2c_macros.h"
#include "game/GameState.h"
#include "game/HubTransition.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeColors.h"
#include <string.h>
#include <dolphin/pad.h>
#include "game/PlayUISound.h"
#include "game/SetBgmVolume.h"
#include "game/SetSeVolume.h"
#include "game/StereoMonoModeThunk.h"
#include "game/GameSystem.h"
#include "game/HubItem.h"
#include "game/InitResourceSlotTable.h"
#include "game/ResetResourceRecordManager.h"
#include "game/ResetPadTriggerRecordManager.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/MainMenuState.h"
#include "game/AmbientSoundChannel.h"
#include "game/NewGameSetup.h"
#include "game/RunHubTransitionLoadSequence.h"
#include "game/FadeState.h"
#include "game/StartBootFinalLoadFade.h"
#include "game/Color4f.h"
#include "game/StartBootSplashExitFade.h"
#include "game/MainLoop.h"
#include "game/LanguageSelectMenuDraw.h"
#include "game/InitTextRenderState.h"
#include "game/SoundOptionsMenuDraw.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/SinPoly.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/DrawActiveWidgetRecords.h"
#include "game/UpdateActiveWidgetRecords.h"
#include "game/ReleasePadTriggerPopupRecord.h"
#include "game/UpdateLoadingScreenState.h"
#include "game/PadTriggerPopupManager.h"
#include "game/UpdateActivePadTriggerPopupRecords.h"
#include "game/fn_800BEC88.h"
#include "game/SetupHubTransitionHintWidget.h"
#include "game/sweep_800BEC50.h"
#include "game/DvdAssetPaths.h"
#include "game/DvdReadMode.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/FlushMessageTextureCacheEntry.h"
#include "game/ExitLoadingScreenState.h"
#include "game/GameHeap.h"
#include "game/Scene.h"
#include "game/InitLoadingScreenState.h"
#include "game/ResetScene.h"
#include "game/LevelTransitionParams.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/ReleaseAllPadTriggerPopupRecords.h"
#include "game/InitSoundEngineState.h"

/* The hub's phase handlers (HubPhase order), followed by the front end's
 * screen/UV rectangle layout that the draw functions index by offset. */
void *g_hubTransitionHandlers[116] = {
    (void*) RunHubTransitionLoadSequence,        /* HUB_PHASE_LOAD_SEQUENCE */
    (void*) HubTransitionForwardToConfirm,       /* HUB_PHASE_FORWARD_TO_CONFIRM */
    (void*) UpdateTitleScreenState,                   /* HUB_PHASE_TITLE_SCREEN */
    (void*) UpdateMainMenuState,                      /* HUB_PHASE_MAIN_MENU */
    (void*) UpdateSoundOptionsMenu,              /* HUB_PHASE_OPTIONS_MENU */
    (void*) HubTransitionAwaitSaveSlotSelectLoad,/* HUB_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD */
    (void*) HubTransitionFirstBoot,              /* HUB_PHASE_FIRST_BOOT */
    (void*) HubTransitionEntry,                  /* HUB_PHASE_ENTRY */
    (void*) UpdateLanguageSettingScreen,         /* HUB_PHASE_LANGUAGE_SETTING */
    (void*) HubTransitionIdle,                   /* HUB_PHASE_IDLE */
    (void*) 0x00000000, (void*) 0x020001e0, (void*) 0x00000000, (void*) 0x40003c00, (void*) 0x02000000, (void*) 0x028001e0,
    (void*) 0x00000000, (void*) 0x10003c00, (void*) 0x020301a4, (void*) 0x026301c4, (void*) 0x34000000, (void*) 0x40000400,
    (void*) 0x0016015f, (void*) 0x01360187, (void*) 0x10000000, (void*) 0x34000500, (void*) 0x0016015f, (void*) 0x01360187,
    (void*) 0x10000500, (void*) 0x34000a00, (void*) 0x00230163, (void*) 0x012b0183, (void*) 0x10000a00, (void*) 0x31000e00,
    (void*) 0x00230163, (void*) 0x012b0183, (void*) 0x10000e00, (void*) 0x31001200, (void*) 0x00230183, (void*) 0x012b01a3,
    (void*) 0x10001200, (void*) 0x31001600, (void*) 0x00230183, (void*) 0x012b01a3, (void*) 0x10001600, (void*) 0x31001a00,
    (void*) 0x002301a3, (void*) 0x012b01c3, (void*) 0x10001a00, (void*) 0x31001e00, (void*) 0x002301a3, (void*) 0x012b01c3,
    (void*) 0x10001e00, (void*) 0x31002200, (void*) 0x41d80000, (void*) 0x43bd0000, (void*) 0x43998000, (void*) 0x43d10000,
    (void*) 0x10002200, (void*) 0x33002700, (void*) 0x00c00090, (void*) 0x01c00150, (void*) 0x00000000, (void*) 0x40004000,
    (void*) 0x00c00070, (void*) 0x01c00170, (void*) 0x00000000, (void*) 0x40004000, (void*) 0x00ca002e, (void*) 0x01ba005e,
    (void*) 0x00000000, (void*) 0x1e000c00, (void*) 0x00ca002e, (void*) 0x01ba005e, (void*) 0x1e000c00, (void*) 0x3c001800,
    (void*) 0x00fa00b4, (void*) 0x019a00dc, (void*) 0x00001800, (void*) 0x14002200, (void*) 0x00fa00b4, (void*) 0x019a00dc,
    (void*) 0x00002200, (void*) 0x14002c00, (void*) 0x00f40102, (void*) 0x0194012a, (void*) 0x14002c00, (void*) 0x28003600,
    (void*) 0x00f40102, (void*) 0x0194012a, (void*) 0x14003600, (void*) 0x28004000, (void*) 0xff35ff50, (void*) 0xff75ff78,
    (void*) 0x38003600, (void*) 0x40004000, (void*) 0xff35fef6, (void*) 0xff75ff1e, (void*) 0x30003600, (void*) 0x38004000,
    (void*) 0x00400181, (void*) 0x005801c1, (void*) 0x3c000000, (void*) 0x3f001000, (void*) 0x02280181, (void*) 0x024001c1,
    (void*) 0x3c001000, (void*) 0x3f002000, (void*) 0x00580181, (void*) 0x022901c1, (void*) 0x3f000000, (void*) 0x40001000,
    (void*) 0x000a000a, (void*) 0x004a0032, (void*) 0x3f000000, (void*) 0x40001000,
};

/* The front end's shared UI rectangle atlas. */
TexturedRect lbl_80166828[60] = {
    {192, 208, 448, 272, 0, 0, 16384, 16384},
    {0, 0, 128, 64, 12288, 11520, 16384, 13568},
    {180, 28, 460, 76, 768, 11264, 9728, 12800},
    {27, 346, 91, 482, 14336, 2816, 16384, 7168},
    {91, 346, 603, 434, 0, 0, 16384, 2816},
    {78, 99, 262, 139, 0, 4608, 5888, 5888},
    {78, 147, 262, 187, 5888, 4608, 11776, 5888},
    {78, 195, 262, 235, 0, 5888, 5888, 7168},
    {78, 243, 262, 283, 5888, 5888, 11776, 7168},
    {78, 291, 262, 331, 7168, 8448, 13056, 9728},
    {317, 142, 573, 190, 8192, 0, 16384, 1536},
    {317, 142, 573, 190, 0, 0, 8192, 1536},
    {317, 190, 573, 238, 8192, 0, 16384, 1536},
    {317, 190, 573, 238, 0, 0, 8192, 1536},
    {325, 99, 437, 139, 11776, 4608, 15360, 5888},
    {325, 99, 437, 139, 11776, 5888, 15360, 7168},
    {453, 99, 565, 139, 0, 7168, 3584, 8448},
    {453, 99, 565, 139, 3584, 7168, 7168, 8448},
    {330, 148, 362, 180, 15360, 4608, 16384, 5632},
    {330, 148, 362, 180, 15360, 5632, 16384, 6656},
    {330, 196, 362, 228, 15360, 4608, 16384, 5632},
    {330, 196, 362, 228, 15360, 5632, 16384, 6656},
    {325, 243, 437, 283, 7168, 7168, 10752, 8448},
    {325, 243, 437, 283, 10752, 7168, 14336, 8448},
    {453, 243, 565, 283, 0, 8448, 3584, 9728},
    {453, 243, 565, 283, 3584, 8448, 7168, 9728},
    {340, 289, 380, 329, 14336, 7168, 15616, 8448},
    {340, 289, 380, 329, 12544, 9728, 13824, 11008},
    {426, 289, 466, 329, 13056, 8448, 14336, 9728},
    {426, 289, 466, 329, 13824, 9728, 15104, 11008},
    {512, 289, 552, 329, 14336, 8448, 15616, 9728},
    {512, 289, 552, 329, 15104, 9728, 16384, 11008},
    {108, 363, 244, 411, 4608, 13312, 8960, 14848},
    {288, 363, 436, 411, 0, 14848, 4736, 16384},
    {467, 362, 571, 410, 8960, 12288, 12288, 13824},
    {166, 422, 326, 454, 6912, 12800, 12032, 13824},
    {381, 422, 477, 454, 3840, 12800, 6912, 13824},
    {62, 94, 278, 142, 0, 1536, 6912, 3072},
    {62, 94, 278, 142, 6912, 1536, 13824, 3072},
    {317, 94, 445, 142, 0, 3072, 4096, 4608},
    {317, 94, 445, 142, 4096, 3072, 8192, 4608},
    {317, 238, 445, 286, 0, 3072, 4096, 4608},
    {317, 238, 445, 286, 4096, 3072, 8192, 4608},
    {317, 286, 405, 334, 8192, 3072, 11008, 4608},
    {317, 286, 405, 334, 11008, 3072, 13824, 4608},
    {52, 341, 564, 421, 0, 13824, 16384, 16384},
    {564, 341, 588, 421, 0, 11264, 768, 13824},
    {102, 358, 238, 406, 0, 9728, 4352, 11264},
    {282, 358, 426, 406, 4352, 9728, 8960, 11264},
    {462, 358, 574, 406, 8960, 9728, 12544, 11264},
    {0, 0, 32, 24, 13824, 1536, 14848, 2304},
    {0, 0, 32, 24, 13824, 2304, 14848, 3072},
    {0, 0, 32, 24, 13824, 3072, 14848, 3840},
    {0, 0, 32, 24, 13824, 3840, 14848, 4608},
    {0, 0, 32, 24, 14848, 1536, 15872, 2304},
    {0, 0, 32, 24, 14848, 2304, 15872, 3072},
    {0, 0, 32, 24, 14848, 3072, 15872, 3840},
    {0, 0, 32, 24, 14848, 3840, 15872, 4608},
    {768, 1282, 260, 512, 1283, 260, 774, 1282},
    {1796, 0, 70, 358, 250, 358, 430, 358},
};
s16 lbl_80166828_tail[6] = {
    70, 380, 250, 380, 430, 380,
};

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
 * DrawBootSplashBackground (entry 0), DrawSoundOptionsMenu
 * (this function, entries starting at +0x10), and presumably other
 * hub-phase draw routines not yet found. */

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
 * matching HubTransitionEntry's own default-language bootstrap
 * writing 1, never 0). */
extern u32 lbl_80169E70[4][2]; /* English */
extern u32 lbl_80169E90[4][2]; /* Spanish */
extern u32 lbl_80169EB0[4][2]; /* French */
extern u32 lbl_80169ED0[4][2]; /* German */
extern u32 lbl_80169EF0[4][2]; /* Italian */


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
 * DrawFullscreenGradientQuad's calls. No standalone declaration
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
 * handler UpdateSoundOptionsMenu (game/OptionsMenu.c - see that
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
 * HubTransitionEntry's title%s.cat load), a scrolling tiled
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
 * correction from m2c's raw guess (DrawFullscreenGradientQuad's own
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

void DrawSoundOptionsMenu(OptionsMenuState *menuState) {
    u8 *hubBase = (u8 *) g_hubTransitionHandlers;
    s32 i;
    s32 offset;
    u32 helpLine0;
    u32 helpLine1;

    DrawFullscreenGradientQuad(0xA1D8E1FF, 0x33A5CBFF);
    BindTextTexture(menuState->bgTextureCacheIndex);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    ResetTevStage(0);
    SetTevStageParam(0, 9, 1, 1, 3, 0);
    SetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    FlushChannelState();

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

    SetTevStageParam(0, 9, 1, 1, 3, 0);
    FlushChannelState();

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

    ResetTevStage(0);
    SetTevStageParam(0, 9, 1, 1, 4, 0);
    SetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    SetTevStageParam(0, 0xB, 1, 1, 5, 0);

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
            0x1E6173FF, (char *) helpLine0, 90.0f, 358.0f, 1.0f, 0x12);
    }
    if (helpLine1 != 0) {
        ((void (*)(u32, char *, f32, f32, f32, s32)) DrawTextGlyphs)(
            0x1E6173FF, (char *) helpLine1, 90.0f, 382.0f, 1.0f, 0x12);
    }
}

/* Fundamental UI quad primitive, see game/DrawQuad.c. */
/* g_languagePreviewStrings: real EFIGS preview-sentence table, .data:0x8016A340
 * (see game/LanguageSelectMenu.c/game/DrawText.c's own comments - only
 * slots 0/1 are ever reachable from this shipped build's selector). */


/* Shared message/UI GX-state blob (.bss/.data:0x8029A810, 0x1420 bytes,
 * already used this way by SetChannelParams/RenderEngine.c - see
 * those files' own comments). This function reaches into 2 sub-regions
 * whose exact field layout isn't independently confirmed yet: a small
 * struct at +0x1D0 (dereferenced twice more, ending in a single byte
 * write) and a 10-entry array of unidentified purpose passed to
 * fn_8013069C. */
/* real 1-arg signature CONFIRMED via ground-truth disasm of both this
 * function's own 2 call sites (0x80023574/0x8002357C) and the callee's own
 * body (game/RenderPipeline.c's landed fn_8013069C, real address
 * 0x8013069C): the callee only ever reads r3 (`list`) - internally doing
 * `mr r4,r3` itself for its own use - and neither real call site here
 * loads r4 with anything meaningful before the `bl`; the first call's r4
 * is just `sub` left over from the immediately-preceding unrelated
 * `stb r0,5(r4)` write, and the second call doesn't touch r4 at all. What
 * was previously guessed as a real 2nd argument is dead-register noise,
 * the same K&R-dead-register shape this project has hit before (see
 * kero_no_kr_functions memory) - not a real parameter. */

/* Real render-state-reset-and-draw primitive, landed in
 * game/DrawGradientQuad.c - see that file's own comment. Declared in
 * game/DrawGradientQuad.h. */

/* Real text-specific render-state prep, landed in
 * game/BindTextRenderState.c - see that file's own comment. */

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


/**
 * @note Address: 0x80023504
 * @note Size: 0x2E4
 * @note Match: 65.91% (fuzzy)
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
 * immediately-preceding, similarly-shaped DrawSoundOptionsMenu (real
 * address 0x80022DEC, ends exactly where this one starts - not yet landed
 * itself). `menuState`'s offset-4/8/0x18/1 fields match
 * UpdateLanguageSelectMenu's own struct exactly (this is very likely the
 * SAME 2-choice-highlight widget shared by other boot-sequence screens
 * too, not language-select-exclusive - not independently confirmed).
 *
 * NOT YET BYTE-MATCHED: fn_8013069C and the exact g_hubTransitionHandlers/
 * g_renderState sub-layouts are reconstructed from m2c's inference rather
 * than independent disasm confirmation - DrawColoredQuad's own real
 * signature is CONFIRMED as (rect, depth, u32 color) - a single packed
 * color word, not 4 separate byte args (verified directly: every real call
 * site here only ever sets up 3 argument registers - r3/r4/r5 - before its
 * own `bl DrawColoredQuad`, matching this project's already-landed 3-arg
 * declaration; the color word is built via a real bitwise OR against a
 * 0xFFFFFF00-shaped mask, not 4 independent byte writes). DrawFullscreen
 * GradientQuad and BindTextRenderState (both called below) ARE
 * independently disasm-confirmed - see their own files.
 *
 * UPDATED (this pass): went from 60.6% to 67.1% fuzzy via 2 real structural
 * fixes, both confirmed via fresh tools/elfutil.py diff against
 * build/GKREB2/asm/game/LanguageSelectMenuDraw.s, not just register
 * tie-breaks:
 * 1) The 3 constants used inside the 2-iteration highlight loop
 *    (255.0f/127.0f/128.0f) were re-loaded from their
 *    `.sdata2` addresses fresh on every use - retail loads each ONCE before
 *    the loop and keeps them alive in 3 callee-saved FP registers (f29/f30/
 *    f31, confirmed via the prologue's own stfd/psq_st triple) for the
 *    whole loop. Hoisting them into 3 locals declared just before the loop
 *    (matching retail's real live range) reproduced this exactly.
 * 2) Conversely, `scale = (&menuState->scale0)[i]` WAS being cached in a
 *    local and reused for both DrawColoredQuad calls per iteration - retail
 *    re-reads this field FRESH for the 2nd call instead of reusing the
 *    value from the 1st (confirmed: `lfs f0, 0x4(r30)` appears twice in
 *    retail's disasm for the same offset, once per call, with no
 *    intervening store - the classic "retail re-reads a field fresh at each
 *    use site rather than caching" shape this project's register-tiebreak
 *    playbook already documents elsewhere). This was costing a whole extra
 *    saved FP register (f28) to keep the cached value alive across the
 *    intervening `bl DrawColoredQuad`; removing the cache and re-reading
 *    the field at each use site fixed it.
 * Also tried swapping the color-mask OR's operand order (`byte | 0xFFFFFF00u`
 * vs `0xFFFFFF00u | byte`) to chase the remaining `clrlwi+oris+ori` vs
 * `li+rlwimi` mask-construction shape difference - confirmed via rawdiff to
 * make ZERO byte difference either way; reverted to the more readable
 * constant-first form. That specific residual (and a handful of remaining
 * register-role swaps r23/r25/r26 plus a 1-GPR-narrower stack frame, same
 * class as game/DrawText.c's own accepted residual) is not yet chased
 * further this pass.
 */
void DrawLanguageSelectMenu(TextureCacheEntry *cache, LanguageMenuState *menuState) {
    s8 cursor = menuState->cursor;
    u8 *blobPtr;
    u8 *sub;
    TexturedRect *bgRects;
    TexturedRect *choiceRects;
    s32 i;

    DrawFullscreenGradientQuad(0xFF, 0xFF);
    BindTextTexture(cache->boundIndex);

    blobPtr = (u8 *) g_renderState.drawItemList;
    sub = *(u8 **) (blobPtr + 0x20);
    sub[5] = 0;
    fn_8013069C(NULL);
    fn_8013069C(blobPtr);

    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    SetChannelParams(0, 9, 0, 1);
    SetChannelParams(2, 9, 0, 1);
    ResetTevStage(0);
    SetTevStageParam(0, 9, 1, 1, 3, 0);
    SetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    SetTevStageParam(0, 0xB, 1, 1, 5, 0);
    FlushChannelState();

    bgRects = (TexturedRect *) (g_hubTransitionHandlers + 0x110);
    choiceRects = (TexturedRect *) (g_hubTransitionHandlers + 0x170);

    {
        f32 kBgAlphaScale = 255.0f;
        f32 kChoiceAlphaScale = 127.0f;
        f32 kChoiceAlphaBias = 128.0f;

        for (i = 0; i < 2; i++) {
            DrawColoredQuad(&bgRects[i], 0x64, 0xFFFFFF00u | (u8) (s32) (kBgAlphaScale * (&menuState->scale0)[i]));
            DrawColoredQuad(&choiceRects[i], 0x64, 0xFFFFFF00u | (u8) (s32) ((kChoiceAlphaScale * (&menuState->scale0)[i]) + kChoiceAlphaBias));

            if (cursor == -1) {
                DrawColoredQuad((TexturedRect *) (g_hubTransitionHandlers + 0x130 + i * 0x20), 1, 0xFFFFFFFFu);
            } else {
                u8 alpha = 0xFF;
                if (i == cursor) {
                    alpha = (u8) (s32) (kBgAlphaScale * menuState->highlightScale);
                }
                DrawColoredQuad((TexturedRect *) (g_hubTransitionHandlers + 0x130 + ((2 * i + (i != cursor)) * 0x10)), 1, 0xFFFFFF00u | alpha);
            }
        }
    }

    DrawColoredQuad((TexturedRect *) (g_hubTransitionHandlers + 0x190), 0x64, 0xFFFFFFFFu);
    DrawColoredQuad((TexturedRect *) (g_hubTransitionHandlers + 0x1A0), 0x64, 0xFFFFFFFFu);
    DrawColoredQuad((TexturedRect *) (g_hubTransitionHandlers + 0x1B0), 0x64, 0xFFFFFFFFu);

    if (cursor != -1) {
        SetFontAtlas(0);
        BindTextRenderState();
        DrawText(g_languagePreviewStrings[cursor], 0xFFFF, 1.0f, 320.0f, 400.0f);
    }
}

/* Real size 0x3CC (symbols.txt) - much bigger than one TexturedRect (16
 * bytes), so this is only the first entry of a larger table; the rest is
 * unconfirmed/unused by this function. */

/**
 * @note Address: 0x800237E8
 * @note Size: 0xE4
 * @note Match: 100% (fuzzy)
 *
 * Boot-splash-screen counterpart of DrawLanguageSelectMenu
 * (game/LanguageSelectMenuDraw.c) - called from game/GameBoot.c's own stage-0
 * draw branch with the same renderCtx-shaped scratch buffer (texture ID at
 * +8, confirmed identical convention). Same render-state reset sequence
 * (gradient quad, texture bind, render options, channel params, Tev setup,
 * flush) but draws exactly one quad (from lbl_80166828) instead of the
 * language-menu's animated set - the static boot-splash background image.
 */
void DrawBootSplashBackground(TextureCacheEntry *cache) {
    DrawFullscreenGradientQuad(0xFF, 0xFF);
    BindTextTexture(cache->boundIndex);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    SetChannelParams(0, 9, 0, 1);
    SetChannelParams(2, 9, 0, 1);
    ResetTevStage(0);
    SetTevStageParam(0, 9, 1, 1, 3, 0);
    SetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    FlushChannelState();
    DrawQuad(&lbl_80166828[0], 0x64);
}

/**
 * @note Address: 0x800238CC
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Sets `g_gameSettings.language` to `language` if it's 1 or 2 (Japanese/
 * English?), else defaults to 1, then applies it via
 * SetLanguageStringTables.
 */
void SetGameLanguage(s32 language) {
    if (language == GAME_LANGUAGE_ENGLISH || language == GAME_LANGUAGE_SPANISH) {
        g_gameSettings.language = (u8) language;
    } else {
        g_gameSettings.language = GAME_LANGUAGE_ENGLISH;
    }
    SetLanguageStringTables(g_gameSettings.language);
}

/**
 * @note Address: 0x8002391C
 * @note Size: 0xC
 * @note Match: 100.00% (fuzzy)
 *
 * Returns the selected text language (`g_gameSettings.language`).
 */
s32 GetLanguage(void) {
    return g_gameSettings.language;
}

/**
 * @note Address: 0x80023928
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Resets the active language to 1 and refreshes the language string
 * tables to match.
 */
void ResetLanguageToDefault(void) {
    g_gameSettings.language = GAME_LANGUAGE_ENGLISH;
    SetLanguageStringTables(GAME_LANGUAGE_ENGLISH);
}


/**
 * @note Address: 0x80023958
 * @note Size: 0x134
 * @note Match: 100% (fuzzy)
 *
 * HUB_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD of g_hubTransitionHandlers - see
 * game/HubTransition.c's own top comment for the full phases 1/4/5
 * identification writeup. CONFIRMED reachable (corrected 2026-09-12 - an
 * earlier pass here and in game/HubTransition.c had this as "no confirmed
 * entry point found yet"): game/HubTransitionUpdate.c's own exhaustive
 * return-value enumeration across all 10 g_hubTransitionHandlers entries
 * found `UpdateMainMenuState`'s own `(cursor < 2) ? 5 : 4` return
 * (game/MainMenuState.c, TRUE 100% match) is the sole real producer of
 * this phase. Arms g_screenFadeOverlay as a non-visual timer
 * (SCREEN_FADE_OVERLAY_KIND_TIMER), the same setup as
 * game/OptionsLanguageSetting.c's phase 8, then waits for that elapsed/duration timer to complete before
 * queuing a transition to
 * g_gameStates index 11 or 21 depending on the hub item's own byte 3 - both
 * indices hold byte-identical init/update/exit function pointers
 * (InitSaveSlotSelectState/UpdateSaveSlotSelectState/ExitSaveSlotSelectState,
 * confirmed via a raw dump of the g_gameStates table itself). Keeps
 * returning -1 (stay) throughout, including after queuing the transition -
 * the actual state change happens via MainLoop's own pending-transition
 * flag, not this phase's return value.
 */
s32 HubTransitionAwaitSaveSlotSelectLoad(void *item) {
    if (M2C_FIELD(item, u8 *, 2) == 0) {
        Color4f colorEnd;
        Color4f colorStart;

        colorStart = lbl_801436A0;
        colorEnd = lbl_801436B0.color;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &colorStart, &colorEnd, 0.5f, 0.1f);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
        M2C_FIELD(item, u8 *, 2) = 1;
    }

    if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
        switch (M2C_FIELD(item, u8 *, 3)) {
        case 0:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_SAVE_SLOT_SELECT;
            break;
        case 1:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_SAVE_SLOT_DELETE;
            break;
        }
    }

    return -1;
}


/* PlayUISound's real 1-arg signature (a sound-id-keyed UI SFX trigger) is
 * already confirmed elsewhere in the project (game/OpForwardActorInitValue12.c).
 * SetSeVolume/SetBgmVolume (per-value SE/BGM volume setters, matching this
 * function's own bgmVolume/seVolume row handlers) and ForwardOneArgToSetSoundModeByte (a
 * stereo/mono mode setter) are not yet independently landed - declared
 * locally here with the exact 1-arg shape retail's own disasm shows at
 * every call site in this function. ForwardOneArgToSetSoundModeByte itself is already
 * confirmed (game/StereoMonoModeThunk.c, byte-exact) to take NO real
 * argument - its callers' own r3 setup is dead, the same K&R-dead-argument
 * shape as GameBoot.c's FlushTextRingSegment1/2 calls (see that file's own
 * comment) - reproduced here as a real 1-arg call to match retail's bytes
 * (ForwardOneArgToSetSoundModeByte itself is now landed, game/StereoMonoModeThunk.c)
 * at this call site instead of the header's real void(void) signature. */

/**
 * @note Address: 0x80023A8C
 * @note Size: 0x780
 * @note Match: 77.48% (fuzzy)
 *
 * Real Options-menu update handler - see this function's own declaration
 * in game/OptionsMenu.h for the full reachability/identification writeup.
 * NOT byte-matched yet (NonMatching) - ported from a clean m2c decompile
 * with 2 real fixes applied past its raw guess: PlayUISound is called with
 * exactly 1 argument at every site (m2c guessed a stray 2nd `&g_gameSettings`
 * arg at the 0x179 call site and dropped the argument entirely at the
 * switch's own trailing call site - both from the same dead/leftover-
 * register class of bug this project has hit before, e.g.
 * game/RenderPipeline.c's fn_8013069C).
 */
s32 UpdateSoundOptionsMenu(OptionsMenuState *menuState, PadSlot *pad, f32 elapsedSeconds) {
    s32 rowDelta;
    s32 newCursor;
    s32 playSound;
    s32 i;
    f32 step;
    u16 soundMode;

    rowDelta = 0;

    if (menuState->initialized == 0) {
        menuState->xHeld = 0;
        menuState->rowScale[0] = 1.0f;
        menuState->rowScale[1] = 0.0f;
        menuState->rowScale[2] = 0.0f;
        menuState->rowScale[3] = 0.0f;
        menuState->rowScale[4] = 0.0f;
        menuState->stereoMono = (u8) (g_gameSettings.soundModeOffset & 1);
        menuState->toggle28 = (u8) ((g_gameSettings.soundModeOffset >> 2) & 1);
        menuState->bgmVolume = g_gameSettings.bgmVolume;
        menuState->seVolume = g_gameSettings.seVolume;
        menuState->controllerType = g_gameSettings.controllerType;

        memset(&menuState->stereoMonoScale, 0, 0x24);
        menuState->stereoMonoScale[1 - menuState->stereoMono] = 1.0f;
        menuState->toggle28Scale[1 - menuState->toggle28] = 1.0f;
        menuState->controllerTypeScale[menuState->controllerType] = 1.0f;

        menuState->cursor = 0;
        menuState->blinkPhase = 0;
        menuState->blinkTimer = 0;
        menuState->initialized = 1;
    }

    if (pad->held & PAD_BUTTON_X) {
        menuState->xHeld = 1;
        return -1;
    }
    menuState->xHeld = 0;

    if (pad->trg & PAD_BUTTON_B) {
        /* back: re-sync the live audio engine to the still-saved settings
         * (discarding any in-progress row edits, which only ever touched
         * menuState's own copy), then leave - resuming Hole Preview
         * directly if that's genuinely where we came from. */
        ForwardOneArgToSetSoundModeByte((g_gameSettings.soundModeOffset & 1) ^ 1);
        SetBgmVolume(g_gameSettings.bgmVolume);
        SetSeVolume(g_gameSettings.seVolume);
        PlayUISound(0x17B);
        if (g_prevGameStateIndex == GAME_STATE_HOLE_PREVIEW) {
            g_nextGameStateIndex = GAME_STATE_HOLE_PREVIEW;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            return -1;
        }
        return HUB_PHASE_MAIN_MENU;
    }

    if (pad->trg & PAD_BUTTON_A) {
        /* confirm: commit every edited row into the real settings blob. */
        soundMode = g_gameSettings.soundModeOffset & ~1;
        if (menuState->stereoMono != 0) {
            soundMode |= 1;
        }
        g_gameSettings.soundModeOffset = soundMode;
        soundMode &= ~4;
        if (menuState->toggle28 != 0) {
            soundMode |= 4;
        }
        g_gameSettings.soundModeOffset = soundMode;
        g_gameSettings.bgmVolume = menuState->bgmVolume;
        g_gameSettings.seVolume = menuState->seVolume;
        g_gameSettings.controllerType = menuState->controllerType;
        PlayUISound(0x179);
        return HUB_PHASE_MAIN_MENU;
    }

    if (pad->trg & (PAD_SYNTH_STICK_UP | PAD_BUTTON_UP)) {
        rowDelta = -1;
    }
    if (pad->trg & (PAD_SYNTH_STICK_DOWN | PAD_BUTTON_DOWN)) {
        rowDelta += 1;
    }

    if (rowDelta != 0) {
        newCursor = rowDelta + menuState->cursor;
        if (newCursor >= 0 && newCursor < 5) {
            menuState->blinkPhase = 1;
            menuState->blinkTimer = 0x14;
            menuState->cursor = (u8) newCursor;
            PlayUISound(0x177);
        }
    } else {
        if (pad->trg & (PAD_SYNTH_STICK_LEFT | PAD_BUTTON_LEFT)) {
            rowDelta -= 1;
        }
        if (pad->trg & (PAD_SYNTH_STICK_RIGHT | PAD_BUTTON_RIGHT)) {
            rowDelta += 1;
        }

        if (rowDelta != 0) {
            playSound = -1;
            switch (menuState->cursor) {
            case 0:
                if (rowDelta < 0) {
                    if (menuState->stereoMono == 0) {
                        menuState->stereoMono = 1;
                        ForwardOneArgToSetSoundModeByte(0);
                        playSound = 0x184;
                    }
                } else if (menuState->stereoMono == 1) {
                    menuState->stereoMono = 0;
                    ForwardOneArgToSetSoundModeByte(1);
                    playSound = 0x184;
                }
                break;
            case 1:
                if (rowDelta < 0) {
                    if (menuState->bgmVolume != 0) {
                        menuState->bgmVolume -= 1;
                        SetBgmVolume(menuState->bgmVolume);
                        playSound = 0x184;
                    }
                } else if (menuState->bgmVolume < 3) {
                    menuState->bgmVolume += 1;
                    SetBgmVolume(menuState->bgmVolume);
                    playSound = 0x184;
                }
                break;
            case 2:
                if (rowDelta < 0) {
                    if (menuState->seVolume != 0) {
                        menuState->seVolume -= 1;
                        SetSeVolume(menuState->seVolume);
                        playSound = 0x184;
                    }
                } else if (menuState->seVolume < 3) {
                    menuState->seVolume += 1;
                    SetSeVolume(menuState->seVolume);
                    playSound = 0x184;
                }
                break;
            case 3:
                if (rowDelta < 0) {
                    if (menuState->toggle28 != 1) {
                        playSound = 0x184;
                        menuState->toggle28 = 1;
                    }
                } else if (menuState->toggle28 == 1) {
                    playSound = 0x184;
                    menuState->toggle28 = 0;
                }
                break;
            case 4:
                if (rowDelta < 0) {
                    if (menuState->controllerType != 0) {
                        playSound = 0x184;
                        menuState->controllerType -= 1;
                    }
                } else if (menuState->controllerType < 2) {
                    playSound = 0x184;
                    menuState->controllerType += 1;
                }
                break;
            }
            if (playSound >= 0) {
                PlayUISound(playSound);
            }
        }
    }

    step = elapsedSeconds * 2.0f;

    for (i = 0; i < 5; i++) {
        if (menuState->cursor == i) {
            if (menuState->rowScale[i] < 1.0f) {
                menuState->rowScale[i] += step;
                if (menuState->rowScale[i] > 1.0f) {
                    menuState->rowScale[i] = 1.0f;
                }
            }
        } else if (menuState->rowScale[i] > 0.0f) {
            menuState->rowScale[i] -= step;
            if (menuState->rowScale[i] < 0.0f) {
                menuState->rowScale[i] = 0.0f;
            }
        }
    }

    /* Stereo/Mono row's own 2-button highlight animation. */
    if (menuState->stereoMono == 1) {
        if (menuState->stereoMonoScale[0] < 1.0f) {
            menuState->stereoMonoScale[0] += step;
            if (menuState->stereoMonoScale[0] > 1.0f) {
                menuState->stereoMonoScale[0] = 1.0f;
            }
        }
    } else if (menuState->stereoMonoScale[0] > 0.0f) {
        menuState->stereoMonoScale[0] -= step;
        if (menuState->stereoMonoScale[0] < 0.0f) {
            menuState->stereoMonoScale[0] = 0.0f;
        }
    }
    if (menuState->stereoMono == 0) {
        if (menuState->stereoMonoScale[1] < 1.0f) {
            menuState->stereoMonoScale[1] += step;
            if (menuState->stereoMonoScale[1] > 1.0f) {
                menuState->stereoMonoScale[1] = 1.0f;
            }
        }
    } else if (menuState->stereoMonoScale[1] > 0.0f) {
        menuState->stereoMonoScale[1] -= step;
        if (menuState->stereoMonoScale[1] < 0.0f) {
            menuState->stereoMonoScale[1] = 0.0f;
        }
    }

    /* row 3's own 2-button highlight animation. */
    if (menuState->toggle28 == 1) {
        if (menuState->toggle28Scale[0] < 1.0f) {
            menuState->toggle28Scale[0] += step;
            if (menuState->toggle28Scale[0] > 1.0f) {
                menuState->toggle28Scale[0] = 1.0f;
            }
        }
    } else if (menuState->toggle28Scale[0] > 0.0f) {
        menuState->toggle28Scale[0] -= step;
        if (menuState->toggle28Scale[0] < 0.0f) {
            menuState->toggle28Scale[0] = 0.0f;
        }
    }
    if (menuState->toggle28 == 0) {
        if (menuState->toggle28Scale[1] < 1.0f) {
            menuState->toggle28Scale[1] += step;
            if (menuState->toggle28Scale[1] > 1.0f) {
                menuState->toggle28Scale[1] = 1.0f;
            }
        }
    } else if (menuState->toggle28Scale[1] > 0.0f) {
        menuState->toggle28Scale[1] -= step;
        if (menuState->toggle28Scale[1] < 0.0f) {
            menuState->toggle28Scale[1] = 0.0f;
        }
    }

    /* Controller Type row's own 3-button highlight animation. */
    for (i = 0; i < 3; i++) {
        if (menuState->controllerType == i) {
            if (menuState->controllerTypeScale[i] < 1.0f) {
                menuState->controllerTypeScale[i] += step;
                if (menuState->controllerTypeScale[i] > 1.0f) {
                    menuState->controllerTypeScale[i] = 1.0f;
                }
            }
        } else if (menuState->controllerTypeScale[i] > 0.0f) {
            menuState->controllerTypeScale[i] -= step;
            if (menuState->controllerTypeScale[i] < 0.0f) {
                menuState->controllerTypeScale[i] = 0.0f;
            }
        }
    }

    if (menuState->blinkTimer != 0) {
        menuState->blinkTimer -= 1;
        if (menuState->blinkTimer == 0) {
            menuState->blinkPhase += 1;
            if (menuState->blinkPhase > 2) {
                menuState->blinkPhase = 0;
            } else {
                menuState->blinkTimer = 0xF;
            }
        }
    }

    return -1;
}

/* CONFIRMED via direct DOL byte read - see game/HubTransitionAwaitSaveSlotSelectLoad.c's
 * own identical-call-site comment for the full byte dump/analysis: {0,0,0,0}. */
/* CONFIRMED via direct DOL byte read - see game/HubTransitionAwaitSaveSlotSelectLoad.c's
 * own comment: {0, 0, 0, 1.0f, 5.0f, 5.0f, 5.0f, 0.0f} (first 3 as the s32
 * args read here, rest as f32 - likely read internally by SetScreenFadeOverlayThresholds
 * through the `d` pointer both call sites pass this same array as). */

/**
 * @note Address: 0x8002420C
 * @note Size: 0x1E0
 * @note Match: 96.38% (fuzzy)
 *
 * Phase 8: the Options-menu-reachable "change language" screen - confirmed
 * via disasm to embed ANOTHER instance of the exact same
 * UpdateLanguageSelectMenu widget the one-time boot prompt uses (see
 * game/LanguageSelectMenu.c), proving that widget is genuinely a shared,
 * reusable component, not boot-only. On confirm, maps the widget's 0/1
 * cursor through its own local {1, 2} codes array into the real active-
 * language byte `g_gameSettings.language` - falling back to 1 if the mapped value
 * isn't 1 or 2 (a real sanity check, not a guess: both branches confirmed
 * via disasm) - applies it via the already-confirmed
 * SetLanguageStringTables, starts a brief "applying" screen-fade overlay
 * transition (phase 2), then waits for it to finish before returning to
 * phase 7 (the shared idle/entry phase). The `initialized` field doubles as
 * the phase-8-local sub-state (0=first entry, 1=selecting, 2=applying);
 * dispatch on it is a 2-way `if (initialized==1) {...} if (initialized==2)
 * {...}`, not a `switch` - retail's own compiled form uses a single
 * `cmplwi`+`bne` to fall through into the hot case-1 body rather than a
 * 3-way branch chain.
 *
 * Remaining gap: the `mapped == GAME_LANGUAGE_ENGLISH || mapped ==
 * GAME_LANGUAGE_SPANISH` check and the phase tests compile with signed
 * `cmpwi` in retail vs unsigned `cmplwi` here (`s8 mapped` made it worse),
 * with matching differences in branch layout. */
s32 UpdateLanguageSettingScreen(HubItem *item, PadSlot *pad, f32 elapsedSeconds) {
    u8 codes[2] = {1, 2};

    if (item->initialized == 0) {
        item->promptScale = 0.0f;
        item->xHeld = 0;
        item->initialized = 1;
        ConfigurePadRepeatState(1, 0xF, 0x14, 0xF);
    }

    if (item->initialized == 1) {
        if (UpdateLanguageSelectMenu(pad, &item->languageMenu, elapsedSeconds) != 0) {
            u8 mapped = codes[item->languageMenu.cursor];
            if (mapped == GAME_LANGUAGE_ENGLISH || mapped == GAME_LANGUAGE_SPANISH) {
                g_gameSettings.language = mapped;
            } else {
                g_gameSettings.language = GAME_LANGUAGE_ENGLISH;
            }
            SetLanguageStringTables(g_gameSettings.language);
            InitResourceSlotTable();
            ResetResourceRecordManager(4);
            ResetPadTriggerRecordManager(8);
            {
                /* Real stack-local copies (same technique as game/LevelState.c's
                 * own colorStart/colorEnd and game/HubTransitionAwaitSaveSlotSelectLoad.c's
                 * own identical call site), NOT the raw globals passed by
                 * pointer. */
                Color4f colorEnd;
                Color4f colorStart;

                colorStart = lbl_801436A0;
                colorEnd = lbl_801436B0.color;

                SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &colorStart, &colorEnd, 0.5f, 0.1f);
            }
            SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
            item->initialized += 1;
        }
        return -1;
    }
    if (item->initialized == 2) {
        ConfigurePadRepeatState(1, 0xF, 0xA, 5);
        if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
            return HUB_PHASE_ENTRY;
        }
        return -1;
    }
    return -1;
}


/**
 * @note Address: 0x800243EC
 * @note Size: 0x1D8
 * @note Match: 69.70% (fuzzy)
 *
 * The interactive language-select menu shown right after the boot
 * splash: a 2-way D-pad toggle over the language codes {0xFF, 0, 1}
 * (a local array, indexed by the current language to seed the cursor),
 * with wraparound, a confirm button and a highlight-scale animation
 * between the 2 choices. See LanguageMenuState (game/LanguageMenu.h).
 * Returns 0 while still running, 1 once confirmed.
 *
 * IMPORTANT, confirmed via real retail string content: this SHIPPED
 * BUILD's menu really is a strict 2-way toggle (the wraparound math above
 * uses hardcoded immediates 1/2, not a loaded "language count" - checked
 * directly in disasm since this looked suspicious at first). But the
 * game's own asset data has a full 5-language preview-sentence table
 * (`g_languagePreviewStrings`, .data:0x8016A340, real strings: "Text
 * Displayed in English." / "Texto mostrado en espa\xf1ol." / "Texte
 * affich\xe9 en fran\xe7ais." / "Text wird in Deutsch angezeigt" / "Testo
 * visualizzato in italiano.") - a classic EFIGS set. Since this menu's
 * `cursor` (0 or 1) is used DIRECTLY as the index into that 5-slot table
 * by whichever screen shows the live preview (see game/DrawText.c's own
 * caller in the boot sequence), this build's interactive selector can only
 * ever preview slots 0/1 (English/Spanish) - French/German/Italian are
 * real, present, unused-by-this-selector data, most likely shared across
 * multiple regional PAL master-disc SKUs that each only expose their own
 * 2 relevant languages through this menu's codes. Not chased further:
 * whether a DIFFERENT, not-yet-found code path selects a non-English/
 * Spanish pair for other regions. */
s32 UpdateLanguageSelectMenu(PadSlot *pad, LanguageMenuState *menuState, f32 elapsedSeconds) {
    u8 codes[3] = {0xFF, 0x00, 0x01};
    s8 cursor = menuState->cursor;

    if (menuState->state == 0) {
        u8 initialCursor = codes[g_gameSettings.language];
        menuState->cursor = (s8) initialCursor;
        cursor = (s8) initialCursor;
        menuState->highlightScale = 1.0f;
        menuState->unk_02 = 0;
        menuState->scale0 = 0.0f;
        menuState->scale1 = 0.0f;
        menuState->state += 1;
    }

    switch (menuState->state) {
    case 1: {
        f32 step = 5.0f * elapsedSeconds;
        u32 trg;

        if (cursor == 0) {
            menuState->scale0 += step;
        } else {
            menuState->scale0 -= step;
        }
        if (menuState->scale0 > 1.0f) {
            menuState->scale0 = 1.0f;
        }
        if (menuState->scale0 < 0.0f) {
            menuState->scale0 = 0.0f;
        }

        if (cursor == 1) {
            menuState->scale1 += step;
        } else {
            menuState->scale1 -= step;
        }
        if (menuState->scale1 > 1.0f) {
            menuState->scale1 = 1.0f;
        }
        if (menuState->scale1 < 0.0f) {
            menuState->scale1 = 0.0f;
        }

        trg = pad->trg;
        if (trg & PAD_BUTTON_A) {
            menuState->cursor = cursor;
            menuState->state += 1;
        } else {
            /* Either the D-pad or the stick moves the cursor - see
             * PadSynthDirBits (game/GameSystem.h). */
            if (trg & (PAD_BUTTON_UP | PAD_SYNTH_STICK_UP)) {
                cursor -= 1;
            }
            if (trg & (PAD_BUTTON_DOWN | PAD_SYNTH_STICK_DOWN)) {
                cursor += 1;
            }
            cursor &= 1;
            menuState->cursor = cursor;
        }
        return 0;
    }
    case 2:
        return 1;
    default:
        return 0;
    }
}


/* PlayUISound's real 1-arg signature (a sound-id-keyed UI SFX trigger) is
 * already confirmed elsewhere in the project (game/OpForwardActorInitValue12.c,
 * also used identically by game/OptionsMenu.c). */

/**
 * @note Address: 0x800245C4
 * @note Size: 0x1C4
 * @note Match: 91.61% (fuzzy)
 *
 * See game/MainMenuState.h's own declaration for the full title-screen/
 * delete-save-reachability investigation writeup.
 *
 * NonMatching, 44/456 raw_bytes_match bytes differ - corrected 2026-09-02
 * from an earlier wrong "TRUE 100%" claim (the original agent's
 * verification method, built around a workaround for a broken shared
 * build environment, was flawed). Real logic 100% confirmed; 2 real
 * bugs found and fixed along the way: the one-time init block was
 * missing `menuState->xHeld = 0;` (retail zeroes it there too, offset
 * 0x24, even though it's also set unconditionally later in the
 * function on non-X-held frames - closed 103->44 diffs together with
 * caching `0.0f` into a local since it's read 3 times
 * in that same block), and the grow/shrink clamp loop needed a
 * `newScale` local instead of reading the struct field back for its
 * own comparison (retail keeps the new value live in a register and
 * stores once; reading the field back for the clamp check cost an
 * extra load/store round-trip).
 *
 * 2026-09 follow-up: closed 1 more diff in the init block. Ground-truth
 * disasm shows retail hoists BOTH `0.0f`/`Max`'s `lfs`
 * loads to the top of the block (right after the `initialized`/`xHeld`
 * flag setup), before either field store - our compile was instead
 * loading the (until-now-anonymous) `1.0f` late, right
 * at its one use site. Moving the `cursorScale[0] = 1.0f;`
 * statement up to right after `minScale`'s own declaration (still no
 * named local for it - adding one, tried both as a second `f32 maxScale`
 * declared alongside `minScale` and as a separately-assigned local,
 * SWAPS which of f0/f1 gets which constant instead of just rescheduling
 * the load, a worse net result) reproduces retail's load order and its
 * exact f0=max/f1=min register assignment; the 2 stores that follow
 * (`promptScale`/`cursorScale[0]`) end up ordered oppositely from
 * retail's, which is the one still-open diff in this block, not
 * chased further this pass.
 *
 * 2026-09-06: permuter closed 1 more diff (94.07% -> 95.77% fuzzy) -
 * retail stores `xHeld = 0` right after `cursorScale[0] = max`, before
 * `promptScale = minScale`, not after. Pure statement-reorder in a
 * straight-line init block, verified via a real rebuild + report
 * regen.
 *
 * KNOWN RESIDUAL: the grow/shrink clamp loop's own register-role swap
 * (f0/f1 and r3/r4 swapped throughout) plus one extra branch, unrelated
 * to the init-block fix above - a good permuter candidate if revisited.
 */
s32 UpdateMainMenuState(MainMenuState *menuState, PadSlot *pad, f32 elapsedSeconds) {
    s32 cursorDelta;
    s32 newCursor;
    f32 step;
    s32 i;

    cursorDelta = 0;

    if (menuState->initialized == 0) {
        f32 minScale = 0.0f;
        menuState->cursorScale[0] = 1.0f;
        menuState->xHeld = 0;
        menuState->promptScale = minScale;
        menuState->cursorScale[2] = minScale;
        menuState->cursorScale[1] = minScale;
        menuState->cursor = 0;
        menuState->initialized = 1;
    }

    if (pad->held != 0) {
        menuState->promptScale = 0.0f;
    }

    if (pad->held & PAD_BUTTON_X) {
        menuState->xHeld = 1;
        return -1;
    }
    menuState->xHeld = 0;

    if (pad->trg & PAD_BUTTON_B) {
        /* cursor-independent "quick start a new game" shortcut - see this
         * function's own header comment. */
        PlayUISound(0x17B);
        return HUB_PHASE_TITLE_SCREEN;
    }

    if (pad->trg & PAD_BUTTON_A) {
        /* confirm the highlighted item. */
        PlayUISound(0x179);
        /* The (s32) casts on both branches are load-bearing, not decoration:
         * MWCC computes an un-cast `cond ? HUB_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD
         * : HUB_PHASE_OPTIONS_MENU` as having HubPhase's own enum type (despite
         * both enumerators being plain `int` per the C standard), which
         * disables the adjacent-integer-values optimization retail's own
         * compile uses here (`subi/srwi/addi` computing 4+(cursor<2) directly)
         * in favor of a bulkier branch-based li/cmplwi/bge/li sequence -
         * confirmed via a real rebuild + raw_bytes_match regression (13 extra
         * mismatching bytes) the first time this was written without the
         * casts. Casting each branch back to `s32` restores the exact
         * original byte-identical codegen. */
        return (menuState->cursor < 2) ? (s32) HUB_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD : (s32) HUB_PHASE_OPTIONS_MENU;
    }

    if (pad->trg & (PAD_SYNTH_STICK_UP | PAD_BUTTON_UP)) {
        cursorDelta = -1;
    }
    if (pad->trg & (PAD_SYNTH_STICK_DOWN | PAD_BUTTON_DOWN)) {
        cursorDelta += 1;
    }

    if (cursorDelta != 0) {
        newCursor = menuState->cursor + cursorDelta;
        if (newCursor >= 0 && newCursor < 3) {
            menuState->cursor = (u8) newCursor;
            PlayUISound(0x177);
        }
    }

    step = elapsedSeconds * 2.0f;

    for (i = 0; i < 3; i++) {
        if (menuState->cursor == i) {
            if (menuState->cursorScale[i] < 1.0f) {
                f32 newScale = menuState->cursorScale[i] + step;
                if (newScale > 1.0f) {
                    newScale = 1.0f;
                }
                menuState->cursorScale[i] = newScale;
            }
        } else if (menuState->cursorScale[i] > 0.0f) {
            f32 newScale = menuState->cursorScale[i] - step;
            if (newScale < 0.0f) {
                newScale = 0.0f;
            }
            menuState->cursorScale[i] = newScale;
        }
    }

    return -1;
}


/* Real 30-second real-time idle threshold (.sdata2:0x8029CC0C, confirmed
 * float 30.0f) - see this function's own comment. */


/**
 * @note Address: 0x8002478C
 * @note Size: 0xC4
 * @note Match: 100.00% (fuzzy)
 *
 * Phase 2 of g_hubTransitionHandlers (game/HubTransition.c) - was named
 * "ConfirmMainMenuSelection" from an earlier, incomplete reading (only its
 * reachability from UpdateMainMenuState's PAD_BUTTON_B "quick start"
 * shortcut had been traced). Renamed once its OTHER, primary entry point
 * was found: RunHubTransitionLoadSequence (phase 0) itself transitions
 * here once its own internal loading-progress-bar sequence completes (its
 * step counter, `item`'s own byte 2, reaching 9) - i.e. THIS is the real
 * "press START to continue" title-screen gate the user remembered seeing
 * right after the boot/loading sequence and before the interactive 3-item
 * main menu, resolving the long-open "where's the title screen" investigation
 * (see kero_mainloop_exoskeleton memory for the full prior trail).
 *
 * Reuses the exact same shared hub `item` blob/struct as UpdateMainMenuState
 * (`MainMenuState`, game/MainMenuState.h) - byte 2 (`initialized`) is reset
 * to 0 by this state machine's own outer dispatcher (UpdateLoadingScreenState,
 * .text:0x80024D28, not yet ported) every time the current phase changes,
 * so it doubles here as "just entered this phase" exactly like it does for
 * UpdateMainMenuState. On a fresh entry, starts ambient sound channel 0 and
 * resets `promptScale` (offset 0x4) to `0.0f`.
 *
 * Every frame after that, `promptScale` grows by real elapsed time
 * (`elapsedSeconds`) - this is the confirmed source of the continuous
 * sinusoidal "Press Start" pulse the user remembered: this phase's own
 * still-unported DRAW routine (case 2 of UpdateLoadingScreenState's
 * `jumptable_80166C30` draw dispatch, .text:0x80024FD8-0x80025134) computes
 * `0.05f * sin(2.0f * promptScale) + 1.0f` every single
 * frame (no gating condition at all, unlike the analogous one-shot
 * computation in the main-menu's own draw case) and uses it to scale a
 * decorative quad about its own center - the literal grow/shrink breathing
 * effect. `UpdateLoadingScreenState`'s own outer loop separately wraps
 * `promptScale` by 24*pi (.sdata2:0x8029CC18) whenever it grows past that,
 * keeping the sine's argument bounded during an arbitrarily long idle title
 * screen without ever visibly resetting the animation (24*pi is exactly 24
 * whole periods of `sin(2x)`).
 *
 * PAD_BUTTON_START (checked as `pad->trg`, i.e. pressed THIS frame) plays
 * the "confirm" SFX (0x179), clears `initialized` back to 0 (so the NEXT
 * time this phase is entered - e.g. after backing out of the main menu with
 * PAD_BUTTON_B - it resets `promptScale` again, restarting the pulse from
 * its dimmest point) and returns phase 3 (`UpdateMainMenuState`, the
 * interactive cursor menu) - `promptScale` itself is deliberately left as-is
 * across this transition, so the main menu's own draw case's one-shot
 * pulse-quad computation picks up and freezes the SAME box already mid-
 * pulse rather than visibly snapping it, matching the 2 screenshots'
 * confirmed identical background.
 *
 * If PAD_BUTTON_START is never pressed, `promptScale` (never reset by
 * anything else in this branch) reaches 30 after 30 real seconds of
 * showing this screen -
 * at which point this function auto-starts a new game itself
 * (`SeedNewGameRandomOrder`+`StartNewGameSetup`, the exact same pair
 * UpdateMainMenuState's own PAD_BUTTON_B shortcut eventually reaches via
 * this same phase) and resets `promptScale` back to the minimum - a classic
 * GameCube-era attract-mode/idle-timeout fallback, not documented anywhere
 * before this. This single function is genuinely reused for 2 real
 * purposes depending purely on which phase transitioned into it (a fresh
 * boot's loading-complete hand-off, or the main menu's own "back"/quick-
 * start shortcut) - both share the identical "show this decorative pulse,
 * wait for START or a 30s timeout" behavior, so one function correctly
 * covers both call sites without any special-casing.
 *
 * CONFIRMED 2026-09-10: this really is THE attract-mode trigger, not just
 * an analogous mechanism - `StartNewGameSetup` is the ONLY function in the
 * whole game that sets `lbl_8029C090 = 1`, the byte game/LogoState.c's own
 * router switches on to reach `GAME_STATE_ATTRACT_MODE` (formerly named
 * `GAME_STATE_SUDDEN_DEATH`, renamed once the user confirmed from having
 * played retail Ribbit King that this is really its single-player,
 * unmotivated-random-shots "DEMO"-watermarked attract loop - see
 * include/game/GameState.h's own updated enum comment for the full
 * writeup). PAD_BUTTON_A on the main menu's "Start a game"/"Delete a saved
 * game" items never reaches this branch at all (see game/MainMenuState.h's
 * own writeup) - so THIS 30-second idle timeout, and the PAD_BUTTON_B
 * quick-start shortcut that funnels into it, are the only 2 ways attract
 * mode is ever entered.
 */
s32 UpdateTitleScreenState(MainMenuState *item, PadSlot *pad, f32 elapsedSeconds) {
    if (item->initialized == 0) {
        SetAmbientSoundChannel(0, 1);
        item->promptScale = 0.0f;
        item->initialized = 1;
    }

    if (pad->trg & PAD_BUTTON_START) {
        PlayUISound(0x179);
        item->initialized = 0;
        return HUB_PHASE_MAIN_MENU;
    }

    item->promptScale += elapsedSeconds;
    if (item->promptScale > 30.0f) {
        SeedNewGameRandomOrder();
        StartNewGameSetup();
        item->promptScale = 0.0f;
    }

    return -1;
}

/**
 * @note Address: 0x80024850
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * HUB_PHASE_FORWARD_TO_CONFIRM of g_hubTransitionHandlers - see
 * game/HubTransition.c's own top comment for the full phases 1/4/5
 * identification writeup. Trivial: always forwards straight to
 * HUB_PHASE_TITLE_SCREEN (UpdateTitleScreenState's post-confirm delay). No
 * confirmed entry point into this phase has been found yet.
 */
s32 HubTransitionForwardToConfirm(void) {
    return HUB_PHASE_TITLE_SCREEN;
}

extern void *lbl_8029C05C; /* real meaning unconfirmed - gates the PAD_BUTTON_START "skip this wait step" shortcut below */

/**
 * @note Address: 0x80024858
 * @note Size: 0x348
 * @note Match: 76.87% (fuzzy)
 *
 * GAME_STATE hub-transition phase 0 handler (g_hubTransitionHandlers[0],
 * see game/HubTransitionHandlers.c) - a multi-segment loading-screen
 * fade sequencer, confirmed NOT a menu (see game/HubTransition.c's
 * own top comment, which already investigated and ruled this out as the
 * remembered language-select screen: "internal 15-step sub-state machine
 * ... reconstructs to [a repeating] 2 distinct steps ... re-runs the same
 * SetScreenFadeOverlayThresholds/SetScreenFadeOverlayEasingType overlay setup
 * ... or waits for that fade's elapsed/duration timer to complete before
 * advancing. No pad/button reads anywhere in it" - this landing
 * additionally found one real pad read, see below).
 *
 * `elapsedSeconds` is unused - every timer
 * advance here uses this function's own fixed 0.5-per-tick sdata2 rate
 * constant instead. `item->initialized` (0-14) is this phase's own real
 * internal sub-state (the "own byte 2" convention every other hub-
 * transition phase also reuses per game/HubItem.h's own field comment),
 * dispatched via a real 15-entry jump table (jumptable_80166BF4,
 * game/sweep_data/sweep_data_80166828.c - already landed as data, not
 * reproduced byte-for-byte here since this function's own freshly-
 * compiled switch necessarily emits its own separate jump table, same
 * accepted gap class as dolphin/dvd/dvd_2.c's own stateBusy). Retail
 * jumps into the MIDDLE of 2 other cases' own bodies for several sub-
 * states (5/10 share case 0's tail, 6/11 share case 1's tail) rather than
 * having independent bodies - reproduced here via shared `goto` labels.
 *
 * Real per-substate behavior: 0 = one-time setup (fades g_screenFadeOverlay
 * in from opaque black, resets item->cursor/promptScale); 1/6/11 = wait
 * for item->promptScale (advanced by a fixed rate each call) to reach a
 * per-cursor threshold (waits[item->cursor], all 5.0f) OR for the
 * player to hold PAD_BUTTON_START (a real "hold Start to skip" shortcut,
 * gated by the still-unconfirmed lbl_8029C05C); 2/7/12 = a SECOND widget
 * setup, this time fading to black;
 * 3/8/13 = wait for g_screenFadeOverlay's own elapsed>=duration, then reset
 * promptScale; 4/9/14 = advance promptScale toward a fixed 1.0f
 * threshold, then re-fade FROM black (same as substate 0) and either
 * advance to the next substate or - once item->initialized reaches 9 at
 * this exact point - return HUB_PHASE_TITLE_SCREEN (the sequence's own
 * "finished" sentinel, every other path returns -1 "still running"); 5/10 = just reset
 * item->cursor/promptScale and advance (no widget setup).
 *
 * The fade colors and the `waits` table are written as local initializers:
 * that reproduces retail's single pooled-.rodata base register (retail's
 * pool is the kFadeColorOpaqueBlack..lbl_801436B0 block, see
 * game/FadeColors.h) and its exact 0x90-byte frame.
 *
 * Remaining gap: this compile's jump table and initializer pool are
 * anonymous rather than retail's jumptable_80166BF4/kFadeColorOpaqueBlack,
 * the pool's entries are ordered differently (retail places `waits` last),
 * retail's pool has only 2 color pairs for this compile's 3 initializer
 * sites, and several wait/setup blocks that retail duplicates (see
 * kero_branch_duplication_pattern) are shared via goto here.
 */
s32 RunHubTransitionLoadSequence(HubItem *item, PadSlot *pad, f32 elapsedSeconds) {
    f32 waits[3] = {5.0f, 5.0f, 5.0f};

    switch (item->initialized) {
    case 0:
        {
            Color4f colorStart = {0.0f, 0.0f, 0.0f, 1.0f};
            Color4f colorEnd = {0.0f, 0.0f, 0.0f, 0.0f};
            SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart, &colorEnd, 0.5f, 0.5f);
        }
        g_screenFadeOverlay.flags |= 1;
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
        g_fadeState.phase = 0;
    reset_and_advance:
        item->cursor = 0;
        item->promptScale = 0.0f;
        item->initialized++;
        return -1;

    case 1:
    case 6:
    case 11:
        item->promptScale += 0.5f;
        if (item->promptScale > waits[item->cursor]) {
            goto advance_substep;
        }
        if (lbl_8029C05C != NULL && (pad->held & PAD_BUTTON_START)) {
            goto advance_substep;
        }
        return -1;

    case 2:
    case 7:
    case 12:
        {
            Color4f colorStart = {0.0f, 0.0f, 0.0f, 0.0f};
            Color4f colorEnd = {0.0f, 0.0f, 0.0f, 1.0f};
            SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &colorStart, &colorEnd, 0.5f, 0.5f);
        }
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    advance_substep:
        item->initialized++;
        return -1;

    case 3:
    case 8:
    case 13:
        if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
            item->initialized++;
            item->promptScale = 0.0f;
        }
        return -1;

    case 4:
    case 9:
    case 14:
        item->promptScale += 0.5f;
        if (item->promptScale >= 1.0f) {
            {
                Color4f colorStart = {0.0f, 0.0f, 0.0f, 1.0f};
                Color4f colorEnd = {0.0f, 0.0f, 0.0f, 0.0f};
                SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart, &colorEnd, 0.5f, 0.5f);
            }
            g_screenFadeOverlay.flags |= 1;
            SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
            g_fadeState.phase = 0;

            if (item->initialized < 9) {
                item->cursor++;
                item->initialized++;
                return -1;
            }
            return HUB_PHASE_TITLE_SCREEN;
        }
        return -1;

    case 5:
    case 10:
        goto reset_and_advance;

    default:
        return -1;
    }
}

/**
 * @note Address: 0x80024BA0
 * @note Size: 0xBC
 * @note Match: 100.00% (fuzzy)
 *
 * game/GameBoot.c's BOOT_STAGE_UNKNOWN_9 handler: arms g_screenFadeOverlay
 * as a fade from transparent to opaque black, the same kind-2 setup as
 * game/HubTransitionAwaitSaveSlotSelectLoad.c. BOOT_STAGE_FINAL_LOAD then
 * polls its elapsed/duration timer to end the boot sequence. The fade
 * covers the idle language-select menu, which game/GameBoot.c draws every
 * frame in every stage but BOOT_STAGE_SPLASH.
 *
 * Remaining gap: retail loads 0.5f/0.1f before the r30 save in
 * the prologue; this compile loads them after it.
 */
void StartBootFinalLoadFade(void) {
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;

    colorStart.c = lbl_801436A0;
    colorEnd.c = lbl_801436B0.color;

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, SCREEN_FADE_OVERLAY_KIND_TIMER, &colorStart.c, &colorEnd.c, 0.5f, 0.1f);
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
}


/**
 * @note Address: 0x80024C5C
 * @note Size: 0xCC
 * @note Match: 100.00% (fuzzy)
 *
 * game/GameBoot.c's BOOT_STAGE_SPLASH_EXIT handler: starts the
 * full-screen fade from opaque to transparent black on g_screenFadeOverlay
 * once RunBootSequence advances past the boot splash.
 *
 * Remaining gap: retail keeps `colorStart`'s first word in callee-saved r31
 * (0x10 larger frame, extra save/restore) and computes both argument
 * addresses before the copy - the same residual as
 * game/InitLoadingScreenState.c. Swapping the declaration or copy
 * order makes it worse.
 */
void StartBootSplashExitFade(void) {
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;

    colorStart.c = kFadeColorOpaqueBlack;
    colorEnd.c = kFadeColorTransparentBlack;

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, SCREEN_FADE_OVERLAY_KIND_VISUAL, &colorStart.c, &colorEnd.c, 0.5f, 0.5f);
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
}





/* g_hubTransitionHandlers (.data:0x80166658, size 0x1D0) starts with the 10
 * real g_hubTransitionHandlers phase function pointers (see
 * game/HubTransition.c's own top comment) but is also independently
 * declared and read as raw UI-rect/atlas data further in by
 * game/LanguageSelectMenuDraw.c (+0x110/+0x130/+0x190/+0x1A0/+0x1B0) and
 * game/SoundOptionsMenuDraw.c (+0x1E0 atlas) - one shared, overloaded data
 * blob, not a name collision. This file adds a 3rd, disjoint range within
 * the same 0x1D0 bytes (+0x28/+0x38/+0xd8-0xf0/+0xf0/+0x100) for ITS OWN
 * draw dispatch below - the background/decoration quad rects for the
 * loading screen, title-screen prompt, and main menu. */

typedef s32 (*HubPhaseHandler)(void *item, PadSlot *pad, f32 elapsedSeconds);

 /* not yet independently landed */

/* Real name/signature confirmed via game/DrawOffsetQuad.c's own landed
 * body - was previously declared as a 3rd "texOffsetY" argument, but the
 * real function only ever adds this onto y0/y1 alongside the position
 * writes, nowhere near the u/v writes; it's a Y POSITION offset, not a
 * texture-coordinate one. Also the 2nd argument is a GX depth-sort value
 * (matches every sibling call in that file), not a "scale". */
/* Real, already-landed Options-menu draw routine (game/SoundOptionsMenuDraw.c) -
 * declared here with a generic `void *` (rather than its own OptionsMenuState*)
 * since this file treats the shared hub item generically; same locally-
 * shadowed-declaration convention as game/FlushMessageTextureCacheEntry.c's
 * own note. */
/* Real, already-landed language-select draw routine (game/LanguageSelectMenuDraw.c),
 * declared the same generic way as DrawSoundOptionsMenu above. */


/**
 * Scales `srcBox` about its own center by `scale` (a copy - `srcBox` itself
 * is left untouched, matching retail's own stack-copy-then-mutate pattern)
 * and submits it as a single quad via DrawFloatUvRectQuad. Shared by exactly 3 real
 * call sites (phase 2/title-prompt, phase 3/main-menu's one-shot entry
 * pose, phase 5/save-slot-select-await's "came from the title screen" case) - all 3
 * are byte-identical in retail's own disasm (down to the stack-slot
 * offsets differing only by frame layout), strongly indicating retail
 * itself had this as one small helper, inlined at each call site under
 * -O4 auto-inline.
 *
 * The center-and-scale math itself is real Gekko paired-single: {x0,y0}
 * and {x1,y1} are each loaded/stored as one paired-single vec2 (`psq_l`/
 * `psq_st`), `{centerX,centerY}` is subtracted from both via one more
 * paired load + `ps_sub`, and `scale` (a plain scalar) is multiplied back
 * in and `center` re-added via `ps_madds0` (which broadcasts scale's own
 * ps0 slot across both lanes) - m2c can't decode ps_* math (see
 * kero_ps_math_asm_blocks memory), hand-transcribed directly from disasm,
 * not derived from the plain-scalar C shape below.
 *
 * game/DrawText.c's own scale-about-pivot transform uses this exact same
 * `ps_sub`+`ps_madds0` formula (per-point `(p-pivot)*scale+pivot`), but
 * CONFIRMED NOT extractable into one shared callable function: factoring
 * just the 2-instruction single-point core out of this box's own 2-point
 * batch (tested directly via a real MWCC compile+rebuild+raw_bytes_match
 * pass) changes this function's own compiled instruction stream at this
 * exact call site even with the helper marked `static inline`/`-inline
 * auto` - MWCC does not reproduce the identical inlined shape once the
 * math is behind a separate function boundary, even a trivial 5-instruction
 * one. Kept as 2 independent, hand-transcribed asm islands per file
 * (matching each file's own real retail instruction order) rather than
 * risk a byte regression for the sake of tidiness.
 */
static inline void ScaleBoxAboutCenterAndDraw(FloatUvRect *box, f32 scale) {
    f32 centerX = 0.5f * (box->x0 + box->x1);
    f32 centerY = 0.5f * (box->y0 + box->y1);
    f32 center[2];

    center[0] = centerX;
    center[1] = centerY;

    {
        register FloatUvRect *b = box;
        register f32 *c = center;
        register f32 s = scale;
        register f32 p0, p1, pc;
        asm {
            psq_l p0, 0(b), 0, 0
            psq_l p1, 8(b), 0, 0
            psq_l pc, 0(c), 0, 0
            ps_sub p0, p0, pc
            ps_sub p1, p1, pc
            ps_madds0 p0, p0, s, pc
            ps_madds0 p1, p1, s, pc
            psq_st p0, 0(b), 0, 0
            psq_st p1, 8(b), 0, 0
        }
    }

    DrawFloatUvRectQuad(box, 1.0f);
}

/**
 * THE real "Press Start" pulse: `promptScale` (MainMenuState.promptScale,
 * grown every frame by game/TitleScreenState.c's own UpdateTitleScreenState
 * while phase 2 is showing) drives a continuous
 * `0.05*sin(2*promptScale)+1.0f` scale, applied to `box`
 * about its own center - confirmed via direct disasm at 3 real call sites
 * (below), unconditional every frame at 2 of them (phase 2's own title-
 * prompt background, phase 5's "came from the title screen" case) and
 * one-shot only at the 3rd (phase 3/main-menu's own entry frame, which
 * picks up and freezes whatever pulse phase was left over rather than
 * animating further - see DrawMainMenuBackground below).
 */
static inline void DrawPulsingTitleBox(HubItem *item, void *boxSrc) {
    /* Real disasm copies this box to a stack-resident local FIRST, before
     * even computing the pulse angle/scale - not lazily right before the
     * scale-and-draw math like a naive "copy where it's used" port would.
     * Hoisting the copy to this function's own top (instead of inside
     * ScaleBoxAboutCenterAndDraw) matches that real instruction order. */
    FloatUvRect box = *(FloatUvRect *) boxSrc;
    f32 angle = 2.0f * item->promptScale;
    f32 scale = 0.05f * SinPoly(angle) + 1.0f;

    ResetTevStage(0);
    SetTevStageParam(0, 9, 1, 1, 4, 0); /* blend mode 4 - alpha-blended, unlike the opaque backgrounds below (always mode 3) */
    SetTevStageParam(0, 0xd, 1, 1, 3, 0xe);
    FlushChannelState();
    ScaleBoxAboutCenterAndDraw(&box, scale);
}

/* The shared opaque background-quad pair every phase 2/3/4/5 draw case
 * below starts with - 2 of the 5 title%s.cat sub-images HubTransitionEntry
 * (game/HubTransitionEntry.c) registers into the hub item's own texture-
 * cache entries at +0x78/+0x84 (their real bound-index sub-fields sit 8
 * bytes further in, +0x80/+0x8c, confirmed via game/SoundOptionsMenuDraw.c's
 * own identical +0x90/+0x98 pattern for the 5th slot) - i.e. THIS is the
 * real title-screen background render, shared by every hub-phase screen
 * that shows it (title prompt, main menu, options, save-slot-select-await), not
 * exclusive to any one of them. */
static inline void DrawSharedHubBackground(HubItem *item, u8 *base) {
    BindTextTexture(item->entries[2].boundIndex);
    ResetTevStage(0);
    SetTevStageParam(0, 9, 1, 1, 3, 0);
    SetTevStageParam(0, 0xd, 1, 1, 3, 0xe);
    FlushChannelState();
    DrawQuad((TexturedRect *) (base + 0x28), 0x64);

    BindTextTexture(item->entries[3].boundIndex);
    FlushChannelState();
    DrawQuad((TexturedRect *) (base + 0x38), 0x64);
}

/* One of the interactive main menu's 3 items (0/1/2) - the icon graphic
 * itself (DrawQuadOffsetY, see game/DrawOffsetQuad.c) picked from a
 * highlighted/dim row pair (+0x20/+0x30 within the 3-row-tall icon atlas
 * at g_hubTransitionHandlers+0x38) based on whether `item->cursor==index`,
 * then shifted down by `index*0x20` to reach that item's own row.
 *
 * Real disasm shows this is NOT a shared runtime-indexed helper at all -
 * retail unrolls all 3 items (and all 3 highlight boxes below) as literal
 * per-index code, each one re-reading `item->cursor` (offset 0x3) FRESH
 * from memory rather than reusing a cached `cursor` value across the 6
 * calls (see kero_branch_duplication_pattern / kero_dont_cache_pointer_fields
 * memories) - this file's own helper functions stay parameterized by
 * `index` for readability (they still fully inline to the same 3 literal
 * call sites either way), but now take `HubItem *item` and read
 * `item->cursor` themselves so each inlined instance re-derives it fresh,
 * and the "selected" test is a direct arithmetic `2 + (cursor==index)`
 * instead of a ternary - a ternary here compiles to an EXTRA
 * `neg/or/srwi` re-normalization of the already-0/1 comparison result
 * that retail's disasm doesn't have. */
static inline void DrawMenuItemIcon(HubItem *item, s32 index, u8 *base) {
    DrawQuadOffsetY((TexturedRect *) (base + 0x38 + (2 + (item->cursor == index)) * 0x10), 0x64, index * 0x20);
}

/* The same item's own highlight/selection box, a separate decorative quad
 * (a different row pair per item, `4+2*index` vs `+1` when selected). */
static inline void DrawMenuItemBox(HubItem *item, s32 index, u8 *base) {
    DrawQuad((TexturedRect *) (base + 0x38 + (4 + 2 * index + (item->cursor == index)) * 0x10), 0x32);
}

/* The interactive 3-item cursor list itself - shared verbatim by phase 3
 * (the main menu) and phase 5 (the save-slot-select-await gate, when it was
 * entered from the main menu rather than the title screen - see
 * DrawAwaitSaveSlotSelectLoadBackground). */
static inline void DrawMenuItemList(HubItem *item, u8 *base) {
    DrawQuad((TexturedRect *) (base + 0x48), 0x64);
    DrawMenuItemIcon(item, 0, base);
    DrawMenuItemIcon(item, 1, base);
    DrawMenuItemIcon(item, 2, base);
    DrawMenuItemBox(item, 0, base);
    DrawMenuItemBox(item, 1, base);
    DrawMenuItemBox(item, 2, base);
}

/* Phase 0 (RunHubTransitionLoadSequence) draw case - the genuine
 * asset-streaming loading screen, crossfading between 2 OTHER title%s.cat
 * sub-images (+0x60/+0x6c, i.e. their bound-index sub-fields at +0x68/+0x74 -
 * disjoint from the +0x78/+0x84 pair every later phase's background uses)
 * keyed by the SAME 0-14 step counter phase 0's own update handler
 * advances (MainMenuState.initialized, offset 0x2 - reused here as the
 * loading sequence's own internal step, not an "initialized" flag). */
static inline void DrawLoadingScreenBackground(HubItem *item, u8 *base) {
    /* Real disasm re-reads `item->initialized` (the step counter) FRESH
     * from memory at each of these checks rather than caching it into a
     * local - matches the same "never cache" pattern already confirmed
     * project-wide (see kero_dont_cache_pointer_fields memory).
     *
     * CONFIRMED REAL BUG, traced via exact branch-target address (real's
     * `blt` here jumps straight to the SECOND check's own first
     * instruction, skipping this call entirely when step<5): the
     * fullscreen gradient quad draws during the LATER half of the loading
     * sequence (step>=5, while entries[1]/steps 5-9's texture is bound),
     * not the earlier half - the condition here was inverted. */
    if (item->initialized >= 5) {
        DrawFullscreenGradientQuad(-1, -1);
    }

    if (item->initialized < 5) {
        BindTextTexture(item->entries[0].boundIndex);
    } else if (item->initialized < 10) {
        BindTextTexture(item->entries[1].boundIndex);
    }

    ResetTevStage(0);
    SetTevStageParam(0, 9, 1, 1, 3, 0);
    SetTevStageParam(0, 0xd, 1, 1, 3, 0xe);
    FlushChannelState();

    if (item->initialized < 5) {
        DrawQuad((TexturedRect *) (base + 0xf0), 1);
    } else {
        DrawQuad((TexturedRect *) (base + 0x100), 1);
    }
}

/* Phase 2 (UpdateTitleScreenState, game/TitleScreenState.c) draw case -
 * THE REAL "PRESS START" TITLE SCREEN: the shared background pair plus the
 * continuous sinusoidal pulse box, unconditionally every single frame (no
 * one-shot gating at all, unlike phase 3's own copy of this same box
 * below) - this is the exact effect the user remembered. */
static inline void DrawTitleScreenBackground(HubItem *item, u8 *base) {
    DrawSharedHubBackground(item, base);
    DrawPulsingTitleBox(item, base + 0xd8);
}

/* Phase 3 (UpdateMainMenuState, game/MainMenuState.c) draw case - the
 * interactive 3-item cursor menu. On the very first frame after entering
 * (`initialized==0`, reset by the outer dispatcher on every phase change),
 * draws ONE final pose of the SAME pulsing box using whatever `promptScale`
 * was left over from phase 2 (frozen, not reset across the transition -
 * see game/TitleScreenState.c's own comment) instead of the cursor list;
 * every frame after that draws the real interactive list. This is why the
 * title screen and main menu render an identical background (the user's
 * own 2 screenshots) - they share the exact same background draw AND the
 * same mid-pulse decorative box, the menu just freezes it as-is. */
static inline void DrawMainMenuBackground(HubItem *item, u8 *base) {
    /* Real disasm reads+reduces `item->initialized` to a plain 0/1 flag
     * BEFORE calling DrawSharedHubBackground (kept live across that call
     * in its own saved register), rather than re-reading the raw field at
     * the branch point below - the opposite of this file's usual "never
     * cache" rule, but confirmed here via the exact `neg/or/srwi`
     * boolean-reduction sequence appearing right at entry. */
    s32 initializedFlag = (item->initialized != 0);

    DrawSharedHubBackground(item, base);

    if (!initializedFlag) {
        DrawPulsingTitleBox(item, base + 0xd8);
    } else {
        DrawMenuItemList(item, base);
    }
}

/* Phase 4 (UpdateSoundOptionsMenu, game/OptionsMenu.c) draw case - on
 * entry only, draws the shared background + the interactive 3-item menu
 * list (CONFIRMED via direct disasm - NOT the pulsing title box; this
 * differs from phase 3/main-menu's own entry-frame special case, which
 * DOES show the pulsing box on its first frame - this phase never does);
 * every frame after that defers entirely to the Options menu's own real,
 * already-landed draw routine (DrawSoundOptionsMenu, game/
 * SoundOptionsMenuDraw.c), which draws its own independent background
 * from the shared pool's 5th slot. */
static inline void DrawOptionsBackground(HubItem *item, u8 *base) {
    if (item->initialized != 0) {
        DrawSoundOptionsMenu((OptionsMenuState *) item);
        return;
    }

    DrawSharedHubBackground(item, base);
    DrawMenuItemList(item, base);
}

/* Phase 5 (HubTransitionAwaitSaveSlotSelectLoad) draw case - the
 * ScreenFadeOverlay non-visual completion gate's own draw case (see that
 * function's own comment). RENAMED 2026-09-17 (was `DrawMovieWaitBackground`,
 * a stale pre-2026-09-05 "plays a movie" framing): game/HubTransition.c's
 * own phase-5 identification (RESOLVED 2026-09-05) confirmed the real
 * destination this gate leads to is the save-slot-select screen, not a
 * movie - this is the background shown while waiting for the
 * ScreenFadeOverlay completion timer that gates entry into
 * GAME_STATE_SAVE_SLOT_SELECT/GAME_STATE_SAVE_SLOT_DELETE (see
 * game/HubTransition.c's own phase-5 writeup and game/SaveSlotSelectDraw.c
 * for the real save-slot-select screen's own draw routines, called only
 * once this gate's timer completes and the state transition actually
 * happens). The `prevPhase == 0xa` (10) early-out below is
 * CONFIRMED DEAD CODE, not an unidentified byte use: `MainMenuState.prevPhase`
 * has exactly one write site anywhere in the game (this same file's
 * UpdateLoadingScreenState, `item->prevPhase = (u8) phase` immediately
 * before every real phase transition), and only ever copies a PRIOR value of
 * `MainMenuState.phase`. `phase` itself has exactly one other write site
 * (`item->phase = (u8) result`, same function, gated on `result != phase`),
 * where `result` is one of the 10 real g_hubTransitionHandlers entries'
 * return value. Every one of those 10 handlers' literal return values was
 * enumerated directly (including phase 0/RunHubTransitionLoadSequence,
 * re-disassembled from retail bytes for this check since it isn't ported to
 * C yet - its own internal 15-entry jump table converges to exactly 2 `li r3`
 * sites, -1 and 2, no others): the complete set ever returned anywhere is
 * {-1, 0, 2, 3, 4, 5, 7} - 0xa is not among them, so neither `phase` nor
 * `prevPhase` can ever numerically become 10. A raw .text scan for every
 * reference to the shared hub item pointer (`g_hubState`, 9 hits total:
 * 7 loads + the alloc-time seed store + the exit-time clear store) confirms
 * no other function anywhere in the DOL reads or writes these 2 fields, so
 * this isn't just "no write site found yet" - it's a closed, exhaustively-
 * checked enumeration.
 *
 * The `prevPhase == 2` split right below is ALSO dead in practice, for the
 * same reason: the only confirmed edge INTO phase 5 anywhere in the 10
 * handlers is phase 3's own `(cursor < 2) ? 5 : 4` (MainMenuState.c, TRUE
 * 100%) - no handler, including phase 2/UpdateTitleScreenState, ever
 * returns 5 - so `prevPhase` is always 3 (never 2) whenever this function
 * runs. Despite this file's own now-corrected "from the title screen"
 * framing, only the `else` branch (DrawMenuItemList) has ever been
 * observed to execute in retail; the still-pulsing-title-box branch is
 * unreachable given the current known transition graph. Kept as-is
 * (matches retail's own compiled logic, dead branches included) rather
 * than simplified, per this project's decompile-exactly convention. */
static inline void DrawAwaitSaveSlotSelectLoadBackground(HubItem *item, u8 *base) {
    u8 prevPhase = item->prevPhase;

    if (prevPhase == 0xa) {
        return;
    }

    DrawSharedHubBackground(item, base);

    if (prevPhase == HUB_PHASE_MAIN_MENU) {
        DrawMenuItemList(item, base);
    } else {
        DrawPulsingTitleBox(item, base + 0xd8);
    }
}

/* Phase 8 (UpdateLanguageSettingScreen, game/OptionsLanguageSetting.c)
 * draw case - defers entirely to the already-landed, real language-select
 * widget draw routine. */
static inline void DrawLanguageSelectBackground(HubItem *item) {
    DrawLanguageSelectMenu(&item->languageBgEntry, &item->languageMenu);
}

/**
 * @note Address: 0x80024D28
 * @note Size: 0xB4C
 * @note Match: 75.28% (fuzzy)
 *
 * State 0 (GAME_STATE_LOADING)'s real `update` - the hub/menu machine's
 * whole per-frame exoskeleton, driving BOTH real dispatches keyed by the
 * shared hub item's own `phase` byte: the already-landed g_hubTransitionHandlers
 * per-phase UPDATE table (game/HubTransition.c) inside a real "catch-up"
 * loop (runs the update up to `tickCount` times in one real frame - the
 * exact same elapsed-tick value MainLoop.c's own per-frame dispatch passes
 * through, whichever of its 2 call shapes is active), and a SEPARATE 9-
 * entry DRAW table (`jumptable_80166C30`, see DrawHubPhase above) called
 * exactly once per real frame after the update loop finishes - resolving
 * the standing "where's the title screen draw routine" investigation (see
 * kero_mainloop_exoskeleton memory): it was never a separate function or
 * state, just the other half of THIS function's own dual dispatch.
 *
 * On every real phase transition (the update handler's return value differs
 * from the current phase), saves the old phase to `prevPhase`, advances
 * `phase`, and resets both `initialized` and `xHeld` to 0 - i.e. those 2
 * "MainMenuState-owned-looking" fields are really this shared dispatcher's
 * own generic "just changed phase" bookkeeping, reused per-phase for
 * whatever each handler needs (a one-time-init flag for
 * UpdateMainMenuState, a 0-14 step counter for RunHubTransitionLoadSequence).
 *
 * `promptScale` (MainMenuState.promptScale) is periodically wrapped by
 * 24*pi here (not by any individual phase) to keep the title-screen pulse's
 * sine argument bounded during an arbitrarily long idle session, without
 * ever visibly resetting the animation (24*pi is exactly 24 whole periods
 * of `sin(2x)`).
 *
 * The `xHeld`-gated `fn_800B9B10`/`SetupHubTransitionHintWidget`/`ReleasePadTriggerPopupRecord` block (phase
 * 6 excluded, using `item->helpOverlayHandle`) is the Help message overlay
 * shown while holding X (CONFIRMED by the user directly from in-game
 * screenshots) - allocates it via the shared hint/message-box widget
 * factory `SetupHubTransitionHintWidget` while X is held and none is up yet, releases it via
 * `ReleasePadTriggerPopupRecord` once X is released (independently confirmed real: the
 * hub's own not-yet-ported exit function, .text:0x8002599C, frees the
 * exact same field via the same `ReleasePadTriggerPopupRecord` call on teardown). The
 * separate `UpdateActiveWidgetRecords`/`UpdateActivePadTriggerPopupRecords`/`AdvanceScreenFadeOverlay`/
 * `UpdateFadeState` calls right after it are a DIFFERENT,
 * still-unidentified generic growth/fade-widget update - structurally
 * confirmed via disasm but not independently understood beyond that.
 * `item`'s real type/layout (game/HubItem.h) is now fully confirmed
 * though, including its real 0x500-byte GameHeapAlloc size - see that
 * header for the complete derivation - so this field is a named struct
 * member rather than a raw offset cast even though its purpose isn't
 * further identified (same convention as game/GameState.h's own
 * `PlayerRecord` pad/field style).
 *
 * The draw-side switch below (`jumptable_80166C30`, a 9-entry table keyed
 * by the SAME `phase` byte the update-side g_hubTransitionHandlers dispatch
 * uses) was previously factored out as its own DrawHubPhase(item, phase,
 * cursor) static helper, matching the file's other small per-phase Draw*
 * helpers above. Real retail disasm shows it's NOT a separate function at
 * all, though: DrawHubPhase had exactly one call site here and its own
 * compiled body (0x9ac bytes, entirely switch dispatch - a real function
 * containing a switch/jump table is never chosen by MWCC's `-inline auto`
 * heuristic here regardless of the `inline` keyword, unlike every other
 * helper in this file, all of which DO successfully auto-inline at their
 * own call site(s) once marked `static inline` despite several being
 * individually larger, e.g. DrawAwaitSaveSlotSelectLoadBackground's 0x300-byte body) was
 * never actually reachable via a real `bl` in retail - the raw bytes show
 * the switch's own `cmplwi/bgt/jumptable/mtctr/bctr` dispatch sequence
 * sitting directly in THIS function's own instruction stream, immediately
 * after the SetTextRenderState call below. So the switch is inlined
 * here by hand instead, matching retail's real shape; phases 1/6/7 (and 9,
 * out of this table's own range) draw nothing - no jumptable entry does
 * anything but fall straight through to the shared tail below.
 *
 * NonMatching, real logic/call-order/globals confirmed via direct disasm
 * (every branch, struct field, and call site read and cross-checked
 * against this file's own draw-side callers). UPDATED: this pass did the
 * first-ever real tools/elfutil.py diff_symbol/raw_bytes_match byte-level
 * pass (was 19.6% fuzzy, un-diffed; now 61.8% fuzzy, object size 2832 vs
 * retail's real 2892 - only 60 bytes over). 4 real, confirmed fixes
 * landed:
 *   1) The whole draw-side switch (see above) and every one of its Draw*
 *      helper bodies were real functions in our compile (separate `bl`s)
 *      where retail has them ALL fully inlined into this one function -
 *      marking every one of them `static inline` (not just `static`) was
 *      enough to force MWCC's `-inline auto` to actually do it, EXCEPT the
 *      switch itself (a real function containing a jump table is never
 *      auto-inlined here regardless of size or the `inline` keyword), which
 *      is why the switch is written directly inline above by hand instead
 *      of through a wrapper. This one structural fix closed the vast
 *      majority of the gap (628 -> 3020 bytes compiled, vs retail's 2892).
 *   2) `ScaleBoxAboutCenterAndDraw`'s center-and-scale math is real Gekko
 *      paired-single (`psq_l`/`ps_sub`/`ps_madds0`/`psq_st` operating on
 *      {x0,y0}/{x1,y1} as 2 vec2 pairs) - the plain-scalar C shape compiled
 *      to 4 separate `fmadds`, not matching; hand-transcribed as an asm
 *      block (kero_ps_math_asm_blocks convention), fixing all 3 of its
 *      real inlined call sites (title screen, main menu one-shot,
 *      save-slot-select-await) at once.
 *   3) `DrawPulsingTitleBox` called `Sin` - a real, confirmed WRONG
 *      FUNCTION bug (this file's own top-of-file comment had already
 *      identified `SinPoly` as the real callee via direct disasm of
 *      its own body, but the fix was never actually applied until now).
 *      Its 2nd f32 parameter is confirmed dead here too (same as
 *      game/QuatSlerp.c's identical note) - passed as a harmless 0.0f.
 *   4) `g_screenFadeOverlay`/`g_fadeState` were both undersized (`u8[0xC]`/lone
 *      `u8`) vs their real symbol sizes (`0xA0`/`0x40`, config/GKREB2/
 *      symbols.txt) - same bug class as game/ShopStateUpdate.c's own fix.
 *      The undersized `g_fadeState` made MWCC wrongly pick 1-instruction
 *      SDA-relative addressing where retail's real (too-big-for-SDA)
 *      symbol needs full lis/addi addressing cached across the loop.
 *      Also threaded the update loop's own `handlers` local down into
 *      every draw helper as an explicit `u8 *base` parameter (instead of
 *      each helper re-referencing the `g_hubTransitionHandlers` global by
 *      name) so MWCC reuses ONE already-materialized base address across
 *      every draw call site instead of re-doing `lis+addi` per use - this
 *      alone accounted for a large share of fix #4's improvement.
 *
 * Remaining ~38% gap is systematic register-allocation renumbering
 * (nearly every GPR/FPR is shifted by a small constant offset from
 * retail's own choice throughout the whole function - e.g. retail's
 * `stmw r24` vs our `stmw r25`, one GPR short) plus a couple of isolated
 * `cmplwi`-vs-`cmpwi` mnemonic ties (semantically identical, e.g. the
 * `phase != 6` check) and one small `lbzu`-address-reuse trick at the very
 * end (retail reuses the already-materialized `&g_screenFadeOverlay` register via
 * displacement to also reach the adjacent `&g_fadeState`, exploiting that
 * `g_fadeState`'s real 0x40-byte span ends exactly where `g_screenFadeOverlay`
 * begins) - all textbook "register/instruction differs, logic already
 * correct" residuals per this project's own convention, not chased
 * further. Tried moving the new `base` local's declaration earlier to
 * force retail's extra duplicate `handlers`-in-2-registers copy - no
 * effect (MWCC already collapses it to 1 register either way), confirming
 * that specific gap isn't reachable via simple reordering.
 *
 * 2 MORE real fixes landed 2026-09-05 (61.79% -> 61.84% fuzzy, small but
 * both independently confirmed via report.json, not just eyeballed disasm):
 *   5) The `delta = (g_use60HzUpdate != 0) ? CC14 : CC10` ternary compiled
 *      to the OPPOSITE branch sense from retail (`beq`+swapped fall-
 *      through/branch bodies vs retail's `bne`) - flipping the source to
 *      `(g_use60HzUpdate == 0) ? CC10 : CC14` (same value either way, just
 *      restated from the other polarity) matched retail's real `bne`
 *      exactly.
 *   6) `item->promptScale > 75.398224f` / `item->promptScale -=
 *      75.398224f` computed the field-vs-constant `fcmpo` with the 2
 *      operands in swapped f0/f1 registers vs retail (a pure register-
 *      choice tie, not a real operand-order difference - both computed
 *      `promptScale > CC18` correctly). Reading `item->promptScale` into
 *      an explicit local BEFORE the comparison (forcing it to be computed
 *      before the constant load, per this project's documented "read one
 *      operand into its own named temp before the other is computed"
 *      technique) made MWCC choose the same f0/f1 assignment as retail -
 *      the whole `fcmpo`+`ble`+`fsubs` sequence is now byte-for-byte
 *      identical, register numbers included.
 * The remaining systematic 1-register-shift gap described above was NOT
 * resolved by either fix and is still the dominant remaining residual.
 *
 * MAJOR follow-up pass 2026-09-06 (61.84% -> 74.32% fuzzy, 8 more real bugs
 * found via a full section-by-section ground-truth disasm comparison, not
 * just the register-tiebreak polish the previous pass's comment implied
 * was all that was left):
 *   7) The draw-side switch was wrapped in a redundant `if (phase <= 8)`
 *      guard - retail relies ENTIRELY on the switch's own generated bounds
 *      check (a single `cmplwi r0,8; bgt <tail>`); the extra wrapping `if`
 *      compiled to a genuinely duplicate 2nd bounds check retail doesn't
 *      have. Removed - the plain `switch` alone reproduces retail's exact
 *      single check.
 *   8) `DrawMenuItemIcon`/`DrawMenuItemBox` (the interactive 3-item cursor
 *      list's icon/highlight-box helpers) took a `cursor` parameter cached
 *      ONCE by the caller from `item->cursor` - retail's real disasm
 *      re-reads `item->cursor` (offset 0x3) FRESH at each of the 6 calls
 *      (3 icons + 3 boxes), never caching it, and computes the offset as
 *      a direct `2 + (cursor==index)` arithmetic expression rather than a
 *      `selected ? 3 : 2` ternary (a ternary here compiles to an extra
 *      `neg/or/srwi` re-normalization of the already-0/1 comparison result
 *      that retail doesn't have). Fixed both: helpers now take `HubItem
 *      *item` and read `item->cursor` themselves (a fresh read per
 *      inlined instance), and the ternary was rewritten as direct
 *      arithmetic.
 *   9) `DrawOptionsBackground` (phase 4) was WRONG about what it draws on
 *      entry: this file's own prior comment claimed it shows the shared
 *      background + pulsing title box (like phase 2/3); real disasm shows
 *      it draws the shared background + the interactive 3-item MENU LIST
 *      instead - phase 4 never shows the pulsing box at all. Fixed the
 *      call and the doc comment.
 *  10) `DrawAwaitSaveSlotSelectLoadBackground` (phase 5) compared `prevPhase == 2` to
 *      decide between the pulsing box and the menu list - the literal
 *      constant was wrong, confirmed via the exact branch-target address
 *      in retail's disasm (`cmplwi r24,3; beq <menu-list-body>`): it's
 *      `prevPhase == 3`, not `2`. Since `prevPhase` is confirmed (this
 *      file's own earlier exhaustive-enumeration paragraph above) to
 *      always be exactly 3 whenever this handler runs, this had zero
 *      *observable* behavioral effect (the "always menu list, box branch
 *      dead" conclusion was accidentally still correct) but was the wrong
 *      constant on its own terms - fixed to match retail exactly.
 *  11) `ScaleBoxAboutCenterAndDraw` copied its `FloatUvRect` argument
 *      (`*(FloatUvRect*)srcBox`) lazily, right where the copy was first used
 *      inside the function - retail's real disasm performs this exact
 *      24-byte raw copy (6 plain `lwz`/`stw` word pairs, NOT paired-single)
 *      much EARLIER, immediately on entering `DrawPulsingTitleBox`, before
 *      even computing the pulse angle/scale. Restructured: the copy now
 *      happens at the top of `DrawPulsingTitleBox` itself, and
 *      `ScaleBoxAboutCenterAndDraw` takes an already-materialized
 *      `FloatUvRect *` instead of copying internally. This one fix alone
 *      closed the single largest remaining chunk of the gap (~8 points of
 *      fuzzy%) - every one of this box's 3 real inlined call sites had
 *      been affected.
 *  12) `DrawLoadingScreenBackground`'s (phase 0) `step` local
 *      (`item->initialized` used as an internal 0-14 counter) was BOTH
 *      cached across 3 separate checks (retail re-reads
 *      `item->initialized` fresh at each one - same "never cache" pattern
 *      as elsewhere in this file) AND, separately, its very first check
 *      (`step < 5` gating `DrawFullscreenGradientQuad`) had an
 *      INVERTED condition - confirmed via the branch target address
 *      (retail's `blt` jumps straight to the 2nd check's own first
 *      instruction, i.e. it SKIPS the call when step<5): the real
 *      condition is `step >= 5`, meaning the gradient quad only draws
 *      during the LATER half of the loading sequence, not the earlier
 *      half. Both fixed (removed the cached local entirely, flipped the
 *      condition).
 *  13) The per-tick update loop's own `phase = item->phase;` local, after
 *      being used once to index `handlers[phase]`, was reused again for
 *      the `result != phase` comparison and the `item->prevPhase = phase`
 *      store - retail re-reads `item->phase` fresh for BOTH of those,
 *      never reusing the earlier handler-table-index read. Fixed (index
 *      lookup still uses the cached read, since retail does too; the
 *      comparison/store now read `item->phase` directly). Also changed
 *      `phase`'s own declared type from `s32` to `u8` - retail's `phase !=
 *      6` check (a separate, later re-read of `item->phase`) uses
 *      `cmplwi` (unsigned); the `s32` declaration made ours compile
 *      `cmpwi` (signed) for that same otherwise-identical comparison.
 *  14) `DrawMainMenuBackground` (phase 3) computed its
 *      `item->initialized == 0` branch condition fresh at the branch
 *      point, right before choosing between the pulsing box and the menu
 *      list - retail's real disasm instead reads+reduces
 *      `item->initialized` to a plain 0/1 flag (a `neg/or/srwi`
 *      boolean-reduction sequence) immediately on ENTERING this function,
 *      BEFORE even calling `DrawSharedHubBackground`, keeping that flag
 *      alive in its own saved register across the intervening call. This
 *      is the opposite of this file's usual "never cache" rule, confirmed
 *      here specifically by the exact boolean-reduction instruction
 *      sequence appearing at function entry rather than at the branch
 *      point. Fixed by hoisting the flag computation to the top.
 *  15) `item->frameCopyPending` (HubItem.h +0x8) was declared a plain
 *      `s32` flag, with both its real callees (fn_800BEC88/ForwardToThpPlayerDrawDone)
 *      invoked on `&item->frameCopyPending` (address-of) per a PRIOR,
 *      never-independently-reverified same-project claim. Real
 *      ground-truth disasm at both call sites shows a single `lwz`
 *      loading the field's own VALUE (immediately reused unclobbered for
 *      the following `bl`, matching every sibling struct's
 *      `frameCopyPendingPtr` field/calling convention - WorldHubState.h/
 *      HolePreviewState.h/SaveSlotSelectState.h), never an `addi` address
 *      computation. Retyped the field to `s32 *frameCopyPendingPtr` and
 *      both call sites to pass it directly (74.32% -> 74.73%).
 *
 * Remaining ~25% gap after all of the above: (a) the same systematic
 * 1-register-shift described above, now also affecting the newer code;
 * (b) `DrawOptionsBackground`'s early-return guard clause
 * (`DrawSoundOptionsMenu` + return) compiles as the NEAR/fall-through
 * path with the main background+menu-list body pushed out as a far
 * branch target, while retail's real layout is the reverse (main body
 * near, the rare early-return call pushed to the far end, right before
 * phase 8 begins) - tried several equivalent restatements (inverted
 * condition, removing the early `return` in favor of a plain if/else,
 * matching bodies) and NONE changed MWCC's chosen layout at all, so
 * whatever heuristic controls this specific choice isn't reachable from
 * simple source restructuring; (c) `DrawMenuItemIcon`/`DrawMenuItemBox`'s
 * own `base + 0x38 + offset` address computation sometimes chains through
 * a scratch register instead of recomputing directly from the persistent
 * `base` register retail always uses - tried hoisting a `u8 *row = base +
 * 0x38;` local, which is DIRECTLY CONFIRMED HARMFUL, not neutral: it pushed
 * these two helpers over MWCC's `-inline auto` complexity threshold,
 * un-inlining them into real separate `bl`s and collapsing the compiled
 * function from 2892 down to 1656 bytes (52.2% fuzzy) - reverted
 * immediately. Neither (b) nor (c) responded to any source-level technique
 * tried this pass; a real permuter run isn't possible here (this file has
 * a raw inline `asm{}` block embedded in `ScaleBoxAboutCenterAndDraw`,
 * which decomp-permuter's parser can't handle at all - see
 * kero_permuter_inline_asm_limitation memory).
 */
void UpdateLoadingScreenState(s32 tickCount) {
    HubPhaseHandler *handlers = (HubPhaseHandler *) g_hubTransitionHandlers;
    f32 delta = (g_use60HzUpdate == 0) ? 0.033333335f : 0.016666668f;
    HubItem *item = g_hubState;
    u8 *base = (u8 *) handlers;
    s32 i;
    u8 phase;

    {
        f32 promptScale = item->promptScale;
        if (promptScale > 75.398224f) {
            item->promptScale = promptScale - 75.398224f;
        }
    }

    for (i = 0; i < tickCount; i++) {
        u16 angle = item->scrollPhase;
        s32 result;

        angle += 1;
        item->scrollPhase = angle;
        if (angle >= 0x780) {
            item->scrollPhase = 0;
        }

        if (i > 0) {
            g_padStatus = UpdatePadSystem(0);
        }

        phase = item->phase;
        result = handlers[phase](item, g_padStatus, delta);

        /* Real disasm re-reads `item->phase` fresh for both the comparison
         * AND the prevPhase store below, rather than reusing the `phase`
         * local read above for the handler-table index - same "never
         * cache" pattern as elsewhere in this file. */
        if (result >= 0 && result != item->phase) {
            item->prevPhase = item->phase;
            item->phase = (u8) result;
            item->initialized = 0;
            item->xHeld = 0;
        }

        phase = item->phase;
        if (phase != HUB_PHASE_FIRST_BOOT) {
            if (item->xHeld != 0) {
                if (item->helpOverlayHandle == NULL) {
                    s32 mask = (phase == HUB_PHASE_OPTIONS_MENU) ? 6 : 0;
                    u8 *growAmount = fn_800B9B10(9);
                    item->helpOverlayHandle = SetupHubTransitionHintWidget(mask, -1, growAmount);
                }
            } else if (item->helpOverlayHandle != NULL) {
                ReleasePadTriggerPopupRecord(item->helpOverlayHandle);
                item->helpOverlayHandle = NULL;
            }
        }

        UpdateActiveWidgetRecords(g_padStatus->trg, delta);
        UpdateActivePadTriggerPopupRecords(g_padStatus->trg, delta);

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, delta);
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, delta);
        }
    }

    ResetRenderState();
    SetTextRenderState();

    phase = item->phase;
    switch (phase) {
    case HUB_PHASE_LOAD_SEQUENCE:
        DrawLoadingScreenBackground(item, base);
        break;
    case HUB_PHASE_TITLE_SCREEN:
        DrawTitleScreenBackground(item, base);
        break;
    case HUB_PHASE_MAIN_MENU:
        DrawMainMenuBackground(item, base);
        break;
    case HUB_PHASE_OPTIONS_MENU:
        DrawOptionsBackground(item, base);
        break;
    /* Real disasm's jump-table entries resolve to case bodies laid out in
     * this exact order (0, 2, 3, 4, 8, 5) - case 8's tiny body (just an
     * addi/addi/bl) physically sits BETWEEN case 4's and case 5's, not
     * after case 5 in source numeric order - so the switch's own case
     * order here matches retail's real source order, not ascending value
     * order. */
    case HUB_PHASE_LANGUAGE_SETTING:
        DrawLanguageSelectBackground(item);
        break;
    case HUB_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD:
        DrawAwaitSaveSlotSelectLoadBackground(item, base);
        break;
    default:
        break;
    }

    DrawActiveWidgetRecords();
    DrawActivePadTriggerPopupRecords();

    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
    if (item->frameCopyPendingPtr != NULL) {
        fn_800BEC88(item->frameCopyPendingPtr);
        if (item->textRenderPending != 0) {
            InitTextRenderState(item->textRenderPending);
        }
    }
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);

    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }
    if (g_fadeState.phase != 0) {
        DrawFadeState(&g_fadeState);
    }

    RestoreRenderState();
    FinishFrameCopy();

    if (item->frameCopyPendingPtr != NULL) {
        ForwardToThpPlayerDrawDone(item->frameCopyPendingPtr);
    }
}

/* FlushTextureCacheEntry's real signature is the 3-arg
 * (void *entry, s32 value, s32 flags) form (game/FlushMessageTextureCacheEntry.h)
 * - this file's own calls pass 4 distinct pieces (entry, srcPtr, size,
 * flags) instead, a 3rd inconsistent calling convention on top of the
 * 2 already documented as an unresolved oddity in that function's own
 * comment (raw_bytes_match 13/61, flagged there for a future pass).
 * Kept local rather than switching to the shared header. */


/* Real 4-argument call shape confirmed via THIS function's own disasm:
 * r3(entry)/r4(srcPtr)/r5(size)/r6(flags) are ALL populated at every one
 * of this function's 5 call sites, with no gaps - a 3rd, independent data
 * point beyond the 2 already-documented-as-inconsistent caller shapes in
 * game/FlushMessageTextureCacheEntry.c's own comment (that file's
 * canonical 3-arg `(entry, value, flags)` declaration matches neither this
 * shape nor its own 2 real Message.c callers, which use yet another
 * r4/r5-only shape skipping r3 entirely - a genuinely unresolved,
 * already-flagged ABI puzzle, not solved here). Declared function-local
 * (shadowing the canonical 3-arg extern) purely to reproduce THIS
 * function's own real register-per-argument shape, matching this
 * project's established convention for a locally-observed call
 * convention that conflicts with a shared declaration elsewhere (see
 * game/GameBoot.c's own FlushTextRingSegment1/2 shadow declarations). */

/**
 * @note Address: 0x80025874
 * @note Size: 0x128
 * @note Match: 100% (fuzzy)
 *
 * Phase 7 of g_hubTransitionHandlers (game/HubTransition.c) - the hub's real
 * "entry" phase, seeded as the very first phase by
 * InitLoadingScreenState.
 *
 * It loads `title%s.cat` (via the same generic
 * SetDvdReadMode/LoadDvdAssetEntry/SetSyncDvdRead LZ-asset-load sequence used
 * throughout this project) and, if the load succeeds, splits the decompressed
 * archive into 5 sub-images by reading 6 consecutive u32 offsets packed at
 * the start of the buffer (buf[1..6], i.e. a tiny embedded "sub-resource
 * directory" - each image is `buf + offset[i]`..`buf + offset[i+1]`) and
 * registers each one into the shared message-texture-cache system via 5 calls
 * to `FlushTextureCacheEntry`
 * (game/FlushMessageTextureCacheEntry.c), targeting `item->entries[0..4]`
 * (item+0x60/0x6c/0x78/0x84/0x90 - see game/HubItem.h for the full confirmed
 * struct, including this array's own real 0xC-byte stride and its individual
 * consumers: entries[0]/[1] feed game/HubTransitionUpdate.c's own
 * loading-screen crossfade, entries[2]/[3] feed the shared title/menu/options
 * background pair, and entries[4] IS OptionsMenuState.bgTextureCacheIndex).
 * The raw decompressed buffer pointer is stashed at `item->titleCatBuffer`
 * either way (even on a failed load, where it's just NULL) - not read back by
 * any currently-decompiled code, but confirmed (via the hub's own
 * not-yet-ported exit function) to be GameHeapFree'd on teardown.
 *
 * There is no separate g_gameStates entry or hub-transition phase that itself
 * IS a "title screen" - instead, this one-time entry phase preloads a shared
 * decoration/background texture set from title%s.cat (retail's DVD image
 * ships title_en.cat/title_sp.cat, 362KB/368KB) into the SAME shared hub
 * `item` every later phase reuses. game/SoundOptionsMenuDraw.c (phase 4's own
 * draw routine, landed separately) reads item+0x90's own +8 sub-field
 * (item+0x98) as a plain texture-cache index fed into BindTextTexture for its
 * OWN background - i.e. at least one of these 5 cached title%s.cat images is
 * reused by the Options menu too, not exclusive to a single "title screen".
 * These 5 slots are better understood as a shared decoration/background
 * texture set used across MULTIPLE hub-phase screens (loading, main menu,
 * Options...), loaded once here rather than per-phase - which still explains
 * why no separate title-screen state/phase was ever found (its background is
 * just one particular use of this shared, already-loaded pool), but does NOT
 * independently confirm a still-unfound MainMenuState.c draw routine uses
 * these SPECIFIC slots for a "PRESS START"/Help-overlay graphic - that
 * remains unconfirmed. The real title-screen DRAW routine (whatever shows the
 * background the user remembers, live behind UpdateMainMenuState's cursor) is
 * still not independently found.
 *
 * After the load, picks the next phase by `g_prevGameStateIndex`: -1 (first
 * boot) -> phase 0 (the loading sequence), 0x10 (Attract Mode) -> phase 2
 * (skip straight to the post-confirm delay, i.e. resume in progress), 0x13
 * (Hole Preview) -> phase 4 (Options, matching game/OptionsMenu.c's own
 * cross-confirmed reachability note), anything else -> starts ambient channel
 * 0 and enters phase 3 (the main menu).
 */
s32 HubTransitionEntry(HubItem *item) {
    s32 size;
    void *buf;

    SetDvdReadMode(1);
    buf = LoadDvdAssetEntry(&g_titleCatPath, &size);
    SetSyncDvdRead();

    if (buf != NULL) {
        u32 *offsets = (u32 *) buf;

        FlushTextureCacheEntry(&item->entries[0],
            (u8 *) buf + offsets[1], offsets[2] - offsets[1], 0);
        FlushTextureCacheEntry(&item->entries[2],
            (u8 *) buf + offsets[2], offsets[3] - offsets[2], 0x430);
        FlushTextureCacheEntry(&item->entries[3],
            (u8 *) buf + offsets[3], offsets[4] - offsets[3], 0x430);
        FlushTextureCacheEntry(&item->entries[1],
            (u8 *) buf + offsets[4], offsets[5] - offsets[4], 0);
        FlushTextureCacheEntry(&item->entries[4],
            (u8 *) buf + offsets[5], offsets[6] - offsets[5], 0x430);
    }

    item->titleCatBuffer = buf;

    if (g_prevGameStateIndex == -1) {
        return HUB_PHASE_LOAD_SEQUENCE;
    } else if (g_prevGameStateIndex == GAME_STATE_ATTRACT_MODE) {
        return HUB_PHASE_TITLE_SCREEN;
    } else if (g_prevGameStateIndex == GAME_STATE_HOLE_PREVIEW) {
        return HUB_PHASE_OPTIONS_MENU;
    } else {
        SetAmbientSoundChannel(0, 1);
        return HUB_PHASE_MAIN_MENU;
    }
}

/* Real 1-arg signature confirmed via this call site (called with the
 * state's own +0xa4 field). Possibly the same function
 * include/game/GameState.h's own HubTransitionUpdate writeup calls
 * "SetupHubTransitionHintWidget" at this identical address (a lazily-
 * allocated help-overlay handle, gated on a flag) - that identification
 * was made in a different investigation context and not independently
 * re-confirmed here, so kept as ReleasePadTriggerPopupRecord rather than asserting the
 * name. Not yet independently landed. */

/**
 * @note Address: 0x8002599C
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * GAME_STATE_LOADING (0)'s real exit handler: clears pad slot 1's
 * flags, mutes the ambient sound channel, conditionally releases the
 * state's own +0xa4 field via ReleasePadTriggerPopupRecord, conditionally frees the
 * state's own +0x9c and +0xa0 fields via GameHeapFree (clearing
 * each), then unconditionally frees the whole state blob via
 * GameHeapFree (no null check on `state` itself here, unlike sibling
 * exit handlers) and clears the state pointer.
 */
void ExitLoadingScreenState(void) {
    ClearPadSlotFlags(1);
    SetAmbientSoundChannel(0, 0);
    if (*(void **) ((u8 *) g_hubState + 0xa4) != NULL) {
        ReleasePadTriggerPopupRecord(*(void **) ((u8 *) g_hubState + 0xa4));
    }
    if (*(void **) ((u8 *) g_hubState + 0x9c) != NULL) {
        GameHeapFree(*(void **) ((u8 *) g_hubState + 0x9c));
        *(void **) ((u8 *) g_hubState + 0x9c) = NULL;
    }
    if (*(void **) ((u8 *) g_hubState + 0xa0) != NULL) {
        GameHeapFree(*(void **) ((u8 *) g_hubState + 0xa0));
        *(void **) ((u8 *) g_hubState + 0xa0) = NULL;
    }
    GameHeapFree(g_hubState);
    g_hubState = NULL;
}

/**
 * @note Address: 0x80025A30
 * @note Size: 0x130
 * @note Match: 100.00% (fuzzy)
 *
 * GAME_STATE_LOADING (0)'s real init handler - see game/GameStates.c's
 * own dispatch table. Clears g_levelTransitionParams entirely (the
 * results-screen input data written by several other states'
 * exit handlers - see game/ExitVsArenaState.c/game/
 * ExitVsSetupState.c's own comments), resets the scene,
 * calls the 2 still-unclaimed 0-arg siblings FreeAllWidgetRecords/ReleaseAllPadTriggerPopupRecords
 * (same pair game/ExitSaveScreenState.c/game/ExitSlideshowState.c
 * call), then InitSoundEngineState/ResetFontAtlases - the same
 * generic per-level-entry cleanup sequence game/InitGashaponState.c/
 * game/InitVsArenaState.c's own comments already document.
 *
 * Allocates a 0x500-byte state blob (GameHeapAlloc, zeroed) - this IS the
 * real HubItem (include/game/HubItem.h), confirmed via
 * game/HubTransitionUpdate.c's own identical GameHeapAlloc(0x500) callee
 * - and seeds its own byte 0 (HubItem.phase) to HUB_PHASE_ENTRY, the hub
 * dispatcher's real first phase (see include/game/HubTransition.h), then
 * stores it into g_hubState (this screen's own private blob pointer,
 * read by game/ExitLoadingScreenState.c but with a completely
 * different real struct shape/size accessed there - only a handful of
 * its 0x500 bytes are used by either landed function so far).
 *
 * Finishes by starting a full-screen fade from opaque to transparent black
 * on g_screenFadeOverlay (there is no loading progress bar), configuring
 * pad repeat, and setting g_frameTimeNeedsReset.
 *
 * Remaining gap: retail keeps `colorStart`'s first word in callee-saved r30
 * (with a matching prologue save/restore) because it computes both
 * argument addresses before the copy; this compile computes `&colorEnd`
 * after it and uses a volatile register instead.
 */
void InitLoadingScreenState(void) {
    void *state;
    Color4f colorEnd;
    Color4f colorStart;

    memset(&g_levelTransitionParams, 0, 0xAC);
    ResetScene(g_scene);
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    InitSoundEngineState();
    ResetFontAtlases();

    state = GameHeapAlloc(0x500);
    memset(state, 0, 0x500);

    colorStart = kFadeColorOpaqueBlack;
    colorEnd = kFadeColorTransparentBlack;

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart, &colorEnd, 0.5f, 0.5f);
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;

    *(u8 *) state = HUB_PHASE_ENTRY;
    g_hubState = state;
    ConfigurePadRepeatState(1, 0xF, 0xA, 5);
    g_frameTimeNeedsReset = 1;
}
