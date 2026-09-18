#include <dolphin/types.h>
#include <string.h>
#include "game/ResetTimedEventLog.h"

extern u8 lbl_80263E18[0x88]; /* real backing storage - see game/AppendPairedTimedEventCluster_8007764C.c's own extern comment */

/**
 * @note Address: 0x800776AC
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Resets this cluster's own paired-value timed-event log (zeroes the
 * first 0x84 of lbl_80263E18's 0x88 real bytes, leaving the last 4
 * untouched).
 */
void ResetTimedEventLog(void) {
    memset(lbl_80263E18, 0, 0x84);
}
