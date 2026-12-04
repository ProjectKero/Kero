/* Decals: see game/PortHooks.h. */
#include "kero_port.h"
#include "game/PortHooks.h"
#include "game/ActorPool.h"
#include "game/CourseMeshNode.h"
#include "game/Scene.h"

BOOL PortDecalInView(SceneView *view, CourseMeshDecal *decal) {
    /* Which sides of the box each corner takes (1 for +x, 2 for +y, 4 for
     * +z), in BuildAabbCorners' order, the order the game's own boxes
     * come in. */
    static const u8 sCornerSides[8] = {6, 7, 3, 2, 4, 5, 1, 0};
    Vec corners[8];
    f32 r = decal->radius;
    s32 i;

    for (i = 0; i < 8; i++) {
        corners[i].x = decal->pos.x + ((sCornerSides[i] & 1) ? r : -r);
        corners[i].y = decal->pos.y + ((sCornerSides[i] & 2) ? r : -r);
        corners[i].z = decal->pos.z + ((sCornerSides[i] & 4) ? r : -r);
    }
    return ClassifyAabbCorners(corners, 6, view->planes) != -1;
}
