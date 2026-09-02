#include <dolphin/types.h>

extern void fn_800CC540(s32 a, s32 b, s32 c);

/**
 * @note Address: 0x8002B520
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm; target's real purpose
 * unconfirmed. Event-forwarder shape (owner, list) forwarding 3 values
 * (list-0xC, list-8, list-4) to fn_800CC540 - same 0x800CCxxx address
 * region as the earlier-landed sound-param forwarders
 * (game/ForwardSoundParams1-6, see their own files), likely a sibling
 * of the same subsystem.
 */
void MaybeForwardSoundParams7(void *owner, void *list) {
    fn_800CC540(*(s32 *) ((u8 *) list - 0xC), *(s32 *) ((u8 *) list - 8), *(s32 *) ((u8 *) list - 4));
}
