#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_800830A8(s32 a);
extern void fn_800830CC(s32 a);
extern void MaybeSetSharedFloatField0x8(f32 a);
extern void MaybeSetSharedFloatField0x4(f32 a);

/**
 * @note Address: 0x8002DCE4
 * @note Size: 0x24
 *
 * Same list-node-back-link convention as MaybeQueueActorSpawnA/B: `dest`
 * (r3) is a real argument at the call site but never read here; forwards
 * `list`'s own field -4 to fn_800830A8. True 100%.
 */
void MaybeForwardIntEvent1(ActorEventRecord *dest, s32 *list) {
    fn_800830A8(list[-1]);
}

/**
 * @note Address: 0x8002DD08
 * @note Size: 0x24
 *
 * Same shape as MaybeForwardIntEvent1 above, forwarding to fn_800830CC.
 * True 100%.
 */
void MaybeForwardIntEvent2(ActorEventRecord *dest, s32 *list) {
    fn_800830CC(list[-1]);
}

/**
 * @note Address: 0x8002DD2C
 * @note Size: 0x24
 *
 * Same shape as MaybeForwardIntEvent1 above, but the forwarded field is a
 * float and the target is MaybeSetSharedFloatField0x8. True 100%.
 */
void MaybeForwardFloatEvent1(ActorEventRecord *dest, s32 *list) {
    MaybeSetSharedFloatField0x8(*(f32 *) &list[-1]);
}

/**
 * @note Address: 0x8002DD50
 * @note Size: 0x24
 *
 * Same shape as MaybeForwardFloatEvent1 above, forwarding to
 * MaybeSetSharedFloatField0x4. True 100%.
 */
void MaybeForwardFloatEvent2(ActorEventRecord *dest, s32 *list) {
    MaybeSetSharedFloatField0x4(*(f32 *) &list[-1]);
}
