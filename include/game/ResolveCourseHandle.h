#ifndef GAME_RESOLVECOURSEHANDLE
#define GAME_RESOLVECOURSEHANDLE

#include <dolphin/types.h>
#include "game/Scene.h"

/* Loads the course data at `path` (a DVD asset-table entry, e.g.
 * `g_stateAssetTable + N`, handed to LoadCompressedAsset) into `scene`. */
s32 ResolveCourseHandle(Scene *scene, char **path);

#endif
