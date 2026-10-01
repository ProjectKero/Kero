#ifndef _GAME_DISPATCHACTORMOVEMENTSTATE
#define _GAME_DISPATCHACTORMOVEMENTSTATE

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"

/* Steps an actor's movement state machine by `dt`; `extra` is
 * actor->extraData. */
void DispatchActorMovementState(Actor *actor, RenderSlotExtraData *extra, f32 dt);

/* The pair of attach points {3, 4} that mark the track segment an actor follows. */
extern u16 g_trackSegmentPoints[2];

#endif
