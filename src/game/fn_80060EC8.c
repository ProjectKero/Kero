#include <dolphin/types.h>
#include "game/fn_80060EC8.h"
#include "game/fn_8006DE18.h"

extern u8 lbl_80263C38[0x3C]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 lbl_80263C38[0x3C]` - address-contiguous immediately before lbl_80263C74 (see game/AppendTimedEventCluster_80060DE8.c). Real structure unconfirmed. */

/**
 * @note Address: 0x80060EC8
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Thin forwarder: passes `b`/`c` plus the fixed `lbl_80263C38` base
 * pointer and `a` straight through to fn_8006DE18.
 */
void fn_80060EC8(f32 a, s32 b, s32 c) {
    fn_8006DE18(lbl_80263C38, b, c, a);
}
