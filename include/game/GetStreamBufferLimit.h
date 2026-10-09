#ifndef _GAME_GETSTREAMBUFFERLIMIT
#define _GAME_GETSTREAMBUFFERLIMIT

#include <dolphin/types.h>
#include "game/StreamBuffer.h"
#include "game/CloseStreamBufferSlot.h"
#include "game/OpenDvdAudioStream.h"
#include "game/SeekStreamBufferSlot.h"

u32 GetStreamBufferLimit(StreamBuffer *slot);

#endif
