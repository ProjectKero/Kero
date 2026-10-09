#ifndef GAME_SEEKSTREAMBUFFERSLOT_H
#define GAME_SEEKSTREAMBUFFERSLOT_H

#include <dolphin/types.h>
#include <dolphin/dvd.h>
#include "game/StreamBuffer.h"
#include "game/OpenDvdAudioStream.h"

s32 SeekStreamBufferSlot(StreamBuffer *slot, s32 offset, s32 whence);

#endif
