#ifndef _GAME_APPENDTEXTUREKEYFRAME
#define _GAME_APPENDTEXTUREKEYFRAME

#include <dolphin/types.h>
#include "game/Actor.h"

/* Adds a key to the texture keyframes (kind 17) of the motion node `node`:
 * the texture of primitive `primitiveIndex` of shape `shapeIndex`, held for
 * `duration` seconds. Returns that primitive's texture id. */
u16 AppendTextureKeyframe(Actor *node, s32 shapeIndex, f32 duration, s32 primitiveIndex);

#endif
