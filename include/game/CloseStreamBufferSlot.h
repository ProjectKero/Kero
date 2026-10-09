#ifndef GAME_CLOSESTREAMBUFFERSLOT_H
#define GAME_CLOSESTREAMBUFFERSLOT_H

#include <dolphin/types.h>
#include <dolphin/dvd.h>
#include "game/StreamBuffer.h"
#include "game/OpenDvdAudioStream.h"
#include "game/SeekStreamBufferSlot.h"

void CloseStreamBufferSlot(StreamBuffer *slot);

#endif
