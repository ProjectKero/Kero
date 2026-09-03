#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void Nop_800CBA50(f32 a);
extern s32 fn_800CC04C(s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);

/**
 * @note Address: 0x8002AFC8
 * @note Size: 0x60
 *
 * Event-forwarder: unpacks 6 argSlots values (2 ints, 4 floats) into
 * fn_800CC04C, then forwards a 7th float argSlot into the already-named
 * (but no-op-bodied) Nop_800CBA50, storing fn_800CC04C's return in
 * dest->result. Sibling of game/ForwardSoundParams3.c (same fn_800CC04C
 * callee, fewer args). Reached only through g_actorInitValueHandlers.
 * True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardSoundParams4(ActorEventRecord *dest, s32 *list) {
    s32 result = fn_800CC04C(list[-7], list[-6], *(f32 *) &list[-5], *(f32 *) &list[-4], *(f32 *) &list[-3], *(f32 *) &list[-2]);
    Nop_800CBA50(*(f32 *) &list[-1]);
    dest->result = result;
}
