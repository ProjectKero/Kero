#include <dolphin/types.h>
#include "game/fn_8007764C.h"
#include "game/fn_8007767C.h"

extern u8 lbl_80263E18[0x88]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 lbl_80263E18[0x88]` - same class as game/AppendTimedEventCluster_80060DE8.c's own lbl_80263C74/lbl_80263B64, but appending a PAIR of s32 values (2 render-slot pointers) plus a scaled float each call, tracked by its own s16 counter (confirmed SIGNED via retail's own `lha`, not `lhz` - `s16` needed here, not `u16`). */

/**
 * @note Address: 0x8007764C
 * @note Size: 0x30
 * @note Match: 96.25% (fuzzy)
 *
 * Confirmed via ground-truth disasm. Slot 1 of this cluster's own
 * paired-value timed-event log in lbl_80263E18 (s16 counter at +0x3E,
 * s32 arrays at +0x40/+0x54, f32 array at +0x68, each stride 4). Sole
 * caller game/ActorEventHandlerCluster_8002D488.c.
 *
 * NonMatching: logic/offsets fully confirmed, byte-length identical -
 * retail keeps the table base and the index-offset entry pointer in
 * different registers than this compiles them into (a base-vs-entry
 * swap); same -O4 register-allocation tie class already documented in
 * game/AppendTimedEventCluster_80060DE8.c.
 */
void fn_8007764C(s32 a, s32 b, f32 c) {
    s16 index = *(s16 *) (lbl_80263E18 + 0x3E);
    u8 *entry = lbl_80263E18 + index * 4;

    *(s32 *) (entry + 0x40) = a;
    *(s32 *) (entry + 0x54) = b;
    *(f32 *) (entry + 0x68) = c;
    *(s16 *) (lbl_80263E18 + 0x3E) = *(s16 *) (lbl_80263E18 + 0x3E) + 1;
}

/**
 * @note Address: 0x8007767C
 * @note Size: 0x30
 * @note Match: 81.58% (fuzzy)
 *
 * Confirmed via ground-truth disasm. Slot 0 of this cluster's own
 * paired-value timed-event log in lbl_80263E18 (s16 counter at +0x3C,
 * s32 arrays at +0x0/+0x14, f32 array at +0x28, each stride 4). Sole
 * caller game/ActorEventHandlerCluster_8002D488.c.
 *
 * NonMatching: logic/offsets fully confirmed - retail stores the first
 * (offset-0) s32 field via a raw indexed `stwx` instead of materializing
 * `entry` first, the same addressing-mode tie already documented in
 * game/AppendTimedEventCluster_8005ACE4.c's own fn_8005AD54.
 */
void fn_8007767C(s32 a, s32 b, f32 c) {
    s16 index = *(s16 *) (lbl_80263E18 + 0x3C);
    u8 *entry = lbl_80263E18 + index * 4;

    *(s32 *) (entry + 0x0) = a;
    *(s32 *) (entry + 0x14) = b;
    *(f32 *) (entry + 0x28) = c;
    *(s16 *) (lbl_80263E18 + 0x3C) = *(s16 *) (lbl_80263E18 + 0x3C) + 1;
}
