#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern f32 lbl_8029CFE0;
extern s32 fn_8004CF58(s32 a, s32 b);
extern void MaybeSetActorExtraDataVec3Field0x54(s32 a, Vec *b);

/**
 * @note Address: 0x8002F0A4
 * @note Size: 0x70
 *
 * `record` is unused. Looks up lbl_80262AD8[list[-4]-1] and
 * lbl_80262AD8[list[-3]-1], forwards them to fn_8004CF58, then forwards
 * that return plus a Vec3 (list[-2], the constant lbl_8029CFE0,
 * list[-1]) to the already-named MaybeSetActorExtraDataVec3Field0x54
 * (game/SetActorExtraDataVec3Field0x54.c). True 100%.
 */
void fn_8002F0A4(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    s32 obj = fn_8004CF58(lbl_80262AD8[args[-4] - 1], lbl_80262AD8[args[-3] - 1]);
    Vec v;

    v.x = *(f32 *) &args[-2];
    v.y = lbl_8029CFE0;
    v.z = *(f32 *) &args[-1];

    MaybeSetActorExtraDataVec3Field0x54(obj, &v);
}
