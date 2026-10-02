#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>
#include "game/Actor.h"
#include "game/AllocExtraBuffer.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/PathExtraData.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/BuildShapePathExtraData.h"

extern const f32 lbl_8029E5F4;

/**
 * @note Address: 0x800874A8
 * @note Size: 0x21C
 * @note Match: 100% (fuzzy)
 *
 * Builds the path extra data of `actor` from its shape (the shape table
 * entry its param2 picks): one stretch per point list of the shape, each
 * stretch's centre being the mean of the points its list indexes. Then, for
 * each stretch but the last, works out the distance to the next centre and
 * the point halfway between them. Real shape layout names are unconfirmed:
 * +0x20/+0x22 are the point counts of two groups (the lists follow the points
 * at +0x30), +0x24 the number of lists.
 *
 * NonMatching: byte-identical code; the only difference is the relocation of
 * the int-to-float bias constant (retail's shared lbl_8029E600 vs this
 * compile's own local copy).
 */
void BuildShapePathExtraData(Actor *actor) {
    s32 size;
    u8 *shape;
    PathExtraData *extra;
    Vec *points;
    u16 *list;
    PathStretch *stretch;
    Vec delta;
    s32 i;
    s32 j;

    shape = (u8 *) g_scene->shapeTable->entries[actor->param2].shape;
    size = *(u16 *) (shape + 0x24) * sizeof(PathStretch) + 0x5C;
    extra = (PathExtraData *) AllocExtraBuffer(actor, size, 0);
    if (extra == NULL) {
        return;
    }
    actor->extraData = extra;
    memset(extra, 0, size);
    points = (Vec *) (shape + 0x30);
    extra->count = *(u16 *) (shape + 0x24);
    stretch = extra->stretches;
    extra->index = -1;
    extra->radius = lbl_8029E5F4;
    list = (u16 *) ((u8 *) points + *(u16 *) (shape + 0x20) * 0xC + *(u16 *) (shape + 0x22) * 0xC);
    for (i = 0; i < extra->count; i++) {
        stretch->center = points[list[1]];
        for (j = 1; j < list[0]; j++) {
            AddVecInPlace(&stretch->center, &points[list[1 + j]]);
        }
        ScaleVec(&stretch->center, &stretch->center, lbl_8029E5F4 / (f32) list[0]);
        stretch++;
        list += list[0] + 1;
    }
    stretch = extra->stretches;
    for (i = 0; i < extra->count - 1; i++) {
        SubVec(&delta, &stretch[0].center, &stretch[1].center);
        stretch->length = ComputeDistance3D(&delta.x);
        MidpointVec(&stretch->midpoint, &stretch[0].center, &stretch[1].center);
        stretch++;
    }
}
