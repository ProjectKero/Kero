#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_800CC190(s32 a, s32 b, void *c, f32 d);

/**
 * @note Address: 0x8002B1C0
 * @note Size: 0x40
 *
 * Event-forwarder: unpacks 2 int argSlots plus the `list` pointer itself
 * and 1 float argSlot into fn_800CC190 (same callee as
 * game/ForwardSoundParams3.c, different arg shape), storing its return
 * in dest->result. Reached only through g_actorInitValueHandlers. True
 * 100%. Graduated out of the sweep pile.
 */
void MaybeForwardSoundParams1(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_800CC190(list[-3], list[-2], (void *) list, *(f32 *) &list[-1]);
}
