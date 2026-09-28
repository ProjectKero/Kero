#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/GetSkyDomePosition.h"

/**
 * @note Address: 0x800ABDD4
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Copies the sky dome's position into `out` and returns TRUE, or returns
 * FALSE and leaves `out` alone when the scene has no sky dome. Getter
 * counterpart to OpSetSkyDomePosition (game/ActorEventHandlers_80025B9C.c).
 */
BOOL GetSkyDomePosition(Vec *out) {
    SkyDome *dome = g_scene->skyDome;

    if (dome != NULL) {
        *out = dome->pos;
        return TRUE;
    }
    return FALSE;
}
