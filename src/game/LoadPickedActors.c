#include <dolphin/types.h>
#include "game/CandidateActors.h"
#include "game/DolphinRuntimeState.h"
#include "game/LoadPickedActors.h"

/**
 * @note Address: 0x8008647C
 * @note Size: 0x1A8
 * @note Match: 86.82% (fuzzy)
 *
 * Empties the candidate pool of PushCandidateActor and loads g_pickedActors with the
 * actors of the `count` render slot handles that start at 1-based slot
 * `firstSlot`, then remembers `count` in lbl_8029C130.
 *
 * NonMatching: retail zeroes the pool without a trip-count guard and shares
 * its zero register with the count; this compile keeps the guard.
 */
void LoadPickedActors(s32 firstSlot, s32 count) {
    s32 i;

    for (i = 0; i < 30; i++) {
        g_candidateActors[i] = NULL;
    }
    g_candidateCount = 0;
    for (i = 0; i < count; i++) {
        s32 index = firstSlot + i - 1;

        g_pickedActors[i] = g_actorTable[index];
    }
    lbl_8029C130[0] = count;
}
