#ifndef GAME_OPENDVDAUDIOSTREAM_H
#define GAME_OPENDVDAUDIOSTREAM_H

#include <dolphin/types.h>
#include <dolphin/dvd.h>
#include "game/StreamBuffer.h"

StreamBuffer *OpenDvdAudioStream(char **path, char *mode);

#endif
