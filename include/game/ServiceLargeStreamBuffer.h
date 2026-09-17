#ifndef _GAME_FN_8012E88C
#define _GAME_FN_8012E88C

#include <dolphin/types.h>
#include "game/StreamBuffer.h"

s32 ServiceLargeStreamBuffer(void *dst, u32 elemSize, u32 count, StreamBuffer *stream);

#endif
