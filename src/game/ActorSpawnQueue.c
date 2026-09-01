#include <dolphin/types.h>

extern void MaybeUnlinkPoolNode(void *node);
extern void fn_8006394C(void *node, s32 a);
extern s32 fn_80135074(s32 a, s32 b);

extern void *lbl_8029C074;

/**
 * @note Address: 0x80028BE0
 * @note Size: 0x80
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8002860C_text.s).
 * Pushes `list`'s owning node (list-1[-2], i.e. the 8 bytes right before
 * `list`) onto the front of lbl_8029C074's own list at +0x24, after first
 * unlinking it from wherever it currently lives. Sibling of
 * MaybeQueueActorSpawnB (game/ActorSpawnQueueB.c), identical but for
 * lbl_8029C074's +0x20 list instead. True 100%.
 */
void MaybeQueueActorSpawnA(void *owner, void *list) {
    u8 *node = *(u8 **) ((u8 *) list - 8);

    if (node != NULL) {
        MaybeUnlinkPoolNode(node);
        *(void **) (node + 4) = *(void **) ((u8 *) lbl_8029C074 + 0x24);
        *(void **) ((u8 *) lbl_8029C074 + 0x24) = node;
        fn_8006394C(node, fn_80135074(*(s32 *) ((u8 *) owner + 0x28), *(s32 *) ((u8 *) list - 4)) + 4);
    }
}
