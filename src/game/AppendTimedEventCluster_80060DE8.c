#include <dolphin/types.h>
#include "game/fn_80060DE8.h"
#include "game/fn_80060E20.h"
#include "game/fn_80060E58.h"
#include "game/fn_80060E90.h"

extern u8 lbl_80263C74[0xDC]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 lbl_80263C74[0xDC]` - also used by game/SetSubFieldsAndClampGap.c/MaybeSetVec3State0xCC as an opaque blob at other fixed offsets. This cluster treats it as 4 independent "append value, running sum" logs, one per slot (byte counter, s32 array, f32 array, f32 running-sum scalar, all at their own per-slot offsets - see each function's own top comment). */

/* Shared shape for all 4 sibling functions below - confirmed via disasm
 * to be genuine branch duplication (each is its own separate `bl` target,
 * no shared subroutine), not decompiled as one shared helper. Each slot
 * appends `(a, b)` into its own counter-indexed s32/f32 array pair,
 * accumulates `b` into its own running-sum float, then increments its
 * own counter - re-reading the counter from memory for the increment
 * (not reusing the earlier-loaded value) to match retail's own redundant
 * reload exactly.
 *
 * NonMatching, all 4: logic/offsets fully confirmed (raw_bytes_match
 * shows only register-number substitutions, no structural differences),
 * but retail materializes the `lbl_80263C74` base address into one
 * register and keeps the entry pointer in a DIFFERENT one (r5=base,
 * r4=entry) while this compiles the opposite assignment (r4=base,
 * r5=entry) - tried both inline and via an explicit intermediate `base`
 * local, byte-identical either way; a pure -O4 register-allocation tie,
 * same class as this session's other documented instances. Slot 0
 * (fn_80060E90) additionally differs by instruction selection, not just
 * register choice: this compiles the counter-offset-0 base+load as a
 * single `lbzu` (load-with-update), while retail keeps the base
 * materialization (`addi`) and load (`lbz`) as 2 separate instructions
 * even though the offset is 0 - not reproduced from any source variant
 * tried. */
#define APPEND_TIMED_EVENT(counterOff, s32ArrOff, f32ArrOff, sumOff, a, b)    \
    do {                                                                     \
        u8 *entry = lbl_80263C74 + lbl_80263C74[counterOff] * 4;             \
        *(s32 *) (entry + s32ArrOff) = (a);                                  \
        *(f32 *) (entry + f32ArrOff) = (b);                                  \
        *(f32 *) (lbl_80263C74 + sumOff) += (b);                            \
        lbl_80263C74[counterOff] = lbl_80263C74[counterOff] + 1;             \
    } while (0)

/**
 * @note Address: 0x80060DE8
 * @note Size: 0x38
 * @note Match: 96.43% (fuzzy)
 *
 * Confirmed via ground-truth disasm. Slot 3 of the shared 4-slot
 * timed-event log in lbl_80263C74 (counter at +3, s32 array at +0x8C,
 * f32 array at +0xA4, running sum at +0xC8) - see this file's own top
 * comment. Sole caller game/ActorEventHandlerCluster_8002DC24.c.
 */
void fn_80060DE8(s32 a, f32 b) {
    APPEND_TIMED_EVENT(3, 0x8C, 0xA4, 0xC8, a, b);
}

/**
 * @note Address: 0x80060E20
 * @note Size: 0x38
 * @note Match: 96.43% (fuzzy)
 *
 * Confirmed via ground-truth disasm. Slot 2 of the shared 4-slot
 * timed-event log in lbl_80263C74 (counter at +2, s32 array at +0x5C,
 * f32 array at +0x74, running sum at +0xC4) - see this file's own top
 * comment. Sole caller game/ActorEventHandlerCluster_8002DC24.c.
 */
void fn_80060E20(s32 a, f32 b) {
    APPEND_TIMED_EVENT(2, 0x5C, 0x74, 0xC4, a, b);
}

/**
 * @note Address: 0x80060E58
 * @note Size: 0x38
 * @note Match: 96.43% (fuzzy)
 *
 * Confirmed via ground-truth disasm. Slot 1 of the shared 4-slot
 * timed-event log in lbl_80263C74 (counter at +1, s32 array at +0x2C,
 * f32 array at +0x44, running sum at +0xC0) - see this file's own top
 * comment. Sole caller game/ActorEventHandlerCluster_8002DC24.c.
 */
void fn_80060E58(s32 a, f32 b) {
    APPEND_TIMED_EVENT(1, 0x2C, 0x44, 0xC0, a, b);
}

/**
 * @note Address: 0x80060E90
 * @note Size: 0x38
 * @note Match: 85.71% (fuzzy)
 *
 * Confirmed via ground-truth disasm. Slot 0 of the shared 4-slot
 * timed-event log in lbl_80263C74 (counter at +0, s32 array at +0x4,
 * f32 array at +0x18, running sum at +0xBC) - see this file's own top
 * comment. Sole caller game/ActorEventHandlerCluster_8002DC24.c.
 */
void fn_80060E90(s32 a, f32 b) {
    APPEND_TIMED_EVENT(0, 0x4, 0x18, 0xBC, a, b);
}
