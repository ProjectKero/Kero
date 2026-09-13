#include <dolphin/types.h>
#include <string.h>
#include "game/fn_80060EFC.h"

extern u8 lbl_80263C74[0xDC]; /* real backing storage - see game/AppendTimedEventCluster_80060DE8.c's own extern comment */
extern u8 lbl_80263C38[0x3C]; /* real backing storage - see game/fn_80060EC8.c's own extern comment */
extern void fn_8006DE64(void *ctx); /* still unclaimed - real 1-arg shape confirmed via this file's own disasm */

/**
 * @note Address: 0x80060EFC
 * @note Size: 0x3C
 *
 * Confirmed via ground-truth disasm. Resets the shared timed-event log
 * (zeroes all 0xD8 of lbl_80263C74's first 0xD8 real bytes, leaving its
 * last 4 bytes untouched - same "not the whole declared size" shape
 * already seen elsewhere in this project, e.g. game/fn_80066F10.c), then
 * calls the still-undecompiled fn_8006DE64(lbl_80263C38) - likely a
 * matching reset for that adjacent blob. Sole caller game/
 * ForwardVoidCallToFn80060EFC.c.
 */
void fn_80060EFC(void) {
    memset(lbl_80263C74, 0, 0xD8);
    fn_8006DE64(lbl_80263C38);
}
