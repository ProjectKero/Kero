/* The corner-shot camera's shared state (SetCornerShotBase,
 * SetCornerShotCorner, UpdateSceneViewCornerShot). */
#include "game/CornerShot.h"
#include <dolphin/types.h>


CornerShot g_cornerShot = {
    0,
    { 0, 0, 0 },
    8.0f,
    6.0f,
    { 0.0f, 0.0f, 0.0f },
};
