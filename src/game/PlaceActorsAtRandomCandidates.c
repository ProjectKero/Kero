#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/CandidateActors.h"
#include "game/MTRandom.h"
#include "game/PlaceActorsAtRandomCandidates.h"
#include "game/RenderSlotAnim.h"
#include "game/SnapActorToGroundHeight.h"

/**
 * @note Address: 0x80086384
 * @note Size: 0xD8
 * @note Match: 100% (fuzzy)
 *
 * Draws `count` distinct random candidates from g_candidateActors (one
 * whose short flag at extraData+0x2E is not yet 1), records the drawn index
 * and marks the candidate, moves the next picked actor onto the candidate's
 * position with its 0x40 flag cleared, snaps it to the ground and restarts
 * its animation 0. Real struct names past the offsets used here are
 * unconfirmed - kept as raw offset casts.
 */
void PlaceActorsAtRandomCandidates(s32 count) {
    s32 i;

    g_pickedCount = 0;
    for (i = 0; i < count; i++) {
        Actor *candidate;
        s32 pick;
        u8 *candidateExtra;
        Actor *placed;
        s32 n;

        do {
            pick = MTRandomSmall() % g_candidateCount;
            candidate = g_candidateActors[pick];
            candidateExtra = (u8 *) candidate->extraData;
        } while (*(u16 *) (candidateExtra + 0x2E) == 1);
        n = g_pickedCount;
        g_pickedIndex[n] = pick;
        placed = g_pickedActors[n];
        g_pickedCount = n + 1;
        placed->pos = candidate->pos;
        placed->flags &= ~0x40;
        SnapActorToGroundHeight(placed);
        SwitchAnimChannel(placed, 0);
        *(u16 *) (candidateExtra + 0x2E) = 1;
    }
}
