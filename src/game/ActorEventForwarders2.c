#include <dolphin/types.h>

extern void fn_8008645C(s32 a);
extern void fn_80086384(s32 a);

/**
 * @note Address: 0x8002F1A0
 * @note Size: 0x24
 *
 * Same list-node-back-link convention as MaybeQueueActorSpawnA/B: `owner`
 * (r3) is a real argument at the call site but never read here; forwards
 * `list`'s own field -4 to fn_80086384. True 100%.
 */
void MaybeForwardIntEvent5(void *owner, void *list) {
    fn_80086384(*(s32 *) ((u8 *) list - 4));
}

/**
 * @note Address: 0x8002F1C4
 * @note Size: 0x24
 *
 * Same shape as MaybeForwardIntEvent5 above, forwarding to fn_8008645C.
 * True 100%.
 */
void MaybeForwardIntEvent6(void *owner, void *list) {
    fn_8008645C(*(s32 *) ((u8 *) list - 4));
}
