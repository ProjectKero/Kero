#ifndef GAME_SEGMENTHITSPLANE_H
#define GAME_SEGMENTHITSPLANE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/PlaneOutcode.h"

/* Whether the segment from `start` by `delta` crosses `plane` from its front;
 * the crossing point goes to `hit` unless that is NULL. */
s32 SegmentHitsPlane(Plane *plane, Vec *start, Vec *delta, Vec *hit);

#endif
