#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/GameState.h"
#include "game/MTRandom.h"
#include "game/fn_800CB8D8.h"
#include <dolphin/os/OSTime.h>

extern u8 lbl_8029BD80;            /* tick counter for this multi-frame setup, -1 = idle */
extern s16 lbl_8029C070;           /* shared "pending state param" - see LogoState.c */
extern void *g_actorManager;
extern s8 lbl_8029C090;            /* shared "pending state param" - see LogoState.c */
extern s16 lbl_8029C15C[6];        /* 4 of 6 slots used - pre-shuffled course-table indices */
extern const f32 kRoundDataField0x3CZero;

/* Real 40-entry course/level table (0x6E0 / 0x2C == 40 exactly), stride
 * 0x2C bytes/entry. Field layout beyond offsets 0,1,2,4,8 (all confirmed
 * via disasm below) is not determined. */
extern u8 lbl_8016E850[40 * 0x2C];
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

/* Real Mersenne Twister rejection-sample shuffle: seeds `lbl_8029BD80` to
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
 * each (5*8 = 40, matching `lbl_8016E850`'s own real 40-entry/0x2C-stride
 * size exactly) - not 4 worlds as the DVD-asset-filename table alone
 * suggests (game/sweep_data/sweep_data_80167448.c's `green/fire/city/
 * space1..4.db` groups). The 5th world is "Planet Frosticle" (an ice/
 * snow planet) - see game/sweep_data/sweep_data_801696EC.c's own
 * `lbl_80169704`/`80169718`/etc. doc comment for the real localized
 * per-world name+description table (5 entries per language, one per
 * world here, not per individual course). */
void SeedNewGameRandomOrder(void) {
    u16 seed;
    s64 time;
    u32 timeLo;
    s32 discard;
    u8 used[0x28];
    s32 i;
    s32 slot;

    seed = MTRandom();
    time = OSGetTime();
    timeLo = (u32) time;
    discard = (s32) ((((timeLo << 0x1B) | (timeLo >> 5)) & ~0xF8000000) | (time << 0x1B)) & 0x3F;
    for (; discard != 0; discard--) {
        MTRandom();
    }

    lbl_8029BD80 = -1;
    for (i = 0; i < 0x28; i++) {
        used[i] = 0;
    }

    for (i = 0; i < 4; i++) {
        slot = MTRandom() & 7;
        if (used[slot] != 0) {
            i--;
        } else {
            used[slot] = 1;
            lbl_8029C15C[i] = (s16) (((seed % 5) * 8) + slot);
        }
    }
}

/* Real multi-tick "start a new game" setup, ticked once per frame via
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
 *   - `g_levelTransitionParams[0x96] = 1` is a plain BYTE store, but every
 *     other site touching this field (game/CharacterSelectState.c, game/
 *     ForwardLevelTransitionFlagBits.c) treats offset 0x96 as a big-endian
 *     `u16` flags word and only ever sets/clears its bit 0. A byte store to
 *     the field's FIRST byte sets bit 8 (0x100) of that u16 instead - a
 *     distinct flag bit from every other known use, plausibly an
 *     "auto-started/demo session" marker, though no reader of bit 8 has
 *     been found yet (not chased further this pass). */
s32 StartNewGameSetup(void) {

    u8 tick;
    u8 *entry;
    void *roundData;

    if ((s8) (lbl_8029BD80 + 1) >= 4) {
        return 0;
    }
    tick = lbl_8029BD80 + 1;
    lbl_8029BD80 = tick;

    if (tick == 0) {
        u8 startHole;
        u8 startHoleIndex;
        s32 randomValue;
        s32 clearIndex;

        g_levelTransitionParams[0x96] = 1;
        entry = &lbl_8016E850[lbl_8029C15C[0] * 0x2C];
        g_levelTransitionParams[0x95] = entry[1];
        g_levelTransitionParams[0x94] = entry[2];
        g_levelTransitionParams[2] = 1;
        for (clearIndex = 4; clearIndex < 0x94; clearIndex++) {
            g_levelTransitionParams[clearIndex] = 0;
        }

        randomValue = MTRandomSmall();
        startHoleIndex = (u8) (randomValue % 0x1B);
        startHole = lbl_8016E73C[startHoleIndex];

        g_levelTransitionParams[0xC] = -1;
        g_levelTransitionParams[5] = 0;
        g_levelTransitionParams[0xD] = 0;
        g_levelTransitionParams[4] = startHole;
        g_levelTransitionParams[6] = lbl_8016E758[startHole];
        *(s32 *) &g_levelTransitionParams[0x10] = 0;
        g_levelTransitionParams[0xAB] = -1;
        g_levelTransitionParams[0xAA] = -1;
        g_levelTransitionParams[0xA9] = -1;
        g_levelTransitionParams[0xA8] = -1;
        g_levelTransitionParams[0] = 6;
        lbl_8029C070 = (s16) entry[0];
        g_levelTransitionParams[1] = entry[0];
        lbl_8029C090 = 1;
        g_gameStateFlags |= 0x1000;
        g_nextGameStateIndex = GAME_STATE_LOGO;
        return 1;
    }

    entry = &lbl_8016E850[lbl_8029C15C[tick] * 0x2C];
    roundData = M2C_FIELD(g_levelData, void **, 0x24);
    if (roundData != NULL) {
        f32 heightTarget;

        M2C_FIELD(roundData, f32 *, 0x38) = *(f32 *) &entry[4];
        heightTarget = *(f32 *) &entry[8];
        M2C_FIELD(roundData, f32 *, 0x40) = heightTarget;
        M2C_FIELD(roundData, f32 *, 0x3C) = kRoundDataField0x3CZero;
        {
            f32 adjusted;
            fn_800CB8D8(M2C_FIELD(g_actorManager, s32 *, 0x1C), (u8 *) roundData + 0x38, &adjusted, heightTarget);
            M2C_FIELD(roundData, f32 *, 0x3C) = adjusted;
        }
    }
    return 1;
}
