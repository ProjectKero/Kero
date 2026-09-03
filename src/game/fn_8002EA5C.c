#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern void fn_8004F478(s32 a, s32 b, s32 c, f32 d);

/**
 * @note Address: 0x8002EA5C
 * @note Size: 0x74
 *
 * Byte-for-byte identical shape to game/fn_8002E9E8.c, same target
 * fn_8004F478 - a different g_actorInitValueHandlers slot with the
 * exact same handler logic. Same NOT-byte-matched register/branch-
 * scheduling residual as that file.
 */
void fn_8002EA5C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    s32 a = (args[-4] < 0) ? 0 : lbl_80262AD8[args[-4] - 1];

    fn_8004F478(a, lbl_80262AD8[args[-3] - 1], lbl_80262AD8[args[-2] - 1], *(f32 *) &args[-1]);
}
