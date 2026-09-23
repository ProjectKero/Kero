#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <string.h>
#include "m2c_macros.h"
#include "game/GameState.h"
#include "game/MTRandom.h"
#include "game/FindNearestNodeAndStoreResult.h"
#include <dolphin/os/OSTime.h>

extern u8 lbl_8029BD80;            /* tick counter for this multi-frame setup, -1 = idle */
extern s16 lbl_8029C070;           /* shared "pending state param" - see LogoState.c */
extern s8 lbl_8029C090;            /* shared "pending state param" - see LogoState.c */
extern u16 lbl_8029C15C[6];        /* 4 of 6 slots used - pre-shuffled course-table indices. CORRECTED
                                     * 2026-09-10 (was s16): retail's own disasm reads this array via
                                     * plain `lhz` (zero-extend), not `lha`, at both StartNewGameSetup
                                     * call sites - real element type is unsigned. Sibling files
                                     * (fn_80096540.c/SetupBallisticPowerTurnState.c/LevelStateAttractMode.c) keep their
                                     * own `s16`/`u8[]` local externs unchanged - values are always
                                     * 0-39 so this doesn't affect their own already-verified behavior,
                                     * only this file's own zero-vs-sign-extend codegen. */
extern const f32 kRoundDataField0x3CZero;

/* Real 40-entry course/level table (0x6E0 / 0x2C == 40 exactly), stride
 * 0x2C bytes/entry. Field layout beyond offsets 0,1,2,4,8 (all confirmed
 * via disasm below) is not determined. */
extern u8 g_levelTable[40 * 0x2C];
/* CONFIRMED via direct DOL byte read (.data:0x8016E73C, 28 bytes): {0,0,0,
 * 0,0,0,0,0,0,0,0, 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16, 0} - i.e.
 * indices 0-10 (11 entries) are all 0, indices 11-26 (16 entries) ramp
 * linearly 1..16, and index 27 is 0 again but unreachable (the only
 * reader here does `% 0x1B` = mod 27, so only indices 0-26 are ever hit).
 * Net effect: startHole comes out 0 with 11/27 (~41%) weight and each of
 * 1..16 with 1/27 weight - a real weighted distribution, not a uniform
 * shuffle or a "day of year" table (matching this file's own note that
 * the "day" name was wrong). */
extern u8 lbl_8016E73C[0x1C];   /* 28-entry byte lookup, indexed by MTRandomSmall() % 27 - not actually day-related, see this file's own comment on the "day"-named locals below (kept for now despite the misleading name) */
/* CONFIRMED via direct DOL byte read (.data:0x8016E758, 20 bytes): {0,1,2,
 * 3,3,4,4,5,5,6,6,7,7,8,8,9,9,10, 0,0} - indices 0-2 map identically
 * (0->0,1->1,2->2), then indices 3-16 pair up 2-to-1 (3,3 -> 3; 5,6 -> 4;
 * ...; 15,16 -> 9), and indices 17-19 (0,0, only 18/19 ever unreachable
 * since startHole tops out at 16) are unused padding. A real monotonic
 * many-to-one mapping from startHole to a smaller 0-9 range - genuinely
 * looks like a "starting checkpoint/section index" grouping (later holes
 * pair up into shared sections) but the exact gameplay concept it
 * represents isn't independently confirmed beyond this shape. */
extern u8 lbl_8016E758[0x14];   /* 20-entry byte lookup, indexed by lbl_8016E73C's result */

/**
 * @note Address: 0x800987B8
 * @note Size: 0xD4
 * @note Match: 96.21% (fuzzy)
 *
 * Real Mersenne Twister rejection-sample shuffle: seeds `lbl_8029BD80` to
 * -1 (idle -> about to run `StartNewGameSetup`'s per-tick sequence)
 * and picks 4 DISTINCT random slots in [0,39] into `lbl_8029C15C`, used one
 * per tick as the random course-table index for `StartNewGameSetup`.
 *
 * CORRECTED 2026-09-10: NOT called from a real "Start a game" confirm - per
 * game/MainMenuState.h/game/TitleScreenState.c's own confirmed writeups,
 * PAD_BUTTON_A on "Start a game"/"Delete a saved game" goes to phase 5
 * (save-slot select), never here. This pair is only ever called from
 * `UpdateTitleScreenState`'s own 30-second idle-timeout attract-mode
 * fallback (or repeatedly via the main menu's PAD_BUTTON_B "quick start"
 * shortcut looping back through that same timeout) - see game/
 * TitleScreenState.c's own top comment and include/game/GameState.h's
 * updated `GAME_STATE_ATTRACT_MODE` enum comment for the full traced
 * chain and the user's own 2026-09-10 confirmation that this is Ribbit
 * King's real attract-mode demo.
 *
 * The real index formula below, `(seed % 5) * 8 + slot` (seed%5 in
 * [0,4], slot in [0,7] via rejection sampling of `MTRandom() & 7`), is
 * CONFIRMED ground truth that the game has EXACTLY 5 worlds of 8 courses
 * each (5*8 = 40, matching `g_levelTable`'s own real 40-entry/0x2C-stride
 * size exactly) - not 4 worlds as the DVD-asset-filename table alone
 * suggests (game/sweep_data/sweep_data_80167448.c's `green/fire/city/
 * space1..4.db` groups). The 5th world is "Planet Frosticle" (an ice/
 * snow planet) - see game/sweep_data/sweep_data_801696EC.c's own
 * `lbl_80169704`/`80169718`/etc. doc comment for the real localized
 * per-world name+description table (5 entries per language, one per
 * world here, not per individual course).
 *
 * CORRECTED 2026-09-10 (ground-truth disasm cross-check, was 384 bytes vs
 * retail's real 212 - a near-2x bloat, not just a cosmetic gap): 3 real
 * bugs fixed. (1) `(seed % 5) * 8` is loop-INVARIANT (`seed` never
 * changes across the 4 rejection-sample iterations) but was written
 * inline inside the loop body, so it got recomputed via the full
 * divide-by-5 reciprocal-multiply sequence on every iteration - hoisted
 * to a `worldOffset` local computed once, matching retail's own `r27`
 * (set once before the loop). (2) the `discard` bit-extraction was a
 * hand-derived (and wrong-shaped) expression splitting `time` into a
 * separate `timeLo`; retail's real disasm (`rotlwi`+`rlwimi`) is a
 * genuine 64-bit rotate-left-by-0x1B of the whole `s64 time` value,
 * masked to 6 bits - now written as a literal 64-bit rotate idiom
 * (`(time << 0x1B) | (time >> (64 - 0x1B))`), which MWCC recognizes and
 * compiles back to the same rotlwi/rlwimi pair. (3) the `used[0x28]`
 * zero-init was a hand-written byte loop; retail's real call is
 * `memset(used, 0, 0x28)`. */
void SeedNewGameRandomOrder(void) {
    u16 seed;
    s64 time;
    s32 discard;
    u8 used[0x28];
    s32 i;
    s32 slot;
    s32 worldOffset;

    seed = MTRandom();
    worldOffset = ((u32) seed % 5) * 8;

    time = OSGetTime();
    discard = (s32) (((u64) time << 0x1B) | ((u64) time >> (64 - 0x1B))) & 0x3F;
    for (; discard != 0; discard--) {
        MTRandom();
    }

    lbl_8029BD80 = -1;
    memset(used, 0, 0x28);

    for (i = 0; i < 4; i++) {
        slot = MTRandom() & 7;
        if (used[slot] != 0) {
            i--;
        } else {
            used[slot] = 1;
            lbl_8029C15C[i] = (u16) (worldOffset + slot);
        }
    }
}

/**
 * @note Address: 0x800985CC
 * @note Size: 0x1EC
 * @note Match: 81.29% (fuzzy)
 *
 * Real multi-tick "start a new game" setup, ticked once per frame via
 * `lbl_8029BD80` (see game/HubTransition.c's own comment): the FIRST tick
 * (lbl_8029BD80 going from -1 to 0) picks the first pre-shuffled random
 * course-table entry, fills g_levelTransitionParams (player count HARDCODED
 * to 1, course index, a random "starting hole" derived from `MTRandomSmall`
 * (this file's earlier comment calling it a "day of year" source was
 * wrong - it's just the same shared MT19937 RNG, see game/MTRandom.c)),
 * and transitions to state 1 (the router in
 * game/LogoState.c) via g_nextGameStateIndex/g_gameStateFlags. The next 3
 * ticks instead apply a picked entry's fields into g_levelData's own
 * per-round sub-object (already-loaded level state, not a transition).
 * Returns 0 once all 4 ticks are done (nothing left to do), 1 otherwise.
 *
 * ATTRACT MODE MECHANISM (2026-09-10): this is the exclusive entry point
 * for `GAME_STATE_ATTRACT_MODE` (see include/game/GameState.h's own
 * updated enum comment) - only ever called from `UpdateTitleScreenState`'s
 * 30-second idle timeout or the main menu's PAD_BUTTON_B shortcut, never
 * from a real "Start a game" confirm. 2 of its own field writes below
 * directly explain 2 user-reported attract-mode symptoms that looked
 * mysterious from gameplay alone:
 *   - `g_levelTransitionParams[4] = startHole` is a genuine "starting
 *     hole" field for Champion's own flow, but `MaybeInitLevelStateAttractMode`
 *     (game/LevelStateAttractMode.c) re-reads this SAME byte as a
 *     per-player costume/character lookup index instead (there is no real
 *     character-select step anywhere in this auto-start chain) - so the
 *     "randomized" attract-mode character the user remembers is just this
 *     reused, randomly-seeded starting-hole byte, not a deliberate demo
 *     character picker.
 *   - `g_levelTransitionParams[0x96] = 1` was originally documented (WRONGLY -
 *     see CORRECTED note below) as a byte store. It is actually a plain
 *     `u16` assignment, matching every other site's own convention.
 *
 * CORRECTED 2026-09-10 (ground-truth disasm cross-check of
 * `build/GKREB2/obj/game/NewGameSetup.o`, not a guess): retail's real
 * instruction at this site is `sth r8, 0x96(r7)` with `r8 = 1` - a
 * HALFWORD store, not a byte store. The earlier "distinct flag bit 0x100,
 * plausibly an auto-started/demo marker" theory was flatly wrong - this is
 * the exact same big-endian `u16` flags word every other site (game/
 * CharacterSelectState.c, game/ForwardLevelTransitionFlagBits.c) already
 * treats offset 0x96 as, just written as a plain `= 1` assignment here
 * instead of those sites' own `|=`. Fixed to `g_levelTransitionParams.flags = 1;`
 * Also found and fixed while re-deriving this function from scratch: the
 * "clear g_levelTransitionParams[4..0x94)" step is a real `bl memset`
 * call in retail (`memset(&g_levelTransitionParams[4], 0, 0x90)`), not a
 * hand-written byte loop; and the function's real branch layout checks
 * `tick != 0` FIRST (the per-round `roundData` update is retail's
 * fall-through/primary path, with the one-time `tick == 0` setup placed
 * out-of-line after it) - the opposite order from this function's
 * previous `if (tick == 0) {...} else-shaped` source, which was
 * logically correct but compiled to a structurally different branch
 * layout. */
s32 StartNewGameSetup(void) {

    u8 tick;
    u8 *entry;
    void *roundData;

    if ((s8) lbl_8029BD80 + 1 >= 4) {
        return 0;
    }
    tick = lbl_8029BD80 + 1;
    lbl_8029BD80 = tick;

    if (tick != 0) {
        void *levelData = g_levelData;

        if ((s8) tick >= 0) {
            if ((s8) tick < 4) {
                entry = &g_levelTable[lbl_8029C15C[tick] * 0x2C];
            } else {
                entry = NULL;
            }
        } else {
            entry = NULL;
        }
        if (entry != NULL) {
            roundData = M2C_FIELD(levelData, void **, 0x24);
            if (roundData != NULL) {
                f32 heightTarget;

                M2C_FIELD(roundData, f32 *, 0x38) = *(f32 *) &entry[4];
                heightTarget = *(f32 *) &entry[8];
                M2C_FIELD(roundData, f32 *, 0x40) = heightTarget;
                M2C_FIELD(roundData, f32 *, 0x3C) = kRoundDataField0x3CZero;
                {
                    f32 adjusted;
                    FindNearestNodeAndStoreResult((s32) g_actorManager->field0x1C, (u8 *) roundData + 0x38, &adjusted, heightTarget);
                    M2C_FIELD(roundData, f32 *, 0x3C) = adjusted;
                }
            }
        }
    } else {
        u8 startHole;
        u8 startHoleIndex;
        u32 randomValue;

        entry = &g_levelTable[lbl_8029C15C[0] * 0x2C];

        g_levelTransitionParams.flags = 1;
        g_levelTransitionParams.mode1 = entry[1];
        g_levelTransitionParams.mode0 = entry[2];
        g_levelTransitionParams.playerCount = 1;
        memset(g_levelTransitionParams.players, 0, sizeof(g_levelTransitionParams.players));

        randomValue = MTRandomSmall();
        startHoleIndex = (u8) (randomValue % 0x1B);
        startHole = lbl_8016E73C[startHoleIndex];

        g_levelTransitionParams.players[0].field8 = -1;
        g_levelTransitionParams.players[0].unk1 = 0;
        g_levelTransitionParams.players[0].unk9 = 0;
        g_levelTransitionParams.players[0].id = startHole;
        g_levelTransitionParams.players[0].field2 = lbl_8016E758[startHole];
        g_levelTransitionParams.players[0].score = 0;
        g_levelTransitionParams.rank[3] = -1;
        g_levelTransitionParams.rank[2] = -1;
        g_levelTransitionParams.rank[1] = -1;
        g_levelTransitionParams.rank[0] = -1;
        g_levelTransitionParams.exitReason = 6;
        lbl_8029C070 = (s16) entry[0];
        g_levelTransitionParams.courseIndex = entry[0];
        lbl_8029C090 = 1;
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_LOGO;
    }
    return 1;
}
