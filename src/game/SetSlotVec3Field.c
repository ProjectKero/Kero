#include <dolphin/types.h>
#include "game/RenderSlotFlags.h"

extern void *AllocActor(s32 type, void *parent, s32 unused);
extern const f32 kSpawnChildTimerZero;

/**
 * @note Address: 0x8008DD60
 * @note Size: 0x54
 *
 * Confirmed via ground-truth disasm. Reaches into a nested struct at
 * ctx+0x74 and copies 3 floats (a Vec3) from `values` into one of 2
 * possible field slots depending on `mode`: mode==2 writes +0x74/+0x78/
 * +0x7C, mode==1 writes +0x80/+0x84/+0x88, any other mode is a no-op.
 * A plain `switch` here (case 2 before case 1, matching m2c's own guess)
 * reproduces retail's exact branch chain and case-body layout order -
 * an if/else chain compiles to a different (non-matching) layout for
 * this one, unlike some other 2-way dispatchers in this project. Only
 * one direct `bl` caller found: `OpForwardSlotGroundPosition`
 * (game/ForwardSlotGroundPosition.c, 0x8002EAF8), which calls this at
 * 0x8002EB2C.
 * Real struct/field names and which slot means "position" vs
 * "scale"/"rotation" unconfirmed.
 */
void MaybeSetSlotVec3Field(void *ctx, void *values, s32 mode) {
    u8 *dst = *(u8 **) ((u8 *) ctx + 0x74);
    f32 *src = (f32 *) values;

    switch (mode) {
    case 2:
        *(f32 *) (dst + 0x74) = src[0];
        *(f32 *) (dst + 0x78) = src[1];
        *(f32 *) (dst + 0x7C) = src[2];
        break;
    case 1:
        *(f32 *) (dst + 0x80) = src[0];
        *(f32 *) (dst + 0x84) = src[1];
        *(f32 *) (dst + 0x88) = src[2];
        break;
    }
}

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
