#include <dolphin/types.h>
#include "game/CandidateActors.h"

/**
 * @note Address: 0x8008645C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Pushes arg0 onto the end of g_candidateActors's pool and bumps its count
 * (g_candidateCount). Retail-contiguous with PlaceActorsAtRandomCandidates above and
 * LoadPickedActors below (both still unclaimed) - all 3 clearly share this
 * same pool (LoadPickedActors resets it to empty, PlaceActorsAtRandomCandidates randomly draws
 * from it, reading each entry's own extra-data +0x2E field the same way
 * game/GetActorExtraDataShortField0x2E.c does). No confirmed caller found
 * yet.
 */
void PushCandidateActor(Actor *actor) {
    g_candidateActors[g_candidateCount++] = actor;
}
