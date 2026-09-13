#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <string.h>
#include "game/GameState.h"
#include "game/GameHeap.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/game.h"
#include "game/fn_800AD458.h"
#include "game/fn_800BDC50.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/AmbientSoundChannel.h"

extern ActorManager *g_actorManager;
extern s8 g_frameTimeNeedsReset;
extern void *g_currentSaveSlot;
extern void *lbl_8029C0F0; /* scorecard-screen context blob, see game/ScorecardState.c */

extern void *g_stateAssetTable[]; /* g_stateAssetTable, see game/LevelState.c's own extern comment */
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
extern s32 kFadeColorBlackOpaqueScorecard[4];  /* real RGBA color, same value as game/LevelState.c's own kFadeColorBlackOpaque */
extern s32 kFadeColorBlackTransparentScorecard[4];
extern const s32 lbl_802A00C0; /* real zero constant, used only to seed a stack-local "already ranked" marker array */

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
 * 2 fields `game/ScorecardStateUpdate.c`'s own `MaybeUpdateScorecardState`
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
 * array seeded from `lbl_802A00C0`) - ties correctly share the same rank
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
 * asset table (`g_stateAssetTable[0x28+group]`, offset by 5 entries when
 * `ctx+0x18 != 0` - a separate match-play variant of each group's asset
 * table) and picks 2 background gradient colors (`ctx+0x28`/`+0x2C`) from
 * a per-group literal table, then configures 3 identical-shaped 0x90-byte
 * UI panel records (`ctx+0x30`/`+0xC0`/`+0x150`) and a further block of
 * rect/scale floats (`ctx+0xF0..0x1D4`) from shared float constants, resets
 * the viewport (`g_actorManager+0xC`) via `fn_800BDC50`, and configures the
 * shared screen-fade overlay (`g_screenFadeOverlay`, via `SetScreenFadeOverlayThresholds`/
 * `SetScreenFadeOverlayEasingType`) plus an ambient sound channel (`MaybeSetAmbientSoundChannel`)
 * for the scorecard's own fade-in.
 *
 * NonMatching, 46.8% -> 72.6% fuzzy this pass, driven entirely by real
 * bug fixes found via ground-truth disasm cross-check (this function had
 * never actually been diffed against retail before this pass):
 *   - each 0x90-byte panel record is 36 floats, not 18 - half of every
 *     panel was left as uninitialized GameHeapAlloc garbage.
 *   - the win-condition compare wrote its 3-way result through cached
 *     `p0Hist`/`p1Hist` base pointers and a `for(i<4)` reset/copy loop;
 *     retail never caches those pointers (every access is a fresh
 *     `g_levelTransitionParams[snd[0x41]+fixedOffset]`, index re-read
 *     before EVERY store) and both small loops are hand-unrolled.
 *   - the course-group asset-table/gradient-color selection was
 *     collapsed into one shared call site fed by 2 small lookup tables;
 *     retail is a genuine `switch(group)` with 5 duplicated call sites
 *     (verified: every literal below matches what the tables held at
 *     the same index - functionally identical, structurally not).
 *   - `g_currentSaveSlot` was cached at function entry; retail defers
 *     the load to its first real use (costs 1 extra callee-saved
 *     register up front otherwise).
 *   - the ranking sort's `used[4]` marker array was a bare `{0,0,0,0}`
 *     literal (an anonymous MWCC pool constant); retail's real
 *     relocation points at the named `lbl_802A00C0` zero constant.
 * decomp-permuter (72.6% -> 78.6%, score 16340 -> 16290) found one more
 * real caching fact: `lbl_8029E1D8` (the `zeroFloat` local below) is
 * loaded into ONE hoisted float register ONCE at function scope and
 * reused at all ~25 of its uses across the panel loop and the
 * fixed-offset viewport block, rather than re-loaded from .sdata at
 * each site - real object-code change, verified via a `.o` byte-diff
 * and report.json fuzzy-match check. Remaining gap (~156 bytes, mostly
 * in the descending-rank selection sort's inner scan loop, plus this
 * function still needing one more callee-saved register than retail's
 * real 7) not fully chased this pass - real register/instruction-
 * selection residue, not re-verified against further structural
 * hypotheses. `ctx`'s own field names beyond the ones cited above, and
 * the exact real-world meaning of each per-player `+4` id field, are
 * unconfirmed.
 */
void MaybeInitScorecardState(void) {
    void *actorManager = g_actorManager;
    u8 *ctx = (u8 *) GameHeapAlloc(0x204);
    s32 group;
    f32 zeroFloat;
    s32 i;

    lbl_8029C0F0 = ctx;
    memset(ctx, 0, 0x204);
    *(f32 *) (ctx + 0x14) = lbl_8029E234;

    switch (g_levelTransitionParams.exitReason) {
    case 4: ctx[0x18] = 1; break;
    case 5: ctx[0x18] = 2; break;
    default: ctx[0x18] = 0; break;
    }

    /* CORRECTED 2026-09-06: ground-truth disasm shows this whole block is
     * fully unrolled straight-line code with `snd[0x41]` (the current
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
     * offset]` (reset block) or `g_levelTransitionParams[snd[0x41] +
     * fixed offset]` (comparison-result block, index computed fresh
     * each time, not cached either) directly off the ONE shared array. */
    if (ctx[0x18] != 0) {
        u8 *snd = (u8 *) g_currentSaveSlot;

        if (snd[0x41] == 0) {
            g_levelTransitionParams.players[0].holeResults[0] = 0; g_levelTransitionParams.players[1].holeResults[0] = 0;
            g_levelTransitionParams.players[0].holeResults[1] = 0; g_levelTransitionParams.players[1].holeResults[1] = 0;
            g_levelTransitionParams.players[0].holeResults[2] = 0; g_levelTransitionParams.players[1].holeResults[2] = 0;
            g_levelTransitionParams.players[0].holeResults[3] = 0; g_levelTransitionParams.players[1].holeResults[3] = 0;
        }

        if (*(u32 *) &g_levelTransitionParams.players[0].score == *(u32 *) &g_levelTransitionParams.players[1].score) {
            g_levelTransitionParams.players[0].holeResults[snd[0x41]] = 0;
            g_levelTransitionParams.players[1].holeResults[snd[0x41]] = 0;
        } else if (*(u32 *) &g_levelTransitionParams.players[0].score > *(u32 *) &g_levelTransitionParams.players[1].score) {
            g_levelTransitionParams.players[0].holeResults[snd[0x41]] = 1;
            g_levelTransitionParams.players[1].holeResults[snd[0x41]] = -1;
        } else {
            g_levelTransitionParams.players[0].holeResults[snd[0x41]] = -1;
            g_levelTransitionParams.players[1].holeResults[snd[0x41]] = 1;
        }

        ctx[0x20] = (u8) (g_levelTransitionParams.players[0].holeResults[0] + 1); ctx[0x24] = (u8) (g_levelTransitionParams.players[1].holeResults[0] + 1);
        ctx[0x21] = (u8) (g_levelTransitionParams.players[0].holeResults[1] + 1); ctx[0x25] = (u8) (g_levelTransitionParams.players[1].holeResults[1] + 1);
        ctx[0x22] = (u8) (g_levelTransitionParams.players[0].holeResults[2] + 1); ctx[0x26] = (u8) (g_levelTransitionParams.players[1].holeResults[2] + 1);
        ctx[0x23] = (u8) (g_levelTransitionParams.players[0].holeResults[3] + 1); ctx[0x27] = (u8) (g_levelTransitionParams.players[1].holeResults[3] + 1);
    }

    MaybeResetActorManager(actorManager);
    ResetFontAtlases();
    SetDvdReadMode(1);

    /* CORRECTED 2026-09-06: ground-truth disasm shows this is a genuine
     * `switch (group)` with 5 duplicated case bodies (each re-reading
     * ctx[0x18] fresh and using its own 2 literal ARGB colors), NOT a
     * single formula + 2 small lookup tables - the previous pass's
     * array-based rewrite was functionally equivalent (verified: every
     * literal below matches what the old kColorTop/kColorBottom tables
     * held at the same index) but structurally very different, so it
     * never had a chance at byte-matching retail's real switch-dispatch
     * shape (5 separate `bl fn_800AD458` sites, not one shared call
     * site fed by a table index). */
    group = (g_levelTransitionParams.courseIndex - 8) >> 2;
    switch (group) {
    case 1:
        fn_800AD458(actorManager, g_stateAssetTable[ctx[0x18] == 0 ? 0x29 : 0x2E], 0, 0);
        *(u32 *) (ctx + 0x28) = 0xDD7ACFFF;
        *(u32 *) (ctx + 0x2C) = 0x7841BEFF;
        break;
    case 2:
        fn_800AD458(actorManager, g_stateAssetTable[ctx[0x18] == 0 ? 0x2A : 0x2F], 0, 0);
        *(u32 *) (ctx + 0x28) = 0xEDC9D6FF;
        *(u32 *) (ctx + 0x2C) = 0xC1AEFFFF;
        break;
    case 3:
        fn_800AD458(actorManager, g_stateAssetTable[ctx[0x18] == 0 ? 0x2B : 0x30], 0, 0);
        *(u32 *) (ctx + 0x28) = 0xA9DDFFFF;
        *(u32 *) (ctx + 0x2C) = 0x54D5D9FF;
        break;
    case 4:
        fn_800AD458(actorManager, g_stateAssetTable[ctx[0x18] == 0 ? 0x2C : 0x31], 0, 0);
        *(u32 *) (ctx + 0x28) = 0x8F26F5FF;
        *(u32 *) (ctx + 0x2C) = 0x2738AEFF;
        break;
    default:
        fn_800AD458(actorManager, g_stateAssetTable[ctx[0x18] == 0 ? 0x28 : 0x2D], 0, 0);
        *(u32 *) (ctx + 0x28) = 0x29E86FFF;
        *(u32 *) (ctx + 0x2C) = 0x29D9A1FF;
        break;
    }

    SetSyncDvdRead();
    ctx[0x19] = 1;
    ctx[0x1A] = 0x14;
    ctx[0x1F] = (u8) (*((u8 *) g_currentSaveSlot + 0x41) + 1);

    if (ctx[0x18] != 0) {
        u8 *rec = (u8 *) &g_levelTransitionParams;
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
        g_levelTransitionParams.players[0].score = p0Total;
        g_levelTransitionParams.players[1].score = p1Total;
    } else {
        u8 used[4];
        s32 playerCount = g_levelTransitionParams.playerCount;
        s32 prevBest = 0;
        s32 rank = 0;
        s32 pos;

        /* Real named zero constant, not an anonymous 4-zero-byte literal -
         * see this project's own "anonymous-vs-named pooled constant"
         * convention (kero_register_tiebreak_playbook memory): retail's
         * real relocation points at lbl_802A00C0, a genuine 4-byte-zero
         * .data symbol, copied here as ONE word store. */
        *(s32 *) used = lbl_802A00C0;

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
                    u32 val = *(u32 *) &g_levelTransitionParams.players[p].score;

                    if (val >= bestVal) {
                        bestVal = val;
                        bestIdx = p;
                    }
                }
            }
            used[bestIdx] = 1;

            *(s16 *) (ctx + 0x1FC + pos * 2) = *(s16 *) ((u8 *) &g_levelTransitionParams + bestIdx * 0x24 + 4);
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

    /* CORRECTED 2026-09-06: ground-truth disasm shows each 0x90-byte
     * panel record is 36 floats (0x90/4), not 18 - the previous pass
     * only initialized the first HALF of each panel, a genuine
     * completeness bug (the other 18 fields were left uninitialized
     * GameHeapAlloc garbage), not just a register-alloc gap. The real
     * pattern is 9 identical 4-float groups (3 groups of 3 repeated):
     * 3 floats of zeroFloat followed by a 4th that's lbl_8029E210
     * except every 3rd group's 4th float, which is lbl_8029E238 -
     * written below in retail's own real execution order (confirmed via
     * ground-truth disasm: all 36 stores are straight-line, no inner
     * loop/branch - retail groups them by which of the 3 loop-hoisted
     * float registers is being stored, not by ascending field index).
     * `zeroFloat` (permuter-found, score 16340 -> 16290, real object-
     * code change): retail loads this shared constant into ONE float
     * register ONCE at function scope and reuses it at every one of its
     * ~25 uses across both this loop and the fixed-offset viewport
     * block below, rather than re-loading it from .sdata at each use
     * site - a real hoisted-shared-constant caching, not a register
     * tie-break artifact. */
    zeroFloat = lbl_8029E1D8;
    for (i = 0; i < 3; i++) {
        f32 *panel = (f32 *) (ctx + 0x30 + i * 0x90);

        panel[1] = zeroFloat;  panel[0] = zeroFloat;
        panel[5] = zeroFloat;  panel[4] = zeroFloat;
        panel[9] = zeroFloat;  panel[8] = zeroFloat;
        panel[7] = lbl_8029E210;  panel[3] = lbl_8029E210;
        panel[0xB] = lbl_8029E238;
        panel[0xA] = zeroFloat; panel[6] = zeroFloat; panel[2] = zeroFloat;

        panel[0xD] = zeroFloat; panel[0xC] = zeroFloat;
        panel[0x11] = zeroFloat; panel[0x10] = zeroFloat;
        panel[0x15] = zeroFloat; panel[0x14] = zeroFloat;
        panel[0x13] = lbl_8029E210; panel[0xF] = lbl_8029E210;
        panel[0x17] = lbl_8029E238;
        panel[0x16] = zeroFloat; panel[0x12] = zeroFloat; panel[0xE] = zeroFloat;

        panel[0x19] = zeroFloat; panel[0x18] = zeroFloat;
        panel[0x1D] = zeroFloat; panel[0x1C] = zeroFloat;
        panel[0x21] = zeroFloat; panel[0x20] = zeroFloat;
        panel[0x1F] = lbl_8029E210; panel[0x1B] = lbl_8029E210;
        panel[0x23] = lbl_8029E238;
        panel[0x22] = zeroFloat; panel[0x1E] = zeroFloat; panel[0x1A] = zeroFloat;
    }

    *(f32 *) (ctx + 0xF0) = lbl_8029E23C; *(f32 *) (ctx + 0xF4) = lbl_8029E23C;
    *(f32 *) (ctx + 0x100) = lbl_8029E240; *(f32 *) (ctx + 0x104) = lbl_8029E240;
    *(f32 *) (ctx + 0x110) = lbl_8029E244; *(f32 *) (ctx + 0x114) = lbl_8029E244;
    *(f32 *) (ctx + 0x120) = lbl_8029E248; *(f32 *) (ctx + 0x124) = lbl_8029E248;
    *(f32 *) (ctx + 0x130) = lbl_8029E240; *(f32 *) (ctx + 0x134) = lbl_8029E240;
    *(f32 *) (ctx + 0x150) = zeroFloat; *(f32 *) (ctx + 0x154) = zeroFloat;
    *(f32 *) (ctx + 0x160) = lbl_8029E240; *(f32 *) (ctx + 0x164) = lbl_8029E240;
    *(f32 *) (ctx + 0x180) = lbl_8029E220; *(f32 *) (ctx + 0x184) = lbl_8029E220;
    *(f32 *) (ctx + 0x190) = lbl_8029E230; *(f32 *) (ctx + 0x194) = lbl_8029E230;
    *(f32 *) (ctx + 0x1B0) = lbl_8029E23C; *(f32 *) (ctx + 0x1B4) = lbl_8029E23C;
    *(f32 *) (ctx + 0x1C0) = lbl_8029E24C; *(f32 *) (ctx + 0x1C4) = lbl_8029E24C;
    *(f32 *) (ctx + 0x1D0) = zeroFloat; *(f32 *) (ctx + 0x1D4) = zeroFloat;

    {
        void *viewport = ((ActorManager *) actorManager)->primaryWidget;

        *(s32 *) ((u8 *) viewport + 0x2F0) = 0;
        /* fn_800BDC50's real confirmed signature is 4 args (dst,x,y,z) -
         * see include/game/fn_800BDC50.h. m2c's raw output showed several
         * extra float values here, but those are leftover live f-regs
         * from the preceding panel-init stfs sequence right above (real
         * disasm confirmed: only r3 is freshly loaded right before this
         * `bl`), not real arguments - same class of artifact documented
         * in game/ResultsState.c's own top comment. */
        fn_800BDC50(viewport, zeroFloat, lbl_8029E250, lbl_8029E254);
        *(f32 *) ((u8 *) viewport + 0xC) = lbl_8029E210;
        *(f32 *) ((u8 *) viewport + 0x10) = zeroFloat;
        *(f32 *) ((u8 *) viewport + 0x14) = zeroFloat;
        *(f32 *) ((u8 *) viewport + 0x18) = zeroFloat;
        *(f32 *) ((u8 *) viewport + 0x1C) = lbl_8029E210;
        *(f32 *) ((u8 *) viewport + 0x20) = zeroFloat;
        *(f32 *) ((u8 *) viewport + 0x24) = zeroFloat;
        *(f32 *) ((u8 *) viewport + 0x28) = zeroFloat;
        *(f32 *) ((u8 *) viewport + 0x2C) = lbl_8029E210;
    }

    {
        /* Real 16-byte-aligned stack locals, same established convention
         * as game/LevelState.c's own colorStart/colorEnd (see that file's own
         * top comment for the full evidence trail) - declaring them
         * this way forces MWCC to emit retail's real dynamic-stack-
         * realignment prologue (`clrlwi`/`subfic`/`stwux`) instead of a
         * plain `stwu` frame. Filled B before A, matching that same
         * precedent's confirmed load/store interleaving order. */
        s32 colorStart[4] __attribute__((aligned(16)));
        s32 colorEnd[4] __attribute__((aligned(16)));

        colorEnd[0] = kFadeColorBlackTransparentScorecard[0];
        colorEnd[1] = kFadeColorBlackTransparentScorecard[1];
        colorEnd[2] = kFadeColorBlackTransparentScorecard[2];
        colorEnd[3] = kFadeColorBlackTransparentScorecard[3];
        colorStart[0] = kFadeColorBlackOpaqueScorecard[0];
        colorStart[1] = kFadeColorBlackOpaqueScorecard[1];
        colorStart[2] = kFadeColorBlackOpaqueScorecard[2];
        colorStart[3] = kFadeColorBlackOpaqueScorecard[3];

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, colorStart, colorEnd,
                    kFadeColorBlackTransparentScorecard[2], kFadeColorBlackTransparentScorecard[1], kFadeColorBlackTransparentScorecard[0], kFadeColorBlackTransparentScorecard,
                    lbl_8029E210, lbl_8029E250);
    }
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
    MaybeSetAmbientSoundChannel(0, 0xE);

    g_frameTimeNeedsReset = 1;
}
