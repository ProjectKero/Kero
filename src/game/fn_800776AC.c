#include <dolphin/types.h>
#include <string.h>
#include "game/fn_800776AC.h"

extern u8 lbl_80263E18[0x88]; /* real backing storage - see game/AppendPairedTimedEventCluster_8007764C.c's own extern comment */

/**
 * @note Address: 0x800776AC
 * @note Size: 0x30
 *
 * Confirmed via ground-truth disasm. Resets this cluster's own
 * paired-value timed-event log (zeroes the first 0x84 of lbl_80263E18's
 * 0x88 real bytes, leaving its last 4 bytes untouched - same "not the
 * whole declared size" shape as game/fn_80066F10.c/game/fn_80060EFC.c).
 * Sole caller game/ForwardVoidCallToFn800776AC.c.
 */
void fn_800776AC(void) {
    memset(lbl_80263E18, 0, 0x84);
}
