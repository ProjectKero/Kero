#include <dolphin/types.h>

extern void fn_800CD3C8(s32 a, void *pos, s32 flags);

/**
 * @note Address: 0x800CC5BC
 * @note Size: 0x24
 *
 * Confirmed via ground-truth disasm. Same transparent-forwarding shape
 * as MaybeInvokeMarkerCallbackA/B (game/InvokeMarkerCallbackA.c), but
 * targeting a different callee (fn_800CD3C8, still auto-blob
 * passthrough) with flags 0x40 instead of 0x7F. 2 direct `bl` callers
 * found (0x8002B58C, 0x80045B48).
 */
void MaybeInvokeMarkerCallbackC(s32 a, void *pos) {
    fn_800CD3C8(a, pos, 0x40);
}
