#include <dolphin/types.h>

extern void *g_actorManager;
/* MaybeReleasePoolNode's confirmed minimal real signature (game/ReleasePoolNode.c)
 * is (s32 unused, void *node) - only the 2nd param is ever read. THIS call
 * site's own compiled bytes set up all 3 registers, with `arg0` landing in
 * r4 - the real `node` argument - while param 1 (g_actorManager's own +0x48
 * field) and param 3 (g_actorManager itself) are as dead here as they are
 * inside the callee. Real historical prototype mismatch, not a bug - see
 * game/ReleaseActorPoolNode.c for the same pattern with full detail. */
extern void MaybeReleasePoolNode(s32 allocCtx, s32 node, void *pool);

/**
 * @note Address: 0x8002F4A4
 * @note Size: 0x28
 *
 * Sole caller is MaybeForwardActorInitValue37 (game/
 * MaybeForwardActorInitValue37.c), one of the per-actor-type dispatch
 * table's forwarding wrappers. True 100%. Graduated out of the sweep
 * pile.
 */
void Thunk_8002F4A4(s32 arg0) {
    MaybeReleasePoolNode(*(s32 *) ((u8 *) g_actorManager + 0x48), arg0, g_actorManager);
}
