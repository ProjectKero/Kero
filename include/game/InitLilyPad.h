#ifndef _GAME_INITLILYPAD
#define _GAME_INITLILYPAD

#include <dolphin/types.h>

struct Actor;

void InitLilyPad(struct Actor *actor, f32 launchSpeed, f32 swingAngle, f32 duration, f32 settleDuration);

#endif
