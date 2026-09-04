#include <dolphin/types.h>

extern void *AllocActor(s32 type, void *parent, s32 unused);
extern void fn_8003E6B8(void *ctx, s32 code);
extern const f32 kSpawnChildTimerZero;

/**
 * @note Address: 0x8008DDB4
 * @note Size: 0xC8
 *
 * TRUE 100% - named the pooled float constant (kSpawnChildTimerZero)
 * instead of a bare 0.0f literal, closing the old anonymous-vs-named
 * relocation gap. Sets bits
 * 0x08000000/0x104 in parent->0x10, allocates a type-3 actor, dispatches
 * fn_8003E6B8(child, 0x39), then copies parent->{0x38,0x3C,0x40} (likely
 * position) and parent->{0x5C,0x60,0x64} into child's own +0x74 sub-struct
 * at {0x5C,0x60,0x64} and {0x68,0x6C,0x70} respectively, along with a
 * back-pointer to parent at +0x58. Links the child into parent->0x74->0x4,
 * ORs bit 0x04000000 into parent->0x74->0, clears bit 4 from parent->0x10,
 * and initializes the child sub-struct's +0x4C timer to 0.0f and +0x20
 * state byte to 9. Real struct/field names unconfirmed. Called from
 * game/ActorEventHandlerCluster_8002E934.c (0x8002EB40, part of the
 * g_actorInitValueHandlers dispatch table) as a 1-arg getter whose return
 * value becomes dest->result - confirms the 1-arg/1-return-value shape.
 */
void *MaybeSpawnLinkedChildActor(void *parent) {
    void *child;
    void *sub;
    void *parentSub;

    *(s32 *) ((u8 *) parent + 0x10) |= 0x08000000 | 0x104;
    child = AllocActor(3, parent, -1);
    fn_8003E6B8(child, 0x39);
    sub = *(void **) ((u8 *) child + 0x74);
    *(void **) ((u8 *) sub + 0x58) = parent;
    *(f32 *) ((u8 *) sub + 0x5C) = *(f32 *) ((u8 *) parent + 0x38);
    *(f32 *) ((u8 *) sub + 0x60) = *(f32 *) ((u8 *) parent + 0x3C);
    *(f32 *) ((u8 *) sub + 0x64) = *(f32 *) ((u8 *) parent + 0x40);
    *(f32 *) ((u8 *) sub + 0x68) = *(f32 *) ((u8 *) parent + 0x5C);
    *(f32 *) ((u8 *) sub + 0x6C) = *(f32 *) ((u8 *) parent + 0x60);
    *(f32 *) ((u8 *) sub + 0x70) = *(f32 *) ((u8 *) parent + 0x64);
    parentSub = *(void **) ((u8 *) parent + 0x74);
    *(void **) ((u8 *) parentSub + 4) = child;
    *(s32 *) ((u8 *) parentSub + 0) |= 0x04000000;
    *(s32 *) ((u8 *) parent + 0x10) &= 0xFFFFFFFB;
    *(f32 *) ((u8 *) sub + 0x4C) = kSpawnChildTimerZero;
    *(s8 *) ((u8 *) sub + 0x20) = 9;
    return child;
}
