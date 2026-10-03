#ifndef GAME_ABANDONGROUNDMOVEMENT_H
#define GAME_ABANDONGROUNDMOVEMENT_H

#include <dolphin/types.h>

struct Actor;
struct RenderSlotExtraData;
#include "game/Actor.h"

/* Confirmed via ground-truth disasm: 2 args (actor,obj), no meaningful
 * return - every real call site (5 across this ground/ledge-probe
 * cluster) discards the result and the body never sets r3/f1 for a
 * return before any of its `blr` paths. `actor`'s own field reads
 * (+0x38/+0x50/+0x5C/+0x64) confirm it's a real `Actor*` - matches
 * `Actor.posX`/`Actor.rot[1]`/`Actor.rot[2]`. */
void AbandonGroundMovement(Actor *actor, struct RenderSlotExtraData *obj);

#endif
