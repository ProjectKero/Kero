#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern void fn_8004EA90(s32 a, s32 b, s32 c, s32 d, s32 e, f32 f, f32 g);

/**
 * @note Address: 0x8002E974
 * @note Size: 0x74
 *
 * Forwards lbl_80262AD8[list[-N]-1] for N=7,6,4,3,2 plus list[-5] and
 * list[-1] (both reinterpreted as floats) to fn_8004EA90. No result
 * stored.
 *
 * NOT byte-matched (4 words): retail interleaves the list[-5] float
 * load between the list[-6] and list[-4] table lookups; this compile's
 * -O4 scheduler groups all 5 table lookups before either float load
 * regardless of source statement order (tried explicit temps in
 * retail's own order, no change) - same register/instruction-
 * scheduling residual class as game/fn_8002D880.c.
 */
void fn_8002E974(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_8004EA90(lbl_80262AD8[args[-7] - 1], lbl_80262AD8[args[-6] - 1], lbl_80262AD8[args[-4] - 1],
                lbl_80262AD8[args[-3] - 1], lbl_80262AD8[args[-2] - 1], *(f32 *) &args[-5], *(f32 *) &args[-1]);
}
