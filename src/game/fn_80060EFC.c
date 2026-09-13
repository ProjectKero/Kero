#include <dolphin/types.h>
#include <string.h>
#include "game/fn_80060EFC.h"
#include "game/TimedEventLog3C.h"

extern u8 lbl_80263C74[0xDC]; /* real backing storage - see game/AppendTimedEventCluster_80060DE8.c's own extern comment */
extern TimedEventLog3C g_timedEventLog; /* real backing storage - see game/fn_80060EC8.c's own extern comment */
extern void fn_8006DE64(void *ctx); /* still unclaimed - real 1-arg shape confirmed via this file's own disasm */

/**
 * @note Address: 0x80060EFC
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Resets the shared timed-event log (zeroes the first 0xD8 of
 * lbl_80263C74's 0xDC real bytes, leaving the last 4 untouched), then
 * calls fn_8006DE64(&g_timedEventLog).
 */
void fn_80060EFC(void) {
    memset(lbl_80263C74, 0, 0xD8);
    fn_8006DE64(&g_timedEventLog);
}
