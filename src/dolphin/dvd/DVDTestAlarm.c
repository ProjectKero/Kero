#include <dolphin/types.h>
#include <dolphin/os/OSAlarm.h>
#include <dolphin/dvd.h>
#include <dolphin/dvd/dvdlow.h>

extern OSAlarm ResetAlarm; /* see dolphin/dvd/DvdRuntimeState.c's own real storage definition */
extern BOOL __DVDLowTestAlarm(OSAlarm *alarm); /* see dolphin/dvd/dvdlow_2.c */

/**
 * @note Address: 0x800DB0A4
 * @note Size: 0x38
 *
 * Real verbatim port of pikmin2's own dvd.c __DVDTestAlarm (same exact
 * 0x38 size). Own file, not merged into a neighboring dvd_N.c - its
 * address range (0x800DB0A4-0x800DB0DC) isn't contiguous with any
 * already-claimed sibling, same non-contiguous-range constraint as
 * dolphin/dvd/dvd_9.c's own comment documents (see
 * kero_cyclic_link_order_gap_merge memory).
 *
 * NonMatching, 6/16 real instruction diffs, same compiled size (0x38).
 * Real logic 100% confirmed correct. Retail's own prologue DEFERS its
 * stack-frame allocation: `mflr r0` comes first with no frame at all,
 * the ResetAlarm comparison runs frame-less, and `stwu r1,-8(r1)` only
 * appears right before the `bl __DVDLowTestAlarm` branch (i.e. only
 * the path that actually needs a saved LR pays for a frame) - this
 * compile always allocates the full frame up front. Tried both a
 * ternary and an explicit if/return shape, zero difference either way
 * - a genuine -O4 conditional-frame-allocation tie-break, not chased
 * further by hand.
 */
BOOL __DVDTestAlarm(OSAlarm *alarm) {
    if (alarm == &ResetAlarm) {
        return TRUE;
    }
    return __DVDLowTestAlarm(alarm);
}
