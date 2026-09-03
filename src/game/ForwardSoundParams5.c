#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002A7A8
 * @note Size: 0x40
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Forwards 1
 * int and 3 float argSlots values to fn_8008787C, storing its return
 * into dest->result - part of the batch-mined MaybeForwardSoundParamsN
 * family (see game/sweep's MaybeForwardSoundParams1-4/6, shared "N
 * ints/floats forwarded to a sound helper" shape). Graduated out of the
 * sweep pile - target fn_8008787C not independently landed.
 */
void MaybeForwardSoundParams5(ActorEventRecord *dest, s32 *list) {
    extern s32 fn_8008787C(s32 a, f32 b, f32 c, f32 d);

    dest->result = fn_8008787C(list[-4], *(f32 *) &list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
