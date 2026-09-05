#include <dolphin/types.h>
#include <string.h>
#include "game/GameState.h"
#include "game/GameHeap.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/game.h"
#include "game/fn_800AD458.h"
#include "game/fn_800BDC50.h"
#include "game/fn_801400A0.h"
#include "game/SetProgressBarWidgetMode.h"
#include "game/AmbientSoundChannel.h"

extern s32 g_actorManager;
extern s8 g_frameTimeNeedsReset;
extern void *g_soundEngineState;
extern void *lbl_8029C0F0; /* scorecard-screen context blob, see game/ScorecardState.c */

extern void *lbl_80167448[]; /* g_levelAssetTable, see game/LevelState.c's own extern comment */
extern u8 lbl_80262520[0xA0]; /* shared progress-bar widget */
extern u8 lbl_802624E0[0x40]; /* shared fade widget */
extern s32 lbl_8014A720[4];  /* rect/threshold array, same shape as game/LevelState.c's own fn_801400A0 callers */
extern s32 lbl_8014A730[4];
extern s32 lbl_802A00C0;     /* real zero constant, used only to seed a stack-local "already ranked" marker array */

extern f32 lbl_8029E1D8, lbl_8029E210, lbl_8029E220, lbl_8029E230, lbl_8029E234, lbl_8029E238,
           lbl_8029E23C, lbl_8029E240, lbl_8029E244, lbl_8029E248, lbl_8029E24C, lbl_8029E250, lbl_8029E254;

/**
 * @note Address: 0x80075FB0
 * @note Size: 0x808
 *
 * Game state 9 (GAME_STATE_SCORECARD)'s `init`. Allocates a 0x204-byte
 * context blob (`lbl_8029C0F0`, the same global `game/ScorecardState.c`'s
 * own already-landed `MaybeExitScorecardState` frees) and sets its own
 * view-mode byte (`ctx+0x18`: exit reason 4 -> 1, reason 5 -> 2, anything
 * else -> 0 - the SAME reason values `game/ResultsState.c`'s own
 * `MaybeInitResultsState` and `game/ResultsStateExit.c`'s own
 * `MaybeExitResultsState` treat as "2-player head-to-head" cases).
 *
 * ============================================================
 * REAL WIN-CONDITION LOGIC FOUND (both remaining string-table rulesets):
 * ============================================================
 *
 * If `ctx+0x18 != 0` (the 2-player head-to-head/"Match Play" scorecard):
 * on the FIRST hole (`g_soundEngineState+0x41 == 0` - this byte reads
 * like a 0-based "current hole index", consistent with its use just below
 * as a direct index into `g_levelTransitionParams`), resets 2 persistent
 * 4-byte per-hole result arrays living inside `g_levelTransitionParams`
 * itself (`+0x14..0x17` for player 0, `+0x38..0x3B` for player 1 - i.e.
 * this reuses the SAME global `game/LevelStateExit.c`'s own per-player
 * copy-out already writes `field0x7C`/rank into, just past the 4-player
 * array's own 0x90-byte span). Then - EVERY time the scorecard is shown,
 * not just hole 0 - compares the 2 players' own RUNNING CUMULATIVE
 * hole-win counts (`g_levelTransitionParams[0x10]` vs `[0x34]`, the SAME
 * 2 fields `game/ScorecardStateUpdate.c`'s own `MaybeUpdateScorecardState`
 * checks for equality) and stamps the CURRENT hole's own result slot
 * (indexed by `g_soundEngineState+0x41`) with +1/0/-1 (player 0 ahead/
 * tied/behind so far), the exact mirror image into player 1's own array.
 * The full 4-hole history (both players' arrays) is then copied into
 * `ctx+0x20..0x27` as 0/1/2 tile-grid icon indices (lose/tie/win) for
 * display. Later in this same function (after the DVD asset load below),
 * `g_levelTransitionParams[0x10]`/`[0x34]` are THEMSELVES RECOMPUTED from
 * that same 4-entry history (counting how many of the 4 `ctx+0x20..0x23`/
 * `ctx+0x24..0x27` bytes equal 2, i.e. "holes actually won so far") -
 * i.e. this function is BOTH the reader AND the writer of the real
 * cumulative "most holes won" tally the Match Play rule text
 * (`lbl_80148718`) describes, called once per hole as the scorecard is
 * shown between holes.
 *
 * If `ctx+0x18 == 0` (the normal, non-head-to-head scorecard - Stroke
 * Play or Champion): builds a full DESCENDING RANKING of all
 * `g_levelTransitionParams[2]` players by their own `+0x10` field (the
 * SAME `field0x7C` "score/time value" `game/LevelStateExit.c`'s own
 * per-player copy-out writes) via a real selection-sort ("repeatedly pick
 * the highest not-yet-picked value" using a stack-local `used[]` marker
 * array seeded from `lbl_802A00C0`) - ties correctly share the same rank
 * number (`ctx+0x1F8`, only advanced when the running best value CHANGES
 * from the previous pick, not on every iteration). Each ranked player's
 * own `+4` field (a per-player id, not independently confirmed) is copied
 * to `ctx+0x1FC`, and their `+0x10` score/time value is clamped to 99999
 * and split into a per-digit array (`ctx+0x1E0..`) plus a digit count
 * (`ctx+0x1F4`) for the scorecard's own numeric display. THIS is the real
 * "highest total after 4 holes wins" Stroke Play ranking (`lbl_801486C8`)
 * - a genuine descending sort by score/time, computed once per scorecard
 * showing, not incrementally during gameplay.
 *
 * Neither ranking is a NEW gameplay computation from raw per-hole
 * throws - both consume the SAME already-populated `field0x7C`/rank
 * values `game/LevelStateExit.c`'s own per-player copy-out produces every
 * time a level exits - but this function is where those values are
 * actually turned into a WIN DETERMINATION (a sorted placement, or a
 * head-to-head ahead/behind/tied comparison), which is exactly the piece
 * `game/ResultsState.c`'s own `MaybeInitResultsState` was confirmed to be
 * missing (it only ever READS an already-known `field0x17` rank byte,
 * never a raw score). This closes the open question from this
 * investigation's earlier passes: the real hole-by-hole win-condition
 * logic for BOTH remaining rulesets lives here, in
 * `GAME_STATE_SCORECARD`'s own `init`, not in `GAME_STATE_RESULTS`.
 * ============================================================
 *
 * The rest of the function is course/UI setup, not gameplay logic:
 * resets the actor manager/font atlases, streams a course-group-specific
 * asset table (`lbl_80167448[0x28+group]`, offset by 5 entries when
 * `ctx+0x18 != 0` - a separate match-play variant of each group's asset
 * table) and picks 2 background gradient colors (`ctx+0x28`/`+0x2C`) from
 * a per-group literal table, then configures 3 identical-shaped 0x90-byte
 * UI panel records (`ctx+0x30`/`+0xC0`/`+0x150`) and a further block of
 * rect/scale floats (`ctx+0xF0..0x1D4`) from shared float constants, resets
 * the viewport (`g_actorManager+0xC`) via `fn_800BDC50`, and configures the
 * shared progress-bar widget (`lbl_80262520`, via `fn_801400A0`/
 * `fn_80140098`) plus an ambient sound channel (`MaybeSetAmbientSoundChannel`)
 * for the scorecard's own fade-in.
 *
 * NonMatching, not yet built/diffed against retail. The 3x0x90-byte panel
 * init block below is written as a loop (retail may have unrolled it,
 * same 18 float writes each pass) - logic-equivalent, not chased for byte
 * match this pass. `ctx`'s own field names beyond the ones cited above,
 * and the exact real-world meaning of each per-player `+4` id field, are
 * unconfirmed.
 */
void MaybeInitScorecardState(void) {
    void *actorManager = (void *) g_actorManager;
    u8 *ctx = (u8 *) GameHeapAlloc(0x204);
    u8 *snd = (u8 *) g_soundEngineState;
    s32 group;
    s32 i;

    lbl_8029C0F0 = ctx;
    memset(ctx, 0, 0x204);
    *(f32 *) (ctx + 0x14) = lbl_8029E234;

    switch (g_levelTransitionParams[0]) {
    case 4: ctx[0x18] = 1; break;
    case 5: ctx[0x18] = 2; break;
    default: ctx[0x18] = 0; break;
    }

    if (ctx[0x18] != 0) {
        s32 holeIndex = snd[0x41];
        u8 *p0Hist = g_levelTransitionParams + 0x14;
        u8 *p1Hist = g_levelTransitionParams + 0x38;
        s32 p0Total = *(u32 *) (g_levelTransitionParams + 0x10);
        s32 p1Total = *(u32 *) (g_levelTransitionParams + 0x34);
        s8 result;

        if (holeIndex == 0) {
            for (i = 0; i < 4; i++) {
                p0Hist[i] = 0;
                p1Hist[i] = 0;
            }
        }

        result = (p0Total == p1Total) ? 0 : (p0Total > p1Total ? 1 : -1);
        p0Hist[holeIndex] = (u8) result;
        p1Hist[holeIndex] = (u8) -result;

        for (i = 0; i < 4; i++) {
            ctx[0x20 + i] = (u8) (p0Hist[i] + 1);
            ctx[0x24 + i] = (u8) (p1Hist[i] + 1);
        }
    }

    MaybeResetActorManager(actorManager);
    ResetFontAtlases();
    SetDvdReadMode(1);

    group = (g_levelTransitionParams[1] - 8) >> 2;
    {
        static const u32 kColorTop[5] = { 0x29E86FFF, 0xDD7ACFFF, 0xEDC9D6FF, 0xA9DDFFFF, 0x8F26F5FF };
        static const u32 kColorBottom[5] = { 0x29D9A1FF, 0x7841BEFF, 0xC1AEFFFF, 0x54D5D9FF, 0x2738AEFF };
        s32 idx = (group >= 1 && group <= 4) ? group : 0;
        s32 tableIndex = 0x28 + idx + (ctx[0x18] != 0 ? 5 : 0);

        fn_800AD458(actorManager, lbl_80167448[tableIndex], 0, 0);
        *(u32 *) (ctx + 0x28) = kColorTop[idx];
        *(u32 *) (ctx + 0x2C) = kColorBottom[idx];
    }

    SetSyncDvdRead();
    ctx[0x19] = 1;
    ctx[0x1A] = 0x14;
    ctx[0x1F] = (u8) (snd[0x41] + 1);

    if (ctx[0x18] != 0) {
        u8 *rec = g_levelTransitionParams;
        s32 p0Total = 0;
        s32 p1Total = 0;

        for (i = 0; i < 4; i++) {
            *(s16 *) (ctx + 0x1FC + (i / 2) * 4 + (i % 2) * 2) = *(s16 *) (rec + i * 0x24 + 4);
            if (ctx[0x20 + i] == 2) {
                p0Total += 1;
            }
            if (ctx[0x24 + i] == 2) {
                p1Total += 1;
            }
        }
        *(u32 *) (g_levelTransitionParams + 0x10) = p0Total;
        *(u32 *) (g_levelTransitionParams + 0x34) = p1Total;
    } else {
        u8 used[4] = { 0, 0, 0, 0 };
        s32 playerCount = g_levelTransitionParams[2];
        s32 prevBest = 0;
        s32 rank = 0;
        s32 pos;

        ctx[0x1C] = (u8) playerCount;
        ctx[0x1D] = 0;

        for (pos = 0; pos < playerCount; pos++) {
            s32 bestIdx = 0;
            u32 bestVal = 0;
            s32 p;
            u32 clamped;
            s32 digitCount;
            u8 *digits;

            for (p = 0; p < playerCount; p++) {
                if (!used[p]) {
                    u32 val = *(u32 *) (g_levelTransitionParams + p * 0x24 + 0x10);

                    if (val >= bestVal) {
                        bestVal = val;
                        bestIdx = p;
                    }
                }
            }
            used[bestIdx] = 1;

            *(s16 *) (ctx + 0x1FC + pos * 2) = *(s16 *) (g_levelTransitionParams + bestIdx * 0x24 + 4);
            if (prevBest != (s32) bestVal) {
                rank = pos;
            }
            ctx[0x1F8 + pos] = (u8) rank;
            prevBest = (s32) bestVal;

            clamped = bestVal > 99999 ? 99999 : bestVal;
            digits = ctx + 0x1E0 + pos * 5;
            digitCount = 0;
            while (clamped != 0) {
                digits[digitCount] = (u8) (clamped % 10);
                clamped /= 10;
                digitCount += 1;
            }
            if (digitCount == 0) {
                digits[0] = 0;
                digitCount = 1;
            }
            ctx[0x1F4 + pos] = (u8) digitCount;
            ctx[0x1D] = (u8) (ctx[0x1D] + digitCount);
        }
    }

    for (i = 0; i < 3; i++) {
        f32 *panel = (f32 *) (ctx + 0x30 + i * 0x90);

        panel[0] = lbl_8029E1D8; panel[1] = lbl_8029E1D8;
        panel[3] = lbl_8029E210; panel[2] = lbl_8029E210;
        panel[5] = lbl_8029E238; panel[4] = lbl_8029E1D8;
        panel[7] = lbl_8029E1D8; panel[6] = lbl_8029E1D8;
        panel[9] = lbl_8029E1D8; panel[8] = lbl_8029E1D8;
        panel[0xB] = lbl_8029E210; panel[0xA] = lbl_8029E210;
        panel[0xD] = lbl_8029E238; panel[0xC] = lbl_8029E1D8;
        panel[0xF] = lbl_8029E1D8; panel[0xE] = lbl_8029E1D8;
        panel[0x11] = lbl_8029E1D8; panel[0x10] = lbl_8029E1D8;
    }

    *(f32 *) (ctx + 0xF0) = lbl_8029E23C; *(f32 *) (ctx + 0xF4) = lbl_8029E23C;
    *(f32 *) (ctx + 0x100) = lbl_8029E240; *(f32 *) (ctx + 0x104) = lbl_8029E240;
    *(f32 *) (ctx + 0x110) = lbl_8029E244; *(f32 *) (ctx + 0x114) = lbl_8029E244;
    *(f32 *) (ctx + 0x120) = lbl_8029E248; *(f32 *) (ctx + 0x124) = lbl_8029E248;
    *(f32 *) (ctx + 0x130) = lbl_8029E240; *(f32 *) (ctx + 0x134) = lbl_8029E240;
    *(f32 *) (ctx + 0x150) = lbl_8029E1D8; *(f32 *) (ctx + 0x154) = lbl_8029E1D8;
    *(f32 *) (ctx + 0x160) = lbl_8029E240; *(f32 *) (ctx + 0x164) = lbl_8029E240;
    *(f32 *) (ctx + 0x180) = lbl_8029E220; *(f32 *) (ctx + 0x184) = lbl_8029E220;
    *(f32 *) (ctx + 0x190) = lbl_8029E230; *(f32 *) (ctx + 0x194) = lbl_8029E230;
    *(f32 *) (ctx + 0x1B0) = lbl_8029E23C; *(f32 *) (ctx + 0x1B4) = lbl_8029E23C;
    *(f32 *) (ctx + 0x1C0) = lbl_8029E24C; *(f32 *) (ctx + 0x1C4) = lbl_8029E24C;
    *(f32 *) (ctx + 0x1D0) = lbl_8029E1D8; *(f32 *) (ctx + 0x1D4) = lbl_8029E1D8;

    {
        void *viewport = *(void **) ((u8 *) actorManager + 0xC);

        *(s32 *) ((u8 *) viewport + 0x2F0) = 0;
        /* fn_800BDC50's real confirmed signature is 4 args (dst,x,y,z) -
         * see include/game/fn_800BDC50.h. m2c's raw output showed several
         * extra float values here, but those are leftover live f-regs
         * from the preceding panel-init stfs sequence right above (real
         * disasm confirmed: only r3 is freshly loaded right before this
         * `bl`), not real arguments - same class of artifact documented
         * in game/ResultsState.c's own top comment. */
        fn_800BDC50(viewport, lbl_8029E1D8, lbl_8029E250, lbl_8029E254);
        *(f32 *) ((u8 *) viewport + 0xC) = lbl_8029E210;
        *(f32 *) ((u8 *) viewport + 0x10) = lbl_8029E1D8;
        *(f32 *) ((u8 *) viewport + 0x14) = lbl_8029E1D8;
        *(f32 *) ((u8 *) viewport + 0x18) = lbl_8029E1D8;
        *(f32 *) ((u8 *) viewport + 0x1C) = lbl_8029E210;
        *(f32 *) ((u8 *) viewport + 0x20) = lbl_8029E1D8;
        *(f32 *) ((u8 *) viewport + 0x24) = lbl_8029E1D8;
        *(f32 *) ((u8 *) viewport + 0x28) = lbl_8029E1D8;
        *(f32 *) ((u8 *) viewport + 0x2C) = lbl_8029E210;
    }

    {
        s32 thresholdsA[4];
        s32 thresholdsB[4];

        thresholdsA[0] = lbl_8014A720[0];
        thresholdsA[1] = lbl_8014A720[1];
        thresholdsA[2] = lbl_8014A720[2];
        thresholdsA[3] = lbl_8014A720[3];
        thresholdsB[0] = lbl_8014A730[0];
        thresholdsB[1] = lbl_8014A730[1];
        thresholdsB[2] = lbl_8014A730[2];
        thresholdsB[3] = lbl_8014A730[3];

        fn_801400A0(lbl_80262520, 1, thresholdsA, thresholdsB,
                    lbl_8014A730[2], lbl_8014A730[1], lbl_8014A730[0], lbl_8014A730,
                    lbl_8029E210, lbl_8029E250);
    }
    lbl_80262520[3] |= 1;
    fn_80140098(lbl_80262520, 1);
    lbl_802624E0[0] = 0;
    MaybeSetAmbientSoundChannel(0, 0xE);

    g_frameTimeNeedsReset = 1;
}
