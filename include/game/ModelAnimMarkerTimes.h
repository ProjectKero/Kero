#ifndef GAME_MODELANIMMARKERTIMES_H
#define GAME_MODELANIMMARKERTIMES_H

#include <dolphin/types.h>

/* Per model kind (RenderSlotExtraData::modelKind), the animation times in
 * milliseconds that the animations 3 to 6 are checked against
 * (IsModelAnimPastMarker); the fifth is not read there. */
typedef struct ModelAnimMarkerTimes {
    u16 marker[5];
} ModelAnimMarkerTimes;

extern ModelAnimMarkerTimes g_modelAnimMarkerTimes[20];

#endif
