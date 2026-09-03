#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern f32 kOneThirtieth;
extern void fn_8007764C(s32 a, s32 b, f32 c);

/**
 * @note Address: 0x8002D8DC
 * @note Size: 0x6C
 *
 * Looks up lbl_80262AD8[list[-3]-1] and lbl_80262AD8[list[-2]-1] and
 * forwards them plus kOneThirtieth * (f32) list[-1] (same frames-to-
 * seconds scale as game/ForwardTableLookupScaledFloat1.c - the int-to-
 * float bit-trick constants MWCC emits for a plain `(f32) list[-1]`
 * cast) to fn_8007764C. No result stored.
 *
 * NOT byte-matched (14 words, all instruction-scheduling): retail
 * loads the 2nd sdata2 constant (kOneThirtieth) right after the 1st,
 * before either table lookup; this compile's -O4 scheduler defers it
 * until just before its first use - same residual class as
 * game/fn_8002D880.c.
 */
void fn_8002D8DC(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_8007764C(lbl_80262AD8[args[-3] - 1], lbl_80262AD8[args[-2] - 1], kOneThirtieth * (f32) args[-1]);
}
