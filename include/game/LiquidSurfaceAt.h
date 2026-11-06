#ifndef _GAME_LIQUIDSURFACEAT
#define _GAME_LIQUIDSURFACEAT

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/GroundProbe.h"
#include "game/GroundHeightProbes.h"


/* The height of the liquid surface at `pos` (FindLiquidSurface): the one
 * below or the one above, and when both are found the one above unless it is
 * 0.6f or more above `pos`. With no liquid there it is `pos` itself. Uses
 * `probe` as scratch for the lookup. */
static inline f32 LiquidSurfaceAt(GroundProbe *probe, Vec *pos) {
    f32 bound;

    probe->pos = *pos;
    switch (FindLiquidSurface(probe)) {
    case 1:
        bound = probe->floorY;
        break;
    case 2:
        bound = probe->ceilY;
        break;
    case 3:
        if ((probe->ceilY - pos->y) < 0.6f) {
            bound = probe->ceilY;
        } else {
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
