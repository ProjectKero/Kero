#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/PlaceActorsAtRandomCandidates.h"
#include "game/PushCandidateActor.h"
#include "game/OpPlaceActorsAtRandomCandidates.h"
#include "game/OpPushCandidateActor.h"


/**
 * @note Address: 0x8002F1A0
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * `owner` is a real argument at the call site but never read here; forwards
 * `stack`'s own field -4 to PlaceActorsAtRandomCandidates.
 */
void OpPlaceActorsAtRandomCandidates(ActorEventRecord *owner, void *stack) {
    PlaceActorsAtRandomCandidates(*(s32 *) ((u8 *) stack - 4));
}

/**
 * @note Address: 0x8002F1C4
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * `owner` is a real argument at the call site but never read here; forwards
 * `stack`'s own field -4 to PushCandidateActor.
 */
void OpPushCandidateActor(ActorEventRecord *owner, void *stack) {
    PushCandidateActor(*(Actor **) ((u8 *) stack - 4));
}
