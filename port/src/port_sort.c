/* Depth sorting: see game/PortHooks.h. */
#include "kero_port.h"
#include "game/PortHooks.h"
#include "game/Actor.h"
#include "game/ActorPool.h"
#include "game/ModelNodeDraw.h"
#include "game/Mtx44.h"
#include "game/PsVec.h"
#include "game/Scene.h"

void PortParticleSortBounds(SceneView *view, Actor *node, Vec *min, Vec *max) {
    AlignedMtx44 localToWorld;
    Vec corners[8];
    Vec corner;
    s32 i;

    for (i = 0; i < 8; i++) {
        corners[i].x = (i & 1) ? node->extentMax.x : node->extentMin.x;
        corners[i].y = (i & 2) ? node->extentMax.y : node->extentMin.y;
        corners[i].z = (i & 4) ? node->extentMax.z : node->extentMin.z;
    }
    /* A particle node's extents are already in world space; any other
     * node's are its own. */
    if (node->type != ACTOR_TYPE_PARTICLE) {
        BuildNodeLocalToWorldMtx(localToWorld.m, node);
        BuildAabbCorners(corners, &node->extentMin, &node->extentMax, localToWorld.m);
    }
    for (i = 0; i < 8; i++) {
        TransformPoint(&corner, &corners[i], view->viewMtx);
        if (min->x > corner.x) {
            min->x = corner.x;
        }
        if (min->y > corner.y) {
            min->y = corner.y;
        }
        if (min->z > corner.z) {
            min->z = corner.z;
        }
        if (max->x < corner.x) {
            max->x = corner.x;
        }
        if (max->y < corner.y) {
            max->y = corner.y;
        }
        if (max->z < corner.z) {
            max->z = corner.z;
        }
    }
}

void PortCallbackNodeViewPos(SceneView *view, Actor *node, Vec *out) {
    Vec pos = node->pos;

    if (node->parent != NULL) {
        AddVecInPlace(&pos, &node->parent->pos);
    }
    TransformPoint(out, &pos, view->viewMtx);
}
