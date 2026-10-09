#ifndef GAME_CHOMP_H
#define GAME_CHOMP_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

void TickChomp(Scene *scene, Actor *actor);

/* a/b are s32-wide here, not s16: the real body (game/
 * SetChompLaunch.c) only
 * ever STORES each into a 16-bit field, which truncates identically
 * via `sth` no matter how wide the incoming parameters are declared -
 * so widening them lets the sole real caller (game/
 * KeroNatives_8002E2AC.c's merged
 * OpSetChompLaunch half, which forwards raw un-narrowed
 * argSlot words) use this header directly. Verified 100% fuzzy-matched
 * on both this function and its caller after this change. */
void SetChompLaunch(void *actor, s32 a, s32 b, f32 c);

Actor *InitChomp(Actor *ctx);

#endif
