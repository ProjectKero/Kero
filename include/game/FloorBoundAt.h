#ifndef _GAME_FLOORBOUNDAT
#define _GAME_FLOORBOUNDAT

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/GroundProbe.h"
#include "game/FindFirstGroundHit.h"
#include "game/SharedConstants.h"


/* The height the surfaces around `pos` allow: the floor when only a floor
 * is found, the ceiling when only a ceiling is found, and when both are
 * found the ceiling unless it is more than lbl_8029CAF4 above `pos`
 * (then the floor). With no surface found it is `pos` itself. Uses
 * `probe` as scratch for the lookup. */
static inline f32 FloorBoundAt(GroundProbe *probe, Vec *pos) {
    f32 bound;

    probe->pos = *pos;
    switch (FindFirstGroundHit(probe)) {
    case 1:
        bound = probe->floorY;
        break;
    case 2:
        bound = probe->ceilY;
        break;
    case 3:
        bound = probe->ceilY;
        if (!((bound - pos->y) < lbl_8029CAF4)) {
            bound = probe->floorY;
        }
        break;
    default:
        bound = pos->y;
        break;
    }
    return bound;
}

#endif
