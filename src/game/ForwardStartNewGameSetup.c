#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002A670
 * @note Size: 0x30
 *
 * True 100%. Reached only through g_actorInitValueHandlers, 0-arg (no
 * `list` use). Forwards the already-named StartNewGameSetup's return
 * value into dest->result. Sibling of
 * MaybeForwardStartNewGameSetupWithSeed below (retail-contiguous,
 * immediately following it) - together they look like plain vs.
 * seeded-order variants of starting a new game. Graduated out of the
 * sweep pile as one unit.
 */
void MaybeForwardStartNewGameSetup(ActorEventRecord *dest) {
    extern s32 StartNewGameSetup(void);

    dest->result = StartNewGameSetup();
}

/**
 * @note Address: 0x8002A6A0
 * @note Size: 0x34
 *
 * Sibling of MaybeForwardStartNewGameSetup above (retail-contiguous,
 * immediately preceding it): calls the already-named
 * SeedNewGameRandomOrder first, then StartNewGameSetup, storing its
 * return value into dest->result. True 100%.
 */
void MaybeForwardStartNewGameSetupWithSeed(ActorEventRecord *dest) {
    extern s32 StartNewGameSetup(void);
    extern void SeedNewGameRandomOrder(void);

    SeedNewGameRandomOrder();
    dest->result = StartNewGameSetup();
}
