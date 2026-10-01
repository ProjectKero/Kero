#include <dolphin/types.h>
#include "game/AlignedMtx44.h"
#include "game/AnimSkeleton.h"
#include "game/AttachPoint.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/Actor.h"
#include "game/GetAttachPointPositions.h"
#include "game/Mtx44Identity.h"
#include "game/MtxRowConcat.h"
#include "game/RenderSlotExtraData.h"
#include "game/SharedConstants.h"
#include "game/ShapeRecord.h"

/**
 * @note Address: 0x8012B7E4
 * @note Size: 0x2F0
 * @note Match: 93.83% (fuzzy)
 *
 * Poses the render slot's skeleton at its current animation time and builds
 * the matrix that takes it from model space to the world: a correction that
 * swaps the model's Y and Z axes and, unless `skipRootAdjust`, keeps the
 * root in place per the slot's RENDER_SLOT_PIN_ROOT / PIN_ROOT_HEIGHT flags
 * (as PoseRenderSlotSkeleton does), then the node's own local-to-world
 * matrix. Each of the `count` indices then picks an attach point; its
 * position is the sum, over the bones that carry it, of the point run
 * through that bone's posed matrix and the world matrix, times the bone's
 * weight. An index past the model's last point writes (0, 0, 0). Returns 0
 * when the model has no attach points.
 *
 * The weighted paired-single sum has no C spelling; it is one asm block on
 * the loop's register variables.
 */
s32 GetAttachPointPositions(Actor *actor, s32 count, u16 *indices, Vec *out, BOOL skipRootAdjust) {
    RenderSlotExtraData *slot = actor->extraData;
    ParsedBlobHeader *model = slot->link;
    AnimSkeleton *skeleton = slot->skeleton;
    s32 anim;
    AlignedMtx44 bone;
    AlignedMtx44 world;
    AlignedMtx44 local;
    f32 zero;
    s32 i;

    if (model->attachPoints == NULL) {
        return 0;
    }
    anim = slot->animIndex & 0x7FFF;
    PoseAnimSkeleton(skeleton, anim, slot->animTime);
    Mtx44Identity(world.m);
    world.m[1][1] = world.m[2][2] = lbl_8029FD68;
    world.m[1][2] = world.m[2][1] = lbl_8029FD6C;
    if (!skipRootAdjust) {
        if (slot->flags & RENDER_SLOT_PIN_ROOT) {
            world.m[3][0] = -slot->rootPos.x;
            world.m[3][1] = -slot->rootPos.z;
            world.m[3][2] = -slot->rootPos.y;
        } else {
            world.m[3][2] = -slot->rootPos.y;
            if (slot->flags & RENDER_SLOT_PIN_ROOT_HEIGHT) {
                world.m[3][1] = -(slot->rootPos.z - slot->rootZOffset);
            }
        }
    }
    SetShapeNormalGQR();
    BuildNodeLocalToWorldMtx(local.m, actor);
    ConcatMtx44(world.m, world.m, local.m);

    zero = lbl_8029FD68;
    for (i = 0; i < count; i++, out++) {
        s32 index = *indices++;

        out->x = zero;
        out->y = zero;
        out->z = zero;
        if (index < model->attachPointCount) {
            AttachPoint *point = model->attachPoints;
            AttachInfluence *influence;
            s32 j;
            s32 n;

            j = index;
            while (j-- != 0) {
                point = (AttachPoint *) ((u8 *) point + point->influenceCount * 4);
                point++;
            }
            n = point->influenceCount;
            influence = point->influences;
            for (j = 0; j < n; j++, influence++) {
                AnimBone *b = &skeleton->bones[influence->bone];
                register Vec *dst = out;
                register f32 *src = &point->pos.x;
                register AttachInfluence *w = influence;
                register f32 *m = &bone.m[0][0];
                register f32 v;
                register f32 pXY;
                register f32 pZ;
                register f32 rowA;
                register f32 rowB;
                register f32 oXY;
                register f32 oZ;

                ConcatMtx44(bone.m, b->tracks[anim].mtx, b->mtx);
                ConcatMtx44(bone.m, bone.m, world.m);
                asm {
                    psq_l     v, 0(src), 0, 0
                    psq_l     rowA, 0(m), 0, 0
                    psq_l     pXY, 0x30(m), 0, 0
                    psq_l     rowB, 8(m), 0, 0
                    psq_l     pZ, 0x38(m), 0, 0
                    ps_madds0 pXY, rowA, v, pXY
                    psq_l     rowA, 0x10(m), 0, 0
                    ps_madds0 pZ, rowB, v, pZ
                    psq_l     rowB, 0x18(m), 0, 0
                    ps_madds1 pXY, rowA, v, pXY
                    psq_l     rowA, 0x20(m), 0, 0
                    ps_madds1 pZ, rowB, v, pZ
                    psq_l     v, 8(src), 1, 0
                    psq_l     rowB, 0x28(m), 0, 0
                    ps_madds0 pXY, rowA, v, pXY
                    ps_madds0 pZ, rowB, v, pZ
                    psq_l     v, 2(w), 1, 6
                    psq_l     oXY, 0(dst), 0, 0
                    psq_l     oZ, 8(dst), 1, 0
                    ps_madds0 oXY, pXY, v, oXY
                    ps_madds0 oZ, pZ, v, oZ
                    psq_st    oXY, 0(dst), 0, 0
                    psq_st    oZ, 8(dst), 1, 0
                }
            }
        }
    }
    return 1;
}
