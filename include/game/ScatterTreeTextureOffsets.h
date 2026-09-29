#ifndef _GAME_SCATTERTREETEXTUREOFFSETS
#define _GAME_SCATTERTREETEXTUREOFFSETS

#include <dolphin/types.h>
#include "game/CollisionNode.h"

/* Shifts the texture coordinates of every shape under the target of the
 * scroll motion `motionNode` by a random amount up to `rangeU` and
 * `rangeV` of the texture, the same amount for each primitive. */
void ScatterTreeTextureOffsets(CollisionNode *motionNode, f32 rangeU, f32 rangeV);

#endif
