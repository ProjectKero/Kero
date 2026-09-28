#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/BuildAndFlushRenderSlotChildren.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/MtxRowConcat.h"
#include "game/BuildAabbCorners.h"
#include "game/SetChannelMtx.h"
#include "game/TransformPoint.h"
#include "game/ClassifyAabbCorners.h"
#include "game/FlushRenderSlotItems.h"
#include "game/FlushRenderSlotItemsStatic.h"
#include "game/AlignedMtx44.h"
#include "game/SharedConstants.h"
#include "game/Scene.h"
#include "game/CollisionNode.h"
#include "game/PsVec.h"

/* The extraData of a morphing render-slot node: three child nodes, each
 * drawing a blend between two shapes. */
typedef struct MorphChildSlots {
    u8 unk00[0x90];
    struct {
        CollisionNode *node;
        u8 unk04[0xC];
    } children[3]; /* +0x90 */
} MorphChildSlots;

/* A child node's extraData: the two shapes it blends between and the
 * blend weight (read by FlushRenderSlotItems). */
typedef struct ShapeMorph {
    u16 fromShape; /* +0x0: ShapeTable index */
    u16 toShape;   /* +0x2 */
    f32 weight;    /* +0x4 */
} ShapeMorph;

static inline void SetViewNodeMtx(SceneView *view, AlignedMtx44 *model, AlignedMtx44 *modelView) {
    view->modelMtx = *model;
    view->modelViewMtx = *modelView;
}

/**
 * @note Address: 0x8005731C
 * @note Size: 0xBD4
 *
 * Draws a morphing render-slot node: `node->extraData` holds three child
 * nodes, each blending between two shapes. Builds each child's world
 * matrix (re-parented through `parentMtx` when given) and its
 * model-view matrix, classifies `node`'s box against the view's clip
 * planes, and unless it is culled draws the three children with
 * FlushRenderSlotItemsStatic (fully inside) or FlushRenderSlotItems
 * (crossing a plane, which tests each shape itself). Each child's matrices
 * are loaded into the view before its draw, and the first child's are
 * restored afterwards. `node`'s box is reset to empty first; the draws
 * refit it. The depth passed to the draws is the view-space depth of the
 * box centre.
 */
s32 BuildAndFlushRenderSlotChildren(SceneView *view, CollisionNode *node, ShapeTable *shapeTable, Mtx44Ptr parentMtx) {
    MorphChildSlots *slots = node->extraData;
    CollisionNode *child1 = slots->children[0].node;
    CollisionNode *child2 = slots->children[1].node;
    CollisionNode *child3 = slots->children[2].node;
    ShapeMorph *morph1 = child1->extraData;
    ShapeMorph *morph2 = child2->extraData;
    ShapeMorph *morph3 = child3->extraData;
    ShapeRecord *from1;
    ShapeRecord *from2;
    ShapeRecord *from3;
    ShapeRecord *to1;
    ShapeRecord *to2;
    ShapeRecord *to3;
    AlignedMtx44 world1;
    AlignedMtx44 world2;
    AlignedMtx44 world3;
    AlignedMtx44 modelView1;
    AlignedMtx44 modelView2;
    AlignedMtx44 modelView3;
    Vec corners[8];
    Vec centre;

    from1 = shapeTable->entries[morph1->fromShape].shape;
    to1 = shapeTable->entries[morph1->toShape].shape;
    from2 = shapeTable->entries[morph2->fromShape].shape;
    to2 = shapeTable->entries[morph2->toShape].shape;
    from3 = shapeTable->entries[morph3->fromShape].shape;
    to3 = shapeTable->entries[morph3->toShape].shape;

    BuildNodeLocalToWorldMtx(world1.m, child1);
    BuildNodeLocalToWorldMtx(world2.m, child2);
    BuildNodeLocalToWorldMtx(world3.m, child3);

    if (parentMtx != NULL) {
        ConcatMtx44(world1.m, world1.m, parentMtx);
        ConcatMtx44(world2.m, world2.m, parentMtx);
        ConcatMtx44(world3.m, world3.m, parentMtx);
    }

    ConcatMtx44(modelView1.m, world1.m, view->viewMtx);
    ConcatMtx44(modelView2.m, world2.m, view->viewMtx);
    ConcatMtx44(modelView3.m, world3.m, view->viewMtx);

    BuildAabbCorners(corners, &node->extentMin.x, &node->extentMax.x, world1.m);
    SetViewNodeMtx(view, &world1, &modelView1);
    SetGQR6(PSVEC_GQR6_FIXED14);
    SetChannelMtxMirrored(0, view->modelMtx.m, node->flags & 0x10000000);

    MidpointVec(&centre, &node->extentMin, &node->extentMax);
    TransformPoint(&centre, &centre, view->modelViewMtx.m);

    node->extentMin.x = 3.4028235e+38f;
    node->extentMin.y = 3.4028235e+38f;
    node->extentMin.z = 3.4028235e+38f;
    node->extentMax.x = -3.4028235e+38f;
    node->extentMax.y = -3.4028235e+38f;
    node->extentMax.z = -3.4028235e+38f;

    switch (ClassifyAabbCorners(corners, 6, view->planes)) {
    case 1:
        SetViewNodeMtx(view, &world1, &modelView1);
        FlushRenderSlotItemsStatic(view, node, child1, from1, to1, child1->extraData, centre.z);
        SetViewNodeMtx(view, &world2, &modelView2);
        FlushRenderSlotItemsStatic(view, node, child2, from2, to2, child2->extraData, centre.z);
        SetViewNodeMtx(view, &world3, &modelView3);
        FlushRenderSlotItemsStatic(view, node, child3, from3, to3, child3->extraData, centre.z);
        SetViewNodeMtx(view, &world1, &modelView1);
        break;
    case 0:
        SetViewNodeMtx(view, &world1, &modelView1);
        FlushRenderSlotItems(view, node, child1, from1, to1, child1->extraData, corners, centre.z);
        SetViewNodeMtx(view, &world2, &modelView2);
        FlushRenderSlotItems(view, node, child2, from2, to2, child2->extraData, corners, centre.z);
        SetViewNodeMtx(view, &world3, &modelView3);
        FlushRenderSlotItems(view, node, child3, from3, to3, child3->extraData, corners, centre.z);
        SetViewNodeMtx(view, &world1, &modelView1);
        break;
    }
    return 0;
}
