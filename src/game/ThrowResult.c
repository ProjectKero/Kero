#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/UpdateSuddenDeathThrowResult.h"
#include "game/PlayUISound.h"
#include "game/MTRandom.h"
#include "game/ResetThrowResultLayoutPhase2.h"
#include "game/ResetThrowResultLayoutPhase1.h"
#include "game/SwapActivePlayerActor.h"
#include "game/AdvanceThrowResultOutcome.h"
#include "game/Scene.h"
#include "game/DrawAttractModeThrowMarkerBoard.h"
#include "game/RenderPipelineState.h"
#include "game/DrawQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/SetTevPresetA.h"
#include "game/DrawEngineFlush.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/ResourceSlotTable.h"
#include "game/TextureCacheEntry.h"
#include "game/DrawMultilineText.h"
#include "game/LanguageStringTables.h"
#include "game/SetSlotOption.h"
#include "game/TevStageSetters.h"
#include "game/SharedConstants.h"
#include "game/DrawOffsetQuad.h"
#include "game/UiFrameRects.h"
#include "game/ThrowResultConstants.h"
#include "game/TickChannelApproachValues.h"
#include "game/TickApproachIntegratorWidget.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/LevelTransitionParams.h"
#include "game/StartThrowResultScreen.h"
#include "game/ResetThrowResultBoardLayout.h"
#include "game/SaveSlotState.h"
#include "game/CopyPlayerCustomization.h"
#include "game/ThrowResult.h"
#include "game/LayoutGlyphCells.h"
#include "game/InitThrowResultScreen.h"


/* Real signature confirmed via disasm: a 4-float "approach" integrator
 * (current@0, target@4, rate@8, threshold@0xC) - if |target-current| is
 * still past the threshold, nudges current toward target by rate and
 * returns TRUE; otherwise snaps current to target and returns FALSE.
 * Independently landed, TRUE 100%, at game/TickApproachIntegratorWidget.c. */


TexturedRect g_throwMarkerBoardRect = { 0, 0, 640, 480, 0, 0, 16384, -4096 };

TexturedRect g_stackedPanelRects[2] = {
    { 0, 0, 224, 48, 0, 9216, 7168, 15360 },
    { 0, 0, 224, 40, 7168, 9216, 14336, 14336 },
};

TexturedRect g_stackedPanelTextRect = { 0, 0, 216, 88, 2816, 10240, 9728, 15872 };

TexturedRect g_smallFrameRects[3] = {
    { 1, 1, 24, 55, 11808, 128, 12544, 7040 },
    { 0, 1, 8, 55, 12544, 128, 12800, 7040 },
    { 0, 1, 23, 55, 12832, 128, 13568, 7040 },
};

TexturedRect g_iconFrameRects[3] = {
    { 1, 1, 24, 47, 14368, 4672, 15104, 7616 },
    { 0, 1, 8, 47, 15104, 4672, 15360, 7616 },
    { 0, 1, 23, 47, 15392, 4672, 16128, 7616 },
};

TexturedRect g_frameIconsWhenSet[2] = {
    { 1, 1, 87, 23, 32, 10304, 2784, 11712 },
    { 1, 1, 87, 23, 32, 11840, 2784, 13248 },
};

TexturedRect g_frameIconsUnlessOne[2] = {
    { 1, 1, 87, 23, 32, 13376, 2784, 14784 },
    { 1, 1, 87, 23, 32, 14912, 2784, 16320 },
};

TexturedRect g_wideFrameRects[3] = {
    { 0, 0, 368, 32, 0, 0, 11776, 4096 },
    { 0, 0, 368, 8, 0, 4096, 11776, 5120 },
    { 0, 0, 368, 32, 0, 5120, 11776, 9216 },
};

TexturedRect g_wideFrameTextRects[2] = {
    { 0, 0, 6, 6, 16160, 64, 16352, 448 },
    { 0, 0, 360, 80, 0, 0, 11520, 5120 },
};

TexturedRect g_splitFrameRects[6] = {
    { 0, 0, 200, 32, 0, 0, 6400, 4096 },
    { 0, 0, 200, 8, 0, 4096, 6400, 5120 },
    { 0, 0, 200, 32, 0, 5120, 6400, 9216 },
    { 0, 0, 32, 32, 13568, 0, 14592, 4096 },
    { 0, 0, 32, 8, 13568, 4096, 14592, 5120 },
    { 0, 0, 32, 32, 13568, 5120, 14592, 9216 },
};

TexturedRect g_splitFrameTextRects[10] = {
    { 0, 0, 6, 6, 16160, 64, 16352, 448 },
    { 0, 0, 228, 80, 0, 5120, 7296, 10240 },
    { 0, 0, 8, 64, 15360, 0, 15616, 8192 },
    { 0, 0, 24, 64, 15616, 0, 16384, 8192 },
    { 0, 0, 24, 32, 15616, 8192, 16384, 12288 },
    { 0, 0, 24, 32, 15616, 12288, 16384, 16384 },
    { 0, 0, 8, 32, 15360, 12288, 15616, 16384 },
    { 0, 0, 24, 32, 14592, 12288, 15360, 16384 },
    { 0, 0, 24, 32, 14592, 8192, 15360, 12288 },
    { 0, 0, 24, 64, 14592, 0, 15360, 8192 },
};

TexturedRect g_windowFrameRects[10] = {
    { 0, 0, 6, 6, 16160, 64, 16352, 448 },
    { 0, 0, 7, 64, 13568, 0, 13792, 4096 },
    { 0, 0, 32, 64, 13824, 0, 14848, 4096 },
    { 0, 0, 32, 7, 13824, 4096, 14848, 4544 },
    { 0, 0, 32, 32, 14848, 2048, 15872, 4096 },
    { 0, 0, 7, 32, 15872, 0, 16096, 2048 },
    { 0, 0, 32, 32, 14848, 0, 15872, 2048 },
    { 0, 0, 32, 7, 11520, 4096, 12544, 4544 },
    { 0, 0, 64, 64, 11520, 0, 13568, 4096 },
    { 0, 0, 32, 32, 14336, 7680, 15360, 9728 },
};

TexturedRect g_offsetQuadRect = { 0, 0, 72, 96, 12032, 4608, 14336, 10752 };

TexturedRect g_throwMarkerIcons[18] = {
    { 0, 0, 48, 48, 0, 0, 1536, 6144 },
    { 0, 0, 48, 48, 1536, 0, 3072, 6144 },
    { 0, 0, 48, 48, 3072, 0, 4608, 6144 },
    { 0, 0, 48, 48, 4608, 0, 6144, 6144 },
    { 0, 0, 48, 48, 6144, 0, 7680, 6144 },
    { 0, 0, 48, 48, 7680, 0, 9216, 6144 },
    { 0, 0, 48, 48, 9216, 0, 10752, 6144 },
    { 0, 0, 48, 48, 10752, 0, 12288, 6144 },
    { 0, 0, 48, 48, 12288, 0, 13824, 6144 },
    { 0, 0, 48, 48, 0, 6144, 1536, 12288 },
    { 0, 0, 48, 48, 1536, 6144, 3072, 12288 },
    { 0, 0, 48, 48, 3072, 6144, 4608, 12288 },
    { 0, 0, 48, 48, 4608, 6144, 6144, 12288 },
    { 0, 0, 48, 48, 6144, 6144, 7680, 12288 },
    { 0, 0, 48, 48, 7680, 6144, 9216, 12288 },
    { 0, 0, 48, 48, 9216, 6144, 10752, 12288 },
    { 0, 0, 48, 48, 10752, 6144, 12288, 12288 },
    { 0, 0, 48, 48, 12288, 6144, 13824, 12288 },
};

TexturedRect g_throwResultCornerRectA = { 0, 0, 64, 64, 12288, 0, 16384, 8192 };

TexturedRect g_throwResultCornerRectB = { 0, 0, 48, 56, 14848, 12800, 16384, 16384 };

ThrowMarkerEntry g_throwMarkerDraws[8] = {
    { DrawStackedPanelText, DrawStackedPanel },
    { DrawFrameWithIconWhenSet, DrawSmallFrame },
    { DrawFrameWithIconUnlessOne, DrawSmallFrame },
    { DrawWideFrameText, DrawWideFrame },
    { DrawSplitFrameText, DrawSplitFrame },
    { DrawOffsetQuadWithScroll, NULL },
    { DrawWindowFrame, DrawWindowFrameCopy },
    { DrawAlphaBlendedOffsetQuad, NULL },
};

/**
 * @note Address: 0x80069BE0
 * @note Size: 0x1494
 * @note Match: 90.56% (fuzzy)
 *
 * Attract Mode's slot-7 per-"kind" sub-state handler (an entry of
 * the `g_attractModePhaseHandlers` table) - by far the largest of the 10 entries. Runs while the active
 * player's throw-result caption/board is on screen (see
 * game/LevelStateUpdateAttractMode.c's own top comment): first
 * accumulates the active pad's own analog-stick tilt into a persistent
 * X/Y "flick" counter (`sub->unk0`/`sub->unk4`, wrapping every 0x1E units
 * into `sub->unk808`/`+4`'s own -0x1F4..0x1F4 range) and OR's the real
 * D-pad-shaped bits 1/2/4/8 (PAD_BUTTON_LEFT/RIGHT/DOWN/UP) into a local
 * event mask alongside the pad's own real `trg` bits (so a stick flick is
 * treated exactly like a D-pad press) - then dispatches on
 * `sub->unk9` (the "throw-result board" sub-state: 0 = idle/waiting,
 * 1/2 = 2 different board layouts, each installed by ResetThrowResultLayoutPhase1/
 * ResetThrowResultLayoutPhase2 respectively, 3 = "board dismissed", default = -1 "no
 * change").
 *
 * The core "which sound/caption to show" mechanism: whenever the event
 * mask's PAD_BUTTON_A bit is set (sub-state 1's own "advance a throw"
 * path), the active player's own 5-entry throw-outcome-code array
 * (`g_levelData + activePlayer*0xA0 + 0x14 + slot + 0x71`, values 4-17)
 * is read for the CURRENT throw slot and fed through an identical
 * 4-way grouping switch TWICE (once for "advance" and once for "undo"):
 * codes {7,9,12,13,16} -> `PlayUISound(0x155)`, {5,10,11,14,17} ->
 * `0x156`, {4,6,8} -> `0x157`, {15} -> `0x158` - i.e. the 14 possible
 * per-throw outcome codes collapse to only 4 shared sound effects,
 * grouped by (as far as could be determined from this function's own
 * control flow) throw-distance/quality tier, NOT by character identity:
 * the array is indexed by the ACTIVE PLAYER's own current-throw-slot
 * counter (`sub->unkC`/`unkD`, incremented/decremented like a small
 * deque, capped at 4-5 entries) rather than by any per-character
 * selector, and is a completely different array (different base, index
 * source, and value domain) than the per-character
 * voice-bank tables `g_attractCharacterPicks`/`g_sfxBanks` (game/LevelStateAttractMode.c) -
 * those are indexed by `g_levelTransitionParams` at level-SETUP time,
 * not by anything derived from this per-throw slot counter. No pointer
 * table referencing the project's trophy/name string blob
 * (game/sweep_data/sweep_data_80143640.c's own `"#1 Scooter"`-style
 * entries) was found anywhere in this function or its 5 callees either.
 *
 * The actual on-screen CAPTION text is not composed here: `AdvanceThrowResultOutcome`
 * (called with the same +0x71 outcome code) is what re-points the live
 * caption Actor (`g_levelData+0x298`) at one of 14 pre-existing,
 * pre-composed per-outcome caption Actors (`g_actorTable[code+0x12A]`,
 * i.e. slots 302-315) - see that function's own top comment for the full
 * mechanism and why the literal caption strings could not be
 * independently recovered from static analysis alone.
 *
 * `sub` is the level's ThrowResultScreen (LevelData+0x808). Confirmed via
 * m2c (build/GKREB2/asm/auto_01_80069BE0_text.s) + ground-truth disasm
 * of both internal switches; NonMatching, first cut - not
 * chased to byte-exact given the size of this function.
 *
 * The 2 identical 4-way sound-group switches ({7,9,12,13,16}/{5,10,11,14,17}/
 * {4,6,8}/{15}) match both retail tables' 14 entries index for index.
 *
 * REINVESTIGATED 2026-09-06 with a real `rawdiff` cross-check (not just
 * the fuzzy score): the earlier claim that 5 blocks were "individually
 * byte-correct at their own address range" did NOT hold up - a genuine
 * `tools/elfutil.py rawdiff` showed this compile's very first prologue
 * instruction already differed (frame 0xE0 vs retail's real 0xA0), because
 * those 5 blocks' fix had over-corrected: EVERY reused `.sdata2` constant
 * in a block got promoted to a persistent local, even ones only read in
 * that block's own pre-loop/pre-call straight-line setup section with no
 * loop or call afterward to actually require a callee-saved register.
 * Fixed by narrowing each such constant's C scope to a nested `{ }` block
 * that closes before the next loop/call, so it only ever needs a plain
 * volatile scratch FP register (matching retail's real choice) - applied
 * to case 0's if-branch, case 1's if-branch, and case 2's B-button reset
 * block (kDE94/kDE9C/kDEAC/kDEC4 in each, verified individually via
 * `rawdiff` after each edit). Case 0's else-branch and case 1's
 * else-branch already had no loop/call spanning their locals and needed
 * no change.
 *
 * A second, more fundamental structural bug found the same way: the
 * function-scope `u8 *c = (u8*)ctx;` local (used for `c[0xE]`-style active-
 * player-index lookups in 9 separate spots throughout the function,
 * including 3 spots reached only after multiple intervening
 * `PlayUISound`/`AdvanceThrowResultOutcome`/`MTRandom` calls) forced MWCC to keep it
 * alive in a callee-saved GPR for the ENTIRE function just for those late
 * reuses. Retail instead re-reads `g_levelData` (the real global backing
 * this data, per this file's own top comment) FRESH at each of those
 * sites - the same "don't cache across a scope boundary" default already
 * used elsewhere in this cluster (see ResetThrowResultLayoutPhase1.c's own top comment,
 * point 2). Replacing every `c[...]`/`c + ...` use with a fresh
 * `(u8*)g_levelData + ...` re-read (dropping the `c` local; `ctx` itself
 * is still used once, directly, for `sub = (u8*)ctx + 0x808`) freed 2 GPRs
 * and 3 FPRs. Combined with the scope-narrowing fix above, this compile's
 * prologue is now BYTE-IDENTICAL to retail's (same 0xA0 frame, same 4
 * GPRs r28-r31, same 5 FPRs f27-f31, same save order) - confirmed via
 * direct `rawdiff`, not just a fuzzy-percent guess. fuzzy_match_percent
 * moved 70.82% -> 74.23% as a direct, verified result (raw word-diff count
 * 1256 -> 1210).
 *
 * Remaining gap is real but NOT chased further this pass: past the
 * prologue, several locals (e.g. `sub`/`player`/`mask` in the very first
 * few statements) land in a correct SET of callee-saved registers but a
 * different specific NUMBER than retail assigns them - a genuine register-
 * rotation/tie-break residual (see kero_register_tiebreak_playbook
 * memory), not a logic bug; every field/global/branch touched by this
 * pass was independently verified correct via disasm. `tools/permuter_run.py`
 * (PERM_LINESWAP-style search) is the recommended next tool for this
 * specific residual class rather than further hand-tracing, given this
 * function's size (0x1494 bytes). `@483`/`@485` (real
 * `double`s, exactly 2^52 and 2^52+2^31 - the classic "magic-double
 * integer-to-float" bias constants) are used by retail's own
 * `MTRandom() & 0x7FFF` -> float conversions inside the per-slot init
 * loops and the `sub[0xB]*0x35`/`sub[0xC]*...`-style signed int-to-float
 * conversions - a plain `(f32)(...)` cast already reaches for this same
 * mechanism automatically once the surrounding block's other register
 * pressure matches retail's own (confirmed: these now resolve to their
 * real named symbols in the 3 fixed blocks above instead of anonymous
 * pool labels).
 *
 * NOTE: this pass could not run a full `ninja build/GKREB2/main.dol` to
 * sanity-check the complete link - the shared `orig/GKREB2` checkout (the
 * extracted retail disc image every worktree's dtk split depends on) was
 * found wiped empty on the shared main checkout partway through the prior
 * session, from a cause outside this worktree's own actions; this was
 * fixed for this pass by the coordinator re-junctioning `orig`/
 * `tools/m2c`/`tools/permuter` to the main checkout's shared copies. Every
 * fix in this file was verified via a real per-function `ninja` build
 * (`build/GKREB2/src/game/UpdateSuddenDeathThrowResult.o`) diffed
 * against this worktree's own `build/GKREB2/obj/*.o` retail passthrough
 * object via `tools/elfutil.py rawdiff`/`diff`, plus a full
 * `ninja build/GKREB2/report.json` to confirm the real aggregate
 * `fuzzy_match_percent` moved as expected.
 */
s32 UpdateSuddenDeathThrowResult(LevelData *ctx, PadSlot *pad, f32 dt) {
    ThrowResultScreen *board = &ctx->throwResult;
    u8 *sub = (u8 *) board;
    PlayerState *player = &g_levelData->playerStates[g_levelData->activePlayer];
    u32 mask = pad->trg;
    s8 stickX = pad->prevStickX;
    s8 stickY = pad->prevStickY;

    if (stickX < -0x1E) {
        if (board->field000 == 0) {
            mask |= PAD_BUTTON_LEFT;
        }
        board->field000 = stickX + board->field000 + 0x1E;
    } else if (stickX > 0x1E) {
        if (board->field000 == 0) {
            mask |= PAD_BUTTON_RIGHT;
        }
        board->field000 = (stickX + board->field000) - 0x1E;
    } else {
        board->field000 = 0;
    }

    if (stickY < -0x1E) {
        if (board->field004 == 0) {
            mask |= PAD_BUTTON_DOWN;
        }
        board->field004 = stickY + board->field004 + 0x1E;
    } else if (stickY > 0x1E) {
        if (board->field004 == 0) {
            mask |= PAD_BUTTON_UP;
        }
        board->field004 = (stickY + board->field004) - 0x1E;
    } else {
        board->field004 = 0;
    }

    if (board->field000 < -0x1F4) {
        mask |= PAD_BUTTON_LEFT;
        board->field000 += 0xC8;
    } else if (board->field000 > 0x1F4) {
        mask |= PAD_BUTTON_RIGHT;
        board->field000 -= 0xC8;
    }
    if (board->field004 < -0x1F4) {
        mask |= PAD_BUTTON_DOWN;
        board->field004 += 0xC8;
    } else if (board->field004 > 0x1F4) {
        mask |= PAD_BUTTON_UP;
        board->field004 -= 0xC8;
    }

    switch (board->phase) {
    default:
        return -1;
    case 3:
        return (board->fadeAlpha[0] == 0) ? 0 : -1;

    case 0:
        if (mask & PAD_BUTTON_B) {
            s32 i;
            u8 *e;

            if ((g_levelData->playerStates[g_levelData->activePlayer].field00 != 0) || ((u8) (g_levelTransitionParams.exitReason - 4) <= 1U) || (g_levelTransitionParams.exitReason == 2)) {
                /* Retail caches each 2+-use constant here into a local
                 * (5 of them - kDE90/kDEB0/kDEB4/kDEB8, plus the
                 * implicit MTRandom-conversion magic-double bias - stay
                 * resident in real callee-saved FP registers across the
                 * loop's own MTRandom() calls) instead of re-reading
                 * every global fresh at every use, confirmed via
                 * ground-truth disasm - same pattern already fixed on
                 * the sibling ResetThrowResultLayoutPhase1.c. */
                f32 kDE90;
                f32 kDEB0;
                f32 kDEB4;
                f32 kDEB8;

                e = sub + 0x558;
                board->pairs[0][0].target = -250.0f;
                board->pairs[0][1].target = 106.0f;
                kDE90 = 0.1f;
                board->pairs[0][1].rate = kDE90;
                board->pairs[0][0].rate = kDE90;
                /* kDE94/kDE9C/kDEAC are only referenced in this pre-loop
                 * setup section (never inside the loop below) - scoping
                 * them to their own nested block that closes before the
                 * loop begins matches retail's real register choice: they
                 * stay in plain volatile scratch FP registers instead of
                 * being promoted to callee-saved ones like the 4 constants
                 * above/below that must actually survive the loop's own
                 * MTRandom() calls. */
                {
                    f32 kDE94 = 650.0f;
                    f32 kDE9C = 0.3f;
                    f32 kDEAC = 0.2f;

                    board->pairs[1][0].target = kDE94;
                    board->pairs[1][1].target = 126.0f;
                    board->pairs[1][1].rate = kDE9C;
                    board->pairs[1][0].rate = kDE9C;
                    board->pairs[3][0].target = -400.0f;
                    board->pairs[3][1].target = 207.0f;
                    board->pairs[3][1].rate = kDE9C;
                    board->pairs[3][0].rate = kDE9C;
                    board->pairs[6][0].target = kDE94;
                    board->pairs[6][1].target = 298.0f;
                    board->pairs[6][1].rate = kDEAC;
                    board->pairs[6][0].rate = kDEAC;
                }
                kDEB0 = 460.0f;
                kDEB4 = 0.0f;
                kDEB8 = 9.155553e-06f;
                for (i = 0; i < 5; i++) {
                    *(f32 *) (e + 0x14) = kDEB0;
                    *(f32 *) (e + 0x24) = kDEB4;
                    *(f32 *) (e + 0x18) = (kDEB8 * (f32) (MTRandom() & 0x7FFF)) + kDE90;
                    *(f32 *) (e + 0x28) = (kDEB8 * (f32) (MTRandom() & 0x7FFF)) + kDE90;
                    *(f32 *) (e + 0x44) = kDEB4;
                    e += 0x50;
                }
                /* Retail re-reads these 2 fresh after the loop instead
                 * of reusing the still-live kDEB4/kDE9C values above -
                 * matching the project's usual "don't cache across a
                 * scope boundary" default. */
                board->slots[8][2].target = 0.0f;
                board->slots[8][2].rate = 0.3f;
                board->slots[8][4].target = 0.0f;
            } else {
                /* Same constant-caching pattern - here retail keeps
                 * ALL 5 reused constants (kDE9C/kDEC4/kDEC8/kDECC/
                 * kDEB4) live in scratch FP registers straight through
                 * to the very last store, since this whole block is a
                 * single straight-line run with no intervening call. */
                f32 kDE9C = 0.3f;
                f32 kDEC4 = 244.0f;
                f32 kDEC8 = 500.0f;
                f32 kDECC = 0.5f;
                f32 kDEB4 = 0.0f;

                board->pairs[0][0].target = 206.0f;
                board->pairs[0][1].target = -150.0f;
                board->pairs[0][1].rate = kDE9C;
                board->pairs[0][0].rate = kDE9C;
                board->pairs[1][0].target = kDEC4;
                board->pairs[1][1].target = kDEC8;
                board->pairs[1][1].rate = kDECC;
                board->pairs[1][0].rate = kDECC;
                board->pairs[2][0].target = kDEC4;
                board->pairs[2][1].target = kDEC8;
                board->pairs[2][1].rate = kDECC;
                board->pairs[2][0].rate = kDECC;
                board->slots[8][2].target = kDEB4;
                board->slots[8][2].rate = kDE9C;
                board->slots[8][4].target = kDEB4;
            }
            board->phase = 3;
            ClearPadSlotFlags(1);
            board->started = 0;
            board->fades[0].target = 0.0f;
            board->fades[0].rate = 0.4f;
            PlayUISound(0x188);
        } else if (mask & PAD_BUTTON_A) {
            PlayUISound(0x178);
            if (board->field00B != 0) {
                ResetThrowResultLayoutPhase2(board);
            } else {
                ResetThrowResultLayoutPhase1(board);
            }
        } else {
            if (mask & PAD_BUTTON_UP) {
                if (board->field00B != 0) {
                    PlayUISound(0x184);
                    board->field00B = 0;
                    board->slots[8][1].target = 271.0f + (f32) (board->field00B * 0x35);
                } else {
                    PlayUISound(0x17C);
                }
            }
            if (mask & PAD_BUTTON_DOWN) {
                if (board->field00B == 0) {
                    PlayUISound(0x184);
                    board->field00B = 1;
                    board->slots[8][1].target = 271.0f + (f32) (board->field00B * 0x35);
                } else {
                    PlayUISound(0x17C);
                }
            }
        }
        return -1;

    case 1:
        if (mask & PAD_BUTTON_B) {
            if ((g_levelData->playerStates[g_levelData->activePlayer].field00 != 0) || ((u8) (g_levelTransitionParams.exitReason - 4) <= 1U) || (g_levelTransitionParams.exitReason == 2)) {
                /* Retail repeats case 0's whole B handler here, inner
                 * re-test and unreachable two-row layout included. */
                s32 i;
                u8 *e;

                if ((g_levelData->playerStates[g_levelData->activePlayer].field00 != 0) || ((u8) (g_levelTransitionParams.exitReason - 4) <= 1U) || (g_levelTransitionParams.exitReason == 2)) {
                    /* Retail caches each 2+-use constant here into a local
                     * (5 of them - kDE90/kDEB0/kDEB4/kDEB8, plus the
                     * implicit MTRandom-conversion magic-double bias - stay
                     * resident in real callee-saved FP registers across the
                     * loop's own MTRandom() calls) instead of re-reading
                     * every global fresh at every use, confirmed via
                     * ground-truth disasm - same pattern already fixed on
                     * the sibling ResetThrowResultLayoutPhase1.c. */
                    f32 kDE90;
                    f32 kDEB0;
                    f32 kDEB4;
                    f32 kDEB8;

                    e = sub + 0x558;
                    board->pairs[0][0].target = -250.0f;
                    board->pairs[0][1].target = 106.0f;
                    kDE90 = 0.1f;
                    board->pairs[0][1].rate = kDE90;
                    board->pairs[0][0].rate = kDE90;
                    /* kDE94/kDE9C/kDEAC are only referenced in this pre-loop
                     * setup section (never inside the loop below) - scoping
                     * them to their own nested block that closes before the
                     * loop begins matches retail's real register choice: they
                     * stay in plain volatile scratch FP registers instead of
                     * being promoted to callee-saved ones like the 4 constants
                     * above/below that must actually survive the loop's own
                     * MTRandom() calls. */
                    {
                        f32 kDE94 = 650.0f;
                        f32 kDE9C = 0.3f;
                        f32 kDEAC = 0.2f;

                        board->pairs[1][0].target = kDE94;
                        board->pairs[1][1].target = 126.0f;
                        board->pairs[1][1].rate = kDE9C;
                        board->pairs[1][0].rate = kDE9C;
                        board->pairs[3][0].target = -400.0f;
                        board->pairs[3][1].target = 207.0f;
                        board->pairs[3][1].rate = kDE9C;
                        board->pairs[3][0].rate = kDE9C;
                        board->pairs[6][0].target = kDE94;
                        board->pairs[6][1].target = 298.0f;
                        board->pairs[6][1].rate = kDEAC;
                        board->pairs[6][0].rate = kDEAC;
                    }
                    kDEB0 = 460.0f;
                    kDEB4 = 0.0f;
                    kDEB8 = 9.155553e-06f;
                    for (i = 0; i < 5; i++) {
                        *(f32 *) (e + 0x14) = kDEB0;
                        *(f32 *) (e + 0x24) = kDEB4;
                        *(f32 *) (e + 0x18) = (kDEB8 * (f32) (MTRandom() & 0x7FFF)) + kDE90;
                        *(f32 *) (e + 0x28) = (kDEB8 * (f32) (MTRandom() & 0x7FFF)) + kDE90;
                        *(f32 *) (e + 0x44) = kDEB4;
                        e += 0x50;
                    }
                    /* Retail re-reads these 2 fresh after the loop instead
                     * of reusing the still-live kDEB4/kDE9C values above -
                     * matching the project's usual "don't cache across a
                     * scope boundary" default. */
                    board->slots[8][2].target = 0.0f;
                    board->slots[8][2].rate = 0.3f;
                    board->slots[8][4].target = 0.0f;
                } else {
                    /* Same constant-caching pattern - here retail keeps
                     * ALL 5 reused constants (kDE9C/kDEC4/kDEC8/kDECC/
                     * kDEB4) live in scratch FP registers straight through
                     * to the very last store, since this whole block is a
                     * single straight-line run with no intervening call. */
                    f32 kDE9C = 0.3f;
                    f32 kDEC4 = 244.0f;
                    f32 kDEC8 = 500.0f;
                    f32 kDECC = 0.5f;
                    f32 kDEB4 = 0.0f;

                    board->pairs[0][0].target = 206.0f;
                    board->pairs[0][1].target = -150.0f;
                    board->pairs[0][1].rate = kDE9C;
                    board->pairs[0][0].rate = kDE9C;
                    board->pairs[1][0].target = kDEC4;
                    board->pairs[1][1].target = kDEC8;
                    board->pairs[1][1].rate = kDECC;
                    board->pairs[1][0].rate = kDECC;
                    board->pairs[2][0].target = kDEC4;
                    board->pairs[2][1].target = kDEC8;
                    board->pairs[2][1].rate = kDECC;
                    board->pairs[2][0].rate = kDECC;
                    board->slots[8][2].target = kDEB4;
                    board->slots[8][2].rate = kDE9C;
                    board->slots[8][4].target = kDEB4;
                }
                board->phase = 3;
                ClearPadSlotFlags(1);
                board->started = 0;
                board->fades[0].target = 0.0f;
                board->fades[0].rate = 0.4f;
                PlayUISound(0x188);
            } else {
                u8 *e = sub + 0x558;
                s32 i;

                /* Same constant-caching pattern as the if-branch above,
                 * confirmed via ground-truth disasm - but same real gap
                 * as case 0's if-branch had before its own fix: kDE9C/
                 * kDEC4/kDEAC are only ever read in this pre-loop setup
                 * section (never inside the loop), so they get their own
                 * nested scope that closes before the loop begins,
                 * matching retail's real choice of plain volatile scratch
                 * FP registers for them - only kDE90/kDEB0/kDEB4/kDEB8
                 * (which the loop's own MTRandom() calls require to
                 * survive) stay resident in real callee-saved registers. */
                f32 kDE90 = 0.1f;
                f32 kDEB0 = 460.0f;
                f32 kDEB4 = 0.0f;
                f32 kDEB8 = 9.155553e-06f;

                PlayUISound(0x17B);
                board->phase = 0;
                board->pairs[0][0].target = 206.0f;
                board->pairs[0][1].target = 125.0f;
                board->pairs[0][1].rate = kDE90;
                board->pairs[0][0].rate = kDE90;
                {
                    f32 kDE9C = 0.3f;
                    f32 kDEC4 = 244.0f;
                    f32 kDEAC = 0.2f;

                    board->pairs[1][0].target = kDEC4;
                    board->pairs[1][1].target = 223.0f;
                    board->pairs[1][1].rate = kDE9C;
                    board->pairs[1][0].rate = kDE9C;
                    board->pairs[2][0].target = kDEC4;
                    board->pairs[2][1].target = 276.0f;
                    board->pairs[2][1].rate = kDEAC;
                    board->pairs[2][0].rate = kDEAC;
                    board->slots[8][0].target = 371.0f;
                    board->slots[8][1].target = 271.0f + (f32) (board->field00B * 0x35);
                    board->slots[8][4].target = 255.0f;
                    board->pairs[3][0].target = -400.0f;
                    board->pairs[3][1].target = 207.0f;
                    board->pairs[3][1].rate = kDE9C;
                    board->pairs[3][0].rate = kDE9C;
                    board->pairs[6][0].target = 650.0f;
                    board->pairs[6][1].target = 298.0f;
                    board->pairs[6][1].rate = kDEAC;
                    board->pairs[6][0].rate = kDEAC;
                }
                for (i = 0; i < 5; i++) {
                    *(f32 *) (e + 0x14) = kDEB0;
                    *(f32 *) (e + 0x24) = kDEB4;
                    *(f32 *) (e + 0x18) = (kDEB8 * (f32) (MTRandom() & 0x7FFF)) + kDE90;
                    *(f32 *) (e + 0x28) = (kDEB8 * (f32) (MTRandom() & 0x7FFF)) + kDE90;
                    *(f32 *) (e + 0x44) = kDEB4;
                    e += 0x50;
                }
            }
        } else if (mask & PAD_BUTTON_A) {
            u8 slot = board->field00C;
            LevelData *level = g_levelData;
            s32 remaining = level->playerStates[level->activePlayer].thrownCount - 1;
            s32 thisOne = level->playerStates[level->activePlayer].stockedItems[slot] - 1;
            s32 kind;

            if (thisOne < 0) {
                kind = 4;
            } else if (thisOne < 3) {
                kind = 0;
            } else if (remaining < 0) {
                kind = 1;
            } else if (remaining == (s32) slot) {
                kind = 2;
            } else {
                kind = 3;
            }

            switch (kind) {
            case 0: {
                u8 idx = board->field00C;
                s32 pos;
                u8 *e;
                s32 i;

                PlayUISound(0x131);
                AdvanceThrowResultOutcome(player->stockedItems[idx]);
                if (player->thrownCount > idx) {
                    player->thrownCount -= 1;
                    board->pairs[7][0].target = (f32) (((player->thrownCount - 1) * 0x43) + 9);
                    board->pairs[7][0].rate = 0.4f;
                }

                /* pos/e are only read/written inside the loop below - not
                 * across the 2 calls above - so they're computed here
                 * (matching retail's real choice of plain volatile
                 * scratch registers for them) instead of upfront before
                 * the calls, which would otherwise force them into
                 * callee-saved registers for no reason. */
                pos = (idx * 0x43) + 0xB4;
                e = sub + (idx * 0x50);
                for (i = idx; i < 4; i++) {
                    player->stockedItems[i] = player->stockedItems[i + 1];
                    *(f32 *) (e + 0x55C) = (f32) pos;
                    *(f32 *) (e + 0x558) = (f32) (((i + 1) * 0x43) + 0xB4);
                    *(f32 *) (e + 0x560) = 0.4f;
                    pos += 0x43;
                    e += 0x50;
                }

                player->stockedItems[4] = 0;
                if (((u8 *) player)[board->field00C + 0x71] == 0) {
                    u8 curSlot;
                    s32 kind2;
                    u8 *slotRec = sub + (board->field00C * 0x50);

                    *(f32 *) (slotRec + 0x57C) = 1.0f;
                    *(f32 *) (slotRec + 0x580) = 0.3f;
                    if (board->field00C != 0) {
                        board->field00C -= 1;
                    }
                    slotRec = sub + (board->field00C * 0x50);
                    *(f32 *) (slotRec + 0x580) = 0.3f;

                    curSlot = board->field00C;
                    /* Re-reads g_levelData fresh here instead of reusing
                     * the outer `rec` - same "don't cache across a scope
                     * boundary" default as the rest of this file: `rec`
                     * would otherwise need to survive the calls above,
                     * costing a real callee-saved register it doesn't
                     * need (confirmed via ground-truth disasm - retail
                     * only needs 4 callee-saved GPRs total here). */
                    remaining = g_levelData->playerStates[g_levelData->activePlayer].thrownCount - 1;
                    thisOne = g_levelData->playerStates[g_levelData->activePlayer].stockedItems[curSlot] - 1;
                    if (thisOne < 0) {
                        kind2 = 4;
                    } else if (thisOne < 3) {
                        kind2 = 0;
                    } else if (remaining < 0) {
                        kind2 = 1;
                    } else if (remaining == (s32) curSlot) {
                        kind2 = 2;
                    } else {
                        kind2 = 3;
                    }
                    if (kind2 == 4) {
                        board->fades[2].target = 1.0f;
                        board->fades[2].rate = 0.4f;
                    } else {
                        board->fades[2].target = 0.0f;
                        board->fades[2].rate = 0.3f;
                    }
                    board->slots[8][0].target = 211.0f + (f32) (board->field00C * 0x43);
                }
                break;
            }
            case 1: {
                f32 pos;

                AdvanceThrowResultOutcome(player->stockedItems[slot]);
                player->thrownCount = board->field00C + 1;
                pos = (f32) ((board->field00C * 0x43) + 9);
                board->pairs[7][0].target = pos;
                board->pairs[7][0].current = pos;
                board->fades[1].target = 1.0f;
                board->fades[1].rate = 0.3f;

                switch (((u8 *) player)[board->field00C + 0x71]) {
                case 7: case 9: case 12: case 13: case 16:
                    PlayUISound(0x155);
                    break;
                case 5: case 10: case 11: case 14: case 17:
                    PlayUISound(0x156);
                    break;
                case 4: case 6: case 8:
                    PlayUISound(0x157);
                    break;
                case 15:
                    PlayUISound(0x158);
                    break;
                }
                break;
            }
            case 2:
                PlayUISound(0x178);
                AdvanceThrowResultOutcome(0);
                player->thrownCount = 0;
                board->fades[1].target = 0.0f;
                board->fades[1].rate = 0.4f;
                break;
            case 3:
                PlayUISound(0x178);
                AdvanceThrowResultOutcome(0);
                AdvanceThrowResultOutcome(((u8 *) player)[board->field00C + 0x71]);
                player->thrownCount = board->field00C + 1;
                board->pairs[7][0].target = (f32) ((board->field00C * 0x43) + 9);
                board->pairs[7][0].rate = 0.4f;

                switch (((u8 *) player)[board->field00C + 0x71]) {
                case 7: case 9: case 12: case 13: case 16:
                    PlayUISound(0x155);
                    break;
                case 5: case 10: case 11: case 14: case 17:
                    PlayUISound(0x156);
                    break;
                case 4: case 6: case 8:
                    PlayUISound(0x157);
                    break;
                case 15:
                    PlayUISound(0x158);
                    break;
                }
                break;
            default:
                PlayUISound(0x17C);
                break;
            }
        } else {
            if (mask & PAD_BUTTON_LEFT) {
                if (board->field00C != 0) {
                    s32 kind;
                    u8 curSlot;
                    s32 remaining, thisOne;
                    u8 *e0 = sub + (board->field00C * 0x50);

                    PlayUISound(0x184);
                    *(f32 *) (e0 + 0x57C) = 1.0f;
                    *(f32 *) (e0 + 0x580) = 0.3f;
                    board->field00C -= 1;
                    e0 = sub + (board->field00C * 0x50);
                    *(f32 *) (e0 + 0x580) = 0.3f;
                    board->slots[8][0].target = 211.0f + (f32) (board->field00C * 0x43);

                    curSlot = board->field00C;
                    /* Re-reads g_levelData fresh here instead of reusing
                     * the outer `rec` - same "don't cache across a scope
                     * boundary" default as the rest of this file: `rec`
                     * would otherwise need to survive the calls above,
                     * costing a real callee-saved register it doesn't
                     * need (confirmed via ground-truth disasm - retail
                     * only needs 4 callee-saved GPRs total here). */
                    remaining = g_levelData->playerStates[g_levelData->activePlayer].thrownCount - 1;
                    thisOne = g_levelData->playerStates[g_levelData->activePlayer].stockedItems[curSlot] - 1;
                    if (thisOne < 0) {
                        kind = 4;
                    } else if (thisOne < 3) {
                        kind = 0;
                    } else if (remaining < 0) {
                        kind = 1;
                    } else if (remaining == (s32) curSlot) {
                        kind = 2;
                    } else {
                        kind = 3;
                    }
                    if (kind == 4) {
                        board->fades[2].target = 1.0f;
                        board->fades[2].rate = 0.4f;
                    } else {
                        board->fades[2].target = 0.0f;
                        board->fades[2].rate = 0.3f;
                    }
                } else {
                    PlayUISound(0x17C);
                }
            }
            if (mask & PAD_BUTTON_RIGHT) {
                u8 curIdx = board->field00C;
                if ((curIdx < 4U) && (player->stockedItems[curIdx + 1] != 0)) {
                    s32 kind;
                    u8 curSlot;
                    s32 remaining, thisOne;
                    u8 *e0 = sub + (board->field00C * 0x50);

                    PlayUISound(0x184);
                    *(f32 *) (e0 + 0x57C) = 1.0f;
                    *(f32 *) (e0 + 0x580) = 0.3f;
                    board->field00C += 1;
                    e0 = sub + (board->field00C * 0x50);
                    *(f32 *) (e0 + 0x580) = 0.3f;
                    board->slots[8][0].target = 211.0f + (f32) (board->field00C * 0x43);

                    curSlot = board->field00C;
                    /* Re-reads g_levelData fresh here instead of reusing
                     * the outer `rec` - same "don't cache across a scope
                     * boundary" default as the rest of this file: `rec`
                     * would otherwise need to survive the calls above,
                     * costing a real callee-saved register it doesn't
                     * need (confirmed via ground-truth disasm - retail
                     * only needs 4 callee-saved GPRs total here). */
                    remaining = g_levelData->playerStates[g_levelData->activePlayer].thrownCount - 1;
                    thisOne = g_levelData->playerStates[g_levelData->activePlayer].stockedItems[curSlot] - 1;
                    if (thisOne < 0) {
                        kind = 4;
                    } else if (thisOne < 3) {
                        kind = 0;
                    } else if (remaining < 0) {
                        kind = 1;
                    } else if (remaining == (s32) curSlot) {
                        kind = 2;
                    } else {
                        kind = 3;
                    }
                    if (kind == 4) {
                        board->fades[2].target = 1.0f;
                        board->fades[2].rate = 0.4f;
                    } else {
                        board->fades[2].target = 0.0f;
                        board->fades[2].rate = 0.3f;
                    }
                } else {
                    PlayUISound(0x17C);
                }
            }
        }
        return -1;

    case 2:
        if (mask & PAD_BUTTON_B) {
            u8 *e = sub + 0x558;
            s32 i;
            u32 r;
            f32 f2, f4;

            /* Same constant-caching pattern established above. Only
             * kDE90/kDEB4/kDEB8/kDEF8 truly need to survive across this
             * block's own repeated MTRandom() calls below and so stay in
             * real callee-saved registers; kDE9C/kDEC4/kDEAC are only
             * referenced in the pre-MTRandom() setup section, so (same
             * fix as case 0/case 1 above) they get their own nested scope
             * that closes before the first MTRandom() call. */
            f32 kDE90;
            f32 kDEB4;
            f32 kDEB8;
            f32 kDEF8;

            PlayUISound(0x17B);
            board->phase = 0;
            board->pairs[0][0].target = 206.0f;
            board->pairs[0][1].target = 125.0f;
            kDE90 = 0.1f;
            board->pairs[0][1].rate = kDE90;
            board->pairs[0][0].rate = kDE90;
            {
                f32 kDE9C = 0.3f;
                f32 kDEC4 = 244.0f;
                f32 kDEAC = 0.2f;

                board->pairs[1][0].target = kDEC4;
                board->pairs[1][1].target = 223.0f;
                board->pairs[1][1].rate = kDE9C;
                board->pairs[1][0].rate = kDE9C;
                board->pairs[2][0].target = kDEC4;
                board->pairs[2][1].target = 276.0f;
                board->pairs[2][1].rate = kDEAC;
                board->pairs[2][0].rate = kDEAC;
                board->slots[8][0].target = 371.0f;
                board->slots[8][1].target = 271.0f + (f32) (board->field00B * 0x35);
                board->slots[8][4].target = 255.0f;
                board->pairs[4][0].target = -300.0f;
                board->pairs[4][1].target = 207.0f;
                board->pairs[4][1].rate = kDE9C;
                board->pairs[4][0].rate = kDE9C;
                board->pairs[6][0].target = 650.0f;
                board->pairs[6][1].target = 298.0f;
                board->pairs[6][1].rate = kDEAC;
                board->pairs[6][0].rate = kDEAC;
            }
            kDEB4 = 0.0f;
            kDEB8 = 9.155553e-06f;
            kDEF8 = 400.0f;
            board->slots[5][1].target = kDEF8;
            board->slots[5][2].target = kDEB4;

            r = MTRandom() & 0x7FFF;
            f2 = (f32) r;
            board->slots[5][1].rate = (kDEB8 * f2) + kDE90;
            r = MTRandom() & 0x7FFF;
            f4 = (f32) r;
            f2 = (kDEB8 * f4) + kDE90;
            board->slots[5][2].rate = f2;
            board->slots[5][4].target = kDEB4;
            board->slots[6][1].target = kDEF8;
            board->slots[6][2].target = kDEB4;

            r = MTRandom() & 0x7FFF;
            f2 = (f32) r;
            board->slots[6][1].rate = (kDEB8 * f2) + kDE90;
            r = MTRandom() & 0x7FFF;
            f4 = (f32) r;
            f2 = (kDEB8 * f4) + kDE90;
            board->slots[6][2].rate = f2;
            board->slots[6][4].target = kDEB4;
            board->slots[7][1].target = kDEF8;
            board->slots[7][2].target = kDEB4;

            r = MTRandom() & 0x7FFF;
            f2 = (f32) r;
            board->slots[7][1].rate = (kDEB8 * f2) + kDE90;
            board->slots[7][2].rate = (kDEB8 * (f32) (MTRandom() & 0x7FFF)) + kDE90;
            board->slots[7][4].target = kDEB4;
        } else if (mask & PAD_BUTTON_A) {
            if (board->field00D != player->frogInPlay) {
                PlayUISound(0x178);
                player->frogInPlay = board->field00D;
                SwapActivePlayerActor(player->frogIds[board->field00D] - 1, player->frogs[board->field00D]);
                board->pairs[5][0].target = (f32) ((board->field00D * 0x43) + 9);
                board->pairs[5][0].rate = 0.4f;
                if (board->field00D == g_levelData->playerStates[g_levelData->activePlayer].frogInPlay) {
                    board->fades[2].target = 1.0f;
                    board->fades[2].rate = 0.4f;
                } else {
                    board->fades[2].target = 0.0f;
                    board->fades[2].rate = 0.3f;
                }
            } else {
                PlayUISound(0x17C);
            }
        } else {
            if (mask & PAD_BUTTON_LEFT) {
                if (board->field00D != 0) {
                    u8 *e0 = sub + (board->field00D * 0x50);

                    PlayUISound(0x184);
                    *(f32 *) (e0 + 0x70C) = 1.0f;
                    *(f32 *) (e0 + 0x710) = 0.3f;
                    board->field00D -= 1;
                    e0 = sub + (board->field00D * 0x50);
                    *(f32 *) (e0 + 0x710) = 0.3f;
                    board->slots[8][0].target = 282.0f + (f32) (board->field00D * 0x43);
                    if (board->field00D == g_levelData->playerStates[g_levelData->activePlayer].frogInPlay) {
                        board->fades[2].target = 1.0f;
                        board->fades[2].rate = 0.4f;
                    } else {
                        board->fades[2].target = 0.0f;
                        board->fades[2].rate = 0.3f;
                    }
                } else {
                    PlayUISound(0x17C);
                }
            }
            if (mask & PAD_BUTTON_RIGHT) {
                u8 curIdx = board->field00D;
                if ((curIdx < 2U) && (player->frogIds[curIdx + 1] != 0)) {
                    u8 *e0 = sub + (board->field00D * 0x50);

                    PlayUISound(0x184);
                    *(f32 *) (e0 + 0x70C) = 1.0f;
                    *(f32 *) (e0 + 0x710) = 0.3f;
                    board->field00D += 1;
                    e0 = sub + (board->field00D * 0x50);
                    *(f32 *) (e0 + 0x710) = 0.3f;
                    board->slots[8][0].target = 282.0f + (f32) (board->field00D * 0x43);
                    if (board->field00D == g_levelData->playerStates[g_levelData->activePlayer].frogInPlay) {
                        board->fades[2].target = 1.0f;
                        board->fades[2].rate = 0.4f;
                    } else {
                        board->fades[2].target = 0.0f;
                        board->fades[2].rate = 0.3f;
                    }
                } else {
                    PlayUISound(0x17C);
                }
            }
        }
        return -1;
    }
    return -1;
}

/**
 * @note Address: 0x8006B074
 * @note Size: 0xBDC
 * @note Match: 93.66% (fuzzy)
 *
 * Attract Mode's throw marker board, drawn by UpdateLevelStateAttractMode
 * while the active player's sub-state is 7 (the throw-result caption that
 * fn_80069BE0 drives is on screen). Draws:
 *  1. A translucent backdrop (g_throwMarkerBoardRect) tinted by `ctx->unk92C`.
 *  2. The 8 markers of g_throwMarkerDraws, each called with
 *     `(ctx, ctx+0x828+i*0x20, boardW, boardH, 9999.0f)`: every
 *     background first, then the foregrounds over GetResourceSlot(3)'s
 *     texture.
 *  3. One icon per nonzero code in the active player's outcome array at
 *     +0x71, from g_throwMarkerIcons[code - 1].
 *  4. A second icon pass for the 3-entry array at +0x73, whose texture comes
 *     from the per-index handle table at `g_levelData + (idx+0xC)*0xC +
 *     0x488`.
 *  5. The selected item's (`ctx->unkA` 1: g_activeStockedItemTable) or
 *     frog's (2: g_activeFrogRosterTable) name and description as two
 *     stacked captions via DrawMultilineText.
 *  6. A final shaking quad with the same corner offsets as
 *     UpdateLevelStateAttractMode's caption quad.
 *
 * NonMatching: register numbering, several small per-slot reads (+0x71/
 * +0x73/+0x85/+0x8C/+0x90) compile to an indexed `lbzx` where retail uses
 * `lbz` off a separately materialized pointer, and an f0/f1 swap in the
 * first loop's x/y conversion.
 */
void DrawAttractModeThrowMarkerBoard(ThrowResultScreen *ctx) {
    u8 *actor = (u8 *) g_scene->activeView;
    f32 boardW = (f32) *(u16 *) (actor + 0x158);
    f32 boardH = (f32) *(u16 *) (actor + 0x15A);
    ThrowMarkerEntry *table;
    PlayerState *player;
    TextureCacheEntry *entry;
    s32 i;

    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 0);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 0);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    SetChannelParams(0, 0xF, 0, 0, 0, 1);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    FlushChannelState();
    SetTexturedBlendState();
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    SetTevPresetA(1);
    DrawColoredQuad(&g_throwMarkerBoardRect, 1, ((u32) (s32) (255.0f * (0.5f * ctx->fades[0].current)) & 0xFF) | 0x6400);
    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 4);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, 0);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_APREV, 0);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);

    /* Retail calls GetResourceSlot(4) ONCE and caches the result across all
     * 3 uses here (confirmed via ground-truth disasm: cached in r28,
     * reused for the LoadTextureCacheEntry arg and the BindTextTexture arg) - not
     * 3 independent calls. */
    {
        TextureCacheEntry *slot4 = GetResourceSlot(4);
        if (slot4->handle == -1) {
            LoadTextureCacheEntry(slot4, 1, 0x430);
        }
        EnableBlendingA();
        BindTextTexture(slot4->boundIndex);
    }
    SetChannelParams(0, 0xF, 0, 0, 0, 1);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    FlushChannelState();
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_F32, 0);

    table = g_throwMarkerDraws;
    for (i = 0; i < 8; i++) {
        ThrowMarkerDrawFn f = table[i].drawBackground;
        if (f != NULL) {
            f(ctx, &ctx->pairs[i][0].current, boardW, boardH, 9999.0f);
        }
    }

    {
        TextureCacheEntry *slot3 = GetResourceSlot(3);
        if (slot3->handle == -1) {
            LoadTextureCacheEntry(slot3, 1, 0x430);
        }
        EnableBlendingA();
        BindTextTexture(slot3->boundIndex);
    }
    SetChannelParams(0, 0xF, 0, 0, 0, 1);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    FlushChannelState();

    for (i = 0; i < 8; i++) {
        ThrowMarkerDrawFn f = table[i].drawForeground;
        if (f != NULL) {
            f(ctx, &ctx->pairs[i][0].current, boardW, boardH, 9999.0f);
        }
    }

    /* Retail calls GetResourceSlot(6) ONCE (cached across the setup check
     * AND every loop-body BindTextTexture below), not once per loop
     * iteration - same single-cache pattern as the GetResourceSlot(4)/(3)
     * fix above, confirmed via ground-truth disasm. */
    {
        TextureCacheEntry *slot6 = GetResourceSlot(6);
        if (slot6->handle == -1) {
            LoadTextureCacheEntry(slot6, 1, 0x430);
        }

        /* The active player's stocked items. */
        player = &g_levelData->playerStates[g_levelData->activePlayer];
        for (i = 0; i < 5; i++) {
            u8 code = player->stockedItems[i];
            if (code != 0) {
                s32 x, y;

                EnableBlendingA();
                BindTextTexture(slot6->boundIndex);
                x = (s32) ctx->pairs[3][1].current + i * 0x43;
                y = (s32) ctx->pairs[3][0].current;
                SetTevPresetB(1);
                DrawQuadAtCorners(&g_throwMarkerIcons[code - 1], 1,
                    x + 0x17, y + 0x10, x + 0x47, y + 0x40);
            }
        }
    }

    /* Retail caches this global pointer HERE (right as the first loop
     * ends), in its own persistent register surviving every call in the
     * setup block below, reused later for the loop's `+0x4A8` access -
     * a real "cache the plain scalar global" case (see
     * kero_register_tiebreak_playbook's "don't-cache-fields" lever's
     * own documented exception for globals), confirmed via disasm. */
    {
        LevelData *level = g_levelData;
        u8 *lvl2 = (u8 *) level;

        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        SetTevOrder(0, 0xFF, 0xFF, 4);
        SetTexCoordGenCount(0);
        DisableTexCoordGen(0, 1, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
        FlushChannelState();

        /* A second, differently-indexed throw-outcome-style array
         * (+0x73..). Retail re-derives `g_levelData + ctx[0xE]*0xA0 +
         * 0x14` FRESH here instead of reusing the `player` local from
         * the first loop above (confirmed via ground-truth disasm: a
         * fresh sequence of lwz/lbz/mulli/add, not a cached register
         * carried across the intervening SetChannelParams/
         * SetTevOrder/etc. calls). */
        {
            PlayerState *player2 = &g_levelData->playerStates[g_levelData->activePlayer];
            for (i = 5; i < 8; i++) {
                u8 code2 = player2->frogIds[i - 5];
                if (code2 != 0) {
                    s32 dx = (i - 4) * 0x43;
                    TextureCacheEntry *texSlot = &g_levelData->textures[code2 + 0xC];
                    s32 x = (s32) ctx->pairs[4][0].current + dx;
                    s32 y = (s32) ctx->pairs[4][1].current;

                    EnableBlendingA();
                    BindTextTexture(level->textures[2].boundIndex);
                    EnableBlendingA();
                    BindTextTexture(texSlot->boundIndex);
                    SetTevPresetB(1);
                    DrawQuadAtCorners(&g_throwResultCornerRectA, 1, x - 0x31, y + 9, x + 7, y + 0x41);
                }
            }
        }
    }

    switch (ctx->layoutKind) {
    case 1: {
        u8 slot;
        PlayerState *player;
        s32 a;
        s32 b;
        s32 kind;
        s32 itemId;

        /* Retail calls SetFontAtlas(0) FIRST, before deriving player/a/b -
         * confirmed via ground-truth disasm. */
        SetFontAtlas(0);
        slot = ctx->field00C;
        player = &g_levelData->playerStates[g_levelData->activePlayer];
        a = player->thrownCount - 1;
        b = player->stockedItems[slot] - 1;
        if (b < 0) {
            kind = 4;
        } else if (b < 3) {
            kind = 0;
        } else if (a < 0) {
            kind = 1;
        } else if (a == (s32) slot) {
            kind = 2;
        } else {
            kind = 3;
        }
        DrawMultilineText((s32) ctx->pairs[6][0].current + 0x42, (s32) ctx->pairs[6][1].current + 0x14,
            0x12, 0x14, 0, g_activeVsSetupStringTable->itemActionPrompt[kind], 0xFFFF);
        /* item ID (0-16) into the language-selected STOCKED item table. */
        itemId = player->stockedItems[slot] - 1;
        if ((itemId >= 0) && (itemId <= 0x10)) {
            StockedItemEntry *e = &g_activeStockedItemTable[itemId];
            DrawMultilineText((s32) ctx->pairs[6][0].current + 0x1B, (s32) ctx->pairs[6][1].current + 0x36,
                0x12, 0x15, 0, e->name, 0xF8588FFF);
            DrawMultilineText((s32) ctx->pairs[6][0].current + 0x1B, (s32) ctx->pairs[6][1].current + 0x4B,
                0x12, 0x15, 1, e->desc, 0xBEA0FF);
        }
        break;
    }
    case 2: {
        u8 slot;
        u8 par1;
        s32 dir;
        s32 frogId;

        /* Same SetFontAtlas(0)-called-first fix as case 1 above. */
        SetFontAtlas(0);
        slot = ctx->field00D;
        par1 = g_levelData->playerStates[g_levelData->activePlayer].frogInPlay;
        /* Whether this frog slot is the one currently highlighted/in-use -
         * drives frogActionPrompt[dir+1] below: -1 -> [0] "In use", 0 ->
         * [1] "Swap frogs". 3 equivalent forms tried, compared via
         * elfutil.py diff_symbol raw mismatch count (this whole function
         * is still far from byte-exact, 172/776 words): this bit-twiddle
         * form (172), a `(slot==par1)?-1:0` ternary (173), and
         * `-(slot==par1)` (173). Picked the best-measured of the 3, NOT a
         * confirmed match - retail's real instructions at this spot are
         * close but not identical (retail computes the OR and the NOT as
         * 2 separate instructions, `or` then a self-`nor`; this compiles
         * to one fused `nor a,b`), and the raw count alone doesn't rule
         * out a 4th form doing better. A permuter run is the honest next
         * step to actually close this, not further hand-guessing. */
        dir = (s32) ~((slot - par1) | (par1 - slot)) >> 0x1F;
        DrawMultilineText((s32) ctx->pairs[6][0].current + 0x42, (s32) ctx->pairs[6][1].current + 0x14,
            0x12, 0x14, 0, g_activeVsSetupStringTable->frogActionPrompt[dir + 1], 0xFFFF);
        /* frog ID (0-14) into the language-selected 15-frog roster table. */
        frogId = g_levelData->playerStates[g_levelData->activePlayer].frogIds[slot] - 1;
        if ((frogId >= 0) && (frogId <= 0xE)) {
            FrogRosterEntry *e = &g_activeFrogRosterTable[frogId];
            DrawMultilineText((s32) ctx->pairs[6][0].current + 0x1B, (s32) ctx->pairs[6][1].current + 0x36,
                0x12, 0x15, 0, e->name, 0xF8588FFF);
            DrawMultilineText((s32) ctx->pairs[6][0].current + 0x1B, (s32) ctx->pairs[6][1].current + 0x4B,
                0x12, 0x15, 2, e->bio, 0xBEA0FF);
        }
        break;
    }
    }

    entry = GetResourceSlot(3);
    EnableBlendingA();
    BindTextTexture(entry->boundIndex);
    SetChannelParams(0, 0xF, 0, 0, 0, 1);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    FlushChannelState();
    SetTevPresetB(1);

    {
        f32 fc;
        f32 fx = ctx->slots[8][1].current - 25.0f;
        f32 fy;
        fc = ctx->slots[8][2].current;
        fy = ctx->slots[8][0].current - 15.0f;

        DrawQuadAtCorners(&g_throwResultCornerRectB, 1,
            (s32) -((7.0f * fc) - fy), (s32) -((6.0f * fc) - fx),
            (s32) ((41.0f * fc) + fy), (s32) ((50.0f * fc) + fx));
    }
}

/**
 * @note Address: 0x8006BC50
 * @note Size: 0xCC
 * @note Match: 100% (fuzzy)
 *
 * If `arg0`'s +0x93C alpha field (as a 0-255 byte) is nonzero, sets the
 * TEV preset then draws a fixed white quad with that alpha, offset by
 * `arg1`'s position (+0/+0x10) plus `arg0`'s +0x888/+0x898 offsets.
 * Real struct/field names unconfirmed; no caller found yet.
 */
void DrawAlphaBlendedOffsetQuad(void *arg0, f32 *arg1, f32 boardW, f32 boardH, f32 depth) {
    s32 dx, dy;

    dx = (s32) (arg1[0] + *(f32 *) ((u8 *) arg0 + 0x888));
    dy = (s32) (arg1[4] + *(f32 *) ((u8 *) arg0 + 0x898));
    if ((s32) (255.0f * *(f32 *) ((u8 *) arg0 + 0x93C)) != 0) {
        SetTevPresetA(1);
        DrawColoredQuadOffset(&g_offsetQuadRect, 1,
            (u8) (s32) (255.0f * *(f32 *) ((u8 *) arg0 + 0x93C)) | 0xFFFFFF00,
            dx, dy);
    }
}

/**
 * @note Address: 0x8006BD1C
 * @note Size: 0x7C
 * @note Match: 100.00% (fuzzy)
 *
 * Calls SetTevPresetB(1), then draws `g_offsetQuadRect` via
 * DrawQuadOffsetXY(&g_offsetQuadRect, 1, (s32)(b[0]+a->0x8a8),
 * (s32)(b[4]+a->0x8b8)) - a version of DrawStackedPanelText that also adds a scroll/camera-style offset (`a`'s own
 * +0x8a8/+0x8b8 floats) to the base position (`b`) before truncating -
 * similar offset family to this file's own DrawAlphaBlendedOffsetQuad
 * (+0x888/+0x898). One of g_throwMarkerDraws' entries.
 */
void DrawOffsetQuadWithScroll(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth) {
    u8 *aB = (u8 *) a;
    s32 dx = (s32) (b[0] + *(f32 *) (aB + 0x8a8));
    s32 dy = (s32) (b[4] + *(f32 *) (aB + 0x8b8));

    SetTevPresetB(1);
    DrawQuadOffsetXY(&g_offsetQuadRect, 1, dx, dy);
}

/**
 * @note Address: 0x8006BD98
 * @note Size: 0x3AC
 * @note Match: 94.21% (fuzzy)
 *
 * Draws a window's frame at `pos` ((pos[0], pos[4]) is its top left): the nine
 * pieces of g_windowFrameRects (corners, edges and the fill) and, when the window's
 * fade value (+0x94C, 0 to 1) is not zero, the tinted overlay on top of them.
 * A table entry; the window object's other fields are not known yet.
 *
 * NonMatching: register numbering of the locals (the pieces' edge values), and
 * the int to float bias constant, which retail shares from the pool.
 */
void DrawWindowFrame(void *window, f32 *pos, f32 boardW, f32 boardH, f32 depth) {
    s32 y;
    s32 x;
    s32 x2;
    s32 y2;
    s32 x3;
    s32 left;
    s32 right;
    s32 bottom;
    s32 top;
    s32 lower;
    f32 edge;

    x = (s32) pos[0];
    y = (s32) pos[4];
    SetTevPresetB(1);
    DrawQuadAtCorners(&g_windowFrameRects[0], 1, x + 0xA, y + 0x31, (s32) (((f32) (x + 0xA) + 440.0f) - 21.0f),
                      (s32) (((f32) (y + 0x31) + 128.0f) - 58.0f));
    x2 = x + 0x40;
    y2 = y + 0x40;
    DrawQuadAtCorners(&g_windowFrameRects[1], 1, x2, y, (s32) ((((f32) x2 + 440.0f) - 64.0f) - 32.0f), y2);
    edge = ((f32) x + 440.0f) - 32.0f;
    left = (s32) edge;
    right = (s32) (32.0f + edge);
    DrawQuadAtCorners(&g_windowFrameRects[2], 1, left, y, right, y2);
    lower = (s32) ((((f32) y2 + 128.0f) - 64.0f) - 32.0f);
    DrawQuadAtCorners(&g_windowFrameRects[3], 1, left, y2, right, lower);
    edge = ((f32) y + 128.0f) - 32.0f;
    top = (s32) edge;
    bottom = (s32) (32.0f + edge);
    DrawQuadAtCorners(&g_windowFrameRects[4], 1, left, top, right, bottom);
    x3 = x + 0x20;
    DrawQuadAtCorners(&g_windowFrameRects[5], 1, x3, top, (s32) ((((f32) x3 + 440.0f) - 32.0f) - 32.0f), bottom);
    DrawQuadAtCorners(&g_windowFrameRects[6], 1, x, top, x3, bottom);
    DrawQuadAtCorners(&g_windowFrameRects[7], 1, x, y2, x3, lower);
    DrawQuadAtCorners(&g_windowFrameRects[8], 1, x, y, x2, y2);
    if ((s32) (255.0f * *(f32 *) ((u8 *) window + 0x94C)) != 0) {
        SetTevPresetA(1);
        DrawColoredQuadOffset(&g_windowFrameRects[9], 1, (u8) (s32) (255.0f * *(f32 *) ((u8 *) window + 0x94C)) | 0xFFFFFF00, x + 0x1D, y + 0xD);
    }
}

/**
 * @note Address: 0x8006C144
 * @note Size: 0x3AC
 * @note Match: 94.21% (fuzzy)
 *
 * A byte-identical copy of DrawWindowFrame; the other table entry.
 */
void DrawWindowFrameCopy(void *window, f32 *pos, f32 boardW, f32 boardH, f32 depth) {
    s32 y;
    s32 x;
    s32 x2;
    s32 y2;
    s32 x3;
    s32 left;
    s32 right;
    s32 bottom;
    s32 top;
    s32 lower;
    f32 edge;

    x = (s32) pos[0];
    y = (s32) pos[4];
    SetTevPresetB(1);
    DrawQuadAtCorners(&g_windowFrameRects[0], 1, x + 0xA, y + 0x31, (s32) (((f32) (x + 0xA) + 440.0f) - 21.0f),
                      (s32) (((f32) (y + 0x31) + 128.0f) - 58.0f));
    x2 = x + 0x40;
    y2 = y + 0x40;
    DrawQuadAtCorners(&g_windowFrameRects[1], 1, x2, y, (s32) ((((f32) x2 + 440.0f) - 64.0f) - 32.0f), y2);
    edge = ((f32) x + 440.0f) - 32.0f;
    left = (s32) edge;
    right = (s32) (32.0f + edge);
    DrawQuadAtCorners(&g_windowFrameRects[2], 1, left, y, right, y2);
    lower = (s32) ((((f32) y2 + 128.0f) - 64.0f) - 32.0f);
    DrawQuadAtCorners(&g_windowFrameRects[3], 1, left, y2, right, lower);
    edge = ((f32) y + 128.0f) - 32.0f;
    top = (s32) edge;
    bottom = (s32) (32.0f + edge);
    DrawQuadAtCorners(&g_windowFrameRects[4], 1, left, top, right, bottom);
    x3 = x + 0x20;
    DrawQuadAtCorners(&g_windowFrameRects[5], 1, x3, top, (s32) ((((f32) x3 + 440.0f) - 32.0f) - 32.0f), bottom);
    DrawQuadAtCorners(&g_windowFrameRects[6], 1, x, top, x3, bottom);
    DrawQuadAtCorners(&g_windowFrameRects[7], 1, x, y2, x3, lower);
    DrawQuadAtCorners(&g_windowFrameRects[8], 1, x, y, x2, y2);
    if ((s32) (255.0f * *(f32 *) ((u8 *) window + 0x94C)) != 0) {
        SetTevPresetA(1);
        DrawColoredQuadOffset(&g_windowFrameRects[9], 1, (u8) (s32) (255.0f * *(f32 *) ((u8 *) window + 0x94C)) | 0xFFFFFF00, x + 0x1D, y + 0xD);
    }
}

/**
 * @note Address: 0x8006C4F0
 * @note Size: 0x90
 * @note Match: 100.00% (fuzzy)
 *
 * `a` is dead (retail's own body overwrites r3 before ever reading
 * it). Calls SetTevPresetB(1), then draws `g_splitFrameTextRects[0]` via
 * DrawQuadAtCorners with corners offset from the truncated
 * (round-toward-zero) x/y read from `b[0]`/`b[4]` (x+0x12,y+0xc,
 * x+0xd0,y+0x44), then draws `g_splitFrameTextRects[1]` via DrawQuadOffsetXY
 * using the same x/y unmodified. One of g_throwMarkerDraws' entries.
 */
void DrawSplitFrameText(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth) {
    s32 x = (s32) b[0];
    s32 y = (s32) b[4];

    SetTevPresetB(1);
    DrawQuadAtCorners(&g_splitFrameTextRects[0], 1, x + 0x12, y + 0xc, x + 0xd0, y + 0x44);
    DrawQuadOffsetXY(&g_splitFrameTextRects[1], 1, x, y);
}

/**
 * @note Address: 0x8006C580
 * @note Size: 0x10C
 * @note Match: 100.00% (fuzzy)
 *
 * A six-piece frame (a 200-wide left half, a 32-wide right cap): left cap,
 * body strip, bottom-left corner, top of the right half, its strip and its
 * bottom corner, all placed from the truncated x/y in `b[0]`/`b[4]`. `a` is dead.
 */
void DrawSplitFrame(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth) {
    s32 bottom;
    s32 mid;
    s32 shelf;
    s32 x;
    s32 y;

    x = (s32) b[0];
    y = (s32) b[4];

    SetTevPresetB(1);
    DrawQuadOffsetXY(&g_splitFrameRects[0], 1, x, y);
    shelf = y + 0x20;
    /* mid and bottom are first assigned inside the call, which is where retail
     * computes them (after the next quad address is formed). */
    DrawQuadAtCorners(&g_splitFrameRects[1], 1, x, shelf, mid = x + 0xC8, bottom = y + 0x38);
    DrawQuadOffsetXY(&g_splitFrameRects[2], 1, x, bottom);
    DrawQuadOffsetXY(&g_splitFrameRects[3], 1, mid, y);
    DrawQuadAtCorners(&g_splitFrameRects[4], 1, mid, shelf, x + 0xE8, bottom);
    DrawQuadOffsetXY(&g_splitFrameRects[5], 1, mid, bottom);
}

/**
 * @note Address: 0x8006C68C
 * @note Size: 0x90
 * @note Match: 100.00% (fuzzy)
 *
 * Byte-shape twin of DrawSplitFrameText:
 * `a` is dead. Calls SetTevPresetB(1), then draws
 * `g_wideFrameTextRects[0]` via DrawQuadAtCorners with corners offset from the
 * truncated (round-toward-zero) x/y read from `b[0]`/`b[4]`
 * (x+0x12,y+0xc,x+0x157,y+0x44), then draws `g_wideFrameTextRects[1]` via
 * DrawQuadOffsetXY using the same x/y unmodified. One of g_throwMarkerDraws' entries.
 */
void DrawWideFrameText(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth) {
    s32 x = (s32) b[0];
    s32 y = (s32) b[4];

    SetTevPresetB(1);
    DrawQuadAtCorners(&g_wideFrameTextRects[0], 1, x + 0x12, y + 0xc, x + 0x157, y + 0x44);
    DrawQuadOffsetXY(&g_wideFrameTextRects[1], 1, x, y);
}

/**
 * @note Address: 0x8006C71C
 * @note Size: 0xB8
 * @note Match: 100.00% (fuzzy)
 *
 * A three-piece wide frame (top cap, a 0x170-wide strip, bottom cap) placed
 * from the truncated x/y in `b[0]`/`b[4]`. `a` is dead.
 */
void DrawWideFrame(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth) {
    s32 bottom;
    s32 x = (s32) b[0];
    s32 y = (s32) b[4];

    SetTevPresetB(1);
    DrawQuadOffsetXY(&g_wideFrameRects[0], 1, x, y);
    bottom = y + 0x38;
    DrawQuadAtCorners(&g_wideFrameRects[1], 1, x, y + 0x20, x + 0x170, bottom);
    DrawQuadOffsetXY(&g_wideFrameRects[2], 1, x, bottom);
}

/**
 * @note Address: 0x8006C7D4
 * @note Size: 0xFC
 * @note Match: 100.00% (fuzzy)
 *
 * A three-piece frame (left cap, strip, right cap) with an icon on it: the
 * icon is the second picture unless the byte at a[0xB] is 1.
 */
void DrawFrameWithIconUnlessOne(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth) {
    s32 x = (s32) b[0];
    s32 y = (s32) b[4];
    s32 right;

    SetTevPresetB(1);
    DrawQuadOffsetXY(&g_iconFrameRects[0], 1, x, y);
    right = x + 0x78;
    DrawQuadAtCorners(&g_iconFrameRects[1], 1, x + 0x18, y + 1, right, y + 0x2F);
    DrawQuadOffsetXY(&g_iconFrameRects[2], 1, right, y);
    SetTevPresetB(1);
    DrawQuadOffsetXY(&g_frameIconsUnlessOne[((u8 *) a)[0xB] != 1], 1, x + 0x1C, y + 0xC);
}

/**
 * @note Address: 0x8006C8D0
 * @note Size: 0xF8
 * @note Match: 100.00% (fuzzy)
 *
 * The same three-piece frame as DrawFrameWithIconUnlessOne, with an icon that is the first
 * picture when the byte at a[0xB] is 0 and the second otherwise.
 */
void DrawFrameWithIconWhenSet(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth) {
    s32 x = (s32) b[0];
    s32 y = (s32) b[4];
    s32 right;

    SetTevPresetB(1);
    DrawQuadOffsetXY(&g_iconFrameRects[0], 1, x, y);
    right = x + 0x78;
    DrawQuadAtCorners(&g_iconFrameRects[1], 1, x + 0x18, y + 1, right, y + 0x2F);
    DrawQuadOffsetXY(&g_iconFrameRects[2], 1, right, y);
    SetTevPresetB(1);
    DrawQuadOffsetXY(&g_frameIconsWhenSet[((u8 *) a)[0xB] != 0], 1, x + 0x1C, y + 0xC);
}

/**
 * @note Address: 0x8006C9C8
 * @note Size: 0xC0
 * @note Match: 100.00% (fuzzy)
 *
 * A three-piece frame (left cap, 0x68-wide strip, right cap) placed one pixel
 * up and left of the truncated x/y in `b[0]`/`b[4]`. `a` is dead.
 */
void DrawSmallFrame(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth) {
    s32 y;
    s32 x;
    s32 right;

    x = (s32) b[0] - 1;
    y = (s32) b[4] - 1;

    SetTevPresetB(1);
    DrawQuadOffsetXY(&g_smallFrameRects[0], 1, x, y);
    right = x + 0x80;
    DrawQuadAtCorners(&g_smallFrameRects[1], 1, x + 0x18, y + 1, right, y + 0x37);
    DrawQuadOffsetXY(&g_smallFrameRects[2], 1, right, y);
}

/**
 * @note Address: 0x8006CA88
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy)
 *
 * `a` is dead (retail's own body overwrites r3 before ever reading it).
 * Calls SetTevPresetB(1), then draws `g_stackedPanelTextRect` via
 * DrawQuadOffsetXY(&g_stackedPanelTextRect, 1, (s32)b[0], (s32)b[4]) - the 2
 * float-to-int truncated (round-toward-zero) offsets read from `b`.
 * One of g_throwMarkerDraws' entries.
 */
void DrawStackedPanelText(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth) {
    s32 dx = (s32) b[0];
    s32 dy = (s32) b[4];

    SetTevPresetB(1);
    DrawQuadOffsetXY(&g_stackedPanelTextRect, 1, dx, dy);
}

/**
 * @note Address: 0x8006CAF4
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * `a` is dead (retail's own body overwrites r3 before ever reading it).
 * Calls SetTevPresetB(1), then draws both rects of
 * `g_stackedPanelRects` (a 2-element array) via DrawQuadOffsetXY, each with
 * the same truncated (round-toward-zero) offsets read from `b[0]`/
 * `b[4]` (except the 2nd call's dy offset has 0x30 added). One of g_throwMarkerDraws' entries.
 */
void DrawStackedPanel(void *a, f32 *b, f32 boardW, f32 boardH, f32 depth) {
    s32 dx = (s32) b[0];
    s32 dy = (s32) b[4];

    SetTevPresetB(1);
    DrawQuadOffsetXY(&g_stackedPanelRects[0], 1, dx, dy);
    DrawQuadOffsetXY(&g_stackedPanelRects[1], 1, dx, dy + 0x30);
}

/**
 * @note Address: 0x8006CB7C
 * @note Size: 0x174
 * @note Match: 100% (fuzzy)
 *
 * Steps 3 independent accumulators forward by `dt` in fixed
 * `0.033333335f` (~1/30s) increments, each running until its own
 * accumulator drops to 0.0f:
 * 1. Every tick, calls `TickApproachIntegratorWidget` on 5 approach-integrators (0x10
 *    bytes apart) in each of 9 groups (0x50 bytes apart) starting at
 *    `ctx+0x558` - a 9x5 grid of value-approach integrators.
 * 2. Every tick, calls `TickApproachIntegratorWidget` on 2 approach-integrators (0x10
 *    bytes apart) in each of 8 groups (0x20 bytes apart) starting at
 *    `ctx+0x828`.
 * 3. Every tick, calls `TickApproachIntegratorWidget` on 3 approach-integrators (0x10
 *    bytes apart) starting at `ctx+0x92C`, and after each call reads
 *    that integrator's own current value back out, scales it by
 *    `255.0f` (255.0f, the UNORM8 color-channel scale), and
 *    stores the truncated result as a byte into `ctx[0x928 + i]` -
 *    3 quantized RGB color-channel bytes derived from 3 smoothly-
 *    animated float channels.
 *
 * The outer `threshold`/`step`/`acc` locals must stay declared in
 * that order, and the 3rd block needs its own separate
 * `blockStep`/`blockThreshold` locals rather than reusing the outer
 * pair - both are load-bearing register-allocation constraints, not
 * style choices.
 */
void TickChannelApproachValues(ThrowResultScreen *ctx, f32 dt) {
    u8 *base = (u8 *) ctx;
    f32 threshold;
    f32 step;
    f32 acc;

    acc = dt;
    step = 0.033333335f;
    threshold = 0.0f;
    while (acc > threshold) {
        s32 i = 0;
        u8 *group = base + 0x558;

        for (; i < 9; i++) {
            TickApproachIntegratorWidget((ApproachValue *) (group + 0x00));
            TickApproachIntegratorWidget((ApproachValue *) (group + 0x10));
            TickApproachIntegratorWidget((ApproachValue *) (group + 0x20));
            TickApproachIntegratorWidget((ApproachValue *) (group + 0x30));
            TickApproachIntegratorWidget((ApproachValue *) (group + 0x40));
            group += 0x50;
        }
        acc -= step;
    }

    acc = dt;
    step = 0.033333335f;
    threshold = 0.0f;
    while (acc > threshold) {
        s32 i = 0;
        u8 *group = base + 0x828;

        for (; i < 8; i++) {
            TickApproachIntegratorWidget((ApproachValue *) (group + 0x00));
            TickApproachIntegratorWidget((ApproachValue *) (group + 0x10));
            group += 0x20;
        }
        acc -= step;
    }

    {
        f32 scale = 255.0f;
        f32 blockStep = 0.033333335f;
        f32 blockThreshold = 0.0f;
        while (dt > blockThreshold) {
            s32 i = 0;
            u8 *entry = base + 0x92C;

            for (; i < 3; i++) {
                TickApproachIntegratorWidget((ApproachValue *) entry);
                base[0x928 + i] = (s8) (scale * *(f32 *) entry);
                entry += 0x10;
            }
            dt -= blockStep;
        }
    }
}

/**
 * @note Address: 0x8006CCF0
 * @note Size: 0x144
 * @note Match: 100% (fuzzy)
 *
 * Starts the throw-result screen on the record `sub` (ctx+0x808 of the
 * attract/level state): clears its +0xB..+0xD bytes, has ResetThrowResultBoardLayout set up
 * its later phase, then either resets the layout through
 * ResetThrowResultLayoutPhase1 (when the active player's record has byte
 * +0x14 set, or the level was left for reason 2, 4 or 5) or lays out the
 * caption board at its resting positions. Finally sets up the pad's repeat
 * state, marks the screen started and plays UI sound 0x187.
 *
 * The active player's sub-record (the 0xA0-byte records start at
 * g_levelData+0x14 in this view) is indexed as an array of 0xA0-byte rows:
 * that spelling keeps the +0x14 as a displacement like retail. NonMatching
 * only for the int-to-float bias double, which lives in the pool shared
 * with the neighbouring throw-result functions.
 */
void StartThrowResultScreen(ThrowResultScreen *sub) {
    u8 *s = (u8 *) sub;
    u8 *rec;

    sub->field00D = 0;
    sub->field00C = 0;
    sub->field00B = 0;
    ResetThrowResultBoardLayout(sub);
    rec = ((u8 (*)[0xA0]) ((u8 *) g_levelData + 0x14))[*((u8 *) g_levelData + 0xE)];
    if (rec[0] != 0 ||
        (u8) (g_levelTransitionParams.exitReason - 4) <= 1 || g_levelTransitionParams.exitReason == 2) {
        ResetThrowResultLayoutPhase1(sub);
    } else {
        sub->phase = 0;
        sub->pairs[0][0].target = 206.0f;
        sub->pairs[0][1].target = 125.0f;
        sub->pairs[0][1].rate = 0.1f;
        sub->pairs[0][0].rate = 0.1f;
        sub->pairs[1][0].target = 244.0f;
        sub->pairs[1][1].target = 223.0f;
        sub->pairs[1][1].rate = 0.3f;
        sub->pairs[1][0].rate = 0.3f;
        sub->pairs[2][0].target = 244.0f;
        sub->pairs[2][1].target = 276.0f;
        sub->pairs[2][1].rate = 0.2f;
        sub->pairs[2][0].rate = 0.2f;
        sub->slots[8][0].target = 371.0f;
        sub->slots[8][1].target = 271.0f + (f32) (sub->field00B * 0x35);
        sub->slots[8][4].target = 255.0f;
    }
    ConfigurePadRepeatState(1, 0xF, 8, 4);
    sub->started = 1;
    PlayUISound(0x187);
}

/**
 * @note Address: 0x8006CE34
 * @note Size: 0x328
 * @note Match: 98.24% (fuzzy)
 *
 * NonMatching: retail batches several `.sdata2` float loads together
 * near the top of the function; this compile interleaves the same loads
 * with their stores instead - same values/logic, genuinely reordered
 * (confirmed via a truly standalone isolated compile, outside this
 * file's own fusion entirely, reproducing the identical instruction
 * shape - this predates the fusion and isn't a TU-sharing side effect).
 * Not chased further given the scale of the reorder.
 *
 * Attract Mode throw-result sub-state 2's own "reset visual layout"
 * helper - initializes the caption/board animation-tween fields of the
 * `sub` block (the same `ctx+0x808` working record fn_80069BE0's own
 * dispatch operates on) to their resting positions/colors, and rolls 3
 * pairs of `MTRandom()`-based random offsets (masked to 0x7FFF, scaled by
 * `9.155553e-06f`) for what looks like 3 independently-jittered visual
 * elements (score/streak/combo readouts, exact real-world label
 * unconfirmed). Sets `phase` and `layoutKind` to 2 (the pair
 * UpdateSuddenDeathThrowResult and DrawAttractModeThrowMarkerBoard switch
 * on). Confirmed via m2c (build/GKREB2/asm/auto_01_8006CCF0_text.s).
 *
 * INVESTIGATED 2026-09-06 (full ground-truth disasm pass, same session as
 * the sibling ResetThrowResultLayoutPhase1): 2 real structural gaps found and fixed here
 * (69.2% -> 74.7% fuzzy match):
 *   1) The first cut cached `g_levelData` once at function scope; retail
 *      re-reads it fresh independently in the 2 later blocks that use it
 *      (`ctx` is now scoped to each block, matching ResetThrowResultLayoutPhase1's own
 *      identical fix).
 *   2) 8 of this function's own repeated `.sdata2` float constants are
 *      genuinely reused WITHIN the same pre-`MTRandom()`-call batch (no
 *      intervening call), so retail caches them into locals too - fixed
 *      to match. The constants reused ACROSS separate `MTRandom()` calls
 *      (`20.0f`/`247.0f`/`1.0f`/`255.0f`/etc)
 *      are genuinely NOT cached by retail either - `MTRandom()` clobbers
 *      volatile FP registers, so retail reloads those fresh every time
 *      too; this file's plain repeated-literal reads for those were
 *      already correct and needed no change.
 * A small statement-reorder (permuter-found, real - re-verified against
 * report.json's fuzzy_match_percent, not just the permuter's own score)
 * closed one more gap. Remaining raw word diffs are pure register/
 * scheduling residuals. NonMatching.
 */
void ResetThrowResultLayoutPhase2(ThrowResultScreen *sub) {
    u8 *s = (u8 *) sub;
    u32 r0, r1;
    f32 kA;
    f32 kC;
    f32 kE;
    f32 kH;
    f32 kJ;
    f32 kK;
    f32 kM;
    f32 kN;

    sub->phase = 2;
    sub->layoutKind = 2;
    kA = 126.0f;
    sub->pairs[0][0].target = kA;
    sub->pairs[0][1].target = 106.0f;
    kC = 0.4f;
    sub->pairs[0][1].rate = kC;
    sub->pairs[0][0].rate = kC;
    sub->pairs[2][0].target = 345.0f;
    sub->pairs[2][1].target = kA;
    kE = 0.3f;
    sub->pairs[2][1].rate = kE;
    sub->pairs[2][0].rate = kE;
    sub->pairs[1][0].target = 244.0f;
    sub->pairs[1][1].target = 500.0f;
    kH = 0.5f;
    sub->pairs[1][1].rate = kH;
    sub->pairs[1][0].rate = kH;
    sub->pairs[4][0].current = 650.0f;
    kJ = 207.0f;
    sub->pairs[4][1].current = kJ;
    sub->pairs[4][0].target = kJ;
    sub->pairs[4][1].target = kJ;
    kK = 298.0f;
    sub->pairs[4][1].rate = kE;
    sub->pairs[4][0].rate = kE;
    sub->pairs[6][0].current = -450.0f;
    sub->pairs[6][1].current = kK;
    sub->pairs[6][0].target = 136.0f;
    sub->pairs[6][1].target = kK;
    kM = 0.2f;
    sub->pairs[6][1].rate = kM;
    sub->pairs[6][0].rate = kM;
    kN = 251.0f;
    sub->slots[5][0].target = kN;
    sub->slots[5][0].current = kN;
    sub->slots[5][1].current = 20.0f;
    sub->slots[5][1].target = 247.0f;
    sub->slots[5][2].target = 1.0f;

    r0 = MTRandom() & 0x7FFF;
    sub->slots[5][1].rate = (9.155553e-06f * (f32) r0) + 0.2f;
    r1 = MTRandom() & 0x7FFF;
    sub->slots[5][2].rate = (9.155553e-06f * (f32) r1) + 0.2f;

    sub->slots[5][4].target = 255.0f;
    sub->slots[6][0].target = 318.0f;
    sub->slots[6][0].current = 318.0f;
    sub->slots[6][1].current = 20.0f;
    sub->slots[6][1].target = 247.0f;
    sub->slots[6][2].target = 1.0f;

    r0 = MTRandom() & 0x7FFF;
    sub->slots[6][1].rate = (9.155553e-06f * (f32) r0) + 0.2f;
    r1 = MTRandom() & 0x7FFF;
    sub->slots[6][2].rate = (9.155553e-06f * (f32) r1) + 0.2f;

    sub->slots[6][4].target = 255.0f;
    sub->slots[7][0].target = 385.0f;
    sub->slots[7][0].current = 385.0f;
    sub->slots[7][1].current = 20.0f;
    sub->slots[7][1].target = 247.0f;
    sub->slots[7][2].target = 1.0f;

    r0 = MTRandom() & 0x7FFF;
    sub->slots[7][1].rate = (9.155553e-06f * (f32) r0) + 0.2f;
    r1 = MTRandom() & 0x7FFF;
    sub->slots[7][2].rate = (9.155553e-06f * (f32) r1) + 0.2f;

    sub->slots[7][4].target = 255.0f;
    sub->slots[8][0].target = 282.0f + (f32) (sub->field00D * 0x43);
    sub->slots[8][1].target = 281.0f;

    {
        u8 *ctx = (u8 *) g_levelData;

        if (sub->field00D == ((LevelData *) ctx)->playerStates[ctx[0xE]].frogInPlay) {
            sub->fades[2].target = 1.0f;
            sub->fades[2].rate = 0.4f;
        } else {
            sub->fades[2].target = 0.0f;
            sub->fades[2].rate = 0.3f;
        }
    }

    {
        u8 *ctx = (u8 *) g_levelData;
        f32 v = (f32) ((((LevelData *) ctx)->playerStates[ctx[0xE]].frogInPlay * 0x43) + 9);
        sub->pairs[5][0].target = v;
        sub->pairs[5][0].current = v;
    }
}

/**
 * @note Address: 0x8006D15C
 * @note Size: 0x340
 * @note Match: 98.68% (fuzzy)
 *
 * NonMatching: same reordered-loads-vs-stores shape as the sibling
 * ResetThrowResultLayoutPhase2 above (confirmed via a truly standalone
 * isolated compile that this predates the file's own fusion) - not
 * chased further.
 *
 * Attract Mode throw-result sub-state 1's own "reset visual layout"
 * helper - the sibling of ResetThrowResultLayoutPhase2 (sub-state 2's own version, see
 * that file's own comment) chosen instead whenever the working record's
 * `unkB` byte is 0 (see fn_80069BE0's own dispatch). Sets `sub->unk9 = 1`
 * / `sub->unkA = 1`, resets the same caption/board tween fields to their
 * resting layout, then fills a 5-entry, 0x50-byte-stride record array at
 * `sub+0x558` (the same array shape fn_80069BE0's own sub-state-0
 * initializer fills) with a `0xB4 + i*0x43` ramp position and 2
 * `MTRandom()`-jittered offsets per entry - a 5-item "recent throws"
 * board reset. Confirmed via m2c
 * (build/GKREB2/asm/auto_01_8006CCF0_text.s).
 *
 * INVESTIGATED 2026-09-06 (full ground-truth disasm pass, not just
 * register tuning): the m2c first cut had 4 real structural gaps, all
 * fixed here (63.2% -> 78.5% fuzzy match):
 *   1) Retail caches ~13 repeated `.sdata2` float constants into 8
 *      callee-saved FP registers (f24-f31) across the whole function -
 *      the first cut re-read each global fresh at every use, so MWCC
 *      never needed the extra saved registers and the whole frame size
 *      (0x60 vs retail's real 0xC0) diverged from byte 0. Fixed by
 *      caching each 2+-use constant into a local matching retail's own
 *      reuse pattern.
 *   2) The first cut cached `g_levelData` once at function scope; retail
 *      re-reads it fresh independently in the 2 later blocks that use
 *      it (`ctx` is now scoped to each block).
 *   3) `*(u8 *) (rec + slot + 0x85)` compiled to an indexed `lbzx` load
 *      instead of retail's direct-immediate-offset `lbz` - fixed by
 *      materializing `rec + slot` as its own pointer (`recSlot`) first.
 *      The `rec`/`remaining`/`thisOne` naming (and the kind-0..4 logic
 *      itself) is independently cross-confirmed against the identical
 *      block in game/UpdateSuddenDeathThrowResult.c (the
 *      `PAD_BUTTON_A` case), which spells out the exact same computation
 *      with those exact variable roles.
 *   4) The first cut computed `(f32) pos` twice per loop iteration
 *      (once for `entry+0`, once for `entry+4`); retail computes it once
 *      and stores the same converted value to both offsets.
 * Remaining ~104 raw word diffs are pure register/scheduling residuals
 * (permuter-attempted; every found candidate at the best score replaced
 * the loop-carried `entry` pointer with a fixed pre-loop address for one
 * of the loop's stores - a genuine runtime bug, not a real fix, so
 * rejected). NonMatching.
 */
void ResetThrowResultLayoutPhase1(ThrowResultScreen *sub) {
    u8 *s = (u8 *) sub;
    s32 pos;
    u8 *entry;
    s32 i;
    f32 kBoardEnd;
    f32 kBoardRestY;
    f32 kZero;
    f32 kCaptionOff;
    f32 kBoardOffX;
    f32 kBoardOffY;
    f32 kJitterAdd;
    f32 kA10;
    f32 kA14;
    f32 kA24;
    f32 kMul;
    f32 kA44;

    sub->phase = 1;
    sub->layoutKind = 1;
    kBoardEnd = 126.0f;
    sub->pairs[0][0].target = kBoardEnd;
    sub->pairs[0][1].target = 106.0f;
    kBoardRestY = 0.4f;
    sub->pairs[0][1].rate = kBoardRestY;
    sub->pairs[0][0].rate = kBoardRestY;
    sub->pairs[1][0].target = 345.0f;
    sub->pairs[1][1].target = kBoardEnd;
    kZero = 0.3f;
    sub->pairs[1][1].rate = kZero;
    sub->pairs[1][0].rate = kZero;
    sub->pairs[2][0].target = 244.0f;
    sub->pairs[2][1].target = 500.0f;
    kCaptionOff = 0.5f;
    sub->pairs[2][1].rate = kCaptionOff;
    sub->pairs[2][0].rate = kCaptionOff;
    sub->pairs[3][0].current = 650.0f;
    kBoardOffX = 207.0f;
    sub->pairs[3][1].current = kBoardOffX;
    sub->pairs[3][0].target = 136.0f;
    sub->pairs[3][1].target = kBoardOffX;
    sub->pairs[3][1].rate = kZero;
    sub->pairs[3][0].rate = kZero;
    sub->pairs[6][0].current = -450.0f;
    kBoardOffY = 298.0f;
    sub->pairs[6][1].current = kBoardOffY;
    sub->pairs[6][0].target = 96.0f;
    sub->pairs[6][1].target = kBoardOffY;
    kJitterAdd = 0.2f;
    sub->pairs[6][1].rate = kJitterAdd;
    sub->pairs[6][0].rate = kJitterAdd;

    entry = s + 0x558;
    pos = 0xB4;
    kA10 = 20.0f;
    kA14 = 247.0f;
    kA24 = 1.0f;
    kMul = 9.155553e-06f;
    kA44 = 255.0f;
    for (i = 0; i < 5; i++) {
        f32 posF = (f32) pos;
        *(f32 *) (entry + 4) = posF;
        *(f32 *) (entry + 0) = posF;
        *(f32 *) (entry + 0x10) = kA10;
        *(f32 *) (entry + 0x14) = kA14;
        *(f32 *) (entry + 0x24) = kA24;
        *(f32 *) (entry + 0x18) = (kMul * (f32) (MTRandom() & 0x7FFF)) + kJitterAdd;
        *(f32 *) (entry + 0x28) = (kMul * (f32) (MTRandom() & 0x7FFF)) + kJitterAdd;
        *(f32 *) (entry + 0x44) = kA44;
        pos += 0x43;
        entry += 0x50;
    }

    sub->slots[8][0].target = 211.0f + (f32) (sub->field00C * 0x43);
    sub->slots[8][1].target = 281.0f;
    sub->slots[8][4].target = 255.0f;

    {
        LevelData *level = g_levelData;
        u8 slot = sub->field00C;
        PlayerState *player = &level->playerStates[level->activePlayer];
        s32 remaining = player->thrownCount - 1;
        s32 thisOne = player->stockedItems[slot] - 1;
        s32 kind;

        if (thisOne < 0) {
            kind = 4;
        } else if (thisOne < 3) {
            kind = 0;
        } else if (remaining < 0) {
            kind = 1;
        } else if (remaining == (s32) slot) {
            kind = 2;
        } else {
            kind = 3;
        }

        if (kind == 4) {
            sub->fades[2].target = 1.0f;
            sub->fades[2].rate = 0.4f;
        } else {
            sub->fades[2].target = 0.0f;
            sub->fades[2].rate = 0.3f;
        }
    }

    {
        LevelData *level = g_levelData;
        u8 thrownCount = level->playerStates[level->activePlayer].thrownCount;

        if (thrownCount != 0) {
            f32 v = (f32) (((thrownCount - 1) * 0x43) + 9);
            sub->fades[1].target = 1.0f;
            sub->fades[1].rate = 0.4f;
            sub->pairs[7][0].target = v;
            sub->pairs[7][0].current = v;
        } else {
            sub->fades[1].target = 0.0f;
            sub->fades[1].rate = 0.3f;
        }
    }
}

/**
 * @note Address: 0x8006D49C
 * @note Size: 0xE0
 * @note Match: 100.00% (fuzzy)
 *
 * When a level is left for reason 0, 1, 3 or 7, copies the customization
 * bytes (+0x71..+0x75) of the first of the four player records (0xA0 bytes
 * each, from g_levelData+0x14) whose byte +3 is clear into the current save
 * slot's `look`. `screen` is not read; callers pass their level's throw
 * result screen.
 */
void CopyPlayerCustomization(ThrowResultScreen *screen) {
    u8 *found = NULL;
    u8 *rec = (u8 *) g_levelData + 0x14;
    SaveSlotData *slot = g_currentSaveSlot;
    s32 i;

    for (i = 0; i < 4; i++, rec += 0xA0) {
        if (found == NULL && rec[3] == 0) {
            found = rec;
        }
    }
    switch (g_levelTransitionParams.exitReason) {
    case 0:
    case 1:
    case 3:
    case 7:
        if (found != NULL) {
            slot->stockedItems[0] = found[0x71];
            slot->stockedItems[1] = found[0x72];
            slot->stockedItems[2] = found[0x73];
            slot->stockedItems[3] = found[0x74];
            slot->stockedItems[4] = found[0x75];
        }
        break;
    }
}

/**
 * @note Address: 0x8006D57C
 * @note Size: 0x190
 * @note Match: 98.0% (fuzzy)
 *
 * Sets up the throw-result screen's record `sub` (the one at ctx+0x808):
 * lays out the seven action prompts of the language's VS-setup string table
 * (the five item actions, then the two frog actions; strings 13 to 19) into
 * its seven glyph blocks of 0xC0 bytes from +0x18, keeping each block's cell
 * count at +0xE. Every player record (four, 0xA0 bytes apart from
 * g_levelData+0x14) then has its thrown count (+0x77) and score (+0x7C)
 * cleared, and the first free one (its +3 byte zero) gets the current save
 * slot's look bytes and its three preset bytes when the level was left for
 * reason 0, 1 or 3. Finally runs ResetThrowResultBoardLayout on `sub` and clears its first
 * two words.
 *
 * NonMatching: two independent register moves (the label cursor and the free
 * record's zero) come in the opposite order; nothing else differs.
 */
void InitThrowResultScreen(ThrowResultScreen *sub) {
    u8 *record;
    u8 *freeRecord = NULL;
    SaveSlotData *slot = g_currentSaveSlot;
    u8 *board = (u8 *) sub;
    u8 *label = board;
    s32 i;

    /* the five item prompts are followed directly by the two frog prompts */
    for (i = 0; i < 7; i++, label += 0xC0) {
        board[0xE + i] = LayoutGlyphCells((GlyphCell *) (label + 0x18), (char *) g_activeVsSetupStringTable->itemActionPrompt[i], 0x42, 0x14);
    }
    record = (u8 *) g_levelData + 0x14;
    for (i = 0; i < 4; i++, record += 0xA0) {
        if (freeRecord == NULL && record[3] == 0) {
            freeRecord = record;
        }
        record[0x77] = 0;
        record[0x7C] = 0;
    }
    switch (g_levelTransitionParams.exitReason) {
    case 2:
        break;
    case 0:
    case 1:
    case 3:
        if (freeRecord != NULL) {
            freeRecord[0x71] = slot->stockedItems[0];
            freeRecord[0x72] = slot->stockedItems[1];
            freeRecord[0x73] = slot->stockedItems[2];
            freeRecord[0x74] = slot->stockedItems[3];
            freeRecord[0x75] = slot->stockedItems[4];
            freeRecord[0x78] = slot->partyFrogs[0];
            freeRecord[0x79] = slot->partyFrogs[1];
            freeRecord[0x7A] = slot->partyFrogs[2];
        }
        break;
    }
    ResetThrowResultBoardLayout(sub);
    *(s32 *) (board + 4) = 0;
    *(s32 *) board = 0;
}

/**
 * @note Address: 0x8006D70C
 * @note Size: 0x4F4
 * @note Match: 94.15% (fuzzy)
 *
 * Sets the throw-result board `sub` (ctx+0x808) to its resting layout: the
 * screen positions, scales and fades of its widgets in pairs of a current
 * value and its target, followed by the eight tween slots from +0x558 (0x50
 * bytes each, the first five laid out 0x96 apart from x = 20, the rest
 * 0x118 apart from x = 40). Board layout kind (+0xA) is 1 when the active
 * player's record is in use or the level was left for reason 2, 4 or 5, and
 * 0 otherwise; the two kinds differ in the position and size of the top
 * widgets.
 *
 * NonMatching: scheduling - retail loads a batch of the layout constants
 * ahead of the stores where this compile interleaves them - and the int to
 * float bias constant is this compile's own copy (the pool is shared with
 * ResetThrowResultLayoutPhases).
 */
void ResetThrowResultBoardLayout(ThrowResultScreen *sub) {
    u8 *s = (u8 *) sub;
    u8 *slot;
    s32 i;
    f32 x;

    if (g_levelData->playerStates[g_levelData->activePlayer].field00 != 0 || (u8) (g_levelTransitionParams.exitReason - 4) <= 1 || g_levelTransitionParams.exitReason == 2) {
        sub->layoutKind = 1;
        x = 211.0f + (f32) (sub->field00C * 0x43);
        sub->slots[8][0].target = x;
        sub->slots[8][0].current = x;
        sub->slots[8][1].target = 281.0f;
        sub->slots[8][1].current = 281.0f;
        sub->pairs[0][0].target = -250.0f;
        sub->pairs[0][0].current = -250.0f;
        sub->pairs[0][1].target = 106.0f;
        sub->pairs[0][1].current = 106.0f;
        sub->pairs[0][1].threshold = 1.0f;
        sub->pairs[0][0].threshold = 1.0f;
        sub->pairs[1][0].target = 650.0f;
        sub->pairs[1][0].current = 650.0f;
        sub->pairs[1][1].target = 126.0f;
        sub->pairs[1][1].current = 126.0f;
        sub->pairs[1][1].threshold = 1.0f;
        sub->pairs[1][0].threshold = 1.0f;
        sub->pairs[2][0].current = 650.0f;
        sub->pairs[2][0].current = 650.0f;
        sub->pairs[2][1].current = 500.0f;
        sub->pairs[2][1].current = 500.0f;
        sub->pairs[2][1].threshold = 1.0f;
        sub->pairs[2][0].threshold = 1.0f;
    } else {
        sub->layoutKind = 0;
        x = 271.0f + (f32) (sub->field00B * 0x35);
        sub->slots[8][0].target = 371.0f;
        sub->slots[8][0].current = 371.0f;
        sub->slots[8][1].target = x;
        sub->slots[8][1].current = x;
        sub->pairs[0][0].target = 206.0f;
        sub->pairs[0][0].current = 206.0f;
        sub->pairs[0][1].target = -150.0f;
        sub->pairs[0][1].current = -150.0f;
        sub->pairs[0][1].threshold = 1.0f;
        sub->pairs[0][0].threshold = 1.0f;
        sub->pairs[1][0].target = 244.0f;
        sub->pairs[1][0].current = 244.0f;
        sub->pairs[1][1].target = 500.0f;
        sub->pairs[1][1].current = 500.0f;
        sub->pairs[1][1].threshold = 1.0f;
        sub->pairs[1][0].threshold = 1.0f;
        sub->pairs[2][0].target = 244.0f;
        sub->pairs[2][0].current = 244.0f;
        sub->pairs[2][1].target = 500.0f;
        sub->pairs[2][1].current = 500.0f;
        sub->pairs[2][1].threshold = 1.0f;
        sub->pairs[2][0].threshold = 1.0f;
    }
    sub->pairs[3][0].target = 650.0f;
    sub->pairs[3][0].current = 650.0f;
    sub->pairs[3][1].target = 207.0f;
    sub->pairs[3][1].current = 207.0f;
    sub->pairs[3][1].threshold = 1.0f;
    sub->pairs[3][0].threshold = 1.0f;
    sub->pairs[6][0].target = -450.0f;
    sub->pairs[6][0].current = -450.0f;
    sub->pairs[6][1].target = 298.0f;
    sub->pairs[6][1].current = 298.0f;
    sub->pairs[6][1].threshold = 1.0f;
    sub->pairs[6][0].threshold = 1.0f;
    sub->pairs[7][0].target = 9.0f;
    sub->pairs[7][0].current = 9.0f;
    sub->pairs[7][1].target = -20.0f;
    sub->pairs[7][1].current = -20.0f;
    sub->pairs[7][1].threshold = 1.0f;
    sub->pairs[7][0].threshold = 1.0f;
    sub->pairs[5][0].target = 9.0f;
    sub->pairs[5][0].current = 9.0f;
    sub->pairs[5][1].target = -20.0f;
    sub->pairs[5][1].current = -20.0f;
    sub->pairs[5][1].threshold = 1.0f;
    sub->pairs[5][0].threshold = 1.0f;
    sub->pairs[4][0].target = 650.0f;
    sub->pairs[4][0].current = 650.0f;
    sub->pairs[4][1].target = 207.0f;
    sub->pairs[4][1].current = 207.0f;
    sub->pairs[4][1].threshold = 1.0f;
    sub->pairs[4][0].threshold = 1.0f;
    sub->fades[0].rate = 0.0f;
    sub->fades[0].target = 0.0f;
    sub->fades[0].current = 0.0f;
    sub->fades[0].threshold = 0.003921569f;
    sub->fadeAlpha[0] = 0;
    sub->fades[1].rate = 0.0f;
    sub->fades[1].target = 0.0f;
    sub->fades[1].current = 0.0f;
    sub->fades[1].threshold = 0.003921569f;
    sub->fadeAlpha[1] = 0;
    sub->fades[2].rate = 0.0f;
    sub->fades[2].target = 0.0f;
    sub->fades[2].current = 0.0f;
    sub->fades[2].threshold = 0.003921569f;
    sub->fadeAlpha[2] = 0;
    sub->fades[0].target = 0.5f;
    sub->fades[0].rate = 0.3f;
    slot = s + 0x558;
    for (i = 0; i < 5; i++, slot += 0x50) {
        x = (f32) (0x14 + i * 0x96);
        *(f32 *) (slot + 0x4) = x;
        *(f32 *) (slot + 0x0) = x;
        *(f32 *) (slot + 0x14) = 460.0f;
        *(f32 *) (slot + 0x10) = 460.0f;
        *(f32 *) (slot + 0x24) = 0.0f;
        *(f32 *) (slot + 0x20) = 0.0f;
        *(f32 *) (slot + 0x34) = 0.0f;
        *(f32 *) (slot + 0x30) = 0.0f;
        *(f32 *) (slot + 0x38) = 0.0f;
        *(f32 *) (slot + 0x28) = 0.0f;
        *(f32 *) (slot + 0x18) = 0.0f;
        *(f32 *) (slot + 0x8) = 0.0f;
        *(f32 *) (slot + 0x1C) = 1.0f;
        *(f32 *) (slot + 0xC) = 1.0f;
        *(f32 *) (slot + 0x2C) = 0.015625f;
        *(f32 *) (slot + 0x3C) = 0.001f;
    }
    for (; i < 8; i++, slot += 0x50) {
        x = (f32) ((i - 5) * 0x118 + 0x28);
        *(f32 *) (slot + 0x4) = x;
        *(f32 *) (slot + 0x0) = x;
        *(f32 *) (slot + 0x14) = 400.0f;
        *(f32 *) (slot + 0x10) = 400.0f;
        *(f32 *) (slot + 0x24) = 0.0f;
        *(f32 *) (slot + 0x20) = 0.0f;
        *(f32 *) (slot + 0x44) = 0.0f;
        *(f32 *) (slot + 0x40) = 0.0f;
        *(f32 *) (slot + 0x38) = 0.0f;
        *(f32 *) (slot + 0x28) = 0.0f;
        *(f32 *) (slot + 0x18) = 0.0f;
        *(f32 *) (slot + 0x8) = 0.0f;
        *(f32 *) (slot + 0x4C) = 1.0f;
        *(f32 *) (slot + 0x1C) = 1.0f;
        *(f32 *) (slot + 0xC) = 1.0f;
        *(f32 *) (slot + 0x2C) = 0.015625f;
        *(f32 *) (slot + 0x3C) = 0.001f;
        *(f32 *) (slot + 0x48) = 0.3f;
    }
    *(f32 *) (slot + 0x44) = 0.0f;
    *(f32 *) (slot + 0x40) = 0.0f;
    *(f32 *) (slot + 0x4C) = 1.0f;
    *(f32 *) (slot + 0x1C) = 1.0f;
    *(f32 *) (slot + 0xC) = 1.0f;
    *(f32 *) (slot + 0x2C) = 0.015625f;
    *(f32 *) (slot + 0x3C) = 0.001f;
    *(f32 *) (slot + 0x20) = 0.0f;
    *(f32 *) (slot + 0x24) = 1.0f;
    *(f32 *) (slot + 0x18) = 0.3f;
    *(f32 *) (slot + 0x8) = 0.3f;
    *(f32 *) (slot + 0x38) = 0.0f;
    *(f32 *) (slot + 0x28) = 0.1f;
    *(f32 *) (slot + 0x48) = 0.3f;
}
