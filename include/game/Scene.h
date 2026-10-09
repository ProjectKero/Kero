#ifndef GAME_SCENE_H
#define GAME_SCENE_H

#include <dolphin/types.h>
#include "game/RenderSlotKeyTable.h"
#include "game/InsertRenderSlotKeyRecordFast.h"
#include "game/InsertRenderSlotKeyRecordSlow.h"
#include "game/LookupRenderSlotKeyRecordFast.h"
#include "game/LookupRenderSlotKeyRecordSlow.h"
#include "game/ResetRenderSlotLookupTable.h"
#include "game/TexObjCache.h"
#include "game/ActorMarkerQueue.h"
#include "game/AllocActorMarkerQueue.h"
#include "game/ClearActorMarkerQueue.h"
#include "game/QueueActorMarkerNode.h"
#include "game/ResetActorMarkerQueue.h"
#include <dolphin/mtx.h>
#include "game/KeroVM.h"
#include "game/AlignedMtx44.h"
#include "game/Actor.h"
#include "game/ActorPool.h"
#include "game/SetActorPoolShapeTable.h"
#include "game/PlaneOutcode.h"
#include "game/SkyDome.h"
#include "game/ShapeRecord.h"
#include "game/SceneLight.h"

/* The global scene singleton (`g_scene`, allocated once by
 * game/InitScene.c and torn down/reset by
 * game/ResetScene.c - both files' own ground-truth-disasm
 * comments are this struct's primary evidence source, cross-checked
 * against every one of the 160+ other src/game/ files that touch this
 * global via a raw offset cast). Total size 0xEF0 bytes, confirmed
 * exactly by InitScene's own `Z_Malloc(0xEF0)` call AND by
 * the header (0x70 bytes) + 4*sizeof(SceneView) (4*0x3A0 =
 * 0xE80) arithmetic both landing on the same total.
 *
 * Field-by-field evidence (see each field's own comment for the specific
 * confirming file(s)); genuinely unconfirmed gaps are named `padN`.
 *
 * NAMING CONFLICT NOTE (resolved): an earlier pass mis-identified +0x10
 * as a "collision tree root" root pointer, based on it being passed to
 * QueryCollisionTreeRange by a handful of collision-adjacent files
 * (AllocActorFromKey.c/FindNearestSteppableNodeY.c/
 * InitActorFromTemplate.c/ResolveActorSweepCollision.c). That is
 * wrong - include/game/PoolNodeList.h's own disasm-confirmed comment
 * (double-indirection via the separate g_poolNodeListHead global) proves
 * +0x10 is really the intrusive owner/next-sibling/child-head Actor list
 * root (the same list game/ActorTree.c links new actors onto and
 * game/ReleaseActorPoolNode.c unlinks them from) - PoolNodeList.h's
 * comment is the most disasm-grounded source and wins. Kept as
 * `poolNodeListHead` below; every call site that merely PASSES this
 * pointer onward to a collision-tree-shaped API is doing so because the
 * root Actor list and the collision query happen to share a compatible
 * node shape at this offset, not because +0x10 is itself a distinct
 * collision-tree structure.
 */
/* A view's camera parameters; DrawReflectedSceneFrame saves and restores
 * them around its draw. */
typedef struct SceneCamera {
    Vec eye;         /* +0x00 */
    union {
        struct {
            Vec right;   /* +0x0C: up x forward */
            Vec up;      /* +0x18 */
            Vec forward; /* +0x24 */
        };
        Mtx33 basis;     /* +0x0C: the three axes as rows */
    };
} SceneCamera;

/* The segment from the eye to the scene's focus node (the player); model
 * shapes in the way of it are drawn see-through (ClipFocusSegmentToBox). */
typedef struct SceneViewFocus {
    Vec dir;     /* +0x00: eye -> focus node's box centre */
    u8 pad0C[4];
    Vec eye;     /* +0x10: the eye position `dir` was taken from */
    u8 pad1C[4];
    Plane plane; /* +0x20: faces the eye just past the box centre */
} SceneViewFocus;

typedef struct SceneView {
    /* 0x3A0-byte render/UI viewport widget, set up by the shared sequence
     * in game/SceneCamera.h; only the fields below
     * are individually confirmed. */
    SceneCamera camera;      /* +0x000 */
    Plane planes[6];         /* +0x030: view clip planes */
    Mtx44 viewMtx;           /* +0x090: built from `camera` (BuildCameraViewMtx) */
    AlignedMtx44 modelMtx;   /* +0x0D0: node matrices are built here before drawing */
    AlignedMtx44 modelViewMtx; /* +0x110: modelMtx concatenated with viewMtx */
    struct Actor *lastDrawnNode; /* +0x150: whose matrix is loaded in `modelMtx` */
    struct DepthSortedDrawList *drawStream; /* +0x154: this frame's depth-sorted draws */
    u16 viewportWidth;       /* +0x158 */
    u16 viewportHeight;      /* +0x15A */
    u16 scaledWidth;         /* +0x15C */
    u16 scaledHeight;        /* +0x15E */
    f32 aspect;              /* +0x160: projection width / height */
    f32 fovY;                /* +0x164: vertical field of view, radians */
    f32 nearZ;               /* +0x168 */
    f32 farZ;                /* +0x16C */
    u32 zMin;                /* +0x170: depth range, 0 to 0xFFFFFF */
    u32 zMax;                /* +0x174 */
    u8 pad178[0x180 - 0x178];
    Plane cameraPlanes[6];   /* +0x180: the view frustum in camera space
                              * (left, top, right, bottom, near, far) */
    s32 focusActive;         /* +0x1E0: set once `focus` is filled */
    u32 unk1E4;              /* +0x1E4: bit 0 set: translucent primitives of
                              * render slots draw straight away, unsorted */
    u8 pad1E8[0x1F0 - 0x1E8];
    SceneViewFocus focus;    /* +0x1F0 */
    u8 pad220[0x270 - 0x220];
    Mtx44 projMtx;           /* +0x270 */
    u8 pad2B0[0x2F0 - 0x2B0];
    u8 status;       /* +0x2F0: cleared on every widget by ResetScene */
    u8 unk2F1;       /* +0x2F1: cleared by OrbitSceneViewCamera */
    u16 field0x2F2;  /* +0x2F2: set to 0xFFFF by ActivateSceneView when the widget is activated */
    Vec targetOffset;        /* +0x2F4: added to the followed actor's position */
    struct Actor *followTarget; /* +0x300 */
    Vec lookTarget;          /* +0x304: where the camera points */
    Vec lookTargetStart;     /* +0x310: lookTarget when the follow began */
    Vec lookGoal;            /* +0x31C: status 3 eases lookTarget toward this */
    Vec eyeGoal;             /* +0x328: where the eye is headed; the aim-input steps put it
                              * on the aim line, at its current distance and height */
    /* The orbit/follow camera's tuning (ResetSceneViewOrbit sets defaults): */
    f32 goalPitch;           /* +0x334: radians, pitch eases toward it */
    f32 pitch;               /* +0x338 */
    f32 goalDistance;        /* +0x33C: distance eases toward it */
    f32 distance;            /* +0x340: from the eye to the followed point */
    f32 savedDistance;       /* +0x344: distance as of the last unobstructed step */
    f32 springStiffness;     /* +0x348: pull of the eye toward `distance` */
    f32 springDamping;       /* +0x34C */
    union {
    struct {
        Vec unk350;              /* +0x350: with status 3, kept on the aim line likewise */
        union {
            struct {
                union {
                    Vec eyeStart;    /* +0x35C: status 14 (a transition) blends from this eye */
                    Vec sideAxis;    /* status 10 makes the camera's up vector perpendicular to it */
                };
                u8 pad368[8];
                union {
                    Quaternion startRot; /* +0x370: and from this orientation */
                    f32 sideDistance;    /* status 7 puts the eye this far along sideAxis */
                };
            };
            struct {                 /* status 3, the chase of a thrown arc (StartArcChaseCamera) */
                Vec arcDir;          /* +0x35C: the arc's launch heading */
                f32 arcApexTime;     /* +0x368: seconds from launch to the arc's apex */
                f32 arcRise;         /* +0x36C */
                f32 arcDistance;     /* +0x370: from the eye to where the arc starts */
                f32 arcProgress;     /* +0x374: how far along the chase is, 0 at the start */
            };
            struct {                 /* the reaction shots (StartSceneViewReactionShot) */
                u8 pad35CShot[0x20];
                u8 shot;             /* +0x37C: which shot was started, 0 to 7 */
            };
            struct {                 /* status 12, a camera shake (StartSceneViewShake) */
                u8 shakeTag;         /* +0x35C: set from the script; UpdateSceneViewShake ignores it */
                u8 pad35D[7];
                f32 shakeRightAmp;   /* +0x364: how far it swings along the camera's right axis */
                f32 shakeUpAmp;      /* +0x368: and along its up axis */
                f32 shakeDuration;   /* +0x36C: seconds; negative fades in, positive fades out, 0 is steady */
                f32 shakeElapsed;    /* +0x370 */
            };
        };
        Quaternion goalRot;      /* +0x380: to this one, while the eye goes to unk350 */
        f32 transitionTime;      /* +0x390: seconds into the transition */
        f32 transitionDuration;  /* +0x394 */
    };
    struct {                 /* status 18, a two-actor framing camera */
        struct Actor *partner;   /* +0x350: the second actor it keeps in frame */
        union {
            struct {
                u8 pad354[0x378 - 0x354];
                f32 duelHeight;          /* +0x378: how far above the partner the eye orbits */
                f32 duelLift;            /* +0x37C: raises the point it looks at */
                f32 duelBlend;           /* +0x380: where between the two actors it looks (0 = followed, 1 = partner) */
                f32 duelRadius;          /* +0x384: orbit radius around the partner */
                f32 duelAngle;           /* +0x388: degrees the orbit is turned from the line between them */
                u8 pad38C;
                u8 duelOrbit;            /* +0x38D: nonzero re-places the eye on that orbit */
            };
            struct {                 /* status 15, a timed blend between two eyes */
                f32 blendTime;       /* +0x354: seconds into the blend */
                f32 blendDuration;   /* +0x358 */
                Vec blendFrom;       /* +0x35C: the point the blend ends at */
                Vec blendTo;         /* +0x368: and the one it starts from */
            };
        };
    };
    };
    u8 pad398[0x3A0 - 0x398];
} SceneView;

/* A camera mode's per-frame update (by SceneView::status). */
typedef void (*SceneViewUpdateFn)(SceneView *view, f32 dt);

extern SceneViewUpdateFn g_sceneViewUpdaters[19];

/* g_scene->shapeTable: a counted array (AllocCountedWordArray,
 * filled by AppendTableEntry8) of the shape records an actor's `param2`
 * or a Actor's `shapeIndex` selects. */
typedef struct ShapeTableEntry {
    ShapeRecord *shape;
    ShapeRecord *faceMeshes; /* a chain of collision face meshes linked by
                              * faceMesh.next (TestNodeCollisionCluster) */
} ShapeTableEntry;

typedef struct ShapeTable {
    s32 capacity;
    s32 count;
    ShapeTableEntry entries[];
} ShapeTable;

typedef struct Scene {
    f32 elapsedTime;  /* +0x00: frame deltas accumulated by TickChampionSceneFrame */
    f32 frameDt;      /* +0x04: this frame's delta, set by TickChampionSceneFrame */
    /* +0x08: confirmed real scalar (u32-width) - game/LoadStateScene.c (the
     * per-course/state actor-data loader) sets it from
     * g_resolvedCourseHandle's own field6C; game/UpdateBottleCapGallery.c
     * reads it back, passing it straight through as
     * SetRenderOption(RENDER_OPTION_0x8B, ...)'s value; zeroed by
     * game/ResetScene.c's own teardown. Real purpose beyond
     * that unconfirmed. */
    u32 field0x08;
    /* +0x0C: pointer to the "currently active" render/UI widget - both
     * InitScene and ResetScene point this at
     * `&views[0]` (self-referential, `am+0x70`) as part of setup/reset;
     * game/UpdateBottleCapGallery.c reads it back as its own
     * "focusActor" for camera-relative math. Same pointer, two different
     * callers' own naming - kept neutral here. */
    SceneView *activeView;
    /* +0x10: root of the intrusive owner/next-sibling/child-head Actor
     * list (fields +0/+4/+8 on each linked Actor) - see this header's own
     * top comment for the resolved +0x10 naming conflict. Confirmed via
     * include/game/PoolNodeList.h (the authoritative source, double
     * indirection via g_poolNodeListHead), game/InitScene.c
     * (registers this field's ADDRESS as the pool-node list head via
     * SetPoolNodeListHead), and every LinkPoolNode(g_scene->
     * poolNodeListHead, actor) call site (e.g.
     * game/AllocActorFromKey.c). */
    struct Actor *poolNodeListHead;
    /* +0x14: head of a THIRD, DISTINCT `Actor *` linked list (own
     * `next`/`flags`/`shapeIndex`/`extentMin`/`extentMax`/`pos` fields all
     * confirmed via full instruction cross-check), separate from field0x18
     * below - walked by both game/FindSurfacesAboveAndBelow.c (landed 2026-09-17, once
     * field0x18's own list is exhausted) and game/FindFirstGroundHit.c (a
     * point-vs-footprint/height-band classifier). An earlier pass had
     * mistyped this as a plain `s32 field0x14`; its only other real use,
     * game/LoadStateScene.c's own per-course/state loader, just zeroes it
     * alongside field0x18/spawnQueueBHead/spawnQueueAHead at load time
     * (harmless for a null pointer either way), so the scalar-vs-pointer
     * distinction never showed up there. Real purpose of the node LIST
     * itself (who links onto it) still unconfirmed - only the shape of
     * its own nodes is. */
    Actor *field0x14;
    /* +0x18: head of a second `Actor *` list: DetachFlaggedSceneNodes
     * (game/Scene.c) moves flag-0x8 nodes here and flag-0x800 nodes onto
     * field0x14. Read by FindLowestNodeBottom and FindSurfacesAboveAndBelow; zeroed by
     * game/LoadStateScene.c at course load. */
    Actor *field0x18;
    /* +0x1C: the course's collision mesh octree, passed to
     * FindNearestNodeAndStoreResult/PushSphereOutOfOctree/FindNearestNodeAndCacheResult/SetGqr6AndCullOctree.
     * Built by LoadStateScene (AllocOctreeRoot) from every type-3 pool node
     * of the root Actor list, or NULL if the course has none / `arg2` was 0. */
    struct OctreeRoot *octree;
    /* +0x20: singly-linked spawn-queue list head ("B") - nodes pushed via
     * `node->4 = head; head = node` after UnlinkPoolNode (see
     * game/KeroNatives_80028B24.c's OpQueueActorSpawnB).
     * DISTINCT from spawnQueueAHead below (same push shape, different
     * offset/queue). Released (FreeType3ActorExtraDataResources) and zeroed by
     * game/ResetScene.c. */
    void *spawnQueueBHead;
    /* +0x24: singly-linked spawn-queue list head ("A") - see
     * OpQueueActorSpawnA in the same file as spawnQueueBHead above.
     * Released (FreeType3ActorExtraDataResources) and zeroed by game/ResetScene.c. */
    void *spawnQueueAHead;
    /* +0x28: the current player's actor while the player-state update runs
     * (LevelStateUpdate and siblings set and clear it). DrawChampionSceneFrame
     * aims the active view's focus data at its bounds. */
    Actor *focusNode;
    /* +0x2C: base of an inline pointer array (NOT a separate allocation -
     * game/KeroNatives_80028B24.c's
     * OpSetSceneCollisionActor indexes this FIELD LOCATION
     * itself as `((void**)(g_scene+0x2c))[slot] = actor`, storing
     * directly into the struct rather than through a pointed-to array).
     * Only index [0] is independently confirmed read back (as "pool" in
     * game/UpdateGroundProbeMovementState.c, whose own +0x8 field is a real float constant
     * per GetActorWorldBounds's "g_scene->+0x2C->+0x8"
     * comment - i.e. 2 pointer-hops: this field's slot [0], then that
     * pointee's own +0x8). Real element count N unconfirmed - modeled
     * here as a single confirmed slot plus an explicit unconfirmed-length
     * pad rather than guessing N. */
    void *field0x2C[1];
    u8 pad30[0xC]; /* unconfirmed - covers the rest of field0x2C's real
                     * (unknown) length up to the next confirmed field */
    Actor *deferredNodes; /* +0x3C: type-5 nodes DrawRenderTree defers, linked through resultNext */
    SkyDome *skyDome; /* +0x40: game/SkyDome.c; created by InitScene */
    KeroVM *vm;                  /* +0x44: the scene's script machine, with 4 fibers (InitScene) */
    /* +0x48: the global actor pool array - 0x400 slots, 0x80-byte stride
     * (AllocCounted128ByteArray(0x400) in game/InitScene.c,
     * released via ReleaseAllPoolNodesInArray in
     * game/ResetScene.c). game/ActorTree.c/
     * game/AllocActorSlot.c pull slots from this exact array. */
    ActorPool *actorPool;
    /* +0x4C: allocated via AllocCountedWordArray(0x200) in
     * game/InitScene.c, released via ResetShapeTable in
     * game/ResetScene.c. */
    ShapeTable *shapeTable;
    /* +0x50: the scene's texture bindings (see SetTexBindingCacheBase) */
    struct TexBindingCache *texBindingCache;
    /* +0x54: the scene's loaded textures (g_renderState.texObjCache while
     * it is active) */
    TexObjCache *texObjCache;
    /* +0x58 */
    SceneLightTable *lights;
    struct DepthSortedDrawList *drawStream; /* +0x5C: the depth-sorted draw list each view draws from */
    /* +0x60: the render-slot-by-key lookup table - AllocCounted48ByteArray(0x80)
     * in game/InitScene.c, released via ResetRenderSlotLookupTable in
     * game/ResetScene.c. Looked up via LookupRenderSlotKeyRecordFast/
     * LookupRenderSlotKeyRecordSlow/InsertRenderSlotKeyRecordFast/InsertRenderSlotKeyRecordSlow in game/AllocActorFromKey.c. */
    RenderSlotKeyTable *renderSlotLookupTable;
    ActorMarkerQueue *markerQueue;   /* +0x64 */
    /* +0x68 / +0x6C: both lazily-allocated pointers, freed via
     * Z_Free (each only if non-NULL, then nulled) by
     * game/ResetScene.c's own teardown step 4. No allocation
     * site found in game/InitScene.c itself (both still NULL right
     * after the initial memset) - genuinely set somewhere else,
     * unconfirmed. */
    void *field0x68;
    void *field0x6C;
    /* +0x70: 4 copies of the default full-viewport render/UI widget - one
     * per player slot (see game/InitScene.c's own comment: "almost
     * certainly one such widget per player slot in this 4-player game").
     * `activeView` above normally points at `&views[0]`. */
    SceneView views[4];
} Scene;

/* The global singleton itself - declared once here (same convention as
 * include/game/GameState.h's own inline global declarations) so every
 * .c file that includes this header gets it for free, rather than each
 * repeating its own local `extern Scene *g_scene;`. Set
 * once by game/MainLoop.c (`g_scene = InitScene();`). */
extern Scene *g_scene;

f32 FindLowestNodeBottom(void);
void CopySceneSlotView(Scene *scene, s32 destSlot, s32 srcSlot);
SceneView *HandOverSceneView(Scene *scene, Actor *actor, s32 index, s32 copyCamera);
SceneView *StartSceneView(Scene *scene, Actor *owner, s32 index, s32 copyCamera);

/* `pool` is the Scene; returns &pool->widgets[index]. */
SceneView *ActivateSceneView(Scene *scene, s32 index);

void *SpawnSceneModel(void *unused, char **msfPath, char *name);
void DrawDeferredNodes(Scene *mgr, Actor *node);
void DrawTransformedSubtree(Scene *mgr, Actor *parent, AlignedMtx44 *parentMtx);
void DrawRenderTree(Scene *mgr, Actor *node);
void DrawReflectedSceneFrame(Scene *scene, f32 *plane);
void DrawChampionSceneFrame(Scene *scene);
void TickChampionSceneFrame(Scene *scene, f32 dt);
void DetachFlaggedSceneNodes(Scene *scene, Actor *node);
void LoadStateScene(Scene *scene, char **path, BOOL mergeStaticNodes, void (*onLoaded)(void));

/* Real signature confirmed by its own definition (src/game/
 * ResetScene.c): void*, not s32 - this declaration was simply
 * stale. */
void ResetScene(void *scene);

Scene *InitScene(void);

#endif
