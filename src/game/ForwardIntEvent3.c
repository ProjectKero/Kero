#include <dolphin/types.h>

extern void fn_800627BC(s32 a);

/**
 * @note Address: 0x8002DDBC
 * @note Size: 0x24
 *
 * Same list-node-back-link convention as MaybeQueueActorSpawnA/B: `owner`
 * (r3) is a real argument at the call site but never read here; forwards
 * `list`'s own field -4 to fn_800627BC. True 100%.
 */
void MaybeForwardIntEvent3(void *owner, void *list) {
    fn_800627BC(*(s32 *) ((u8 *) list - 4));
}
