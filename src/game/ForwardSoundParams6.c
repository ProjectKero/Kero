#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_80041B44(s32 a, f32 b);

/**
 * @note Address: 0x8002BBC8
 * @note Size: 0x38
 *
 * Event-forwarder: unpacks 1 int argSlot and 1 float argSlot into
 * fn_80041B44, storing its return in dest->result. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardSoundParams6(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80041B44(list[-2], *(f32 *) &list[-1]);
}
