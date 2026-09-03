#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern f32 kOneThirtieth;
extern void fn_8007767C(s32 a, s32 b, f32 c);

/**
 * @note Address: 0x8002D948
 * @note Size: 0x6C
 *
 * Byte-for-byte identical shape to game/fn_8002D8DC.c, forwarding to
 * fn_8007767C instead. Same NOT-byte-matched scheduling residual as
 * that file.
 */
void fn_8002D948(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_8007767C(lbl_80262AD8[args[-3] - 1], lbl_80262AD8[args[-2] - 1], kOneThirtieth * (f32) args[-1]);
}
