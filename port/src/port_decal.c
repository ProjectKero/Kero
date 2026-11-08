/* Decals: see game/PortHooks.h. */
#include <dolphin/gx.h>
#include <dolphin/gx/GXAurora.h>

#include "kero_port.h"
#include "game/PortHooks.h"
#include "game/ActorPool.h"
#include "game/CourseMeshNode.h"
#include "game/Scene.h"

/* In depth-buffer units: a constant and a slope term, enough to cover the
 * last-bit differences between two shaders' positions. */
#define DECAL_OFFSET -4.0f
#define DECAL_SLOPE -1.0f

void PortSetDecalDepthOffset(BOOL on) {
    if (on) {
        GX2SetPolygonOffset(DECAL_OFFSET, DECAL_SLOPE, DECAL_OFFSET, DECAL_SLOPE, 0.0f);
    } else {
        GX2SetPolygonOffset(0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}

BOOL PortDecalInView(SceneView *view, CourseMeshDecal *decal) {
    Vec corners[8];
    f32 r = decal->radius;
    s32 i;

    for (i = 0; i < 8; i++) {
        corners[i].x = decal->pos.x + ((i & 1) ? r : -r);
        corners[i].y = decal->pos.y + ((i & 2) ? r : -r);
        corners[i].z = decal->pos.z + ((i & 4) ? r : -r);
    }
    return ClassifyAabbCorners(corners, 6, view->planes) != -1;
}
