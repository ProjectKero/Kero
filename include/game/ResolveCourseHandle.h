#ifndef GAME_RESOLVECOURSEHANDLE
#define GAME_RESOLVECOURSEHANDLE

#include <dolphin/types.h>
#include "game/Scene.h"

/* Real 2-arg signature - see game/ResolveCourseHandle.c for the full disasm-
 * confirmed writeup. `tableEntry` is forwarded verbatim as
 * LoadDvdAssetEntry's own `tableEntry` argument (a DVD asset-table entry
 * pointer, e.g. `g_stateAssetTable + N`) - the previous 0-arg placeholder
 * silently dropped both real arguments (`scene` was still live in
 * r3 "for free" at the sole real call site, and `tableEntry` was a
 * genuine dropped argument, not dead - see game/LoadStateScene.c's own
 * corrected doc comment). */
s32 ResolveCourseHandle(Scene *scene, char **path);

#endif
