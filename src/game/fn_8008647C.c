#include <dolphin/types.h>
#include "game/CandidateActors.h"
#include "game/DolphinRuntimeState.h"
#include "game/fn_8008647C.h"

/**
 * @note Address: 0x8008647C
 * @note Size: 0x1A8
 * @note Match: 65.83% (fuzzy)
 *
 * Empties the candidate pool of fn_8008645C and loads g_pickedActors with the
 * actors of the `count` render slot handles that start at 1-based slot
 * `firstSlot`, then remembers `count` in lbl_8029C130.
 *
 * NonMatching: the structure and the 8x unroll match, but retail computes each
 * element's table offset separately (subi, slwi, lwzx from a hoisted table
 * base) where this compile adds them into pointers, and retail zeroes the
 * pool without a trip-count guard, sharing its zero register with the copy
 * loop's start index. Not yet found.
 */
void fn_8008647C(s32 firstSlot, s32 count) {
    s32 i;

    for (i = 0; i < 30; i++) {
        g_candidateActors[i] = NULL;
    }
    g_candidateCount = 0;
    for (i = 0; i < count; i++) {
        s32 slot = firstSlot + i;

        g_pickedActors[i] = (Actor *) g_renderSlotHandleTable[slot - 1];
    }
    lbl_8029C130[0] = count;
}
