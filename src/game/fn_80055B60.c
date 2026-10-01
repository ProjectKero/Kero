#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/BurstPool.h"
#include "game/IntegrateClampedValue.h"
#include "game/MTRandomFloat.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/fn_80055B60.h"
#include "game/fn_80055CF8.h"

extern const f32 lbl_8029DA20;
extern const f32 lbl_8029DA24;

/**
 * @note Address: 0x80055B60
 * @note Size: 0x198
 * @note Match: 96.08% (fuzzy)
 *
 * Fills the pool `table[index]` (a BurstPool) from the shape of `actor` (its
 * shape table entry), when that shape has bit 0 of its flags set: one
 * particle per point of the shape's point list (at most the pool's slots),
 * each at its point, with a random value and four values integrated from
 * the pool's ranges. Then points the pool's callback at fn_80055CF8, gives it
 * the shape's bounding box, and marks it filled (state 9, flag 0x20). The
 * shape's point count (+0x20) and list (+0x30) are read as raw offsets: a
 * ShapeRecord's union has no such view.
 *
 * NonMatching: scheduling only - retail interleaves the setup of the point
 * and particle cursors with the count load.
 */
void fn_80055B60(void *table, s32 index, Actor *actor) {
    BurstPool *pool = ((BurstPool **) ((u8 *) table + 0x68))[index];
    ShapeRecord *shape = g_scene->shapeTable->entries[actor->param2].shape;
    Vec *point;
    BurstParticle *p;
    s32 i;
    s32 count;
    f32 zero;

    if (pool != NULL && (shape->flags & 1)) {
        count = *(u16 *) ((u8 *) shape + 0x20);
        p = pool->particles;
        point = (Vec *) ((u8 *) shape + 0x30);
        if (count > pool->count) {
            count = pool->count;
        }
        zero = lbl_8029DA20;
        for (i = 0; i < count; i++) {
            p->age = zero;
            p->pos = *point++;
            p->random = MTRandomFloat();
            p->unk8 = pool->unk68;
            p->values[0] = IntegrateClampedValue(pool->rangeStart[0], pool->rangeEnd[0], lbl_8029DA20, lbl_8029DA24);
            p->values[1] = IntegrateClampedValue(pool->rangeStart[1], pool->rangeEnd[1], lbl_8029DA20, lbl_8029DA24);
            p->values[2] = IntegrateClampedValue(pool->rangeStart[2], pool->rangeEnd[2], lbl_8029DA20, lbl_8029DA24);
            p->values[3] = IntegrateClampedValue(pool->rangeStart[3], pool->rangeEnd[3], lbl_8029DA20, lbl_8029DA24);
            p->unk6C = 0;
            p++;
        }
        pool->unk34 = 0;
        pool->filled = count;
        pool->callback = (void (*)(void)) fn_80055CF8;
        pool->boundsMin.x = shape->min.x;
        pool->boundsMin.y = shape->min.y;
        pool->boundsMin.z = shape->min.z;
        pool->boundsMax.x = shape->max.x;
        pool->boundsMax.y = shape->max.y;
        pool->boundsMax.z = shape->max.z;
        pool->flags |= 0x20;
        pool->state = 9;
    }
}
