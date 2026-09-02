#include <dolphin/types.h>

extern void fn_80055B60(s32 a, s32 b, s32 c);

/**
 * @note Address: 0x800277F8
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. Event-forwarder shape (owner, list)
 * forwarding 3 values (list-0xC, list-8, list-4) to a 3-arg target.
 */
void MaybeForwardThreeValues1(void *owner, void *list) {
    fn_80055B60(*(s32 *) ((u8 *) list - 0xC), *(s32 *) ((u8 *) list - 8), *(s32 *) ((u8 *) list - 4));
}
