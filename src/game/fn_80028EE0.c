#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/ActorEventRecord.h>

extern void AxisAngleToMtx44(Mtx44 dst, f32 *src, f32 angle);
extern f32 lbl_8029CFAC; /* angle/scale ratio constant, see ForwardLevelDataParams.c */
extern f32 lbl_8029CFB0;

typedef struct {
    f32 x, y, z;
} Vec3Table;
extern Vec3Table lbl_80166450[];

/**
 * @note Address: 0x80028EE0
 * @note Size: 0xB4
 *
 * Entry 49 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `inner = ((void*)list[-3])->
 * unk74`. Builds a rotation matrix via AxisAngleToMtx44 from a fixed
 * axis table (`lbl_80166450`, indexed by `list[-2]`) and an angle
 * `(lbl_8029CFAC * list[-1]) / lbl_8029CFB0` (the same ratio formula
 * used by ForwardLevelDataParams.c/fn_80028DB0.c), then scatters the
 * 3x3 rotation submatrix into `inner`'s own +0x24 nested struct -
 * identical flattening to ForwardAxisAngleToActorManagerRotation.c.
 *
 * NonMatching, extremely close (only 2 instructions swapped/6 bytes
 * differ out of 0xB4): retail schedules the `lbl_8029CFAC` sda21 load
 * before the `lbl_80166450` far-address materialization; MWCC schedules
 * ours the other way regardless of source statement order tried (both
 * orderings of the local decls produced the identical output) - a
 * scheduler tie-break, not chased further.
 */
void fn_80028EE0(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    f32 *axis = (f32 *) &lbl_80166450[args[-2]];
    f32 angle = (lbl_8029CFAC * *(f32 *) &args[-1]) / lbl_8029CFB0;
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) args[-3] + 0x74);
    Mtx44 mtx __attribute__((aligned(16)));

    AxisAngleToMtx44(mtx, axis, angle);

    *(f32 *) (inner + 0x24) = mtx[0][0];
    *(f32 *) (inner + 0x28) = mtx[1][0];
    *(f32 *) (inner + 0x2c) = mtx[2][0];
    *(f32 *) (inner + 0x30) = mtx[0][1];
    *(f32 *) (inner + 0x34) = mtx[1][1];
    *(f32 *) (inner + 0x38) = mtx[2][1];
    *(f32 *) (inner + 0x3c) = mtx[0][2];
    *(f32 *) (inner + 0x40) = mtx[1][2];
    *(f32 *) (inner + 0x44) = mtx[2][2];
}
