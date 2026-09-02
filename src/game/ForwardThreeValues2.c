#include <dolphin/types.h>

extern void fn_8007D644(s32 a, s32 b, s32 c);

/**
 * @note Address: 0x8002D700
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. Event-forwarder shape (owner, list)
 * forwarding 3 values (list-0xC, list-8, list-4) to a 3-arg target.
 */
void MaybeForwardThreeValues2(void *owner, void *list) {
    fn_8007D644(*(s32 *) ((u8 *) list - 0xC), *(s32 *) ((u8 *) list - 8), *(s32 *) ((u8 *) list - 4));
}
