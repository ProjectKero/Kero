#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void Nop_800CBA50(f32 a);
extern s32 fn_800CC190(s32 a, s32 b, f32 c);

/**
 * @note Address: 0x8002B084
 * @note Size: 0x54
 *
 * Event-forwarder: unpacks 3 argSlots values into fn_800CC190, then
 * forwards a 4th float argSlot into the already-named (but no-op-bodied)
 * Nop_800CBA50, storing fn_800CC190's return in dest->result. Sibling of
 * game/ForwardSoundParams4.c and game/ForwardSoundParams1.c (same
 * Nop_800CBA50 tail call). Reached only through g_actorInitValueHandlers.
 * True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardSoundParams3(ActorEventRecord *dest, s32 *list) {
    s32 result = fn_800CC190(list[-4], list[-3], *(f32 *) &list[-2]);
    Nop_800CBA50(*(f32 *) &list[-1]);
    dest->result = result;
}
