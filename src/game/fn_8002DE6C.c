#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern f32 lbl_8029CFE8;
extern f32 lbl_8029CFEC;
extern void fn_80068DA4(f32 a, f32 b, f32 c, f32 d, f32 e);

/**
 * @note Address: 0x8002DE6C
 * @note Size: 0x4C
 *
 * `record` is unused (dead K&R first param, never referenced). Forwards
 * (lbl_8029CFE8*list[-5])/lbl_8029CFEC, list[-4] raw, (lbl_8029CFE8*
 * list[-3])/lbl_8029CFEC, list[-2] raw, list[-1] raw - all 5 argSlots
 * reinterpreted directly as floats - to fn_80068DA4.
 *
 * NOT byte-matched (11 words): retail loads both sdata2 constants
 * up-front before either list value; this compile's -O4 scheduler
 * loads the 2nd constant only right before its first use regardless of
 * source statement order (tried hoisting both into named locals first,
 * no change) - same scheduling-residual class as game/fn_8002D880.c.
 */
void fn_8002DE6C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_80068DA4(lbl_8029CFE8 * *(f32 *) &args[-5] / lbl_8029CFEC, *(f32 *) &args[-4],
                lbl_8029CFE8 * *(f32 *) &args[-3] / lbl_8029CFEC, *(f32 *) &args[-2], *(f32 *) &args[-1]);
}
