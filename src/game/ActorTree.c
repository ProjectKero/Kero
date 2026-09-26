#include <dolphin/types.h>
#include "game/AllocExtraBuffer.h"
#include "game/PoolNodeList.h"
#include "game/AllocActor.h"
#include "game/AllocActorSlot.h"
#include "game/GetActorType13ExtraDataSize.h"
#include "game/ActorManager.h"
#include "game/Actor.h"

#include "game/CollisionTree.h"
#include "game/RotateVectors.h"

extern f32 lbl_8029ED48;

/* Walks over a collision node, its descendants (child/next links) and, if
 * withSiblings, its following siblings. MWCC inlines each walk into itself
 * three levels deep. */

/**
 * @note Address: 0x800B0A70
 * @note Size: 0x314
 */
void ClearCollisionTreeFlags(CollisionNode *node, u32 flags, BOOL withSiblings) {
    node->flags &= ~flags;
    if (node->child != NULL) {
        ClearCollisionTreeFlags(node->child, flags, TRUE);
    }
    if (withSiblings && node->next != NULL) {
        ClearCollisionTreeFlags(node->next, flags, TRUE);
    }
}

/**
 * @note Address: 0x800B0D84
 * @note Size: 0x310
 */
void SetCollisionTreeFlags(CollisionNode *node, u32 flags, BOOL withSiblings) {
    node->flags |= flags;
    if (node->child != NULL) {
        SetCollisionTreeFlags(node->child, flags, TRUE);
    }
    if (withSiblings && node->next != NULL) {
        SetCollisionTreeFlags(node->next, flags, TRUE);
    }
}

/**
 * @note Address: 0x800B1094
 * @note Size: 0x4F4
 *
 * Rotates each node's basis by `rot` and marks it rotated. Does not
 * descend below nodes in tree state 9.
 */
void RotateCollisionTree(CollisionNode *node, Mtx rot, BOOL withSiblings) {
    RotateVectors(rot, &node->basisRow0, &node->basisRow0, 3);
    node->flags |= COLLISION_NODE_FLAG_ROTATED;
    if (node->treeState != 9 && node->child != NULL) {
        RotateCollisionTree(node->child, rot, TRUE);
    }
    if (withSiblings && node->next != NULL) {
        RotateCollisionTree(node->next, rot, TRUE);
    }
}

/**
 * @note Address: 0x800B19D8
 * @note Size: 0x24
 *
 * `*a += *b` with paired singles. Inline: TranslateCollisionTree inlines
 * it into all but its deepest recursion level, and MWCC emits this
 * out-of-line copy right after it.
 */
inline void AddVecInPlace(register Vec *a, register Vec *b) {
    register f32 axy;
    register f32 az;
    register f32 bxy;
    register f32 bz;

#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l  axy, 0(a), 0, 0
        psq_l  bxy, 0(b), 0, 0
        psq_l  az, 8(a), 1, 0
        psq_l  bz, 8(b), 1, 0
        ps_add axy, axy, bxy
        ps_add az, az, bz
        psq_st axy, 0(a), 0, 0
        psq_st az, 8(a), 1, 0
    }
#endif // clang-format on
}

/**
 * @note Address: 0x800B1588
 * @note Size: 0x450
 *
 * Moves each node's position by `offset`. Does not descend below nodes in
 * tree state 9.
 */
void TranslateCollisionTree(CollisionNode *node, Vec *offset, BOOL withSiblings) {
    AddVecInPlace(&node->pos, offset);
    if (node->treeState != 9 && node->child != NULL) {
        TranslateCollisionTree(node->child, offset, TRUE);
    }
    if (withSiblings && node->next != NULL) {
        TranslateCollisionTree(node->next, offset, TRUE);
    }
}

/**
 * @note Address: 0x800B19FC
 * @note Size: 0x13C
 * @note Match: 100% (fuzzy)
 *
 * The actor system's generic allocator (see game/ActorSpawnQueue.c for
 * the same g_actorManager "actor manager" global - this pulls from its
 * +0x48 pool via AllocActorSlot). `type` selects a jump table entry
 * (jumptable_8024FD40, its own claimed range in this file's splits.txt
 * entry - physically split out of game/sweep_data/sweep_data_8024B138.c,
 * 11 slots for type values 3-13; anything outside that range returns
 * NULL immediately) that decides a per-type "extra data" size to attach
 * via AllocExtraBuffer: 0 for most types, a fixed 0x120 for type 8, a
 * dynamic value from fn_800CC688() (always 0x84 in this build) for type
 * 13, or an outright NULL return for types 7/9/11/12 (valid range, but
 * explicitly rejected). After allocating the base actor and setting its
 * type (+0x16) and `param2` (+0x14), always ORs flag bit 0x40 into
 * +0x10 and calls LinkPoolNode(initData, actor) - this is the same
 * intrusive-pool-list link primitive used by game/PoolNodeList.c/
 * InitRenderSlotFromTemplate.c, here treating `initData` as an optional
 * "owner" node - passed through unless it's the sentinel -1 or a plain
 * NULL, in which case NULL is passed instead. Types 5/6 additionally
 * default 3 floats (+0x68/+0x6C/+0x70) to lbl_8029ED48 and OR in flag
 * bit 0x80000000; type 8 just clears a byte at +0x17; every other
 * reachable type leaves the pool allocation's own zeroed/prior contents
 * untouched past that point. Called from game/CreateFadeTask.c
 * (type 5), game/AllocRenderSlotEntry.c (type 8), and
 * game/sweep/sweep_800299D0.c (type from caller).
 */
Actor *AllocActor(s32 type, u32 initData, s32 param2) {
    Actor *actor;
    u32 extraSize = 0;

    switch (type) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 10:
        break;
    case 8:
        extraSize = 0x120;
        break;
    case 13:
        extraSize = fn_800CC688();
        break;
    case 7:
    case 9:
    case 11:
    case 12:
    default:
        return NULL;
    }

    actor = AllocActorSlot(g_actorManager->actorPool);
    if (actor != NULL) {
        actor->type = (u8) type;
        actor->param2 = (u16) param2;

        if (extraSize != 0) {
            void *extra = AllocExtraBuffer(actor, extraSize, 0);
            if (extra != NULL) {
                *(s32 *) extra = 0;
            }
        }

        actor->flags |= 0x40;

        if (initData != -1 && initData != 0) {
            LinkPoolNode((void *) initData, actor);
        } else {
            LinkPoolNode(NULL, actor);
        }

        if (type == 8) {
            actor->subtype = 0;
        } else if (type == 5 || type == 6) {
            f32 scale = lbl_8029ED48;
            actor->scaleX = scale;
            actor->scaleY = scale;
            actor->scaleZ = scale;
            actor->flags |= 0x80000000;
            actor->subtype = 0;
        }
    }

    return actor;
}
