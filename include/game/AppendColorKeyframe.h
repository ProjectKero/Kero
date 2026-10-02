#ifndef GAME_APPENDCOLORKEYFRAME_H
#define GAME_APPENDCOLORKEYFRAME_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* Appends one keyframe to the node's color track: `color` is held for
 * `duration` seconds after the previous ones. */
void AppendColorKeyframe(Actor *node, u32 color, f32 duration);

#endif
