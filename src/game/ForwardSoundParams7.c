#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_800CC540(s32 a, s32 b, s32 c);

/**
 * @note Address: 0x8002B520
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm; target's real purpose
 * unconfirmed. Forwards 3 argSlots values (see game/ActorEventRecord.h)
 * to fn_800CC540 - same 0x800CCxxx address region as the earlier-landed
 * sound-param forwarders (game/ForwardSoundParams1-6), likely a
 * sibling of the same subsystem.
 */
void MaybeForwardSoundParams7(ActorEventRecord *dest, s32 *list) {
    fn_800CC540(list[-3], list[-2], list[-1]);
}
