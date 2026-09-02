#include <dolphin/types.h>

extern void *lbl_8029C074;
extern void MaybeReleasePoolNode(s32 allocCtx, void **nodeRef, void *pool);

/**
 * @note Address: 0x8002F5C0
 * @note Size: 0x68
 *
 * Per-actor pool-node teardown: `*nodeRef` is the actor object itself
 * (same struct as game/AllocActor.c/AllocExtraBuffer.c - `+0x74` is the
 * extra-data buffer pointer, `+0x10`'s bit 0x80000000 is the "borrowed,
 * don't free" flag also referenced there). If the actor's own type
 * byte (`+0x16`) is exactly 0xC, only clears flag bit 0x04000000;
 * otherwise also clears `+0x74` to 0 (the extra-data pointer, without
 * freeing whatever it pointed to - that's presumably already been
 * handled by the caller) and clears BOTH 0x04000000 and 0x80000000.
 * Always finishes by calling the already-named-but-unimplemented
 * MaybeReleasePoolNode (0x8012CAB0, still auto-blob passthrough) via
 * `lbl_8029C074`'s own pool (the same global actor pool
 * AllocActor/AllocActorSlot use), passing its `+0x48` allocator
 * context. TRUE 100% match, confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_8002F544_text.s) - the actor's own type
 * byte at `+0x16` is real `s8`, not `u8` (retail uses a signed
 * compare). Sole caller is MaybeForwardActorInitValue38 (was
 * fn_8002C250, game/MaybeForwardActorInitValue38.c) - one of the
 * per-actor-type dispatch table's forwarding wrappers, itself not
 * telling us anything new about purpose/type-0xC meaning, hence the
 * Maybe prefix stays.
 */
void MaybeReleaseActorPoolNode(void **nodeRef) {
    void *actor = *nodeRef;

    if (*(s8 *) ((u8 *) actor + 0x16) == 0xC) {
        *(u32 *) ((u8 *) actor + 0x10) &= 0xFBFFFFFF;
    } else {
        *(s32 *) ((u8 *) actor + 0x74) = 0;
        *(u32 *) ((u8 *) actor + 0x10) &= 0x7BFFFFFF;
    }

    MaybeReleasePoolNode(*(s32 *) ((u8 *) lbl_8029C074 + 0x48), nodeRef, lbl_8029C074);
}
