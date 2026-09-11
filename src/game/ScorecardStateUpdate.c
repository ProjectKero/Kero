#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/DrawGradientQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/SetTevPresetA.h"
#include "game/Message.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/ForwardSimpleEvent1.h"
#include "game/RenderPipelineState.h"
#include "game/fn_8013F0F0.h"
#include "game/fn_80074C78.h"
#include "game/fn_80075208.h"
#include "game/LanguageStringTables.h"

extern s32 g_actorManager;
extern s32 g_frameUpdateSuspended;
extern s32 lbl_80262AD8[640]; /* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment */
extern u8 lbl_8016C9B0[0x320]; /* claimed data table, see game/sweep_data/sweep_data_8016A5F8.c - real field layout not recovered, used here purely as a TexturedRect-shaped quad source */
extern u8 g_colorFadeWidget[0xA0];  /* shared progress-bar widget */
extern u8 g_fadeStateWidget[0x40];  /* shared fade widget */
extern VsSetupStringTable *g_activeVsSetupStringTable;     /* real shape CONFIRMED 2026-09-11 - only its own `modeDescription[2]` field (the Sudden-Death ruleset blurb) is read here, forwarded as MaybeForwardSimpleEvent1's `data` argument, see include/game/LanguageStringTables.h */
extern void *lbl_8029C0F0;     /* scorecard-screen context blob, see game/ScorecardState.c */

/* game/SetTevPresetA.c, no header export yet */
/* one of this state's own not-yet-decompiled per-tab draw helpers */
/* one of this state's own not-yet-decompiled per-tab draw helpers */
extern void fn_80075838(void *ctx, s32 elapsedFrames, u8 *scratch); /* this state's own not-yet-decompiled per-frame tick/populate step - fills in the ctx->0x18/0x1E/0x1F fields this function reads */
extern void MaybeDrawColorFadeWidget(u8 *widget);

/**
 * @note Address: 0x800749B0
 * @note Size: 0x2C8
 *
 * Game state 9 (GAME_STATE_SCORECARD)'s `update`. `ctx` is the scorecard
 * screen's own context blob (the file-scope `lbl_8029C0F0`, already
 * referenced by name - as an opaque `void*` - by game/ScorecardState.c's
 * own already-landed `MaybeExitScorecardState`).
 *
 * First calls this state's own per-frame tick/populate helper
 * (`fn_80075838(ctx, elapsedFrames, &lbl_8016C9B0)`, still undecompiled -
 * this is presumably where `ctx`'s own `+0x18`/`+0x1E`/`+0x1F` fields read
 * below get filled in). Then, unless the game is frame-suspended: resets
 * text-window/render state, draws the fullscreen gradient background
 * (`ctx+0x28`/`+0x2C` colors), binds a render-slot handle
 * (`lbl_80262AD8[6]`, the SAME "handle -> `+0x14` count -> `g_actorManager
 * +0x4C` array" indirection game/fn_80065680.c's own Shop-screen draw
 * helper already established) and draws a 9-row x 6-column grid of
 * `lbl_8016C9B0`-sourced quads (9 rows, 6 columns - the "9-column tile
 * grid" this state's own enum comment already describes, laid out via
 * `ctx+0x1E`'s own packed low/high nibble-ish byte) before calling one of
 * 2 per-tab draw helpers (`fn_80075208`/`fn_80074C78`) depending on
 * `ctx+0x18` (a tab/view-mode byte: 0 selects the `fn_80074C78`/
 * `&lbl_8016C9B0+0` branch, any other value selects `fn_80075208`/
 * `&lbl_8016C9B0+0x10`).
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
 * `MaybeForwardSimpleEvent1` (the same "queue a UI/gameplay event" helper
 * `game/ShopStateUpdate.c` uses for its own 2 confirmed UI-flash events).
 * `ctx+0x1F` reads like a "which hole/round are we showing" counter
 * (compared against the literal 4, matching the "after 4 holes" framing
 * from `kVsRuleTotalScoreDescEn`'s own Stroke Play rule text) and `ctx+0x18==2` reads
 * like "the head-to-head/2-player scorecard view is selected". This is
 * the ONLY place found anywhere in this investigation (across
 * the MaybeInit/Update/Exit trios for LevelState, LevelStateAttractMode, and
 * LevelStateStrokePlay, plus MaybeInit/Update/ExitResultsState) where two players' own score/time
 * totals are read back and compared against EACH OTHER - i.e. this really
 * does look like the Scorecard screen's own "players 1 and 2 are tied"
 * indicator, gated on having reached (or being at) hole/round 4. It is
 * still only an EQUALITY check (a tie flag), not a full "who has the
 * higher/lower total" ranking computation - no `<`/`>` comparison of
 * these 2 fields was found, here or anywhere else in this investigation.
 *
 * After the tab draw: ticks the 2 shared progress-bar/fade widgets and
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
 * must be a dead, uninitialized declaration with `ctx[0x1E]` re-read
 * fresh at each loop use (not cached at all), while the tab!=0
 * branch's `packed` must be declared `unsigned int` rather than `u8`
 * despite only ever holding a byte value - both landed via the exact
 * permuter diff structure. Remaining ~36-byte gap (retail needs only 5
 * callee-saved registers across the 2 duplicated grid-draw blocks,
 * this compile needs 8) is a real but not yet chased register-
 * allocation residue. `fn_80074C78`/`fn_80075208`/
 * `fn_80075838` (the per-tab draw helpers and the populate step that
 * fills `ctx`'s own dispatch fields) are still undecompiled; `ctx`'s
 * own real field names beyond `+0x18`/`+0x1E`/`+0x1F`/`+0x28`/`+0x2C`
 * cited above are unconfirmed.
 */
void MaybeUpdateScorecardState(s32 elapsedFrames) {
    u8 *ctx = (u8 *) lbl_8029C0F0;

    fn_80075838(ctx, elapsedFrames, lbl_8016C9B0);

    if (g_frameUpdateSuspended == 0) {
        MaybeResetTextWindows();
        MaybeSetTextRenderState();
        MaybeDrawFullscreenGradientQuad(*(s32 *) (ctx + 0x28), *(s32 *) (ctx + 0x2C));

        /* CORRECTED 2026-09-06: ground-truth disasm shows the render-slot
         * portrait lookup + 9x6 tile-grid draw is NOT run unconditionally
         * with a ternary-selected quad source - it's fully DUPLICATED,
         * once per tab branch (tab!=0 draws from &lbl_8016C9B0[0x10] and
         * calls fn_80075208 plus the tie banner below; tab==0 draws from
         * &lbl_8016C9B0[0] and calls fn_80074C78 with no tie banner at
         * all). The previous pass's single shared loop fed by a ternary
         * quad pointer ran this whole block even when tab==0, a real
         * over-eager-draw bug, not just a register-alloc gap. */
        if (ctx[0x18] != 0) {
            void *countHolder = (void *) lbl_80262AD8[6];
            u16 count = *(u16 *) ((u8 *) countHolder + 0x14);
            u8 *nested = *(u8 **) ((u8 *) g_actorManager + 0x4C);
            void *item = nested + count * 8;
            void *itemField8 = *(void **) ((u8 *) item + 8);
            unsigned int packed = ctx[0x1E];
            s32 row, col;

            Thunk_800A52D8();
            BindTextTexture((s32) *(u16 *) ((u8 *) itemField8 + 0x2E));
            MaybeSetTevPresetB(1);

            for (row = 0; row < 9; row++) {
                for (col = 0; col < 6; col++) {
                    s32 dx = (packed & 0x7F) + ((col - 1) << 7);
                    s32 dy = row * 0x40 - (packed & 0x3F);

                    DrawQuadOffsetXY((TexturedRect *) (lbl_8016C9B0 + 0x10), 1, dx, dy);
                }
            }

            fn_80075208(ctx);

            /* Also duplicated per retail's real structure (2 near-
             * identical banner blocks, one per tab==2/else gating
             * window), not a single shared call site behind a ternary
             * condition. */
            if (ctx[0x18] == 2) {
                if (ctx[0x1F] < 4 && *(s32 *) (g_levelTransitionParams + 0x10) == *(s32 *) (g_levelTransitionParams + 0x34)) {
                    MaybeSetTexturedBlendState();
                    MaybeSetTevPresetA(1);
                    DrawColoredQuadAtCorners((TexturedRect *) (lbl_8016C9B0 + 0x310), 1, 0x7F, 0x50, 0x16D, 0x230, 0x1AD);
                    SetFontAtlas(0);
                    MaybeForwardSimpleEvent1(0x56, 0x170, 0x12, 0x14, 1, (void *) g_activeVsSetupStringTable->modeDescription[2], (u32) -1);
                }
            } else {
                if (ctx[0x1F] == 4 && *(s32 *) (g_levelTransitionParams + 0x10) == *(s32 *) (g_levelTransitionParams + 0x34)) {
                    MaybeSetTexturedBlendState();
                    MaybeSetTevPresetA(1);
                    DrawColoredQuadAtCorners((TexturedRect *) (lbl_8016C9B0 + 0x310), 1, 0x7F, 0x50, 0x16D, 0x230, 0x1AD);
                    SetFontAtlas(0);
                    MaybeForwardSimpleEvent1(0x56, 0x170, 0x12, 0x14, 1, (void *) g_activeVsSetupStringTable->modeDescription[2], (u32) -1);
                }
            }
        } else {
            void *countHolder = (void *) lbl_80262AD8[6];
            u16 count = *(u16 *) ((u8 *) countHolder + 0x14);
            u8 *nested = *(u8 **) ((u8 *) g_actorManager + 0x4C);
            void *item = nested + count * 8;
            void *itemField8 = *(void **) ((u8 *) item + 8);
            u8 packed;
            s32 row, col;

            Thunk_800A52D8();
            BindTextTexture((s32) *(u16 *) ((u8 *) itemField8 + 0x2E));
            MaybeSetTevPresetB(1);

            for (row = 0; row < 9; row++) {
                for (col = 0; col < 6; col++) {
                    s32 dx = (ctx[0x1E] & 0x7F) + ((col - 1) << 7);
                    s32 dy = row * 0x40 - (ctx[0x1E] & 0x3F);

                    DrawQuadOffsetXY((TexturedRect *) lbl_8016C9B0, 1, dx, dy);
                }
            }

            fn_80074C78(ctx);
        }

        if (g_colorFadeWidget[0] != 0) {
            MaybeDrawColorFadeWidget(g_colorFadeWidget);
        }
        if (g_fadeStateWidget[0] != 0) {
            fn_8013F0F0();
        }

        MaybeRestoreRenderState();
        MaybeFinishFrameCopy();
    }
}
