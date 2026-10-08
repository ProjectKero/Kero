#include <dolphin/types.h>
#include "game/KeroVM.h"
#include "game/PlaceActorsAtRandomCandidates.h"
#include "game/PushCandidateActor.h"
#include "game/OpPlaceActorsAtRandomCandidates.h"
#include "game/OpPushCandidateActor.h"


/**
 * @note Address: 0x8002F1A0
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Moves the next stack[-1] picked actors onto distinct random candidates
 * (PlaceActorsAtRandomCandidates).
 */
void OpPlaceActorsAtRandomCandidates(KeroFiber *owner, void *stack) {
    PlaceActorsAtRandomCandidates(*(s32 *) ((u8 *) stack - 4));
}

/**
 * @note Address: 0x8002F1C4
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Adds actor stack[-1] to the candidate pool (PushCandidateActor).
 */
void OpPushCandidateActor(KeroFiber *owner, void *stack) {
    PushCandidateActor(*(Actor **) ((u8 *) stack - 4));
}
