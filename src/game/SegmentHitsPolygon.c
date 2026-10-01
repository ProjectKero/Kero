#include <dolphin/types.h>
#include "game/PsVec.h"
#include "game/SegmentHitsPolygon.h"
#include "game/SharedConstants.h"
#include "game/fabsf.h"

/**
 * @note Address: 0x800403BC
 * @note Size: 0x288
 * @note Match: 90.83% (fuzzy)
 *
 * Intersects the segment with the polygon's plane: it must head into the
 * front (a segment that is parallel, or leaves the front, misses) and reach
 * the plane before its end. The point it reaches is stored in `segment->hit`.
 * That point is then rejected if all the vertices lie on one side of it along
 * some axis, and otherwise checked against every edge: it must not be on the
 * outer side of any edge that is long enough to have one.
 *
 * NonMatching: float register numbering (retail keeps the zero constant out of
 * the register that survives the vertex loop, and reloads it inside).
 */
s32 SegmentHitsPolygon(Segment *segment, s32 count, Vec *vertices, Vec *normal) {
    f32 facing;
    f32 t;
    s32 sides;
    s32 i;
    Vec *v;
    Vec *prev;

    facing = DotVec(&segment->delta, normal);
    if (fabsf(facing) < lbl_8029D2A8) {
        return 0;
    }
    if (facing > lbl_8029D27C) {
        return 0;
    }
    t = -(-DotVec(normal, vertices) + DotVec(&segment->origin, normal)) / facing;
    if (t <= lbl_8029D27C || t >= lbl_8029D278) {
        return 0;
    }
    ScaleAddVec(&segment->hit, &segment->delta, t, &segment->origin);

    sides = 0x3F;
    v = vertices;
    for (i = 0; i < count; i++, v++) {
        f32 d;

        d = v->x - segment->hit.x;
        if (fabsf(d) < lbl_8029D2A8) {
            sides &= ~3;
        } else if (d < lbl_8029D27C) {
            sides &= ~1;
        } else {
            sides &= ~2;
        }
        d = v->y - segment->hit.y;
        if (fabsf(d) < lbl_8029D2A8) {
            sides &= ~0xC;
        } else if (d < lbl_8029D27C) {
            sides &= ~4;
        } else {
            sides &= ~8;
        }
        d = v->z - segment->hit.z;
        if (fabsf(d) < lbl_8029D2A8) {
            sides &= ~0x30;
        } else if (d < lbl_8029D27C) {
            sides &= ~0x10;
        } else {
            sides &= ~0x20;
        }
    }
    if (sides != 0) {
        return 0;
    }

    v = vertices;
    prev = vertices + (count - 1);
    for (i = 0; i < count; i++, prev = v, v++) {
        Vec toHit;
        Vec edge;
        Vec cross;

        SubVec(&toHit, &segment->hit, prev);
        SubVec(&edge, v, prev);
        CrossVec(&toHit, &edge, &cross);
        if (!(DotVec(&cross, &cross) < lbl_8029D2A8)) {
            if (DotVec(&cross, normal) < lbl_8029D2AC) {
                return 0;
            }
        }
    }
    return 1;
}
