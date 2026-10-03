#ifndef GAME_CLIPSEGMENTAGAINSTAABBPLANES
#define GAME_CLIPSEGMENTAGAINSTAABBPLANES

#include <dolphin/types.h>
#include <dolphin/mtx.h>

struct Actor;

s32 ClipSegmentAgainstAabbPlanes(struct Actor *node, Vec *start, Vec *end);

#endif
