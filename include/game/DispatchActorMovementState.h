#ifndef _GAME_DISPATCHACTORMOVEMENTSTATE
#define _GAME_DISPATCHACTORMOVEMENTSTATE

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/RenderSlotExtraData.h"

/* Steps an actor's movement state machine by `dt`; `extra` is
 * actor->extraData. */
void DispatchActorMovementState(Actor *actor, RenderSlotExtraData *extra, f32 dt);

/* Opaque 4-byte value passed by address to fn_8012B7E4 (its 3rd arg). */
extern f32 lbl_8029BC4C;

#endif
