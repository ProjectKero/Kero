#include <dolphin/types.h>

extern const f32 lbl_8029D010;
extern const f32 lbl_8029D014;
extern void *g_actorManager;
/* MaybeReleasePoolNode's confirmed minimal real signature (game/ReleasePoolNode.c)
 * is (s32 unused, void *node) - only the 2nd param is ever read. THIS
 * call site's own compiled bytes (`mr r4, r3; lwz r3, g_actorManager+0x48;
 * bl`) genuinely set up 3 registers, with `nodeRef` unmodified in r4 and
 * g_actorManager itself in r5 - both r3 (allocCtx) and r5 (pool) are as
 * dead here as they are inside the callee. This is a real, verified
 * (raw_bytes_match) consequence of separate compilation: this call
 * site's real historical prototype had more params than the callee's
 * actual minimal behavior needs, so it still sets all 3 up even though
 * only param 2 (renamed `node` in the canonical definition) is ever
 * read - not a bug, and not fixable by "correcting" this declaration
 * to 2 params (that would change how many registers THIS call sets up,
 * regressing the match). */
extern void MaybeReleasePoolNode(s32 allocCtx, void **nodeRef, void *pool);

/**
 * @note Address: 0x8002F588
 * @note Size: 0x38
 * @note TRUE 100%
 *
 * Initializes a record pointed to by arg0's own +0x74 field: clears its
 * +5 byte, sets +8/+0xC f32 fields from 2 shared constants (and +0x14
 * to the same value as +8), sets +6 s16 to 0x2000, and clears +0x28
 * s16/+0x25/+0x24 bytes. Real logic confirmed via ground-truth disasm;
 * struct/field semantics unconfirmed, no caller identified yet (12
 * unclaimed bl sites found project-wide). The lbl_8029D014 load needs
 * its own named local (`value2`) declared before `record`/`value`, with
 * the load itself positioned right after the +5 byte clear - matches
 * retail's real instruction order (load lbl_8029D014 before storing
 * +8's value), confirmed via permuter search.
 */
void fn_8002F588(void *arg0) {
    f32 value2;
    void *record = *(void **)((u8 *)arg0 + 0x74);
    f32 value = lbl_8029D010;

    *((s8 *)record + 5) = 0;
    value2 = lbl_8029D014;
    *(f32 *)((u8 *)record + 8) = value;
    *(f32 *)((u8 *)record + 0xC) = value2;
    *(s16 *)((u8 *)record + 6) = 0x2000;
    *(s16 *)((u8 *)record + 0x28) = 0;
    *((s8 *)record + 0x25) = 0;
    *((s8 *)record + 0x24) = 0;
    *(f32 *)((u8 *)record + 0x14) = value;
}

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
 * `g_actorManager`'s own pool (the same global actor pool
 * AllocActor/AllocActorSlot use), passing its `+0x48` allocator
 * context. TRUE 100% match, confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_8002F544_text.s) - the actor's own type
 * byte at `+0x16` is real `s8`, not `u8` (retail uses a signed
 * compare). Sole caller is MaybeForwardActorInitValue38 (was
 * fn_8002C250, game/ActorEventHandlerCluster_8002C040.c) - one of the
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

    MaybeReleasePoolNode(*(s32 *) ((u8 *) g_actorManager + 0x48), nodeRef, g_actorManager);
}
