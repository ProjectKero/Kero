#include <dolphin/types.h>
#include <stddef.h>

#include "game/NumberPopup.h"
#include "game/DepthSortedDrawList.h"
#include "game/PsVec.h"
#include "game/QueueCallbackNodeDraw.h"
#include "game/TransformPoints.h"
#include "game/ClassifyAabbCorners.h"
#include "dolphin/mtx.h"
#include "game/Actor.h"
#include "game/Scene.h"

/**
 * @note Address: 0x80051F3C
 * @note Size: 0x22C
 * @note Match: 100%
 *
 * For a callback-drawn node (type 10): if its box, placed at its
 * position (plus its parent's), is at least partly in view, queues
 * DrawNumberPopup as its depth-sorted draw at the view depth of its position.
 */
void QueueCallbackNodeDraw(SceneView *view, Actor *node) {
    Actor *parent = node->parent;
    Vec viewPos;
    Vec corners[8];
    s32 i;

    if (node->type != ACTOR_TYPE_CALLBACK_DRAW) {
        return;
    }
    corners[0].x = node->extentMin.x;
    corners[0].y = node->extentMax.y;
    corners[0].z = node->extentMax.z;
    corners[1].x = node->extentMax.x;
    corners[1].y = node->extentMax.y;
    corners[1].z = node->extentMax.z;
    corners[2].x = node->extentMax.x;
    corners[2].y = node->extentMax.y;
    corners[2].z = node->extentMin.z;
    corners[3].x = node->extentMin.x;
    corners[3].y = node->extentMax.y;
    corners[3].z = node->extentMin.z;
    corners[4].x = node->extentMin.x;
    corners[4].y = node->extentMin.y;
    corners[4].z = node->extentMax.z;
    corners[5].x = node->extentMax.x;
    corners[5].y = node->extentMin.y;
    corners[5].z = node->extentMax.z;
    corners[6].x = node->extentMax.x;
    corners[6].y = node->extentMin.y;
    corners[6].z = node->extentMin.z;
    corners[7].x = node->extentMin.x;
    corners[7].y = node->extentMin.y;
    corners[7].z = node->extentMin.z;
    for (i = 0; i < 8; i++) {
        AddVecInPlace(&corners[i], &node->pos);
    }
    if (parent != NULL) {
        for (i = 0; i < 8; i++) {
            AddVecInPlace(&corners[i], &parent->pos);
        }
    }
    if (ClassifyAabbCorners(corners, 6, view->planes) != -1) {
        TransformPoint(&viewPos, &node->pos, view->viewMtx);
        AddDepthSortedDrawNoVertices(view->drawStream, viewPos.z, node, (void *) DrawNumberPopup);
    }
}
