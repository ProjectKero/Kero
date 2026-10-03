#ifndef GAME_CANDIDATEACTORS_H
#define GAME_CANDIDATEACTORS_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* A pool of up to 30 candidate actors (PushCandidateActor pushes one, LoadPickedActors
 * resets it) from which PlaceActorsAtRandomCandidates draws distinct random ones. */
extern Actor *g_candidateActors[30];
extern s32 g_candidateCount;

/* What PlaceActorsAtRandomCandidates has drawn so far: the pool indices, and the actors it
 * moved onto the candidates' positions. */
extern s32 g_pickedIndex[2];
extern Actor *g_pickedActors[2];
extern s32 g_pickedCount;

/* [0]: how many actors LoadPickedActors loaded into g_pickedActors (cleared with them on level exit). */
extern s32 g_pickedLoadCount[2];

#endif
