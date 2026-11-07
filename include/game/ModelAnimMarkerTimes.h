#ifndef GAME_MODELANIMMARKERTIMES_H
#define GAME_MODELANIMMARKERTIMES_H

#include <dolphin/types.h>

/* Per model kind (ModelExtraData::modelKind), the animation times in
 * milliseconds that the shot animations (CHARACTER_ANIM_N_SHOT to
 * CHARACTER_ANIM_P_SHOT) are checked against
 * (IsModelAnimPastMarker); the fifth is not read there. */
typedef struct ModelAnimMarkerTimes {
    u16 marker[5];
} ModelAnimMarkerTimes;

extern ModelAnimMarkerTimes g_modelAnimMarkerTimes[20];

#endif
