#ifndef _GAME_DISPATCHACTORMOVEMENTSTATE
#define _GAME_DISPATCHACTORMOVEMENTSTATE

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"

/* Steps an actor's movement state machine by `dt`; `extra` is
 * actor->extraData. */
void DispatchActorMovementState(Actor *actor, RenderSlotExtraData *extra, f32 dt);

/* The node-index list {0, 1} fn_8012B7E4 walks (its 3rd arg). */
extern s16 lbl_8029BC4C[2];

#endif
