#include <dolphin/types.h>
#include <string.h>
#include "game/fn_8005ADB8.h"

extern u8 lbl_80263B64[0xD4]; /* real backing storage - see game/AppendTimedEventCluster_8005ACE4.c's own extern comment */
extern u8 lbl_80263B28[0x3C]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 lbl_80263B28[0x3C]` - address-contiguous immediately before lbl_80263B64, same shape as game/fn_80060EC8.c's own lbl_80263C38. */
extern void fn_8006DE64(void *ctx); /* still unclaimed - same function game/fn_80060EFC.c's own sibling reset calls */

/**
 * @note Address: 0x8005ADB8
 * @note Size: 0x3C
 *
 * Confirmed via ground-truth disasm. Sibling of game/fn_80060EFC.c:
 * resets this cluster's own timed-event log (zeroes all 0xD4 real bytes
 * of lbl_80263B64), then calls the same still-undecompiled
 * fn_8006DE64(lbl_80263B28) - the parallel "channel" context blob for
 * this cluster. Sole caller game/ForwardVoidCallToFn8005ADB8.c.
 */
void fn_8005ADB8(void) {
    memset(lbl_80263B64, 0, 0xD4);
    fn_8006DE64(lbl_80263B28);
}
