#include <dolphin/types.h>
#include <float.h>
#include <dolphin/mtx.h>
#include <stddef.h>
#include "game/Actor.h"
#include "game/AnimationNodeState.h"
#include "game/ActorTreeOps.h"
#include "game/PsVec.h"
#include "game/UnitAxes.h"
#include "game/Vec3Math.h"
#include "game/fabsf.h"
#include "game/AllocExtraBuffer.h"
#include "game/PoolNodeList.h"
#include "game/ActorPool.h"
#include "game/GetSfxEmitterExtraDataSize.h"
#include "game/Scene.h"
#include "game/Mtx44.h"
#include "game/GroundHeightProbes.h"
#include "game/OctreeCollision.h"
#include "doom/z_zone.h"
#include "game/Octree.h"
#include "game/SetTaskManagerSlot.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/FreeActorVertexBuffer.h"
#include "game/AnimSkeleton.h"
#include "game/ModelExtraData.h"
#include "game/AllocShapeVertexBuffer.h"
#include "game/ShapeSkinning.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/ModelKeyTable.h"
#include "game/ModelKeyLookup.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/MergeAabbTreeRecursive.h"
#include "game/GroundProbe.h"
#include "game/ShapeRecord.h"
#include "musyx/musyx.h"
#include "game/ClassifyAabbCorners.h"

/* The header of an .msf model file: where its model resource and its
 * skeleton data sit in the file. */
typedef struct MsfFile {
    u32 pad00;
    s32 modelOffset;    /* 0x04 */
    s32 skeletonOffset; /* 0x08: also the model's end */
    s32 endOffset;      /* 0x0C: the skeleton's end */
} MsfFile;

/* Gives the render slot the parsed shape `link`: its first texture and
 * binding, a vertex buffer for it, animation channel 0. */
static inline void AttachShapeLink(ModelExtraData *extraData, ParsedBlobHeader *link, Actor *actor) {
    extraData->link = link;
    extraData->firstTexIndex = link->firstTexIndex;
    extraData->firstTexBindingIndex = link->firstTexBindingIndex;
    if (link != NULL) {
        extraData->vertexBuffer = AllocShapeVertexBuffer(link);
    }
    SwitchAnimChannel(actor, 0);
}

/**
 * @note Address: 0x800B21B4
 * @note Size: 0x618
 * @note Match: 100%
 *
 * Walks the sibling chain starting at `node`, merging each node's bounds
 * into `parent`'s extents and propagating flag bits 0x800100 up to it.
 * Nodes in tree state 8 are skipped; branches (state 2) are visited both
 * before and after the merge. `node` is never NULL: every caller checks the
 * child pointer first.
 */
void MergeAabbTreeRecursive(Actor *parent, Actor *node) {
    u32 flags;

    do {
        switch (node->type) {
        case ACTOR_TYPE_ANIMATION:
            break;
        case ACTOR_TYPE_BRANCH:
            if (node->child != NULL) {
                MergeAabbTreeRecursive(node, node->child);
            }
        case ACTOR_TYPE_SHAPE:
        default:
            if (!(node->flags & (ACTOR_FLAG_DISABLED | ACTOR_FLAG_DYNAMIC | ACTOR_FLAG_HIDDEN)) && parent->extentMin.x <= parent->extentMax.x &&
                parent->extentMin.y <= parent->extentMax.y && parent->extentMin.z <= parent->extentMax.z) {
                ResolveNodeAabb(node, &parent->extentMin, &parent->extentMax);
            }
            if (node->child != NULL) {
                MergeAabbTreeRecursive(node, node->child);
            }
            flags = node->flags & (ACTOR_FLAG_HAS_EVENT | ACTOR_FLAG_STEPPABLE);
            if (flags != 0) {
                parent->flags |= flags;
            }
            break;
        }
        node = node->next;
    } while (node != NULL);
}

/**
 * @note Address: 0x800B2058
 * @note Size: 0x15C
 * @note Match: 100%
 *
 * Recomputes the bounds of every node in the actor pool `base` (the node
 * count at +8, the 0x80-byte nodes from +0x10, the shape table at +0).
 * A shape node (type 3) takes its shape's box; one flagged 0x10 with
 * shape kind 0 also becomes type 11 and drops flags 0x800100. A
 * branch (type 2) starts empty, then every root branch with a child
 * is merged up from its subtree (MergeAabbTreeRecursive).
 */
void RecomputePoolBounds(ActorPool *base) {
    s32 i;
    Actor *node;

    node = base->slots;
    for (i = 0; i < base->highWater; i++, node++) {
        switch (node->type) {
        case ACTOR_TYPE_SHAPE: {
            u32 flags = node->flags;
            ShapeRecord *shape = base->shapeTable->entries[node->shapeIndex].shape;

            if (flags & 0x10) {
                switch (node->flags & ACTOR_FLAG_SHAPE_KIND_MASK) {
                case 0:
                    node->type = ACTOR_TYPE_BAKED;
                    node->flags &= ~(ACTOR_FLAG_HAS_EVENT | ACTOR_FLAG_STEPPABLE);
                    break;
                }
            }
            node->extentMin.x = shape->min.x;
            node->extentMin.y = shape->min.y;
            node->extentMin.z = shape->min.z;
            node->extentMax.x = shape->max.x;
            node->extentMax.y = shape->max.y;
            node->extentMax.z = shape->max.z;
            break;
        }
        case ACTOR_TYPE_BRANCH: {
            f32 emptyMin = FLT_MAX;
            f32 emptyMax = -FLT_MAX;

            node->extentMin.x = emptyMin;
            node->extentMin.y = emptyMin;
            node->extentMin.z = emptyMin;
            node->extentMax.x = emptyMax;
            node->extentMax.y = emptyMax;
            node->extentMax.z = emptyMax;
            break;
        }
        }
    }

    node = base->slots;
    for (i = 0; i < base->highWater; i++, node++) {
        if (node->type == ACTOR_TYPE_BRANCH && node->parent == NULL && node->child != NULL) {
            MergeAabbTreeRecursive(node, node->child);
        }
    }
}

/**
 * @note Address: 0x800B1E40
 * @note Size: 0x218
 * @note Match: 100%
 *
 * Allocates a render-slot actor for the model `key`, loading the model on
 * first use. If the scene's render-slot lookup table already holds it, its
 * skeleton record is looked up and copied into the model's first skeleton.
 * Otherwise the .msf file at `msfPath` is loaded, its model and skeleton
 * parts are inserted into the table (the skeleton copied the same way) and
 * the file is freed. The actor takes the model's bounds, becomes a render
 * slot (shape index 0) in the scene's pool node list, and gets a
 * ModelExtraData: scale and animation speed 1.0f, no pending
 * animation (-1), the model as its link with its first texture and binding
 * (read even when there is no model), a vertex buffer when there is one,
 * and animation channel 0.
 */
Actor *AllocActorFromKey(char **msfPath, char *key) {
    Scene *mgr = g_scene;
    ParsedBlobHeader *link;
    Actor *actor;
    ModelExtraData *extraData;
    Vec vecA;
    Vec vecB;

    link = LookupModelKeyRecordFast(mgr->modelKeyTable, key, &vecA, &vecB);
    if (link != NULL) {
        AnimSkeleton *rec = LookupModelKeyRecordSlow(mgr->modelKeyTable, key, link->skeletonData);
        link->skeletons[0] = *rec;
    } else {
        s32 size;
        MsfFile *blob = LoadDvdAssetEntry(msfPath, &size);

        if (blob != NULL) {
            s32 modelOffset = blob->modelOffset;
            s32 skeletonOffset = blob->skeletonOffset;

            link = InsertModelKeyRecordFast(mgr->modelKeyTable, key, (u8 *) blob + modelOffset, skeletonOffset - modelOffset, &vecA, &vecB);
            if (link != NULL) {
                s32 off2b = blob->skeletonOffset;
                s32 endOffset = blob->endOffset;
                AnimSkeleton *rec = InsertModelKeyRecordSlow(mgr->modelKeyTable, key, (u8 *) blob + off2b, endOffset - off2b, link->skeletonData);
                link->skeletons[0] = *rec;
            }

            Z_Free(blob);
        }
    }

    actor = AllocActorSlot(mgr->actorPool);
    actor->extentMin = vecA;
    actor->extentMax = vecB;
    actor->shapeIndex = 0;
    actor->type = ACTOR_TYPE_MODEL;

    PoolActor(g_scene->poolNodeListHead, actor);

    extraData = AllocExtraBuffer(actor, 0x180, 0);
    {
        f32 scale = 1.0f;
        extraData->scale = scale;
        extraData->pendingAnim = -1;
        extraData->animSpeed = scale;
    }
    AttachShapeLink(extraData, link, actor);

    return actor;
}

/**
 * @note Address: 0x800B1D88
 * @note Size: 0xB8
 * @note Match: 100%
 *
 * Makes `actor` a render slot (shape index 0) of the model `link`, adds it
 * to the scene's pool node list and gives it a ModelExtraData: scale
 * and animation speed 1.0f, no pending animation (-1), `link` with its
 * first texture and binding, a vertex buffer when `link` is not NULL, and
 * animation channel 0.
 */
void InitActorFromTemplate(Actor *actor, ParsedBlobHeader *link) {
    ModelExtraData *extraData;
    f32 scale;

    actor->shapeIndex = 0;
    actor->type = ACTOR_TYPE_MODEL;
    PoolActor(g_scene->poolNodeListHead, actor);

    extraData = AllocExtraBuffer(actor, 0x180, 0);
    scale = 1.0f;
    extraData->scale = scale;
    extraData->pendingAnim = -1;
    extraData->animSpeed = scale;
    AttachShapeLink(extraData, link, actor);
}

/**
 * @note Address: 0x800B1C58
 * @note Size: 0x130
 * @note Match: 100%
 *
 * The scene pool's release hook (InitScene registers it): frees what a
 * released actor owns, by type. Anim-blend actors free their motion vertex
 * buffer, render slots their model's second skeleton and the vertex buffer,
 * the course mesh its octree, sound emitters their emitter, particles their
 * four tasks, and animation nodes of the frames or sequence kind their vertex
 * buffer (the pointer is left dangling).
 */
void PoolNodeReleaseHook(Actor *actor) {
    Actor *cur;
    s32 i;

    switch (actor->type) {
    case ACTOR_TYPE_SHAPE:
    case ACTOR_TYPE_ANIM_BLEND:
        if (actor->flags & ACTOR_FLAG_ANIM_BLEND) {
            if (((AnimationFrames *) actor->extraData)->vertexBuffer != NULL) {
                Z_Free(((AnimationFrames *) actor->extraData)->vertexBuffer);
                ((AnimationFrames *) actor->extraData)->vertexBuffer = NULL;
            }
        }
        break;
    case ACTOR_TYPE_MODEL: {
        ModelExtraData *extraData = actor->extraData;
        ParsedBlobHeader *model = extraData->link;

        if (model->skeletonData[1] != NULL) {
            Z_Free(model->skeletonData[1]);
            FreeAnimSkeleton(&model->skeletons[1]);
        }
        FreeActorVertexBuffer(actor);
        break;
    }
    case ACTOR_TYPE_COURSE_MESH:
        FreeOctreeRoot(actor->extraData);
        actor->extraData = NULL;
        break;
    case ACTOR_TYPE_SOUND_EMITTER:
        RemoveActorSoundEmitter(actor);
        break;
    case ACTOR_TYPE_PARTICLE:
    case ACTOR_TYPE_PARTICLE_POOL:
        for (i = 0, cur = actor; i < 4; i++, cur = (Actor *) ((u8 *) cur + 4)) {
            if (cur->particleTasks[0] != NULL) {
                FreeTaskFromPool(cur->particleTasks[0]);
                cur->particleTasks[0] = NULL;
            }
        }
        break;
    case ACTOR_TYPE_ANIMATION: {
        AnimationNodeState *sub = actor->extraData;
        u32 kind = sub->kind;

        if (kind == ANIMATION_KIND_FRAMES || kind == ANIMATION_KIND_SEQUENCE) {
            if (sub->u.frames.vertexBuffer != NULL) {
                Z_Free(sub->u.frames.vertexBuffer);
            }
        }
        break;
    }
    }
}

/**
 * @note Address: 0x800B1B38
 * @note Size: 0x120
 * @note Match: 100%
 *
 * Ground-snap step run as the last part of "finalize a freshly spawned
 * actor" (called by WorldHubStateInit, LevelStateAttractMode,
 * LevelStateStrokePlay, SpawnCharacterActor, always right
 * after the actor's own position/scale fields are set up) - picks a
 * candidate ground Y for `actor` from up to 2 independent height sources
 * and, if it clears a sentinel floor, writes it into `actor`'s own
 * position Y (`entity+0x3c`).
 *
 * Source 1: `g_scene->octree` (a collision/ground-probe context,
 * see that field's own struct comment) is queried via
 * `FindNearestNodeAndStoreResult(ctx, entity+0x38, &candidate)` using the
 * actor's own XYZ position as the query point. On failure (no context, or
 * the search itself reports nothing found), `candidate` instead starts at
 * the `-FLT_MAX` sentinel.
 *
 * Source 2: `FindSurfacesAboveAndBelow`, a separate floor/ceiling collision-node
 * classification search, run against the SAME query point through a
 * GroundProbe. Its low 2 return bits select how `candidate` gets refined:
 * bit 0 means a floor (`probe.floorY`) was found, bit 1 means a ceiling
 * (`probe.ceilY`) was found.
 * - floor only: `candidate` raised to the floor height if higher.
 * - ceiling only: `candidate` replaced by the ceiling height if
 *   `candidate` is still exactly the `-FLT_MAX` sentinel, or if the
 *   ceiling is lower than `candidate`.
 * - both: `candidate` raised to the floor height if higher, THEN clamped
 *   down to the ceiling height if the ceiling is lower - i.actor. squeezed
 *   into the found floor/ceiling gap.
 * - neither: `candidate` is left exactly as source 1 produced it.
 *
 * Finally, if `candidate` clears the `-FLT_MAX` sentinel, it's written
 * into `entity+0x3c` (position Y); otherwise the actor's existing Y (0,
 * already zeroed by every known caller before this call) is left alone.
 * Always returns TRUE - every known caller discards the result.
 */
BOOL SnapActorToGroundHeight(Actor *actor) {
    void *ctx = g_scene->octree;
    f32 candidate;
    GroundProbe probe;
    s32 bits;

    if (ctx == NULL || FindNearestNodeAndStoreResult(ctx, &actor->pos, &candidate) == 0) {
        candidate = -FLT_MAX;
    }

    probe.pos = actor->pos;

    bits = FindSurfacesAboveAndBelow(&probe) & GROUND_PROBE_FLOOR_AND_CEILING;

    switch (bits) {
    case 0:
        break;
    case GROUND_PROBE_FLOOR: {
        f32 floorY = probe.floorY;
        if (floorY > candidate) {
            candidate = floorY;
        }
        break;
    }
    case GROUND_PROBE_CEILING:
        if (-FLT_MAX == candidate || probe.ceilY < candidate) {
            candidate = probe.ceilY;
        }
        break;
    case GROUND_PROBE_FLOOR_AND_CEILING: {
        f32 floorY = probe.floorY;
        if (floorY > candidate) {
            candidate = floorY;
        }
        {
            f32 ceilY = probe.ceilY;
            if (ceilY < candidate) {
                candidate = ceilY;
            }
        }
        break;
    }
    default:
        break;
    }

    if (candidate > -FLT_MAX) {
        actor->pos.y = candidate;
    }

    return TRUE;
}

/**
 * @note Address: 0x800B19FC
 * @note Size: 0x13C
 * @note Match: 100%
 *
 * The actor system's generic allocator: takes an actor of `type` from the
 * scene's actor pool. Shapes, render slots, particles, particle pools and
 * callback draws get no extra data; animation nodes get 0x120 bytes and
 * sound emitters GetSfxEmitterExtraDataSize() (0x84), with the first word
 * cleared. Any other type is refused (NULL). The actor takes `type` and
 * `shapeIndex` (most callers pass -1; SpawnGimmickModels passes the
 * template's, OpAllocActor a script word), starts hidden and is pooled
 * under `owner` (with no owner for NULL or -1). Animation nodes clear
 * their subtype; types 5 and 6 also zero their scale and set flag
 * 0x80000000. Called from SpawnGlowRingNode (type 5), OpAllocAnimationNode
 * (type 8) and the script natives (any type).
 */
Actor *AllocActor(s32 type, Actor *owner, s32 shapeIndex) {
    Actor *actor;
    u32 extraSize = 0;

    switch (type) {
    case ACTOR_TYPE_SHAPE:
    case ACTOR_TYPE_MODEL:
    case ACTOR_TYPE_PARTICLE:
    case ACTOR_TYPE_PARTICLE_POOL:
    case ACTOR_TYPE_CALLBACK_DRAW:
        break;
    case ACTOR_TYPE_ANIMATION:
        extraSize = 0x120;
        break;
    case ACTOR_TYPE_SOUND_EMITTER:
        extraSize = GetSfxEmitterExtraDataSize();
        break;
    case ACTOR_TYPE_COURSE_MESH:
    case ACTOR_TYPE_COLLISION_STOP:
    case ACTOR_TYPE_BAKED:
    case ACTOR_TYPE_ANIM_BLEND:
    default:
        return NULL;
    }

    actor = AllocActorSlot(g_scene->actorPool);
    if (actor != NULL) {
        actor->type = type;
        actor->shapeIndex = shapeIndex;

        if (extraSize != 0) {
            void *extra = AllocExtraBuffer(actor, extraSize, 0);
            if (extra != NULL) {
                *(s32 *) extra = 0;
            }
        }

        actor->flags |= ACTOR_FLAG_HIDDEN;

        if (owner != (Actor *) -1 && owner != NULL) {
            PoolActor(owner, actor);
        } else {
            PoolActor(NULL, actor);
        }

        if (type == 8) {
            actor->subtype = 0;
        } else if (type == 5 || type == 6) {
            f32 scale = 0.0f;
            actor->scale.x = scale;
            actor->scale.y = scale;
            actor->scale.z = scale;
            actor->flags |= ACTOR_FLAG_EXTRA_BORROWED;
            actor->subtype = 0;
        }
    }

    return actor;
}

/* The collision tree walks below each visit a node, its descendants
 * (child/next links) and, if withSiblings, its following siblings. */

/**
 * @note Address: 0x800B1588
 * @note Size: 0x450
 * @note Match: 100%
 *
 * Moves each node's position by `offset`. Does not descend below nodes in
 * type 9.
 */
void TranslateCollisionTree(Actor *node, Vec *offset, BOOL withSiblings) {
    AddVecInPlace(&node->pos, offset);
    if (node->type != ACTOR_TYPE_COLLISION_STOP && node->child != NULL) {
        TranslateCollisionTree(node->child, offset, TRUE);
    }
    if (withSiblings && node->next != NULL) {
        TranslateCollisionTree(node->next, offset, TRUE);
    }
}

/**
 * @note Address: 0x800B1094
 * @note Size: 0x4F4
 * @note Match: 100%
 *
 * Rotates each node's basis by `rot` and marks it rotated. Does not
 * descend below nodes in type 9.
 */
void RotateCollisionTree(Actor *node, Mtx rot, BOOL withSiblings) {
    RotateVectors(rot, &node->rot[0], &node->rot[0], 3);
    node->flags |= ACTOR_FLAG_ROTATED;
    if (node->type != ACTOR_TYPE_COLLISION_STOP && node->child != NULL) {
        RotateCollisionTree(node->child, rot, TRUE);
    }
    if (withSiblings && node->next != NULL) {
        RotateCollisionTree(node->next, rot, TRUE);
    }
}

/**
 * @note Address: 0x800B0D84
 * @note Size: 0x310
 * @note Match: 100%
 */
void SetCollisionTreeFlags(Actor *node, u32 flags, BOOL withSiblings) {
    node->flags |= flags;
    if (node->child != NULL) {
        SetCollisionTreeFlags(node->child, flags, TRUE);
    }
    if (withSiblings && node->next != NULL) {
        SetCollisionTreeFlags(node->next, flags, TRUE);
    }
}

/**
 * @note Address: 0x800B0A70
 * @note Size: 0x314
 * @note Match: 100%
 */
void ClearCollisionTreeFlags(Actor *node, u32 flags, BOOL withSiblings) {
    node->flags &= ~flags;
    if (node->child != NULL) {
        ClearCollisionTreeFlags(node->child, flags, TRUE);
    }
    if (withSiblings && node->next != NULL) {
        ClearCollisionTreeFlags(node->next, flags, TRUE);
    }
}

/**
 * @note Address: 0x800B0A2C
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Flags the chain of group nodes (type 2 or 9) above `actor` with
 * `mask`, nearest first. It stops at the first ancestor that is not a group
 * node or that already has every bit of `mask`.
 */
void FlagAncestorGroups(Actor *actor, u32 mask) {
    Actor *node;

    for (node = actor->parent; node != NULL; node = node->parent) {
        s32 state = node->type;

        if (state != 2 && state != 9) {
            return;
        }
        if ((node->flags & mask) == mask) {
            return;
        }
        node->flags |= mask;
    }
}

/**
 * @note Address: 0x800B09FC
 * @note Size: 0x30
 * @note Match: 100%
 *
 * If the parent of `actor` is a group node (type 2 or 9), flags it
 * with 0x01000000.
 */
void FlagParentGroup(Actor *actor) {
    Actor *node = actor->parent;

    if (node != NULL) {
        s32 state = node->type;
        if (state == 2 || state == 9) {
            node->flags |= ACTOR_FLAG_BOUNDS_DIRTY;
        }
    }
}

/**
 * @note Address: 0x800B08E8
 * @note Size: 0x114
 * @note Match: 100%
 *
 * Row 2 is the horizontal part of whichever of the actor's second and third
 * basis rows points less up (so it is never nearly vertical), normalised;
 * row 1 is the world up axis; row 0 is row 1 crossed with row 2; row 3 is
 * (0, 0, 0, 1).
 */
void BuildFacingBasisMtx44(Mtx44 dst, Actor *actor) {
    if (fabsf(actor->rot[1].y) > fabsf(actor->rot[2].y)) {
        dst[2][0] = actor->rot[2].x;
        dst[2][1] = 0.0f;
        dst[2][2] = actor->rot[2].z;
        dst[2][3] = 0.0f;
    } else {
        dst[2][0] = actor->rot[1].x;
        dst[2][1] = 0.0f;
        dst[2][2] = actor->rot[1].z;
    }
    NormalizeVec3((Vec *) dst[2]);
    dst[1][0] = g_unitAxes[1].x;
    dst[1][1] = g_unitAxes[1].y;
    dst[1][2] = g_unitAxes[1].z;
    dst[1][3] = 0.0f;
    dst[3][0] = 0.0f;
    dst[3][1] = 0.0f;
    dst[3][2] = 0.0f;
    dst[3][3] = 1.0f;
    CrossVec((Vec *) dst[1], (Vec *) dst[2], (Vec *) dst[0]);
}
