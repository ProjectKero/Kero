#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_800CC04C(s32 a, s32 b, void *c, f32 d, f32 e, f32 f, f32 g);

/**
 * @note Address: 0x8002B12C
 * @note Size: 0x4C
 *
 * Event-forwarder: unpacks 2 int argSlots plus the `list` pointer itself
 * and 4 float argSlots into fn_800CC04C (same callee as
 * game/ForwardSoundParams4.c, different arg shape), storing its return
 * in dest->result. Reached only through g_actorInitValueHandlers. True
 * 100%. Graduated out of the sweep pile.
 */
void MaybeForwardSoundParams2(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_800CC04C(list[-6], list[-5], (void *) list, *(f32 *) &list[-4], *(f32 *) &list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
