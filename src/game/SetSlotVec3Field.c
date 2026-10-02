#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/SharedConstants.h"
#include "game/RenderSlotFlags.h"
#include "game/AllocActor.h"
#include "game/Actor.h"


/**
 * @note Address: 0x8008DD60
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * `ctx` is a real `Actor *` (game/ Actor.h) - reaches into its own extra-data
 * buffer and copies 3 floats (a Vec3) from `values` into one of 2 possible
 * field slots depending on `mode`: mode==2 writes +0x74/+0x78/+0x7C, mode==1
 * writes +0x80/+0x84/+0x88, any other mode is a no-op. A plain `switch` here
 * (case 2 before case 1, matching m2c's own guess) reproduces retail's exact
 * branch chain and case-body layout order - an if/else chain compiles to a
 * different (non-matching) layout for this one, unlike some other 2-way
 * dispatchers in this project. Only one direct `bl` caller found:
 * `OpForwardSlotGroundPosition` (game/ActorEventHandlerCluster_8002E934.c,
 * 0x8002EAF8), which calls this at 0x8002EB2C. Real extra-data field names
 * and which slot means "position" vs "scale"/"rotation" unconfirmed.
 */
void SetSlotVec3Field(Actor *ctx, void *values, s32 mode) {
    u8 *dst = ctx->extraData;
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
 * @note Match: 100% (fuzzy)
 *
 * `parent` is a real `Actor *` (game/Actor.h) - confirmed by this
 * function's own field reads, which land exactly on Actor's already-
 * independently-confirmed fields: `+0x38/0x3C/0x40` (posX/Y/Z),
 * `+0x5C/0x60/0x64` (the rotation matrix's own 3rd row), `+0x74`
 * (extraData), `+0x10` (flags). Declared directly as the PARAMETER's own
 * type (not an internal `Actor *parent = (Actor *) parentArg;` local) -
 * that distinction matters: introducing an extra local regressed this
 * previously-TRUE-100%-confirmed function to 47 real diffs by forcing
 * an extra register shuffle (retail keeps `parent` in r30/`child` in
 * r31; the extra-local version swapped them). Retyping the parameter
 * itself instead reproduces retail's exact r30/r31 assignment - TRUE
 * 100% confirmed. Sets bits
 * 0x08000000/0x104 in parent's own flags, allocates a type-3 actor,
 * dispatches InitCtxSubtypeAndAllocExtraData(child, ACTOR_CODE_39), then copies parent's position and
 * rotation 3rd row into the child's own extra-data sub-struct at
 * {0x5C,0x60,0x64} and {0x68,0x6C,0x70} respectively, along with a
 * back-pointer to parent at +0x58. Links the child into
 * parent->extraData->0x4, ORs bit 0x04000000 into parent->extraData->0,
 * clears bit 4 from parent's own flags, and initializes the child
 * sub-struct's +0x4C timer to 0.0f and +0x20 state byte to 9. Real
 * extra-data field names unconfirmed. Called from game/
 * ActorEventHandlerCluster_8002E934.c (0x8002EB40, part of the
 * g_actorEventOpcodeTable dispatch table) as a 1-arg getter whose return
 * value becomes dest->result.
 */
Actor *SpawnLinkedChildActor(Actor *parent) {
    Actor *child;
    void *sub;
    void *parentSub;

    parent->flags |= 0x08000000 | 0x104;
    child = AllocActor(3, (s32) parent, -1);
    InitCtxSubtypeAndAllocExtraData(child, ACTOR_CODE_39);
    sub = child->extraData;
    *(void **) ((u8 *) sub + 0x58) = parent;
    *(f32 *) ((u8 *) sub + 0x5C) = parent->pos.x;
    *(f32 *) ((u8 *) sub + 0x60) = parent->pos.y;
    *(f32 *) ((u8 *) sub + 0x64) = parent->pos.z;
    *(f32 *) ((u8 *) sub + 0x68) = parent->rot[2].x;
    *(f32 *) ((u8 *) sub + 0x6C) = parent->rot[2].y;
    *(f32 *) ((u8 *) sub + 0x70) = parent->rot[2].z;
    parentSub = parent->extraData;
    *(void **) ((u8 *) parentSub + 4) = child;
    *(s32 *) ((u8 *) parentSub + 0) |= 0x04000000;
    parent->flags &= 0xFFFFFFFB;
    *(f32 *) ((u8 *) sub + 0x4C) = kSpawnChildTimerZero;
    *(s8 *) ((u8 *) sub + 0x20) = 9;
    return child;
}
