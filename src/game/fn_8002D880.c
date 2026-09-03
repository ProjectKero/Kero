#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern s32 fn_80078628(s32 a, s32 b, f32 c);

/**
 * @note Address: 0x8002D880
 * @note Size: 0x5C
 *
 * Entry 340 of the 508-entry g_actorInitValueHandlers dispatch table.
 * Looks up lbl_80262AD8[list[-2]-1] and lbl_80262AD8[list[-3]-1] (same
 * "-1"-adjusted table indexing as game/ForwardTableLookupScaledFloat1.c)
 * and forwards them plus list[-1] reinterpreted directly as a float
 * (no int->float conversion - a raw bit reinterpret, same idiom as
 * game/ForwardFloatTwoValues1.c) to fn_80078628, storing its return
 * into record->result.
 *
 * NOT byte-matched (14 words differ, all register-allocation/scheduling:
 * retail evaluates the list[-3] table lookup into a scratch register
 * before the list[-2] one, feeding table's own base register (r6) from
 * a single `lis`; this compile's -O4 register allocator makes the
 * opposite choice regardless of source statement order - tried explicit
 * temp variables in retail's own evaluation order, no change). Real
 * logic/values are correct; not chased further, same class as other
 * -O4 register-scheduling residuals in this project.
 */
void fn_8002D880(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    record->result = fn_80078628(lbl_80262AD8[args[-2] - 1], lbl_80262AD8[args[-3] - 1], *(f32 *) &args[-1]);
}
