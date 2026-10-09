#ifndef GAME_SEGMENTHITSPOLYGON_H
#define GAME_SEGMENTHITSPOLYGON_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* A line segment to test: it runs from `origin` by `delta`; SegmentHitsPolygon
 * leaves the point it hits at `hit`. */
typedef struct Segment {
    Vec origin; /* 0x00 */
    Vec delta;  /* 0x0C */
    Vec hit;    /* 0x18 */
} Segment;

#endif
