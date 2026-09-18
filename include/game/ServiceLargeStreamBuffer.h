#ifndef _GAME_SERVICELARGESTREAMBUFFER
#define _GAME_SERVICELARGESTREAMBUFFER

#include <dolphin/types.h>
#include "game/StreamBuffer.h"

s32 ServiceLargeStreamBuffer(void *dst, u32 elemSize, u32 count, StreamBuffer *stream);

#endif
