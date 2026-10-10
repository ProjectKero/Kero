#ifndef _GAME_ACTOR
#define _GAME_ACTOR

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/**
 * Real fixed-size actor slot (0x80 bytes, confirmed ground truth via
 * game/AllocActorSlot.c's own `memset(s, 0, 0x80)` and its `<<7`
 * pool-stride bump-allocation math). Every actor comes from one shared
 * fixed-size pool (`g_scene->actorPool`) - this struct is the
 * common part every actor type shares; per-type polymorphic data lives
 * behind the `extraData` pointer instead (see ActorTree's own
 * per-type `extraSize` dispatch - 0 for most types, a fixed 0x120 for
 * type 8, a dynamic 0x84 for type 13 via GetSfxEmitterExtraDataSize.c -
 * confirming extraData is a genuinely per-type-sized, not fixed-layout,
 * allocation, not a struct field this header can enumerate). Several
 * offsets below (unk08/unk18/vecA/vecB) are real - repeatedly
 * read/written the same way across independent files - but their
 * semantic meaning isn't independently confirmed yet; the `pad`
 * ranges have no confirmed accessor found yet at all. `poolBackLink`
 * (+0x0C) and `freeListNext` (+0x1C) are two DIFFERENT fields, not one
 * dual-purpose one - AllocActorSlot.c reads/writes them at disjoint
 * offsets, so a freed slot's list linkage never overlaps the allocated
 * back-link. IMPORTANT: converting a raw offset-cast call site to real
 * struct-field access is not always codegen-neutral even when the
 * field identity is 100% correct - always verify each conversion with
 * a fresh rawdiff. If it regresses, don't just give up and revert to
 * raw casts - dig into the actual instruction diff first
 * (`elfutil.py diff ... --full`) to find the real cause; it is
 * sometimes fixable. Confirmed real case: SetSlotVec3Field's
 * SpawnSalamanderController regressed from TRUE 100% to 47 real diffs
 * when first converted via an added `Actor *parent = (Actor *) arg;`
 * local - the instruction diff showed retail keeping `parent` in r30/
 * `child` in r31 while the extra-local version swapped them. Declaring
 * the PARAMETER ITSELF as `Actor *` (not an internal cast-local)
 * reproduced retail's exact register assignment - TRUE 100%, no revert
 * needed. When a struct-typed local vs. a struct-typed PARAMETER
 * produces different codegen, prefer retyping the parameter directly.
 * When retyping a function to take `Actor *` directly, update every
 * call site to cast its argument to `(Actor *)` explicitly - never rely
 * on an implicit `void *` -> `Actor *` conversion (whether via a bare
 * `(void *)` cast or no cast at all).
 */
/*
 * Collision-tree view of the same record:
 *
 * Seen as a node in the level's spatial collision tree (BSP/octree-style),
 * shared by every point-vs-node / sweep-vs-node collision test in the
 * cluster around 0x800B2000-0x800B7900 - the terrain/landing collision
 * system for the game's core bottle-cap-throw mechanic. One struct
 * services two roles this cluster's own functions exercise:
 *
 *  (a) tree-traversal node - walked by the octree range query
 *      (QueryCollisionTreeRange) and the AABB-merge walk (MergeAabbTreeRecursive, just outside
 *      this cluster's own scope) via `next`/`child`/`treeState`.
 *  (b) leaf "shape" descriptor - tested by every point/sweep-vs-node
 *      function in this cluster via `flags`/`shapeIndex`/the AABB
 *      extents/`pos`/the orientation basis/`scale`.
 *
 * Field offsets are confirmed via full instruction cross-check against
 * ground-truth disasm across many call sites (see each field's own
 * comment for the confirming function(s)); real field NAMES beyond
 * these offsets are unconfirmed (no source leak available for this
 * game-specific struct), matching this project's "Maybe"-naming
 * standard for descriptive-but-unproven names.
 *
 * NOTE on a real apparent conflict: MergeAabbTreeRecursive.c/ResolveNodeAabb.c (just
 * outside this cluster's own assigned scope) label the extentMin/
 * extentMax pair the OPPOSITE way (calling +0x20 "max" and +0x2c "min")
 * from the convention used below. The convention below (min=+0x20...,
 * max=+0x2c...) is the one actually exercised by the majority of this
 * cluster's own math - e.g. ResolveSweepVsCapsuleNode's heightBot/heightTop directly
 * alias +0x24/+0x30 as the node's own vertical min/max band, and
 * CollectAabbNodesAlongClippedSegment/TestPointVsActor/TestVerticalProbeVsActor all build "top face"/AABB corners
 * the same way. Most likely just a doc-comment mixup in that earlier,
 * out-of-scope pass - not independently re-verified/fixed there.
 */
struct Actor;

/* Actor.callback: run before the actor's shape primitives are drawn, with
 * the primitive (`item`); drawing goes ahead when it returns TRUE. */
typedef BOOL (*ActorDrawHook)(struct Actor *node, void *item);

/* Actor::type / treeState: what kind of node an actor is. AllocActor accepts 3, 4, 5, 6, 8, 10 and 13;
 * the others are states set on tree nodes elsewhere. */
enum ActorType {
    ACTOR_TYPE_BRANCH = 2,          /* a collision-tree branch: its child list is valid */
    ACTOR_TYPE_CODED = 3,           /* a gameplay object driven by an actor code (subtype) */
    ACTOR_TYPE_RENDER_SLOT = 4,     /* a model drawn from a render slot (RenderSlotExtraData) */
    ACTOR_TYPE_PARTICLE = 5,        /* a particle node carrying up to four particle tasks */
    ACTOR_TYPE_PARTICLE_POOL = 6,   /* allocated like type 5 (position floats zeroed) */
    ACTOR_TYPE_MOTION = 8,          /* a motion node (MotionNodeState) */
    ACTOR_TYPE_COLLISION_STOP = 9,  /* tree traversal does not descend below it */
    ACTOR_TYPE_CALLBACK_DRAW = 10,  /* drawn through a callback (DrawNumberPopup) */
    ACTOR_TYPE_ANIM_BLEND = 12,     /* extra data starts with an AnimBlendState */
    ACTOR_TYPE_SOUND_EMITTER = 13   /* a positioned sound emitter (SfxEmitterExtraData) */
};

typedef struct Actor {
    struct Actor *parent;     /* 0x00 - owning node, NULL at the root (LoadPoolNodeTree); a child's position is offset by it (QueueCallbackNodeDraw) */
    struct Actor *next;       /* 0x04 - sibling/walk-next link: CollectAabbNodesAlongClippedSegment walks it, QueryCollisionTreeRange follows the octree sibling chain */
    union {
        struct Actor *child;  /* 0x08 - first-child link of a "branch" tree node (QueryCollisionTreeRange, treeState == 2) */
        s32 unk08;            /* 0x08 - forwarded as an opaque VM result word at its one confirmed read site (KeroNatives_800295B8's OpExtraDataField0x8) - that site does no arithmetic/comparison on it, so it does NOT rule out a pointer interpretation; real type still open, see BindTextureFromNestedActorExtraDataField0x32_1's own actor+8 dereference */
    };
    void *poolBackLink;       /* 0x0C - owning pool back-link, set to `pool` on alloc (AllocActorSlot.c) - NOT the free-list link, see freeListNext at +0x1C */
    u32 flags;                /* 0x10 - flag bits, see ACTOR_FLAG_*; low 2 bits ALSO double as a per-node shape-kind selector (0/1 = box/quad-footprint, 2 = sphere, 3 = capsule) wherever a function masks flags&3 */
    union {
        u16 param2;           /* 0x14 - AllocActor's own `param2` argument, stored verbatim */
        u16 shapeIndex;       /* 0x14 - index into g_scene->0x4c's 8-byte-stride shape table (TestVerticalProbeVsActor/ResolveSweepVsCapsuleNode/TestPointVsActor and others agree on this convention) */
    };
    union {
        u8 type;              /* 0x16 - actor type (3-13), set by AllocActor */
        u8 treeState;         /* 0x16 - octree/BSP traversal state byte: QueryCollisionTreeRange tests `== 2` for "branch" (child list is valid); MergeAabbTreeRecursive dispatches {2,3,8} */
    };
    u8 subtype;               /* 0x17 - 0xFF sentinel default (AllocActorSlot), cleared/overwritten per-type by AllocActor/CourseSelectStateInit */
    union {
        s16 unk18;            /* 0x18 - template-derived signed value; >=0 sets flag bit 0x00800000 */
        s16 eventIndex;       /* 0x18 - actor-event script index, negative for none (ACTOR_FLAG_HAS_EVENT) */
    };
    union {
        u16 renderSlotBits;     /* 0x1A - bits 6-13 pack a render-slot index (`& ~0x3fc0` / `(slot<<6) & 0x3fc0`) */
        struct {
            u8 unk1A;
            u8 unk1B_hi : 2;
            u8 unk1B_lo : 6;    /* 0x1B low six bits - cleared on a copy (SpawnActorCopy) */
        };
        struct {
            u16 renderSlot : 10; /* 0x1A - 1-based g_actorTable slot (LoadPoolNodeTree) */
            u16 drawKind : 6;    /* selects the node's draw callbacks (DrawModelNodes, DrawDepthSortedDraws) */
        };
    };
    union {
        void *freeListNext;     /* 0x1C - while freed, links to the next free slot (pool's own +0xC head walks this chain); meaning while allocated unconfirmed */
        struct Actor *resultNext; /* 0x1C - result-list splice link, DISTINCT from `next`: FindNearestSteppableNodeY/ResolveActorSweepCollision/CollectAabbNodesAlongClippedSegment/QueryCollisionTreeRange walk and write a query RESULT list through it while `next` stays the tree's own sibling link */
    };
    union {
        Vec vecA;               /* 0x20 - real Vec3 (confirmed via AllocActorFromKey's own 3-word block store) */
        Vec extentMin;          /* 0x20 - local-space AABB min (TestVerticalProbeVsActor/ResolveSweepVsCapsuleNode/CollectAabbNodesAlongClippedSegment/TestPointVsActor) */
    };
    union {
        Vec vecB;               /* 0x2C - real Vec3, same confirmation source as vecA */
        Vec extentMax;          /* 0x2C - local-space AABB max */
    };
    Vec pos;                    /* 0x38 - world-space position Vec3 */
    union {
        Mtx33 rotMtx;           /* 0x44: the same nine floats as a 3x3 matrix (Mtx44ToMtx33, Mtx33ToMtx44Alt) */
        Vec rot[3];             /* 0x44..0x64 - rotation basis rows; rot[2] is the facing direction walkers move along, rot[0] = rot[1] x rot[2]; AllocActorSlot defaults it to identity */
        struct {
            Vec basisRow0;      /* 0x44 - orientation basis, row 0 (BuildNodeWorldToLocalMtx builds a world-to-local matrix as its TRANSPOSE, gated by flags&0x08000000) */
            Vec basisRow1;      /* 0x50 */
            Vec basisRow2;      /* 0x5C */
        };
    };
    union {
        struct {
            Vec scale;          /* 0x68 - scale, AllocActorSlot defaults to (1,1,1), AllocActor overrides for types 5/6; BuildNodeWorldToLocalMtx applies it when flags&0x10000000 */
            void *extraData;    /* 0x74 - per-type-sized polymorphic sub-object, see the struct-level comment above */
        };
        struct ParticleTask *particleTasks[4]; /* 0x68 - a particle node's (treeState 5) tasks, in place of scale and extraData */
    };
    ActorDrawHook callback;     /* 0x78 */
    u8 pad7c[4];                /* 0x7C - real total size is 0x80, no confirmed accessor for this tail yet */
} Actor;

/* Flag bits of Actor.flags (grep-confirmed; see each bearer function's own doc comment for the confirming disasm) */
#define ACTOR_FLAG_SHAPE_KIND_MASK 0x00000003 /* 0/1=box, 2=sphere, 3=capsule (TestVerticalProbeVsActor etc.) */
#define ACTOR_FLAG_SOLID 0x00000004 /* walkers collide with it: TestPointVsActor candidates, pushed out of by
                                   * PushSweepEndOutOfNode; gadgets clear it while they hold or launch the player */
#define ACTOR_FLAG_TABLE_ENTRY 0x00000008 /* has an array-table entry chain (ResolveActorSweepCollision) */
#define ACTOR_FLAG_ARRAY_TABLE 0x00000020 /* per-entry: participates in the array-table walk (TestPointVsActor) */
#define ACTOR_FLAG_HIDDEN 0x00000040 /* not drawn: every draw path of DrawRenderTree/DrawTransformedSubtree skips it */
#define ACTOR_FLAG_FACE 0x00000080 /* face/polygon candidate, not a primitive shape (ResolveActorSweepCollision/TestPointVsActor) */
#define ACTOR_FLAG_STEPPABLE 0x00000100 /* "step up onto this instead of colliding" (ResolveSweepVsCapsuleNode/ResolveActorSweepCollision) */
#define ACTOR_FLAG_TRIGGER_STANDING 0x00002000 /* an event trigger that fires only while the frog stands in it (pose 6),
                                                * not as it passes through (CheckObjectTrigger) */
#define ACTOR_FLAG_TRIGGER_FIRED 0x00004000 /* the trigger fired and waits for the frog to leave (CheckObjectTrigger) */
#define ACTOR_FLAG_MARKER 0x00020000 /* casts a ground marker: queued for QueueActorMarkerNode once drawn */
#define ACTOR_FLAG_DEFER_DRAW 0x00040000 /* particle node drawn late (DeferNode) instead of queued at once */
#define ACTOR_FLAG_DYNAMIC 0x00100000 /* set when an actor is spawned or shown at run time; MergeAabbTreeRecursive
                                     * leaves such nodes out of the static bounds (with DISABLED/HIDDEN) */
#define ACTOR_FLAG_NOT_WALL 0x00200000 /* from the level data (no code sets it): a solid node the walker's
                                      * wall handling skips - no push-out, no side probe */
#define ACTOR_FLAG_HIT_MARK 0x00400000 /* set on the winning node after a sweep resolve (ResolveActorSweepCollision);
                                                  * cleared as a "visited" mark during an octree collect (QueryCollisionTreeRange) */
#define ACTOR_FLAG_HAS_EVENT 0x00800000 /* eventIndex is valid (LoadPoolNodeTree); gates the event dispatch in EatFly */
#define ACTOR_FLAG_BOUNDS_DIRTY 0x01000000 /* on a branch: a child moved, so TickCollisionTreeSiblings rebuilds its
                                          * bounds (FlagParentGroup sets it) */
#define ACTOR_FLAG_ANIM_BLEND 0x04000000 /* drawn with DrawAnimBlendShapeNode instead of DrawShapeNode */
#define ACTOR_FLAG_ROTATED 0x08000000 /* has a non-identity orientation basis - BuildNodeWorldToLocalMtx/CollectAabbNodesAlongClippedSegment */
#define ACTOR_FLAG_SCALED 0x10000000 /* has a non-uniform-identity `scale` - BuildNodeWorldToLocalMtx (applies 1/scale)/game/BuildNodeLocalToWorldMtx.c (applies scale directly)/game/BuildNodeWorldAabbCorners.c */
#define ACTOR_FLAG_DISABLED 0x20000000 /* skip during octree traversal (QueryCollisionTreeRange) */
#define ACTOR_FLAG_HIDDEN_TREE 0x40000000 /* DrawRenderTree skips the node and everything under it */

/* A solid node the walker treats as a wall: not steppable, not flagged NOT_WALL. */
#define ACTOR_IS_WALL(flags)     (((flags) & (ACTOR_FLAG_SOLID | ACTOR_FLAG_STEPPABLE | ACTOR_FLAG_NOT_WALL)) == ACTOR_FLAG_SOLID)
/* A solid node the walker side-probes: not flagged NOT_WALL (steppable or not). */
#define ACTOR_IS_PROBED_SOLID(flags) (((flags) & (ACTOR_FLAG_SOLID | ACTOR_FLAG_NOT_WALL)) == ACTOR_FLAG_SOLID)

#endif
