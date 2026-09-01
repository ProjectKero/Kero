#include <dolphin/types.h>

extern void fn_800798BC(s32 a);

/**
 * @note Address: 0x8002DA70
 * @note Size: 0x24
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8002D9D4_text.s).
 * Same list-node-back-link convention as MaybeQueueActorSpawnA/B: `owner`
 * (r3) is a real argument at the call site but never read here; forwards
 * `list`'s own field -4 to fn_800798BC. True 100%.
 */
void MaybeForwardIndexToHelper(void *owner, void *list) {
    fn_800798BC(*(s32 *) ((u8 *) list - 4));
}
