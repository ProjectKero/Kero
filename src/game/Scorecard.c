#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawQuad.h"
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/Scene.h"
#include "game/ScorecardContext.h"
#include "game/Scorecard.h"
#include <stdlib.h>
#include "game/FadeState.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/GameSystem.h"
#include "game/LevelTransitionParams.h"
#include "game/LocalizedText.h"
#include "game/PlayUISound.h"
#include "game/SaveSlotState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/SortLevelTransitionPlayers.h"
#include "game/TickApproachIntegratorWidget.h"
#include "game/WorldHubCourse.h"
#include "game/CompareLevelTransitionParamRecords.h"
#include "doom/z_zone.h"
#include "game/AmbientSoundChannel.h"
#include "game/Planet.h"
#include "game/AssetTables.h"
#include "game/DvdReadMode.h"
#include <string.h>
#include "game/game.h"
#include "game/main.h"
#include "game/SceneViewCameras.h"
#include "game/ChampionLevel.h"
#include "game/Color4f.h"
#include "game/macros.h"
#include "game/DrawTiledScrollBackground.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/DrawMultilineText.h"
#include "game/RenderPipelineState.h"
#include "game/LanguageStringTables.h"


ScorecardContext *g_scorecardContext;




























































































































extern const s32 g_zeroWord; /* real zero constant, used only to seed a stack-local "already ranked" marker array */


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
 * @note Address: 0x80075FB0
 * @note Size: 0x808
 * @note Match: 96.09% (fuzzy)
 *
 * Game state 9 (GAME_STATE_SCORECARD)'s `init`. Allocates a 0x204-byte
 * context blob (`g_scorecardContext`, the same global `game/ScorecardState.c`'s
 * own already-landed `ExitScorecardState` frees) and sets its own
 * view-mode byte (`ctx+0x18`: exit reason 4 -> 1, reason 5 -> 2, anything
 * else -> 0 - the SAME reason values `game/ResultsState.c`'s own
 * `InitResultsState` and `game/ResultsStateExit.c`'s own
 * `ExitResultsState` treat as "2-player head-to-head" cases).
 *
 * ============================================================
 * REAL WIN-CONDITION LOGIC FOUND (both remaining string-table rulesets):
 * ============================================================
 *
 * If `ctx+0x18 != 0` (the 2-player head-to-head/"Match Play" scorecard):
 * on the FIRST hole (`g_currentSaveSlot+0x41 == 0` - this byte reads
 * like a 0-based "current hole index", consistent with its use just below
 * as a direct index into `g_levelTransitionParams`), resets 2 persistent
 * 4-byte per-hole result arrays living inside `g_levelTransitionParams`
 * itself (`+0x14..0x17` for player 0, `+0x38..0x3B` for player 1 - i.e.
 * this reuses the SAME global `game/LevelStateExit.c`'s own per-player
 * copy-out already writes `field0x7C`/rank into, just past the 4-player
 * array's own 0x90-byte span). Then - EVERY time the scorecard is shown,
 * not just hole 0 - compares the 2 players' own RUNNING CUMULATIVE
 * hole-win counts (`g_levelTransitionParams[0x10]` vs `[0x34]`, the SAME
 * 2 fields `game/ScorecardStateUpdate.c`'s own `UpdateScorecardState`
 * checks for equality) and stamps the CURRENT hole's own result slot
 * (indexed by `g_currentSaveSlot+0x41`) with +1/0/-1 (player 0 ahead/
 * tied/behind so far), the exact mirror image into player 1's own array.
 * The full 4-hole history (both players' arrays) is then copied into
 * `ctx+0x20..0x27` as 0/1/2 tile-grid icon indices (lose/tie/win) for
 * display. Later in this same function (after the DVD asset load below),
 * `g_levelTransitionParams[0x10]`/`[0x34]` are THEMSELVES RECOMPUTED from
 * that same 4-entry history (counting how many of the 4 `ctx+0x20..0x23`/
 * `ctx+0x24..0x27` bytes equal 2, i.e. "holes actually won so far") -
 * i.e. this function is BOTH the reader AND the writer of the real
 * cumulative "most holes won" tally the Match Play rule text
 * (`kVsRuleMostHolesDescEn`) describes, called once per hole as the scorecard is
 * shown between holes.
 *
 * If `ctx+0x18 == 0` (the normal, non-head-to-head scorecard - Stroke
 * Play or Champion): builds a full DESCENDING RANKING of all
 * `g_levelTransitionParams[2]` players by their own `+0x10` field (the
 * SAME `field0x7C` "score/time value" `game/LevelStateExit.c`'s own
 * per-player copy-out writes) via a real selection-sort ("repeatedly pick
 * the highest not-yet-picked value" using a stack-local `used[]` marker
 * array seeded from `g_zeroWord`) - ties correctly share the same rank
 * number (`ctx+0x1F8`, only advanced when the running best value CHANGES
 * from the previous pick, not on every iteration). Each ranked player's
 * own `+4` field (a per-player id, not independently confirmed) is copied
 * to `ctx+0x1FC`, and their `+0x10` score/time value is clamped to 99999
 * and split into a per-digit array (`ctx+0x1E0..`) plus a digit count
 * (`ctx+0x1F4`) for the scorecard's own numeric display. THIS is the real
 * "highest total after 4 holes wins" Stroke Play ranking (`kVsRuleTotalScoreDescEn`)
 * - a genuine descending sort by score/time, computed once per scorecard
 * showing, not incrementally during gameplay.
 *
 * Neither ranking is a NEW gameplay computation from raw per-hole
 * throws - both consume the SAME already-populated `field0x7C`/rank
 * values `game/LevelStateExit.c`'s own per-player copy-out produces every
 * time a level exits - but this function is where those values are
 * actually turned into a WIN DETERMINATION (a sorted placement, or a
 * head-to-head ahead/behind/tied comparison), which is exactly the piece
 * `game/ResultsState.c`'s own `InitResultsState` was confirmed to be
 * missing (it only ever READS an already-known `field0x17` rank byte,
 * never a raw score). This closes the open question from this
 * investigation's earlier passes: the real hole-by-hole win-condition
 * logic for BOTH remaining rulesets lives here, in
 * `GAME_STATE_SCORECARD`'s own `init`, not in `GAME_STATE_RESULTS`.
 * ============================================================
 *
 * The rest of the function is course/UI setup, not gameplay logic:
 * resets the scene/font atlases, loads the planet's scorecard scene
 * (`g_stateAssetTable[0x28 + planet]`, rk_<planet>%s.db, or the rm_ scene
 * five entries later when `ctx+0x18 != 0`; the rk/rm difference is not
 * known) and picks 2 background gradient colors (`ctx+0x28`/`+0x2C`) per
 * planet, then configures 3 identical-shaped 0x90-byte
 * UI panel records (`ctx+0x30`/`+0xC0`/`+0x150`) and a further block of
 * rect/scale floats (`ctx+0xF0..0x1D4`) from shared float constants, resets
 * the viewport (`g_scene+0xC`) via `SetVec3`, and configures the
 * shared screen-fade overlay (`g_screenFadeOverlay`, via `SetScreenFadeOverlayThresholds`/
 * `SetScreenFadeOverlayEasingType`) plus an ambient sound channel (`SetAmbientSoundChannel`)
 * for the scorecard's own fade-in.
 *
 * NonMatching: the remaining gap is register allocation, mostly in the
 * descending-rank selection sort's inner scan loop (this compile uses one
 * more callee-saved register than retail's 7). `ctx`'s own field names beyond the ones cited above, and
 * the exact real-world meaning of each per-player `+4` id field, are
 * unconfirmed.
 */
void InitScorecardState(void) {
    void *scene = g_scene;
    ScorecardContext *ctx = (ScorecardContext *) Z_Malloc(sizeof(ScorecardContext));
    s32 planet;
    f32 zeroFloat;
    s32 i;

    g_scorecardContext = ctx;
    memset(ctx, 0, sizeof(ScorecardContext));
    ctx->timer = 30.0f;

    switch (g_levelTransitionParams.exitReason) {
    case 4: ctx->viewMode = 1; break;
    case 5: ctx->viewMode = 2; break;
    default: ctx->viewMode = 0; break;
    }

    /* CORRECTED 2026-09-06: ground-truth disasm shows this whole block is
     * fully unrolled straight-line code with `slot->courseHole` (the current
     * hole index) re-read fresh before EVERY store, never cached into a
     * local - the previous pass's `holeIndex`/`result` locals and the
     * 2 `for(i<4)` loops were a logically-equivalent but structurally
     * very different (and non-byte-matching) rewrite. The 3-way
     * compare below is written as a direct if/else-if/else chain
     * (not a ternary collapsed into a signed result) specifically so
     * MWCC reuses ONE `cmplw` for both the `==` and the following `<=`
     * test, matching retail's real single-comparison shape. Also,
     * retail never materializes p0Hist/p1Hist as separate base
     * pointers - every access is a fresh `g_levelTransitionParams[fixed
     * offset]` (reset block) or `g_levelTransitionParams[slot->courseHole +
     * fixed offset]` (comparison-result block, index computed fresh
     * each time, not cached either) directly off the ONE shared array. */
    if (ctx->viewMode != 0) {
        SaveSlotData *slot = g_currentSaveSlot;
        u8 *snd = (u8 *) slot;

        if (slot->courseHole == 0) {
            g_levelTransitionParams.players[0].holeResults[0] = 0; g_levelTransitionParams.players[1].holeResults[0] = 0;
            g_levelTransitionParams.players[0].holeResults[1] = 0; g_levelTransitionParams.players[1].holeResults[1] = 0;
            g_levelTransitionParams.players[0].holeResults[2] = 0; g_levelTransitionParams.players[1].holeResults[2] = 0;
            g_levelTransitionParams.players[0].holeResults[3] = 0; g_levelTransitionParams.players[1].holeResults[3] = 0;
        }

        if (*(u32 *) &g_levelTransitionParams.players[0].score == *(u32 *) &g_levelTransitionParams.players[1].score) {
            g_levelTransitionParams.players[0].holeResults[slot->courseHole] = 0;
            g_levelTransitionParams.players[1].holeResults[slot->courseHole] = 0;
        } else if (*(u32 *) &g_levelTransitionParams.players[0].score > *(u32 *) &g_levelTransitionParams.players[1].score) {
            g_levelTransitionParams.players[0].holeResults[slot->courseHole] = 1;
            g_levelTransitionParams.players[1].holeResults[slot->courseHole] = -1;
        } else {
            g_levelTransitionParams.players[0].holeResults[slot->courseHole] = -1;
            g_levelTransitionParams.players[1].holeResults[slot->courseHole] = 1;
        }

        ctx->holeIcons[0][0] = (u8) (g_levelTransitionParams.players[0].holeResults[0] + 1); ctx->holeIcons[1][0] = (u8) (g_levelTransitionParams.players[1].holeResults[0] + 1);
        ctx->holeIcons[0][1] = (u8) (g_levelTransitionParams.players[0].holeResults[1] + 1); ctx->holeIcons[1][1] = (u8) (g_levelTransitionParams.players[1].holeResults[1] + 1);
        ctx->holeIcons[0][2] = (u8) (g_levelTransitionParams.players[0].holeResults[2] + 1); ctx->holeIcons[1][2] = (u8) (g_levelTransitionParams.players[1].holeResults[2] + 1);
        ctx->holeIcons[0][3] = (u8) (g_levelTransitionParams.players[0].holeResults[3] + 1); ctx->holeIcons[1][3] = (u8) (g_levelTransitionParams.players[1].holeResults[3] + 1);
    }

    ResetScene(scene);
    ResetFontAtlases();
    SetDvdReadMode(1);

    planet = (g_levelTransitionParams.courseIndex - 8) >> 2;
    switch (planet) {
    case PLANET_LAVATRON:
        LoadStateScene(scene, &g_stateAssetTable[ctx->viewMode == 0 ? 0x29 : 0x2E], FALSE, NULL);
        ctx->gradientTop = 0xDD7ACFFF;
        ctx->gradientBottom = 0x7841BEFF;
        break;
    case PLANET_TECHTRON:
        LoadStateScene(scene, &g_stateAssetTable[ctx->viewMode == 0 ? 0x2A : 0x2F], FALSE, NULL);
        ctx->gradientTop = 0xEDC9D6FF;
        ctx->gradientBottom = 0xC1AEFFFF;
        break;
    case PLANET_FROSTICLE:
        LoadStateScene(scene, &g_stateAssetTable[ctx->viewMode == 0 ? 0x2B : 0x30], FALSE, NULL);
        ctx->gradientTop = 0xA9DDFFFF;
        ctx->gradientBottom = 0x54D5D9FF;
        break;
    case PLANET_HYPNOTRON:
        LoadStateScene(scene, &g_stateAssetTable[ctx->viewMode == 0 ? 0x2C : 0x31], FALSE, NULL);
        ctx->gradientTop = 0x8F26F5FF;
        ctx->gradientBottom = 0x2738AEFF;
        break;
    default: /* PLANET_RIBBETOPIA */
        LoadStateScene(scene, &g_stateAssetTable[ctx->viewMode == 0 ? 0x28 : 0x2D], FALSE, NULL);
        ctx->gradientTop = 0x29E86FFF;
        ctx->gradientBottom = 0x29D9A1FF;
        break;
    }

    SetSyncDvdRead();
    ctx->state = 1;
    ctx->delay = 0x14;
    ctx->holeCount = (u8) (g_currentSaveSlot->courseHole + 1);

    if (ctx->viewMode != 0) {
        g_levelTransitionParams.players[0].score = g_levelTransitionParams.players[1].score = 0;
        for (i = 0; i < 4; i++) {
            ctx->playerId[i] = g_levelTransitionParams.players[i].id;
            if (ctx->holeIcons[0][i] == 2) {
                g_levelTransitionParams.players[0].score++;
            }
            if (ctx->holeIcons[1][i] == 2) {
                g_levelTransitionParams.players[1].score++;
            }
        }
    } else {
        u8 used[4];
        s32 playerCount = g_levelTransitionParams.playerCount;
        u32 prevBest = 0;
        s32 rank = 0;
        s32 pos;

        /* Real named zero constant, not an anonymous 4-zero-byte literal -
         * see this project's own "anonymous-vs-named pooled constant"
         * convention (kero_register_tiebreak_playbook memory): retail's
         * real relocation points at g_zeroWord, a genuine 4-byte-zero
         * .data symbol, copied here as ONE word store. */
        *(s32 *) used = g_zeroWord;

        ctx->playerCount = (u8) playerCount;
        ctx->digitTotal = 0;

        for (pos = 0; pos < playerCount; pos++) {
            s32 bestIdx = 0;
            u32 bestVal = 0;
            s32 p;
            u32 clamped;
            u32 digitCount;

            for (p = 0; p < playerCount; p++) {
                if (!used[p]) {
                    u32 val = *(u32 *) &g_levelTransitionParams.players[p].score;

                    if (val >= bestVal) {
                        bestVal = val;
                        bestIdx = p;
                    }
                }
            }
            used[bestIdx] = 1;

            ctx->playerId[pos] = g_levelTransitionParams.players[bestIdx].id;
            if (prevBest != bestVal) {
                rank = pos;
            }
            ctx->rank[pos] = (u8) rank;
            prevBest = bestVal;

            clamped = MIN(bestVal, 99999);
            digitCount = 0;
            while (clamped != 0) {
                ctx->digits[pos][digitCount] = (u8) (clamped % 10);
                clamped /= 10;
                digitCount += 1;
            }
            if (digitCount == 0) {
                ctx->digits[pos][0] = 0;
                digitCount++;
            }
            ctx->digitCount[pos] = (u8) digitCount;
            ctx->digitTotal = (u8) (ctx->digitTotal + digitCount);
        }
    }

    /* CORRECTED 2026-09-06: ground-truth disasm shows each 0x90-byte
     * panel record is 36 floats (0x90/4), not 18 - the previous pass
     * only initialized the first HALF of each panel, a genuine
     * completeness bug (the other 18 fields were left uninitialized
     * Z_Malloc garbage), not just a register-alloc gap. The real
     * pattern is 9 identical 4-float groups (3 groups of 3 repeated):
     * 3 floats of zeroFloat followed by a 4th that's 1.0f
     * except every 3rd group's 4th float, which is 0.001f -
     * written below in retail's own real execution order (confirmed via
     * ground-truth disasm: all 36 stores are straight-line, no inner
     * loop/branch - retail groups them by which of the 3 loop-hoisted
     * float registers is being stored, not by ascending field index).
     * `zeroFloat` (permuter-found, score 16340 -> 16290, real object-
     * code change): retail loads this shared constant into ONE float
     * register ONCE at function scope and reuses it at every one of its
     * ~25 uses across both this loop and the fixed-offset view
     * block below, rather than re-loading it from .sdata at each use
     * site - a real hoisted-shared-constant caching, not a register
     * tie-break artifact. */
    zeroFloat = 0.0f;
    for (i = 0; i < 3; i++) {
        f32 *panel = (f32 *) &ctx->sprites[i * 3];

        panel[0] = panel[1] = zeroFloat;
        panel[4] = panel[5] = zeroFloat;
        panel[8] = panel[9] = zeroFloat;
        panel[3] = panel[7] = 1.0f;
        panel[0xB] = 0.001f;
        panel[2] = panel[6] = panel[0xA] = zeroFloat;

        panel[0xC] = panel[0xD] = zeroFloat;
        panel[0x10] = panel[0x11] = zeroFloat;
        panel[0x14] = panel[0x15] = zeroFloat;
        panel[0xF] = panel[0x13] = 1.0f;
        panel[0x17] = 0.001f;
        panel[0xE] = panel[0x12] = panel[0x16] = zeroFloat;

        panel[0x18] = panel[0x19] = zeroFloat;
        panel[0x1C] = panel[0x1D] = zeroFloat;
        panel[0x20] = panel[0x21] = zeroFloat;
        panel[0x1B] = panel[0x1F] = 1.0f;
        panel[0x23] = 0.001f;
        panel[0x1A] = panel[0x1E] = panel[0x22] = zeroFloat;
    }

    ctx->sprites[4].x.target = ctx->sprites[4].x.current = 320.0f;
    ctx->sprites[4].y.target = ctx->sprites[4].y.current = 600.0f;
    ctx->sprites[4].size.target = ctx->sprites[4].size.current = 2.0f;
    ctx->sprites[5].x.target = ctx->sprites[5].x.current = 640.0f;
    ctx->sprites[5].y.target = ctx->sprites[5].y.current = 600.0f;
    ctx->sprites[6].x.target = ctx->sprites[6].x.current = zeroFloat;
    ctx->sprites[6].y.target = ctx->sprites[6].y.current = 600.0f;
    ctx->sprites[7].x.target = ctx->sprites[7].x.current = 700.0f;
    ctx->sprites[7].y.target = ctx->sprites[7].y.current = 256.0f;
    ctx->sprites[8].x.target = ctx->sprites[8].x.current = 320.0f;
    ctx->sprites[8].y.target = ctx->sprites[8].y.current = 403.0f;
    ctx->sprites[8].size.target = ctx->sprites[8].size.current = zeroFloat;

    {
        SceneView *view = ((Scene *) scene)->activeView;

        view->status = 0;
        SetVec3(&view->camera.eye, zeroFloat, 0.5f, -1.4f);
        view->camera.right.x = 1.0f;
        view->camera.right.y = zeroFloat;
        view->camera.right.z = zeroFloat;
        view->camera.up.x = zeroFloat;
        view->camera.up.y = 1.0f;
        view->camera.up.z = zeroFloat;
        view->camera.forward.x = zeroFloat;
        view->camera.forward.y = zeroFloat;
        view->camera.forward.z = 1.0f;
    }

    {
        /* Real 16-byte-aligned stack locals, same established convention
         * as game/LevelState.c's own colorStart/colorEnd (see that file's own
         * top comment for the full evidence trail) - declaring them
         * this way forces MWCC to emit retail's real dynamic-stack-
         * realignment prologue (`clrlwi`/`subfic`/`stwux`) instead of a
         * plain `stwu` frame. Filled B before A, matching that same
         * precedent's confirmed load/store interleaving order. */
        AlignedColor4f colorStart = {{0.0f, 0.0f, 0.0f, 1.0f}};
        AlignedColor4f colorEnd = {{0.0f, 0.0f, 0.0f, 0.0f}};

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    }
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
    SetAmbientSoundChannel(0, 0xE);

    g_frameTimeNeedsReset = 1;
}

/**
 * @note Address: 0x80075F70
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Exit handler for game state 9 (scorecard). See
 * game/ScorecardStateInit.c (InitScorecardState) and
 * game/ScorecardStateUpdate.c (UpdateScorecardState) for this same
 * state's `init`/`update`.
 */
void ExitScorecardState(void) {
    SetAmbientSoundChannel(0, 0);

    ResetScene(g_scene);

    Z_Free(g_scorecardContext);

    g_scorecardContext = NULL;
}

/**
 * @note Address: 0x80075838
 * @note Size: 0x738
 * @note Match: 99.68% (fuzzy)
 *
 * Runs `elapsedFrames` ticks of the scorecard screen (game state 9). Each tick
 * reads the four pads (any button pressed counts, and the screen moves on by
 * itself once `timer` has run out), then steps the intro by `state`. 1 sets
 * the first three sprites' targets by the view (the Match Play card, a head to
 * head, or the ranking by player count) and 2 sets how they ease. 3 pops each
 * player's row in with a sound, 4 and 5 the totals' sprites, and 6 waits for
 * the button: the save slot's hole count goes up and, from the exit reason
 * and the scores, the screen leaves for the next hole of the course, for the
 * end of the round (pending stage 0x20 + the course's world) or for the front
 * end. Every sprite's tweens and the screen fades are then ticked by 1/30 s.
 * `rects` is passed by the caller but never read.
 *
 * NonMatching: register numbering only.
 */
void TickScorecardState(ScorecardContext *ctx, s32 elapsedFrames, TexturedRect *rects) {
    s32 frame;

    for (frame = 0; frame < elapsedFrames; frame++) {
        u32 pressed = 0;
        s32 i;

        if (frame > 0) {
            ctx->pads[0] = UpdatePadSystem(0);
        } else {
            ctx->pads[0] = g_padStatus;
        }
        ctx->pads[1] = UpdatePadSystem(1);
        ctx->pads[2] = UpdatePadSystem(2);
        ctx->pads[3] = UpdatePadSystem(3);
        if (ctx->pads[0] != NULL) {
            pressed = ctx->pads[0]->trg;
        }
        if (ctx->pads[1] != NULL) {
            pressed |= ctx->pads[1]->trg;
        }
        if (ctx->pads[2] != NULL) {
            pressed |= ctx->pads[2]->trg;
        }
        if (ctx->pads[3] != NULL) {
            pressed |= ctx->pads[3]->trg;
        }
        if (ctx->timer > 0.0f) {
            ctx->timer = ctx->timer - 0.033333335f;
        } else {
            pressed |= 0x100;
        }
        ctx->scroll++;
        switch (ctx->state) {
        case 0:
            break;
        case 1:
            if (ctx->delay != 0) {
                ctx->delay--;
            } else {
                if (ctx->viewMode != 0) {
                    s32 headY;

                    ctx->sprites[6].y.target = 79.0f;
                    ctx->sprites[5].y.target = 79.0f;
                    headY = 0x52;
                    if (ctx->viewMode == 2) {
                        headY = 0x54;
                    }
                    ctx->sprites[4].y.target = (f32) headY;
                } else {
                    switch (ctx->playerCount) {
                    case 4:
                        ctx->sprites[6].y.target = 54.0f;
                        ctx->sprites[5].y.target = 54.0f;
                        ctx->sprites[4].y.target = 58.0f;
                        break;
                    case 3:
                        ctx->sprites[6].y.target = 68.0f;
                        ctx->sprites[5].y.target = 68.0f;
                        ctx->sprites[4].y.target = 72.0f;
                        break;
                    default:
                        ctx->sprites[6].y.target = 93.0f;
                        ctx->sprites[5].y.target = 93.0f;
                        ctx->sprites[4].y.target = 97.0f;
                        break;
                    }
                }
                ctx->sprites[4].size.target = 2.5f;
                ctx->sprites[4].y.rate = 0.1f;
                ctx->sprites[4].size.rate = 0.4f;
                if (ctx->viewMode == 2) {
                    ctx->sprites[5].x.target = 120.0f;
                    ctx->sprites[6].x.target = 521.0f;
                } else {
                    ctx->sprites[5].x.target = 158.0f;
                    ctx->sprites[6].x.target = 483.0f;
                }
                ctx->state = 2;
                ctx->delay = 3;
            }
            break;
        case 2:
            if (ctx->delay != 0) {
                ctx->delay--;
            } else {
                ctx->sprites[4].size.target = 1.0f;
                ctx->sprites[4].y.rate = 0.4f;
                ctx->sprites[4].size.rate = 0.2f;
                ctx->sprites[5].y.rate = 0.3f;
                ctx->sprites[5].x.rate = 0.3f;
                ctx->sprites[5].size.rate = 0.2f;
                ctx->sprites[6].y.rate = 0.25f;
                ctx->sprites[6].x.rate = 0.25f;
                ctx->sprites[6].size.rate = 0.25f;
                ctx->sprites[6].size.target = 1.0f;
                ctx->sprites[5].size.target = 1.0f;
                if (ctx->viewMode != 0) {
                    ctx->state = 4;
                    ctx->delay = 0xF;
                } else {
                    ctx->state = 3;
                    ctx->delay = 0xC;
                    ctx->rowsShown = 0;
                }
            }
            break;
        case 3:
            if (ctx->delay != 0) {
                ctx->delay--;
            } else {
                ScorecardSprite *row = &ctx->sprites[ctx->rowsShown];

                row->x.current = 700.0f;
                row->x.target = 100.0f;
                row->x.rate = 0.3f;
                row->size.current = 0.0f;
                row->size.target = 1.0f;
                row->size.rate = 0.2f;
                switch (ctx->playerCount) {
                case 4:
                    row->y.current = row->y.target = (f32) (ctx->rowsShown * 0x54 + 0x85);
                    break;
                case 3:
                    row->y.current = row->y.target = (f32) (ctx->rowsShown * 0x58 + 0xAD);
                    break;
                default:
                    row->y.current = row->y.target = (f32) (ctx->rowsShown * 0x58 + 0xD4);
                    break;
                }
                PlayUISound(0x183);
                ctx->rowsShown++;
                if (ctx->rowsShown >= ctx->playerCount) {
                    ctx->state = 6;
                } else {
                    ctx->delay = 4;
                }
            }
            break;
        case 4:
            if (ctx->delay != 0) {
                ctx->delay--;
            } else {
                f32 rowY;

                ctx->sprites[7].x.current = 700.0f;
                ctx->sprites[7].x.target = 116.0f;
                ctx->sprites[7].x.rate = 0.3f;
                ctx->sprites[7].size.current = 0.0f;
                ctx->sprites[7].size.target = 1.0f;
                ctx->sprites[7].size.rate = 0.2f;
                if (ctx->viewMode == 2) {
                    rowY = 240.0f;
                } else {
                    rowY = 256.0f;
                }
                ctx->sprites[7].y.current = ctx->sprites[7].y.target = rowY;
                ctx->state = 5;
                ctx->delay = 0xA;
            }
            break;
        case 5:
            if (ctx->delay != 0) {
                ctx->delay--;
            } else {
                ctx->sprites[8].size.current = 0.0f;
                ctx->sprites[8].size.target = 1.0f;
                ctx->sprites[8].size.rate = 0.4f;
                ctx->state = 6;
            }
            break;
        case 6:
            if (pressed & 0x100) {
                s32 outcome = 0;
                u8 hole;

                ctx->state = 0;
                hole = g_currentSaveSlot->courseHole + 1;
                g_currentSaveSlot->courseHole = hole;
                if (hole >= 4) {
                    if (g_levelTransitionParams.exitReason == 4) {
                        if ((u32) g_levelTransitionParams.players[0].score != (u32) g_levelTransitionParams.players[1].score) {
                            outcome = 1;
                        } else {
                            g_levelTransitionParams.exitReason = 5;
                            g_currentSaveSlot->courseHole = 0;
                        }
                    } else {
                        outcome = 1;
                    }
                } else {
                    u32 reason = g_levelTransitionParams.exitReason;

                    if (reason == 6) {
                        outcome = 2;
                    } else if (reason == 7) {
                        outcome = 3;
                    } else if (reason == 5) {
                        if ((u32) g_levelTransitionParams.players[0].score != (u32) g_levelTransitionParams.players[1].score) {
                            outcome = 1;
                        }
                    } else if (reason == 4) {
                        s32 lead = g_levelTransitionParams.players[0].score - g_levelTransitionParams.players[1].score;

                        if (abs(lead) > 4 - g_currentSaveSlot->courseHole) {
                            outcome = 1;
                        }
                    }
                }
                switch (outcome) {
                case 0:
                    SortLevelTransitionPlayers();
                    g_levelTransitionParams.courseIndex = g_activeCourse->holes[g_currentSaveSlot->courseHole].stage;
                    g_pendingStageIndex = g_levelTransitionParams.courseIndex;
                    break;
                case 1:
                    g_pendingStageIndex = g_activeCourse->world + 0x20;
                    if (g_levelTransitionParams.exitReason == 1) {
                        g_levelTransitionParams.field3 = g_activeCourse->number;
                    } else {
                        g_levelTransitionParams.field3 = 0;
                    }
                    break;
                case 2:
                    g_pendingStageIndex = 0;
                    break;
                case 3:
                    g_pendingStageIndex = 0x20;
                    g_levelTransitionParams.field3 = 0;
                    break;
                default:
                    g_pendingStageIndex = 0;
                    break;
                }
                g_gameStateFlags |= 0x1000;
                g_nextGameStateIndex = GAME_STATE_NOW_LOADING;
            }
            break;
        }
        for (i = 0; i < 9; i++) {
            TickApproachIntegratorWidget(&ctx->sprites[i].x);
            TickApproachIntegratorWidget(&ctx->sprites[i].y);
            TickApproachIntegratorWidget(&ctx->sprites[i].size);
        }
        if (g_screenFadeOverlay.kind != 0) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, 0.033333335f);
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, 0.033333335f);
        }
    }
}

/**
 * @note Address: 0x80075208
 * @note Size: 0x630
 * @note Match: 92.97% (fuzzy)
 *
 * Draws the head to head scorecard (the view modes other than 0): the
 * panel, the pointer for the card being shown (a different one in mode 2),
 * the two player markers, the row of per-hole results for each player
 * and the two portraits.
 *
 * NonMatching: retail keeps the address of the quad table in a saved register
 * for every quad; this compile rebuilds it for the first.
 */
void DrawScorecardHeadToHead(ScorecardContext *ctx) {
    TexturedRect *rects = g_scorecardRects;
    ShapeRecord *shape;
    f32 offset;
    s32 i;
    u8 holes;

    shape = g_scene->shapeTable->entries[g_actorTable[5]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    DrawQuadAtCorners(&rects[0x16], 1, (s32) ctx->sprites[7].x.current,
                      (s32) (((-120.0f * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - 16.0f),
                      (s32) (416.0f + ctx->sprites[7].x.current),
                      (s32) (((128.0f * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - 16.0f));

    shape = g_scene->shapeTable->entries[g_actorTable[6]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    holes = ctx->holeCount;
    if (ctx->viewMode == 2) {
        DrawQuadAtCorners(&rects[0x18], 1, (s32) (ctx->sprites[4].x.current - (164.0f * ctx->sprites[4].size.current)),
                          (s32) ((ctx->sprites[4].y.current - (28.0f * ctx->sprites[4].size.current)) - 16.0f),
                          (s32) (ctx->sprites[4].x.current + (164.0f * ctx->sprites[4].size.current)),
                          (s32) ((ctx->sprites[4].y.current + (28.0f * ctx->sprites[4].size.current)) - 16.0f));
    } else {
        DrawQuadAtCorners(&rects[0x17], 1, (s32) (ctx->sprites[4].x.current - (124.0f * ctx->sprites[4].size.current)),
                          (s32) ((ctx->sprites[4].y.current - (32.0f * ctx->sprites[4].size.current)) - 16.0f),
                          (s32) (ctx->sprites[4].x.current + (124.0f * ctx->sprites[4].size.current)),
                          (s32) ((ctx->sprites[4].y.current + (32.0f * ctx->sprites[4].size.current)) - 16.0f));
    }
    DrawQuadAtCorners(&rects[0x19], 1, (s32) (ctx->sprites[5].x.current - (40.0f * ctx->sprites[5].size.current)),
                      (s32) ((ctx->sprites[5].y.current - (40.0f * ctx->sprites[5].size.current)) - 16.0f),
                      (s32) (ctx->sprites[5].x.current + (40.0f * ctx->sprites[5].size.current)),
                      (s32) ((ctx->sprites[5].y.current + (40.0f * ctx->sprites[5].size.current)) - 16.0f));
    DrawQuadAtCorners(&rects[0x19], 1, (s32) (ctx->sprites[6].x.current - (40.0f * ctx->sprites[6].size.current)),
                      (s32) ((ctx->sprites[6].y.current - (40.0f * ctx->sprites[6].size.current)) - 16.0f),
                      (s32) (ctx->sprites[6].x.current + (40.0f * ctx->sprites[6].size.current)),
                      (s32) ((ctx->sprites[6].y.current + (40.0f * ctx->sprites[6].size.current)) - 16.0f));
    DrawQuadAtCorners(&rects[0x1A], 1, (s32) ctx->sprites[7].x.current,
                      (s32) ((ctx->sprites[7].y.current - (120.0f * ctx->sprites[7].size.current)) - 16.0f),
                      (s32) (408.0f + ctx->sprites[7].x.current),
                      (s32) ((ctx->sprites[7].y.current + (120.0f * ctx->sprites[7].size.current)) - 16.0f));

    offset = 120.0f;
    for (i = 0; i < holes; i++) {
        DrawQuadAtCorners(&rects[0x1B + ctx->holeIcons[0][i]], 1, (s32) (ctx->sprites[7].x.current + offset),
                          (s32) (((-35.0f * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - 16.0f),
                          (s32) (48.0f + (ctx->sprites[7].x.current + offset)),
                          (s32) (((13.0f * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - 16.0f));
        DrawQuadAtCorners(&rects[0x1B + ctx->holeIcons[1][i]], 1, (s32) (ctx->sprites[7].x.current + offset),
                          (s32) (((45.0f * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - 16.0f),
                          (s32) (48.0f + (ctx->sprites[7].x.current + offset)),
                          (s32) (((93.0f * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - 16.0f));
        offset += 70.0f;
    }

    shape = g_scene->shapeTable->entries[g_actorTable[4]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    DrawQuadAtCorners(&rects[2 + ctx->playerId[0]], 1, (s32) (19.0f + ctx->sprites[7].x.current),
                      (s32) (((-49.0f * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - 16.0f),
                      (s32) (99.0f + ctx->sprites[7].x.current),
                      (s32) (((23.0f * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - 16.0f));
    DrawQuadAtCorners(&rects[2 + ctx->playerId[1]], 1, (s32) (19.0f + ctx->sprites[7].x.current),
                      (s32) (((31.0f * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - 16.0f),
                      (s32) (99.0f + ctx->sprites[7].x.current),
                      (s32) (((103.0f * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - 16.0f));
}

/**
 * @note Address: 0x80074C78
 * @note Size: 0x590
 * @note Match: 91.89% (fuzzy)
 *
 * Draws the ranking scorecard (view mode 0): a row for each player with the
 * place, the score's digits and the portrait, and the pointer and markers
 * the head to head card also has.
 *
 * NonMatching: retail keeps the address of the quad past the pointers in a
 * saved register for the loop and hoists the float constants differently, so
 * the saved registers are numbered differently.
 */
void DrawScorecardRanking(ScorecardContext *ctx) {
    TexturedRect *rects = g_scorecardRects;
    TexturedRect *marks;
    ShapeRecord *shape;
    s32 i;
    ScorecardSprite *sprite;
    s32 j;

    shape = g_scene->shapeTable->entries[g_actorTable[5]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    if (ctx->playerCount != 0) {
        for (i = 0, sprite = ctx->sprites; i < ctx->playerCount; i++, sprite++) {
            DrawQuadAtCorners(&rects[0x1E], 1, (s32) sprite->x.current,
                              (s32) ((-40.0f * sprite->size.current) + sprite->y.current),
                              (s32) (448.0f + sprite->x.current),
                              (s32) ((56.0f * sprite->size.current) + sprite->y.current));
        }
    }

    shape = g_scene->shapeTable->entries[g_actorTable[6]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    marks = &g_scorecardRects[0x1F];
    DrawQuadAtCorners(&marks[1], 1, (s32) (ctx->sprites[4].x.current - (124.0f * ctx->sprites[4].size.current)),
                      (s32) (ctx->sprites[4].y.current - (32.0f * ctx->sprites[4].size.current)),
                      (s32) (ctx->sprites[4].x.current + (124.0f * ctx->sprites[4].size.current)),
                      (s32) (ctx->sprites[4].y.current + (32.0f * ctx->sprites[4].size.current)));
    DrawQuadAtCorners(&marks[2], 1, (s32) (ctx->sprites[5].x.current - (40.0f * ctx->sprites[5].size.current)),
                      (s32) (ctx->sprites[5].y.current - (40.0f * ctx->sprites[5].size.current)),
                      (s32) (ctx->sprites[5].x.current + (40.0f * ctx->sprites[5].size.current)),
                      (s32) (ctx->sprites[5].y.current + (40.0f * ctx->sprites[5].size.current)));
    DrawQuadAtCorners(&marks[2], 1, (s32) (ctx->sprites[6].x.current - (40.0f * ctx->sprites[6].size.current)),
                      (s32) (ctx->sprites[6].y.current - (40.0f * ctx->sprites[6].size.current)),
                      (s32) (ctx->sprites[6].x.current + (40.0f * ctx->sprites[6].size.current)),
                      (s32) (ctx->sprites[6].y.current + (40.0f * ctx->sprites[6].size.current)));
    for (i = 0, sprite = ctx->sprites; i < ctx->playerCount; i++, sprite++) {
        DrawQuadAtCorners(&marks[3], 1, (s32) sprite->x.current,
                          (s32) ((-40.0f * sprite->size.current) + sprite->y.current),
                          (s32) (440.0f + sprite->x.current),
                          (s32) ((40.0f * sprite->size.current) + sprite->y.current));
        DrawQuadAtCorners(&marks[4 + ctx->rank[i]], 1, (s32) (26.0f + sprite->x.current),
                          (s32) ((-19.0f * sprite->size.current) + sprite->y.current),
                          (s32) (40.0f + (26.0f + sprite->x.current)),
                          (s32) ((29.0f * sprite->size.current) + sprite->y.current));
        for (j = 0; j < ctx->digitCount[i]; j++) {
            DrawQuadAtCorners(&marks[8 + ctx->digits[i][j]], 1,
                              (s32) ((269.0f + sprite->x.current) - (f32) (j * 0x26)),
                              (s32) ((-22.0f * sprite->size.current) + sprite->y.current),
                              (s32) (40.0f + ((269.0f + sprite->x.current) - (f32) (j * 0x26))),
                              (s32) ((26.0f * sprite->size.current) + sprite->y.current));
        }
    }

    shape = g_scene->shapeTable->entries[g_actorTable[4]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    if ((s32) ctx->playerCount != 0) {
        SetTevPresetB(1);
        for (i = 0, sprite = ctx->sprites; i < ctx->playerCount; i++, sprite++) {
            DrawQuadAtCorners(&rects[2 + ctx->playerId[i]], 1, (s32) (342.0f + sprite->x.current),
                              (s32) ((-37.0f * sprite->size.current) + sprite->y.current),
                              (s32) (422.0f + sprite->x.current),
                              (s32) ((35.0f * sprite->size.current) + sprite->y.current));
        }
    }
}

/**
 * @note Address: 0x800749B0
 * @note Size: 0x2C8
 * @note Match: 95.81% (fuzzy)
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
 * NonMatching: three instructions differ, in register allocation across the
 * two duplicated grid blocks. As in retail, the grid draw and the tie banner
 * are duplicated per tab branch, the scroll byte is re-read at every use and
 * the rect table is held in a register from the first call on.
 */
void UpdateScorecardState(s32 elapsedFrames) {
    TexturedRect *rects = g_scorecardRects;
    ScorecardContext *ctx = g_scorecardContext;

    TickScorecardState(ctx, elapsedFrames, rects);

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
            s32 row, col;

            EnableBlendingB();
            BindTextTexture(shape->firstPrimitive.textureId);
            SetTevPresetB(1);

            for (row = 0; row < 9; row++) {
                for (col = 0; col < 6; col++) {
                    s32 dx = (ctx->scroll & 0x7F) + ((col - 1) << 7);
                    s32 dy = row * 0x40 - (ctx->scroll & 0x3F);

                    DrawQuadOffsetXY(&rects[1], 1, dx, dy);
                }
            }

            DrawScorecardHeadToHead(ctx);

            /* Also duplicated per retail's real structure (2 near-
             * identical banner blocks, one per tab==2/else gating
             * window), not a single shared call site behind a ternary
             * condition. */
            if (ctx->viewMode == 2) {
                if (ctx->holeCount < 4 && (u32) g_levelTransitionParams.players[0].score == (u32) g_levelTransitionParams.players[1].score) {
                    SetTexturedBlendState();
                    SetTevPresetA(1);
                    DrawColoredQuadAtCorners(&rects[0x31], 1, 0x7F, 0x50, 0x16D, 0x230, 0x1AD);
                    SetFontAtlas(0);
                    DrawMultilineText(0x56, 0x170, 0x12, 0x14, 1, g_activeVsSetupStringTable->modeDescription[2], (u32) -1);
                }
            } else {
                if (ctx->holeCount == 4 && (u32) g_levelTransitionParams.players[0].score == (u32) g_levelTransitionParams.players[1].score) {
                    SetTexturedBlendState();
                    SetTevPresetA(1);
                    DrawColoredQuadAtCorners(&rects[0x31], 1, 0x7F, 0x50, 0x16D, 0x230, 0x1AD);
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

                    DrawQuadOffsetXY(rects, 1, dx, dy);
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
