#include <dolphin/types.h>
#include "game/fn_80060EC8.h"

extern u8 lbl_80263C38[0x3C]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 lbl_80263C38[0x3C]` - address-contiguous immediately before lbl_80263C74 (see game/AppendTimedEventCluster_80060DE8.c). Real structure unconfirmed. */
extern void fn_8006DE18(void *ctx, s32 b, s32 c, f32 a); /* still unclaimed - real 4-arg shape confirmed via this file's own disasm (a real register shuffle: this wrapper's own args are reordered ctx,b,c while `a` stays in f1 untouched). */

/**
 * @note Address: 0x80060EC8
 * @note Size: 0x34
 *
 * Confirmed via ground-truth disasm. Thin forwarder: passes `b`/`c`
 * plus the fixed `lbl_80263C38` base pointer and `a` straight through
 * to the still-undecompiled fn_8006DE18. Sole caller game/
 * ActorEventHandlerCluster_8002DC24.c.
 */
void fn_80060EC8(f32 a, s32 b, s32 c) {
    fn_8006DE18(lbl_80263C38, b, c, a);
}
