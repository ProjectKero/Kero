#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern s32 fn_8006312C(s32 a, Vec *b, Vec *c, Vec *d);

/**
 * @note Address: 0x8002E304
 * @note Size: 0x9C
 *
 * Forwards lbl_80262AD8[ARG(s32,10)-1] plus 3 Vec3 groups built from
 * ARG(f32,9..7), ARG(f32,6..4), ARG(f32,3..1) to fn_8006312C, storing
 * its return into dest->result.
 *
 * TRUE 100% (raw_bytes_match 39/39). The 8-word residual this function
 * used to sit at was a Vec-local stack-slot mismatch, not a fill-order
 * one: v1's slot already matched retail, but v2 and v3 were swapped.
 * Fixed by declaring the locals in the order retail's frame layout
 * actually uses (v1, v3, v2) AND filling v3's fields before v2's -
 * matching both the declaration order AND the real fill order was
 * required; either alone left a residual.
 */
void OpForwardTableLookupThreeVectors(ActorEventRecord *dest, s32 *list) {
    Vec v1, v3, v2;
    s32 tableVal = lbl_80262AD8[ARG(s32, 10) - 1];

    v3.x = ARG(f32, 3);
    v3.y = ARG(f32, 2);
    v3.z = ARG(f32, 1);
    v2.x = ARG(f32, 6);
    v2.y = ARG(f32, 5);
    v2.z = ARG(f32, 4);
    v1.x = ARG(f32, 9);
    v1.y = ARG(f32, 8);
    v1.z = ARG(f32, 7);

    dest->result = fn_8006312C(tableVal, &v1, &v2, &v3);
}
