#ifndef _GAME_ACTOR
#define _GAME_ACTOR

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/**
 * A fixed-size actor slot (0x80 bytes; AllocActorSlot clears each one with
 * `memset(s, 0, 0x80)`). Every actor comes from one shared fixed-size pool
 * (`g_scene->actorPool`): this struct is the part every actor type shares,
 * and per-type data lives behind the `extraData` pointer instead (ActorTree
 * sizes it per type: 0 for most types, 0x120 for ACTOR_TYPE_ANIMATION, 0x84 for ACTOR_TYPE_SOUND_EMITTER
 * via GetSfxEmitterExtraDataSize). `poolBackLink` (+0x0C) and `listNext`
 * (+0x1C) are two different fields, so a freed slot's list linkage never
 * overlaps the allocated back-link.
 */
/*
 * Collision-tree view of the same record:
 *
 * Seen as a node in the level's spatial collision tree (the scene's actor tree),
 * shared by every point-vs-node / sweep-vs-node collision test of the
 * terrain/landing collision system. One struct serves two roles:
 *
 *  (a) tree-traversal node - walked by the collision tree range query
 *      (QueryCollisionTreeRange) and the AABB-merge walk
 *      (MergeAabbTreeRecursive) via `next`/`child`/`type`.
 *  (b) leaf "shape" descriptor - tested by every point/sweep-vs-node
 *      function via `flags`/`shapeIndex`/the AABB extents/`pos`/the
 *      orientation basis/`scale`.
 */
struct Actor;

/* Actor.callback: run before the actor's shape primitives are drawn, with
 * the primitive (`item`); drawing goes ahead when it returns TRUE. */
typedef BOOL (*ActorDrawHook)(struct Actor *node, void *item);

/* Actor::type: what kind of node an actor is. AllocActor accepts 3, 4, 5, 6, 8, 10 and 13;
 * the others are states set on tree nodes elsewhere (0 by the release functions,
 * 2 by LoadPoolNodeTree, 7 by the course-mesh merge, 11 by PrepareLoadedPoolNodes).
 * 1 is never assigned in source; DrawRenderTree tests it, grouped with 8. */
enum ActorType {
    ACTOR_TYPE_NONE = 0,            /* freed / unallocated: AllocActorSlot zero-clears the slot, ReleaseActor sets this */
    ACTOR_TYPE_BRANCH = 2,          /* a collision-tree branch: its child list is valid */
    ACTOR_TYPE_SHAPE = 3,           /* a node drawn from a shape-table model (DrawShapeNode), with no actor code yet: giving it one (InitCtxSubtypeAndAllocExtraData) makes it ANIM_BLEND */
    ACTOR_TYPE_MODEL = 4,     /* a model drawn from a render slot (ModelExtraData) */
    ACTOR_TYPE_PARTICLE = 5,        /* a particle node carrying up to four particle tasks */
    ACTOR_TYPE_PARTICLE_POOL = 6,   /* allocated like ACTOR_TYPE_PARTICLE (position floats zeroed) */
    ACTOR_TYPE_COURSE_MESH = 7,     /* the course's static geometry, baked into one mesh: one per course
                                     * load, the course's first static node repurposed to carry the mesh
                                     * (a CourseMesh in extraData, also scene->courseMesh - every static
                                     * shape merged into one mesh by LoadStateScene). Drawn via
                                     * DrawCourseMesh, collision via the CourseMesh find/push probes; the
                                     * other merged statics keep ACTOR_TYPE_SHAPE and are freed, their geometry
                                     * living on in the mesh. Released via FreeCourseMesh */
    ACTOR_TYPE_ANIMATION = 8,          /* an animation node (AnimationNodeState) */
    ACTOR_TYPE_COLLISION_STOP = 9,  /* tree traversal does not descend below it */
    ACTOR_TYPE_CALLBACK_DRAW = 10,  /* drawn through a callback (DrawNumberPopup) */
    ACTOR_TYPE_TRIGGER = 11,        /* an event trigger volume: a box shape node flagged ACTOR_FLAG_TRIGGER, converted by PrepareLoadedPoolNodes; ticked by CheckObjectTrigger, which starts its event when the frog is inside */
    ACTOR_TYPE_ANIM_BLEND = 12,     /* extra data starts with an AnimBlendState */
    ACTOR_TYPE_SOUND_EMITTER = 13   /* a positioned sound emitter (SfxEmitterExtraData) */
};

/* Actor.drawKind: which draw callbacks a node's primitives go to
 * (g_nodeItemDrawFns for shapes, g_nodeHandleDrawFns for nodes drawn from
 * their own vertices). */
typedef enum DrawKind {
    DRAW_KIND_DEFAULT = 0,         /* DrawShapePrimitive */
    DRAW_KIND_BUBBLE_GHOST = 1,    /* DrawBubbleGhost (a shape would get DrawPulledShapePrimitive) */
    DRAW_KIND_DENTED = 2,          /* DrawDentedShapePrimitive (Slimy, water splash); from vertices, DrawShapePrimitiveWithVerticesBlended */
    DRAW_KIND_FLY_SPRITE = 3,      /* DrawFlySprite */
    DRAW_KIND_WEIGHT_BLENDED = 4,  /* DrawWeightBlendedActor */
    DRAW_KIND_JITTERED = 5,        /* DrawJitteredShapePrimitive (electric ball) */
    DRAW_KIND_SHIMMER = 6,         /* DrawShimmerShapePrimitive */
    DRAW_KIND_CLOUD_ELECTRICITY = 7, /* DrawShapePrimitiveListed: the AnimationCallback's texture (SpawnCloudElectricity) */
    DRAW_KIND_LIGHTNING_BOLT = 8,  /* DrawLightningBolt */
    DRAW_KIND_BONUS_BUBBLE = 9,    /* DrawBonusBubble */
    DRAW_KIND_BILLBOARD = 10,      /* DrawBillboardNodePrimitive (tower bonus bubbles) */
    DRAW_KIND_QUAD_BATCH = 12,     /* DrawQuadBatchNode */
    DRAW_KIND_BALLOON_STRING = 13, /* DrawBalloonString */
    DRAW_KIND_DOUBLE_SPIN = 14,    /* DrawDoubleSpinShape */
    DRAW_KIND_EXPLOSION = 15       /* DrawExplosion */
} DrawKind;

typedef struct Actor {
    struct Actor *parent;     /* 0x00 - owning node, NULL at the root (LoadPoolNodeTree); a child's position is offset by it (QueueCallbackNodeDraw) */
    struct Actor *next;       /* 0x04 - sibling/walk-next link: CollectAabbNodesAlongClippedSegment walks it, QueryCollisionTreeRange follows the tree's sibling chain */
    struct Actor *child;      /* 0x08 - first-child link of a "branch" tree node (QueryCollisionTreeRange, type == 2) */
    struct ActorPool *poolBackLink;       /* 0x0C - owning pool back-link, set to `pool` on alloc (AllocActorSlot (game/ActorPool.c)) - NOT the free-list link, see listNext at +0x1C */
    u32 flags;                /* 0x10 - flag bits, see ACTOR_FLAG_*; low 2 bits identify shape-kind (0/1 = box/quad-footprint, 2 = sphere, 3 = capsule) */
    u16 shapeIndex;           /* 0x14 - the actor's scene shape-table index (g_scene->shapeTable,
                               * 8-byte entries): its model for render-slot actors, and the id
                               * GetSceneTextureId, AppendTextureKeyframe and AppendAnimationFrame
                               * take. Marker actors keep a marker kind here instead (InitSpinSwitch,
                               * g_aimArcBuffer). -1 from AllocActor callers */
    u8 type;                /* 0x16 - actor node kind, see ActorType (0 = freed slot) */
    u8 subtype;               /* 0x17 - 0xFF sentinel default (AllocActorSlot), cleared/overwritten per-type by AllocActor/InitWorldHubState */
    s16 eventIndex;         /* 0x18 - actor-event script index, negative for none (ACTOR_FLAG_HAS_EVENT) */
    /* 0x1A: two bit views of the same word - per-byte, or packed render-slot/draw-kind.
     * Most actor init code sets the draw kind through the byte view. */
    union {
        struct {
            u8 pad1A;
            u8 pad1B : 2;
            u8 drawKindByte : 6; /* 0x1B low six bits: drawKind, written as a byte (cleared on a copy, SpawnMammothEvent) */
        };
        struct {
            u16 actorSlot : 10; /* 0x1A - 1-based g_actorTable slot (LoadPoolNodeTree) */
            u16 drawKind : 6;    /* a DrawKind: selects the node's draw callbacks (DrawShapeNode, DrawDepthSortedDraws) */
        };
    };
    struct Actor *listNext;   /* 0x1C - a list link apart from the tree's `next`: while the slot is
                               * free it chains the pool's free list (ActorPool.freeList); while
                               * allocated, collision queries (FindNearestSteppableNodeY,
                               * ResolveActorSweepCollision, CollectAabbNodesAlongClippedSegment,
                               * QueryCollisionTreeRange) chain their result list through it */
    Vec extentMin;            /* 0x20 - local-space AABB min (TestVerticalProbeVsActor/ResolveSweepVsCapsuleNode/CollectAabbNodesAlongClippedSegment/TestPointVsActor; filled from the shape's own bounds by AllocActorFromKey's 3-word block store) */
    Vec extentMax;            /* 0x2C - local-space AABB max */
    Vec pos;                    /* 0x38 - world-space position Vec3 */
    /* Orientation rotation (ACTOR_FLAG_ROTATED), as basis rows or as a 3x3
     * matrix. rot[2] is the facing direction walkers move along,
     * rot[0] = rot[1] x rot[2]; AllocActorSlot defaults it to identity.
     * BuildNodeWorldToLocalMtx builds a world-to-local matrix as its transpose. */
    union {
        Mtx33 rotMtx;           /* 0x44: the rows as a 3x3 matrix (Mtx44ToMtx33, Mtx33ToMtx44Alt) */
        Vec rot[3];             /* 0x44..0x64 - rotation basis rows */
    };
    union {
        struct {
            Vec scale;          /* 0x68 - scale, AllocActorSlot defaults to (1,1,1), AllocActor overrides for types 5/6; BuildNodeWorldToLocalMtx applies it when ACTOR_FLAG_SCALED */
#ifdef KERO_PORT_64BIT
            u8 pad64[12]; /* keeps extraData sharing particleTasks[3]'s slot */
#endif
            void *extraData;    /* 0x74 - per-type-sized polymorphic sub-object, see the struct-level comment above */
        };
        void *particleTasks[4]; /* 0x68 - a particle node's (ACTOR_TYPE_PARTICLE) tasks, in place of scale and extraData */
    };
    ActorDrawHook callback;     /* 0x78 */
    u8 unused[4];
} Actor;

/* Flag bits of Actor.flags */
#define ACTOR_FLAG_SHAPE_KIND_MASK 0x00000003 /* 0/1=box, 2=sphere, 3=capsule (TestVerticalProbeVsActor etc.) */
#define ACTOR_FLAG_SOLID 0x00000004 /* walkers collide with it: TestPointVsActor candidates, pushed out of by
                                     * PushSweepEndOutOfNode; gadgets clear it while they hold or launch the player */
#define ACTOR_FLAG_TABLE_ENTRY 0x00000008 /* taken out of the collision tree onto Scene.detachedTableNodes (DetachFlaggedSceneNodes); the sweep queries skip it */
#define ACTOR_FLAG_TRIGGER 0x00000010 /* level data: this box shape node is an event trigger volume; PrepareLoadedPoolNodes makes it ACTOR_TYPE_TRIGGER (the hole's cup trigger is one). The exporter also sets it on course mesh pieces, which LoadStateScene merges into the course mesh before PrepareLoadedPoolNodes sees them */
#define ACTOR_FLAG_NO_FADE 0x00000020 /* never faded when it blocks the camera's view of the focus (DrawShapeNode); set on the gadgets */
#define ACTOR_FLAG_HIDDEN 0x00000040 /* not drawn: every draw path of DrawRenderTree/DrawTransformedSubtree skips it */
#define ACTOR_FLAG_FACE 0x00000080 /* face/polygon candidate, not a primitive shape (ResolveActorSweepCollision/TestPointVsActor) */
#define ACTOR_FLAG_STEPPABLE 0x00000100 /* "step up onto this instead of colliding" (ResolveSweepVsCapsuleNode/ResolveActorSweepCollision) */
#define ACTOR_FLAG_NO_CALLBACK 0x00000200 /* a branch or leaf node (types 2 and 4) whose code callback is skipped (TickCollisionTreeSiblings) */
#define ACTOR_FLAG_CEILING_ONLY 0x00000400 /* a collision node that only counts as a ceiling in FindSurfacesAboveAndBelow */
#define ACTOR_FLAG_LIQUID 0x00000800 /* a liquid surface (water or lava) the frog swims in: FindSurfacesAboveAndBelow tracks it apart from the floor and ceiling, and DetachFlaggedSceneNodes keeps these nodes in their own list */
#define ACTOR_FLAG_LAVA 0x00001000 /* a liquid that is lava: the frog bounces off it (lavaBounces) unless it is lava-proof or Insta-Ice is active */
#define ACTOR_FLAG_TRIGGER_STANDING 0x00002000 /* an event trigger that fires only while the frog stands in it (MOVEMENT_POSE_RESTING),
                                                * not as it passes through (CheckObjectTrigger) */
#define ACTOR_FLAG_TRIGGER_FIRED 0x00004000 /* the trigger fired and waits for the frog to leave (CheckObjectTrigger) */
#define ACTOR_FLAG_SHADOW 0x00020000 /* casts a blob shadow: queued for QueueActorShadow once drawn */
#define ACTOR_FLAG_DEFER_DRAW 0x00040000 /* particle node drawn late (DeferNode) instead of queued at once */
#define ACTOR_FLAG_FLICKER 0x00080000 /* a billboard number that flickers and draws its sparkle slot (BonusBubble) */
#define ACTOR_FLAG_DYNAMIC 0x00100000 /* set when an actor is spawned or shown at run time; MergeAabbTreeRecursive
                                       * leaves such nodes out of the static bounds (with DISABLED/HIDDEN) */
#define ACTOR_FLAG_NOT_WALL 0x00200000 /* only set from level data: a solid node the walker's
                                        * wall handling skips - no push-out, no side probe */
#define ACTOR_FLAG_HIT_MARK 0x00400000 /* set on the winning node after a sweep resolve (ResolveActorSweepCollision);
                                        * cleared as a "visited" mark during a collision tree collect (QueryCollisionTreeRange) */
#define ACTOR_FLAG_HAS_EVENT 0x00800000 /* eventIndex is valid (LoadPoolNodeTree); gates the event dispatch in EatFly */
#define ACTOR_FLAG_BOUNDS_DIRTY 0x01000000 /* on a branch: a child moved, so TickCollisionTreeSiblings rebuilds its
                                            * bounds (FlagParentGroup sets it) */
#define ACTOR_FLAG_UNUSED_2000000 0x02000000 /* only SpawnMeshParticleBurstActor sets it; no code, script or level data reads it */
#define ACTOR_FLAG_ANIM_BLEND 0x04000000 /* drawn with DrawAnimBlendShapeNode instead of DrawShapeNode */
#define ACTOR_FLAG_ROTATED 0x08000000 /* has a non-identity orientation basis - BuildNodeWorldToLocalMtx/CollectAabbNodesAlongClippedSegment */
#define ACTOR_FLAG_SCALED 0x10000000 /* has a non-uniform-identity `scale` - BuildNodeWorldToLocalMtx (applies 1/scale)/BuildNodeLocalToWorldMtx (game/ModelNodeDraw.c) (applies scale directly)/BuildNodeWorldAabbCorners (game/ActorPool.c) */
#define ACTOR_FLAG_DISABLED 0x20000000 /* skip during collision tree traversal (QueryCollisionTreeRange) */
#define ACTOR_FLAG_HIDDEN_TREE 0x40000000 /* DrawRenderTree skips the node and everything under it */
#define ACTOR_FLAG_EXTRA_BORROWED 0x80000000 /* extraData points into memory the node doesn't own: releasing the node or reallocating its extra data doesn't free it */

/* A solid node the walker treats as a wall: not steppable, not flagged NOT_WALL. */
#define ACTOR_IS_WALL(flags)     (((flags) & (ACTOR_FLAG_SOLID | ACTOR_FLAG_STEPPABLE | ACTOR_FLAG_NOT_WALL)) == ACTOR_FLAG_SOLID)
/* A solid node the walker side-probes: not flagged NOT_WALL (steppable or not). */
#define ACTOR_IS_PROBED_SOLID(flags) (((flags) & (ACTOR_FLAG_SOLID | ACTOR_FLAG_NOT_WALL)) == ACTOR_FLAG_SOLID)

#endif
