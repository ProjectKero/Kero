#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void fn_800ABE58(void *a, s32 b, s32 c);
extern void fn_800ABF8C(void *pool, s32 value);

/**
 * @note Address: 0x80028340
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards g_actorManager
 * itself (the raw pointer, not a dereferenced field) plus 2 argSlots
 * values to a 3-arg target, no result stored. Target not independently
 * landed.
 */
void MaybeForwardGlobalTwoValues1(ActorEventRecord *dest, s32 *list) {
    fn_800ABE58(g_actorManager, list[-2], list[-1]);
}

/**
 * @note Address: 0x80028370
 * @note Size: 0x28
 *
 * A tiny forwarding wrapper: passes the global actor pool
 * (`g_actorManager`, same pool game/AllocActor.c/MaybeReleaseActorPoolNode
 * use) and `*(arg1-4)` (a field just BEFORE the incoming pointer -
 * classic "get the enclosing header from an embedded field" shape) to
 * fn_800ABF8C (still auto-blob passthrough, not independently landed).
 * Real signature takes 2 params - the first (`unused`) is genuinely
 * dead, confirmed via disasm (retail never touches r3, only reads
 * r4 directly - the classic K&R-dead-first-argument shape this
 * project has hit before, e.g. game/LevelState.c's own fn_800A1044).
 * Not called via any direct `bl` in this binary - referenced only
 * through a real function-pointer table at g_actorInitValueHandlers (0x80166C58, 508 entries) (a big
 * per-actor-type dispatch table; immediate neighbors fn_800282F4/28398/
 * 2840C/28448/28484 in that same table remain unclaimed and may still be
 * near-identical wrappers, but 4 others originally lumped in with them
 * turned out to be independently-landed, behaviorally distinct functions,
 * not the same wrapper pattern: MaybeForwardAspectRatio (0x800283E0, an
 * aspect-ratio division), MaybeForwardPtrThreeFloats1 (0x800284D8),
 * MaybeForwardAxisAngleToActorManagerRotation (0x8002850C), and
 * MaybeSetGameContextByte0x2F0 (0x800285BC)). TRUE 100% match, confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_800281D8_text.s).
 */
void MaybeForwardActorPoolValue(s32 unused, void *arg1) {
    fn_800ABF8C(g_actorManager, *(s32 *) ((u8 *) arg1 - 4));
}
