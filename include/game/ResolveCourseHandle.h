#ifndef GAME_RESOLVECOURSEHANDLE
#define GAME_RESOLVECOURSEHANDLE

#include <dolphin/types.h>
#include "game/ActorManager.h"

/* Real 2-arg signature - see game/ResolveCourseHandle.c for the full disasm-
 * confirmed writeup. `tableEntry` is forwarded verbatim as
 * LoadDvdAssetEntry's own `tableEntry` argument (a DVD asset-table entry
 * pointer, e.g. `g_stateAssetTable + N`) - the previous 0-arg placeholder
 * silently dropped both real arguments (`actorManager` was still live in
 * r3 "for free" at the sole real call site, and `tableEntry` was a
 * genuine dropped argument, not dead - see game/fn_800AD458.c's own
 * corrected doc comment). */
s32 ResolveCourseHandle(ActorManager *actorManager, void *tableEntry);

#endif
