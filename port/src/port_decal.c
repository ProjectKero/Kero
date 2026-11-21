/* Decals: see game/PortHooks.h. */
#include "kero_port.h"
#include "game/PortHooks.h"
#include "game/ActorPool.h"
#include "game/CourseMeshNode.h"
#include "game/Scene.h"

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
