#ifndef GAME_PLACEAIMTURNCHILDACTORS_H
#define GAME_PLACEAIMTURNCHILDACTORS_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* 2nd param is a real Actor* (confirmed via direct disasm: it's
 * dereferenced at +0x44/+0x48/+0x4C/+0x50/+0x54/+0x58, matching
 * Actor.rot[0]/rot[1] exactly) - was wrongly declared s32. */
struct PlayerState;

void PlaceAimTurnChildActors(struct PlayerState *player, Actor *child, Actor *childB);

#endif
