#include <dolphin/types.h>
#include "main.h"
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/DrawGradientQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/SetTevPresetA.h"
#include "game/Message.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/DrawMultilineText.h"
#include "game/RenderPipelineState.h"
#include "game/FadeState.h"
#include "game/DrawScorecardRanking.h"
#include "game/DrawScorecardHeadToHead.h"
#include "game/LanguageStringTables.h"
#include "game/TickScorecardState.h"
#include "game/ScorecardContext.h"
#include "game/ScorecardRects.h"

#include "game/ScreenFadeOverlay.h"
#include "game/DolphinRuntimeState.h"
#include "game/UpdateScorecardState.h"

/* game/SetTevPresetA.c, no header export yet */
/* one of this state's own not-yet-decompiled per-tab draw helpers */
/* one of this state's own not-yet-decompiled per-tab draw helpers */

TexturedRect g_scorecardRects[50] = {
    { 0, 0, 128, 64, 8192, 11776, 12288, 15872 },
    { 0, 0, 128, 64, 8192, 7936, 12288, 9984 },
    { 0, 0, 80, 72, 0, 0, 2560, 2304 },
    { 0, 0, 80, 72, 2560, 0, 5120, 2304 },
    { 0, 0, 80, 72, 5120, 0, 7680, 2304 },
    { 0, 0, 80, 72, 7680, 0, 10240, 2304 },
    { 0, 0, 80, 72, 10240, 0, 12800, 2304 },
    { 0, 0, 80, 72, 12800, 0, 15360, 2304 },
    { 0, 0, 80, 72, 0, 2304, 2560, 4608 },
    { 0, 0, 80, 72, 2560, 2304, 5120, 4608 },
    { 0, 0, 80, 72, 5120, 2304, 7680, 4608 },
    { 0, 0, 80, 72, 7680, 2304, 10240, 4608 },
    { 0, 0, 80, 72, 10240, 2304, 12800, 4608 },
    { 0, 0, 80, 72, 12800, 2304, 15360, 4608 },
    { 0, 0, 80, 72, 12800, 4608, 15360, 6912 },
    { 0, 0, 80, 72, 0, 4608, 2560, 6912 },
    { 0, 0, 80, 72, 2560, 4608, 5120, 6912 },
    { 0, 0, 80, 72, 5120, 4608, 7680, 6912 },
    { 0, 0, 80, 72, 7680, 4608, 10240, 6912 },
    { 0, 0, 80, 72, 10240, 4608, 12800, 6912 },
    { 0, 0, 80, 72, 0, 6912, 2560, 9216 },
    { 0, 0, 80, 72, 2560, 6912, 5120, 9216 },
    { 0, 0, 416, 248, 0, 0, 13312, 15872 },
    { 0, 0, 248, 64, 0, 7680, 7936, 9728 },
    { 0, 0, 328, 56, 0, 10240, 10496, 12032 },
    { 0, 0, 80, 80, 13056, 0, 15616, 2560 },
    { 0, 0, 408, 240, 0, 0, 13056, 7680 },
    { 0, 0, 48, 48, 13056, 4096, 14592, 5632 },
    { 0, 0, 48, 48, 14592, 2560, 16128, 4096 },
    { 0, 0, 48, 48, 13056, 2560, 14592, 4096 },
    { 0, 0, 448, 96, 0, 0, 14336, 12288 },
    { 0, 0, 80, 72, 0, 0, 2560, 4608 },
    { 0, 0, 248, 64, 0, 8192, 7936, 12288 },
    { 0, 0, 80, 80, 13824, 8192, 16384, 13312 },
    { 0, 0, 440, 80, 0, 3072, 14080, 8192 },
    { 0, 0, 40, 48, 7936, 8192, 9216, 11264 },
    { 0, 0, 40, 48, 9216, 8192, 10496, 11264 },
    { 0, 0, 40, 48, 10496, 8192, 11776, 11264 },
    { 0, 0, 40, 48, 11776, 8192, 13056, 11264 },
    { 0, 0, 48, 48, 13824, 0, 15360, 3072 },
    { 0, 0, 48, 48, 0, 0, 1536, 3072 },
    { 0, 0, 48, 48, 1536, 0, 3072, 3072 },
    { 0, 0, 48, 48, 3072, 0, 4608, 3072 },
    { 0, 0, 48, 48, 4608, 0, 6144, 3072 },
    { 0, 0, 48, 48, 6144, 0, 7680, 3072 },
    { 0, 0, 48, 48, 7680, 0, 9216, 3072 },
    { 0, 0, 48, 48, 9216, 0, 10752, 3072 },
    { 0, 0, 48, 48, 10752, 0, 12288, 3072 },
    { 0, 0, 48, 48, 12288, 0, 13824, 3072 },
    { 0, 0, 200, 200, 0, 0, 6400, 12800 },
};

/**
 * @note Address: 0x800749B0
 * @note Size: 0x2C8
 * @note Match: 83.69% (fuzzy)
 *
 * Game state 9 (GAME_STATE_SCORECARD)'s `update`. `ctx` is the scorecard
 * screen's own context blob (the file-scope `g_scorecardContext`, already
 * referenced by name - as an opaque `void*` - by game/ScorecardState.c's
 * own already-landed `ExitScorecardState`).
 *
 * First calls this state's own per-frame tick/populate helper
 * (`TickScorecardState(ctx, elapsedFrames, &g_scorecardRects)`, still undecompiled -
 * this is presumably where `ctx`'s own `+0x18`/`+0x1E`/`+0x1F` fields read
 * below get filled in). Then, unless the game is frame-suspended: resets
 * text-window/render state, draws the fullscreen gradient background
 * (`ctx+0x28`/`+0x2C` colors), binds a render-slot handle
 * (`g_actorTable[6]`, the SAME "handle -> `+0x14` count -> `g_scene
 * +0x4C` array" indirection game/DrawShopGlowPanelsAndReadouts.c's own Shop-screen draw
 * helper already established) and draws a 9-row x 6-column grid of
 * `g_scorecardRects`-sourced quads (9 rows, 6 columns - the "9-column tile
 * grid" this state's own enum comment already describes, laid out via
 * `ctx+0x1E`'s own packed low/high nibble-ish byte) before calling one of
 * 2 per-tab draw helpers (`DrawScorecardHeadToHead`/`DrawScorecardRanking`) depending on
 * `ctx+0x18` (a tab/view-mode byte: 0 selects the `DrawScorecardRanking`/
 * `&g_scorecardRects+0` branch, any other value selects `DrawScorecardHeadToHead`/
 * `&g_scorecardRects+0x10`).
 *
 * ONE REAL PLAYER-VS-PLAYER COMPARISON FOUND: when `ctx+0x18==2` (with
 * `ctx+0x1F` still below 4) OR whenever `ctx+0x1F==4` (regardless of
 * `ctx+0x18`), if `g_levelTransitionParams[0x10] ==
 * g_levelTransitionParams[0x34]` - i.e. PLAYER 0's own `field0x7C` value
 * equals PLAYER 1's own `field0x7C` value (the same per-player s32
 * `game/LevelStateExit.c`'s own per-player copy-out writes to
 * `g_levelTransitionParams+0x10+playerIndex*0x24`, "likely a score or
 * elapsed-time value", real semantic meaning still not independently
 * confirmed) - this draws a translucent highlight box
 * (`DrawColoredQuadAtCorners`) and fires event 0x56 via
 * `DrawMultilineText` (the same "queue a UI/gameplay event" helper
 * `game/ShopStateUpdate.c` uses for its own 2 confirmed UI-flash events).
 * `ctx+0x1F` reads like a "which hole/round are we showing" counter
 * (compared against the literal 4, matching the "after 4 holes" framing
 * from `kVsRuleTotalScoreDescEn`'s own Stroke Play rule text) and `ctx+0x18==2` reads
 * like "the head-to-head/2-player scorecard view is selected". This is
 * the ONLY place found anywhere in this investigation (across
 * the Init/Update/Exit trios for LevelState, LevelStateAttractMode, and
 * LevelStateStrokePlay, plus Init/Update/ExitResultsState) where two players' own score/time
 * totals are read back and compared against EACH OTHER - i.e. this really
 * does look like the Scorecard screen's own "players 1 and 2 are tied"
 * indicator, gated on having reached (or being at) hole/round 4. It is
 * still only an EQUALITY check (a tie flag), not a full "who has the
 * higher/lower total" ranking computation - no `<`/`>` comparison of
 * these 2 fields was found, here or anywhere else in this investigation.
 *
 * After the tab draw: ticks the 2 shared fade structs and
 * restores render state/finishes the frame copy, the same closing
 * sequence every other top-level state's own `update` uses.
 *
 * NonMatching, 44.9% -> 78.3% fuzzy this pass. Never diffed against
 * retail before this pass; ground-truth disasm cross-check found a real
 * over-eager-draw BUG, not just a register-alloc gap: the render-slot
 * portrait lookup + 9x6 tile-grid draw was running UNCONDITIONALLY (fed
 * by a ternary-selected quad source), when retail actually fully
 * DUPLICATES that whole block once per tab branch and never runs it at
 * all when `ctx+0x18==0`'s OWN copy hasn't been reached yet - i.e. the
 * old code drew the grid/portrait an extra, wrong time on every
 * `tab==0` frame. The tie-banner block is likewise duplicated (2
 * near-identical copies, one per `ctx+0x18==2`/else gating window), not
 * a single call site behind a ternary. decomp-permuter closed 4 more
 * bytes (score 6560 -> 5245): the tab==0 branch's own `packed` local
 * must be a dead, uninitialized declaration with `ctx->scroll` re-read
 * fresh at each loop use (not cached at all), while the tab!=0
 * branch's `packed` must be declared `unsigned int` rather than `u8`
 * despite only ever holding a byte value - both landed via the exact
 * permuter diff structure. Remaining ~36-byte gap (retail needs only 5
 * callee-saved registers across the 2 duplicated grid-draw blocks,
 * this compile needs 8) is a real but not yet chased register-
 * allocation residue. `DrawScorecardRanking`/`DrawScorecardHeadToHead`/
 * `TickScorecardState` (the per-tab draw helpers and the populate step that
 * fills `ctx`'s own dispatch fields) are still undecompiled; `ctx`'s
 * own real field names beyond `+0x18`/`+0x1E`/`+0x1F`/`+0x28`/`+0x2C`
 * cited above are unconfirmed.
 */
void UpdateScorecardState(s32 elapsedFrames) {
    ScorecardContext *ctx = g_scorecardContext;

    TickScorecardState(ctx, elapsedFrames, g_scorecardRects);

    if (g_frameUpdateSuspended == 0) {
        ResetRenderState();
        SetTextRenderState();
        DrawFullscreenGradientQuad(ctx->gradientTop, ctx->gradientBottom);

        /* CORRECTED 2026-09-06: ground-truth disasm shows the render-slot
         * portrait lookup + 9x6 tile-grid draw is NOT run unconditionally
         * with a ternary-selected quad source - it's fully DUPLICATED,
         * once per tab branch (tab!=0 draws from &g_scorecardRects[0x10] and
         * calls DrawScorecardHeadToHead plus the tie banner below; tab==0 draws from
         * &g_scorecardRects[0] and calls DrawScorecardRanking with no tie banner at
         * all). The previous pass's single shared loop fed by a ternary
         * quad pointer ran this whole block even when tab==0, a real
         * over-eager-draw bug, not just a register-alloc gap. */
        if (ctx->viewMode != 0) {
            Actor *countHolder = g_actorTable[6];
            u16 count = countHolder->param2;
            ShapeRecord *shape = g_scene->shapeTable->entries[count].shape;
            unsigned int packed = ctx->scroll;
            s32 row, col;

            EnableBlendingB();
            BindTextTexture(shape->firstPrimitive.textureId);
            SetTevPresetB(1);

            for (row = 0; row < 9; row++) {
                for (col = 0; col < 6; col++) {
                    s32 dx = (packed & 0x7F) + ((col - 1) << 7);
                    s32 dy = row * 0x40 - (packed & 0x3F);

                    DrawQuadOffsetXY(&g_scorecardRects[1], 1, dx, dy);
                }
            }

            DrawScorecardHeadToHead(ctx);

            /* Also duplicated per retail's real structure (2 near-
             * identical banner blocks, one per tab==2/else gating
             * window), not a single shared call site behind a ternary
             * condition. */
            if (ctx->viewMode == 2) {
                if (ctx->holeCount < 4 && g_levelTransitionParams.players[0].score == g_levelTransitionParams.players[1].score) {
                    SetTexturedBlendState();
                    SetTevPresetA(1);
                    DrawColoredQuadAtCorners(&g_scorecardRects[0x31], 1, 0x7F, 0x50, 0x16D, 0x230, 0x1AD);
                    SetFontAtlas(0);
                    DrawMultilineText(0x56, 0x170, 0x12, 0x14, 1, g_activeVsSetupStringTable->modeDescription[2], (u32) -1);
                }
            } else {
                if (ctx->holeCount == 4 && g_levelTransitionParams.players[0].score == g_levelTransitionParams.players[1].score) {
                    SetTexturedBlendState();
                    SetTevPresetA(1);
                    DrawColoredQuadAtCorners(&g_scorecardRects[0x31], 1, 0x7F, 0x50, 0x16D, 0x230, 0x1AD);
                    SetFontAtlas(0);
                    DrawMultilineText(0x56, 0x170, 0x12, 0x14, 1, g_activeVsSetupStringTable->modeDescription[2], (u32) -1);
                }
            }
        } else {
            Actor *countHolder = g_actorTable[6];
            u16 count = countHolder->param2;
            ShapeRecord *shape = g_scene->shapeTable->entries[count].shape;
            u8 packed;
            s32 row, col;

            EnableBlendingB();
            BindTextTexture(shape->firstPrimitive.textureId);
            SetTevPresetB(1);

            for (row = 0; row < 9; row++) {
                for (col = 0; col < 6; col++) {
                    s32 dx = (ctx->scroll & 0x7F) + ((col - 1) << 7);
                    s32 dy = row * 0x40 - (ctx->scroll & 0x3F);

                    DrawQuadOffsetXY(g_scorecardRects, 1, dx, dy);
                }
            }

            DrawScorecardRanking(ctx);
        }

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }
        if (g_fadeState.phase != 0) {
            DrawFadeState(&g_fadeState);
        }

        RestoreRenderState();
        FinishFrameCopy();
    }
}
