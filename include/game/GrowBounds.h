#ifndef GAME_GROWBOUNDS_H
#define GAME_GROWBOUNDS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Widens the running bounds `boundsMin`/`boundsMax` over the box `min`/`max`. */
static inline void GrowBounds(Vec *boundsMin, Vec *boundsMax, Vec *min, Vec *max) {
    if (boundsMin->x > min->x) {
        boundsMin->x = min->x;
    }
    if (boundsMin->y > min->y) {
        boundsMin->y = min->y;
    }
    if (boundsMin->z > min->z) {
        boundsMin->z = min->z;
    }
    if (boundsMax->x < max->x) {
        boundsMax->x = max->x;
    }
    if (boundsMax->y < max->y) {
        boundsMax->y = max->y;
    }
    if (boundsMax->z < max->z) {
        boundsMax->z = max->z;
    }
}

#endif
