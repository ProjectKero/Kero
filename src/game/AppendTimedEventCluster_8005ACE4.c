#include <dolphin/types.h>
#include "game/fn_8005ACE4.h"
#include "game/fn_8005AD1C.h"
#include "game/fn_8005AD54.h"
#include "game/fn_8005AD8C.h"

extern u8 lbl_80263B64[0xD4]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 lbl_80263B64[0xD4]` - same shape as game/AppendTimedEventCluster_80060DE8.c's own lbl_80263C74 (a parallel, independent "channel"), address-contiguous right after lbl_80263B28 (see game/fn_8005ADB8.c). */

/* Shared shape for the 3 sibling functions below - same class as
 * game/AppendTimedEventCluster_80060DE8.c's own APPEND_TIMED_EVENT.
 * NonMatching (all 3, same documented register-allocation tie as that
 * file's own macro) - see that file's own top comment for the full
 * writeup; not repeated here. fn_8005AD54's own `s32ArrOff=0` case adds
 * a 2nd, related tie: retail stores the s32 field via a raw indexed
 * `stwx` (using the base+index registers directly, no separately
 * materialized pointer) then materializes the `entry` pointer only
 * afterward for the f32 field's own offset store - the mirror image of
 * fn_80060E90's own `lbzu`-vs-`addi+lbz` tie in the sibling cluster
 * (there a LOAD at offset 0 got the special single-instruction form,
 * here a STORE does) - not reproduced from any source variant tried. */
#define APPEND_TIMED_EVENT(counterOff, s32ArrOff, f32ArrOff, sumOff, a, b)    \
    do {                                                                     \
        u8 *entry = lbl_80263B64 + lbl_80263B64[counterOff] * 4;             \
        *(s32 *) (entry + s32ArrOff) = (a);                                  \
        *(f32 *) (entry + f32ArrOff) = (b);                                  \
        *(f32 *) (lbl_80263B64 + sumOff) += (b);                            \
        lbl_80263B64[counterOff] = lbl_80263B64[counterOff] + 1;             \
    } while (0)

/**
 * @note Address: 0x8005ACE4
 * @note Size: 0x38
 * @note Match: 96.43% (fuzzy)
 *
 * Confirmed via ground-truth disasm. Slot 2 of this cluster's own 4-slot
 * timed-event log in lbl_80263B64 (counter at +0xAF, s32 array at +0x48,
 * f32 array at +0x74, running sum at +0xA8). Sole caller game/
 * ActorEventHandlerCluster_8002E2AC.c.
 */
void fn_8005ACE4(s32 a, f32 b) {
    APPEND_TIMED_EVENT(0xAF, 0x48, 0x74, 0xA8, a, b);
}

/**
 * @note Address: 0x8005AD1C
 * @note Size: 0x38
 * @note Match: 96.43% (fuzzy)
 *
 * Confirmed via ground-truth disasm. Slot 1 of this cluster's own 4-slot
 * timed-event log in lbl_80263B64 (counter at +0xAE, s32 array at +0x28,
 * f32 array at +0x38, running sum at +0xA4). Sole caller game/
 * ActorEventHandlerCluster_8002E2AC.c.
 */
void fn_8005AD1C(s32 a, f32 b) {
    APPEND_TIMED_EVENT(0xAE, 0x28, 0x38, 0xA4, a, b);
}

/**
 * @note Address: 0x8005AD54
 * @note Size: 0x38
 * @note Match: 85% (fuzzy)
 *
 * Confirmed via ground-truth disasm. Slot 0 of this cluster's own 4-slot
 * timed-event log in lbl_80263B64 (counter at +0xAD, s32 array at +0x0,
 * f32 array at +0x14, running sum at +0xA0). Sole caller game/
 * ActorEventHandlerCluster_8002E2AC.c.
 */
void fn_8005AD54(s32 a, f32 b) {
    APPEND_TIMED_EVENT(0xAD, 0x0, 0x14, 0xA0, a, b);
}

/**
 * @note Address: 0x8005AD8C
 * @note Size: 0x2C
 * @note Match: 96.36% (fuzzy)
 *
 * Confirmed via ground-truth disasm. A 4th, differently-shaped slot in
 * the SAME lbl_80263B64 blob: its own counter is a u16 (not u8, at
 * +0xB0-0xB1 - packed right after the other 3 slots' own u8 counters at
 * +0xAD/+0xAE/+0xAF) and it has NO running-sum accumulator (just appends
 * `(a, b)` into its own s32/f32 array pair at +0xB4/+0xC4). Sole caller
 * game/ActorEventHandlerCluster_8002E2AC.c. NonMatching: same
 * base-vs-entry register-allocation tie as this file's own
 * APPEND_TIMED_EVENT macro (see its own comment above).
 */
void fn_8005AD8C(s32 a, f32 b) {
    u16 index = *(u16 *) (lbl_80263B64 + 0xB0);
    u8 *entry = lbl_80263B64 + index * 4;

    *(s32 *) (entry + 0xB4) = a;
    *(f32 *) (entry + 0xC4) = b;
    *(u16 *) (lbl_80263B64 + 0xB0) = *(u16 *) (lbl_80263B64 + 0xB0) + 1;
}
