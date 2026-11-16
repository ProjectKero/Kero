#ifndef GAME_SCENE_H
#define GAME_SCENE_H

#include <dolphin/types.h>
#include "game/ModelKeyTable.h"
#include "game/TexBindingCache.h"
#include "game/ActorShadowQueue.h"
#include <dolphin/mtx.h>
#include "game/KeroVM.h"
#include "game/AlignedMtx44.h"
#include "game/Actor.h"
#include "game/ActorPool.h"
#include "game/PlaneOutcode.h"
#include "game/SkyDome.h"
#include "game/ShapeRecord.h"
#include "game/SceneLight.h"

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
    Plane plane; /* +0x20: faces the eye just past the box centre */
} SceneViewFocus;

/* SceneView.orbitFlags */
#define SCENE_VIEW_ORBIT_PUSHED_OUT 0x1 /* the last eye step was pushed out of the level geometry */
#define SCENE_VIEW_ORBIT_CLOSING_IN 0x2 /* the eye is closing in on eyeGoal */

/* SceneView.status: the camera mode, an index into g_sceneViewUpdaters (named for its updater). */
typedef enum SceneViewMode {
    SCENE_VIEW_IDLE = 0,
    SCENE_VIEW_ORBIT_FOLLOW = 1,
    SCENE_VIEW_OVERHEAD = 2,
    SCENE_VIEW_SPRING_FOLLOW = 3,
    SCENE_VIEW_CHASE_TARGET = 4,
    SCENE_VIEW_FOLLOW = 5,
    SCENE_VIEW_PATH_FOLLOW = 6,
    SCENE_VIEW_FACING_UP = 7,
    SCENE_VIEW_SIDE_ORBIT = 8,
    SCENE_VIEW_LOOK_AT_TARGET = 9,
    SCENE_VIEW_SIDE_LOOK = 10,
    SCENE_VIEW_CORNER_SHOT = 11,
    SCENE_VIEW_SHAKE = 12,
    SCENE_VIEW_UNUSED_13 = 13,
    SCENE_VIEW_TRANSITION = 14,
    SCENE_VIEW_BLEND_ORBIT = 15,
    SCENE_VIEW_UNUSED_16 = 16,
    SCENE_VIEW_CLOSE_ORBIT = 17,
    SCENE_VIEW_DUEL = 18
} SceneViewMode;

typedef struct SceneView {
    /* 0x3A0-byte render/UI viewport widget, set up by the shared sequence
     * in game/SceneCamera.h; only the fields below are known. */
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
    Plane cameraPlanes[6];   /* +0x180: the view frustum in camera space
                              * (left, top, right, bottom, near, far) */
    s32 focusActive;         /* +0x1E0: set once `focus` is filled */
    u32 drawFlags;              /* +0x1E4: bit 0 set: translucent primitives of
                              * render slots draw straight away, unsorted */
    SceneViewFocus focus;    /* +0x1F0 */
    u8 pad220[0x270 - 0x220];
    Mtx44 projMtx;           /* +0x270 */
    u8 pad2B0[0x2F0 - 0x2B0];
    u8 status;       /* +0x2F0: a SceneViewMode; cleared on every widget by ResetScene */
    u8 orbitFlags;   /* +0x2F1: 1 the last eye step was pushed out of the level geometry,
                      * 2 the eye is closing in on eyeGoal; cleared when a mode starts */
    u16 ownerActorSlot;  /* +0x2F2: set to 0xFFFF by ActivateSceneView when the widget is activated */
    Vec targetOffset;        /* +0x2F4: added to the followed actor's position */
    struct Actor *followTarget; /* +0x300 */
    Vec lookTarget;          /* +0x304: where the camera points */
    Vec lookTargetStart;     /* +0x310: lookTarget when the follow began */
    Vec lookGoal;            /* +0x31C: SCENE_VIEW_SPRING_FOLLOW eases lookTarget toward this */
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
        Vec anchorEye;           /* +0x350: the eye a mode works from: where a transition (14) ends,
                                  * the centre of a shake (12), the start of an arc chase (3, kept on
                                  * the aim line likewise) */
        union {
            struct {
                union {
                    Vec eyeStart;    /* +0x35C: SCENE_VIEW_TRANSITION blends from this eye */
                    Vec sideAxis;    /* SCENE_VIEW_SIDE_LOOK makes the camera's up vector perpendicular to it */
                };
                u8 pad368[8];
                union {
                    Quaternion startRot; /* +0x370: and from this orientation */
                    f32 sideDistance;    /* SCENE_VIEW_FACING_UP puts the eye this far along sideAxis */
                };
            };
            struct {                 /* SCENE_VIEW_SPRING_FOLLOW, the chase of a thrown arc (StartArcChaseCamera) */
                Vec arcDir;          /* +0x35C: the arc's launch heading */
                f32 arcApexTime;     /* +0x368: seconds from launch to the arc's apex */
                f32 arcRise;         /* +0x36C */
                f32 arcDistance;     /* +0x370: from the eye to where the arc starts */
                f32 arcProgress;     /* +0x374: how far along the chase is, 0 at the start */
            };
            struct {                 /* the reaction shots (StartSceneViewReactionShot) */
                u8 pad35CShot[0x20];
                u8 shot;             /* +0x37C: the ReactionShot that was started */
            };
            struct {                 /* SCENE_VIEW_SHAKE, a camera shake (StartSceneViewShake) */
                u8 shakeTag;         /* +0x35C: set from the script; UpdateSceneViewShake ignores it */
                u8 pad35D[7];
                f32 shakeRightAmp;   /* +0x364: how far it swings along the camera's right axis */
                f32 shakeUpAmp;      /* +0x368: and along its up axis */
                f32 shakeDuration;   /* +0x36C: seconds; negative fades in, positive fades out, 0 is steady */
                f32 shakeElapsed;    /* +0x370 */
            };
        };
        Quaternion goalRot;      /* +0x380: to this one, while the eye goes to anchorEye */
        f32 transitionTime;      /* +0x390: seconds into the transition */
        f32 transitionDuration;  /* +0x394 */
    };
    struct {                 /* SCENE_VIEW_DUEL, a two-actor framing camera */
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
            struct {                 /* SCENE_VIEW_BLEND_ORBIT, a timed blend between two eyes */
                f32 blendTime;       /* +0x354: seconds into the blend */
                f32 blendDuration;   /* +0x358 */
                Vec blendFrom;       /* +0x35C: the point the blend ends at */
                Vec blendTo;         /* +0x368: and the one it starts from */
            };
        };
    };
    };
} SceneView;

/* A camera mode's per-frame update (by SceneView::status). */
typedef void (*SceneViewUpdateFn)(SceneView *view, f32 dt);

extern SceneViewUpdateFn g_sceneViewUpdaters[19];

/* g_scene->shapeTable: a counted array (AllocShapeTable,
 * filled by AppendShapeTableEntry) of the shape records an actor's `shapeIndex`
 * or a Actor's `shapeIndex` selects. */
typedef struct ShapeTableEntry {
    ShapeRecord *shape;
    ShapeRecord *faceMeshes; /* a chain of collision face meshes linked by
                              * faceMesh.next (the sweep tests in game/SweepCollision.c) */
} ShapeTableEntry;

typedef struct ShapeTable {
    s32 capacity;
    s32 count;
    ShapeTableEntry entries[];
} ShapeTable;

/* The global scene singleton (`g_scene`), allocated once by InitScene
 * (Z_Malloc(0xEF0)) and torn down/reset by ResetScene: a 0x70-byte header
 * followed by 4 SceneViews of 0x3A0 bytes. Gaps whose use is unknown are
 * named `padN`.
 *
 * +0x10 is the root of the intrusive owner/next-sibling/child-head Actor
 * list (the list ActorTree links new actors onto and ReleaseActorPoolNode
 * unlinks them from), not a collision tree root, although a few collision
 * routines (AllocActorFromKey, FindNearestSteppableNodeY,
 * InitActorFromTemplate, ResolveActorSweepCollision) pass it to
 * QueryCollisionTreeRange: the root Actor list and the collision query
 * share a compatible node shape.
 */
/* The scene view slots (Scene.views) outside levels; a level uses them as
 * LevelView. */
typedef enum SceneViewSlot {
    SCENE_SLOT_MAIN = 0,    /* the view a scene starts and resets on */
    SCENE_SLOT_PLANET = 1,  /* the planet view of the world hub and planet select */
    SCENE_SLOT_CHASE = 2,   /* used only by levels, as LEVEL_VIEW_CHASE */
    SCENE_SLOT_CATALOG = 3, /* the shop catalog's view (LayoutCatalogDisplay) */
    SCENE_SLOT_COUNT = 4
} SceneViewSlot;

/* What a level uses its scene views (Scene.views) for. */
typedef enum LevelView {
    LEVEL_VIEW_AIM = 0,      /* behind the frog along the aim; the view the scene starts on */
    LEVEL_VIEW_OVERHEAD = 1, /* the overhead view of the landing, and the camera phase's framing shot */
    LEVEL_VIEW_CHASE = 2     /* follows the shot's arc (StartArcChaseCamera), the reaction shots and the script camera */
} LevelView;

typedef struct Scene {
    f32 elapsedTime;  /* +0x00: frame deltas accumulated by TickSceneFrame */
    f32 frameDt;      /* +0x04: this frame's delta, set by TickSceneFrame */
    /* +0x08: LoadStateScene sets it from g_resolvedCourseHandle's
     * sceneRenderParam; the scene draws pass it to
     * SetRenderOption(RENDER_OPTION_UNUSED_8B, ...), which stores it where
     * nothing reads it; zeroed by ResetScene. */
    u32 unusedOption8B;
    /* +0x0C: pointer to the "currently active" render/UI widget - both
     * InitScene and ResetScene point this at
     * `&views[SCENE_SLOT_MAIN]` (self-referential, `am+0x70`) as part of setup/reset;
     * UpdateBottleCapGallery reads it back as its own
     * "focusActor" for camera-relative math. */
    SceneView *activeView;
    /* +0x10: root of the intrusive owner/next-sibling/child-head Actor
     * list (fields +0/+4/+8 on each linked Actor) - see the struct comment.
     * InitScene registers this field's address as the pool-node list head
     * via SetActorPool, and PoolActor(g_scene->poolNodeListHead, actor)
     * links actors onto it (e.g. AllocActorFromKey). */
    struct Actor *poolNodeListHead;
    /* +0x14: the ACTOR_FLAG_LIQUID nodes DetachFlaggedSceneNodes took out of
     * the tree - walked by FindSurfacesAboveAndBelow (after detachedTableNodes)
     * and FindLiquidSurface. LoadStateScene zeroes it alongside
     * detachedTableNodes/spawnQueueBHead/spawnQueueAHead at load time. */
    Actor *detachedLiquids;
    /* +0x18: the ACTOR_FLAG_TABLE_ENTRY nodes DetachFlaggedSceneNodes took out
     * of the tree. Read by FindLowestNodeBottom and FindSurfacesAboveAndBelow;
     * zeroed by LoadStateScene at course load. */
    Actor *detachedTableNodes;
    /* +0x1C: the course's collision mesh, passed to
     * FindNearestNodeAndStoreResult/PushSphereOutOfCourseMesh/FindNearestNodeAndCacheResult/SetGqr6AndCullCourseMesh.
     * Built by LoadStateScene (AllocCourseMesh) from every type-3 pool node
     * of the root Actor list, or NULL if the course has none / `arg2` was 0. */
    struct CourseMesh *courseMesh;
    /* +0x20: singly-linked spawn-queue list head ("B") - nodes pushed via
     * `node->4 = head; head = node` after UnpoolActor (see
     * OpQueueLateTimedShapeNode). Distinct from spawnQueueAHead below
     * (same push shape, different queue). Released (FreeShapeTexAnimNoisyUVs) and zeroed by
     * ResetScene. */
    struct Actor *spawnQueueBHead;
    /* +0x24: singly-linked spawn-queue list head ("A") - see
     * OpQueueEarlyTimedShapeNode.
     * Released (FreeShapeTexAnimNoisyUVs) and zeroed by ResetScene. */
    struct Actor *spawnQueueAHead;
    /* +0x28: the current player's actor while the player-state update runs
     * (UpdateLevelState and siblings set and clear it). DrawSceneFrame
     * aims the active view's focus data at its bounds. */
    Actor *focusNode;
    /* +0x2C: an inline pointer array stored in the struct itself, not a
     * separate allocation: OpSetSceneCollisionActor stores an actor into slot `slot`. Slot [0] is read back by
     * UpdateHalfpipeMovementState, which reads a float at +0x8 of the
     * pointee. The element count is unknown. */
    void *collisionActors[1];
    u8 pad30[0xC]; /* unknown; possibly the rest of collisionActors */
    Actor *deferredNodes; /* +0x3C: type-5 nodes DrawRenderTree defers, linked through listNext */
    SkyDome *skyDome; /* +0x40: game/SkyDome.c; created by InitScene */
    KeroVM *vm;                  /* +0x44: the scene's script machine, with 4 fibers (InitScene) */
    /* +0x48: the global actor pool array - 0x400 slots, 0x80-byte stride
     * (AllocActorPool(0x400) in InitScene,
     * released via ReleaseAllPoolNodesInArray in
     * ResetScene). ActorTree/
     * AllocActorSlot (game/ActorPool.c) pull slots from this exact array. */
    ActorPool *actorPool;
    /* +0x4C: allocated via AllocShapeTable(0x200) in
     * InitScene, released via ResetShapeTable in
     * ResetScene. */
    ShapeTable *shapeTable;
    /* +0x50: the scene's texture bindings (see SetTexBindingCacheBase) */
    struct TexBindingCache *texBindingCache;
    /* +0x54: the scene's loaded textures (g_renderState.texObjCache while
     * it is active) */
    TexObjCache *texObjCache;
    /* +0x58 */
    SceneLightTable *lights;
    struct DepthSortedDrawList *drawStream; /* +0x5C: the depth-sorted draw list each view draws from */
    /* +0x60: the render-slot-by-key lookup table - AllocModelKeyTable(0x80)
     * in InitScene, released via ResetModelKeyTable in
     * ResetScene. Looked up via LookupModelKeyRecordFast/
     * LookupModelKeyRecordSlow/InsertModelKeyRecordFast/InsertModelKeyRecordSlow in AllocActorFromKey. */
    ModelKeyTable *modelKeyTable;
    ActorShadowQueue *shadowQueue;   /* +0x64 */
    /* +0x68 / +0x6C: both lazily-allocated pointers, freed via
     * Z_Free (each only if non-NULL, then nulled) by
     * ResetScene's own teardown step 4. No allocation
     * site found in InitScene itself (both still NULL right
     * after the initial memset) - genuinely set somewhere else,
     * unconfirmed. */
    void *shapeBlob;
    struct TexImageDesc *texCacheBlob;
    /* +0x70: 4 copies of the default full-viewport render/UI widget - one
     * per player slot (see InitScene's own comment: "almost
     * certainly one such widget per player slot in this 4-player game").
     * `activeView` above normally points at `&views[SCENE_SLOT_MAIN]`. */
    SceneView views[SCENE_SLOT_COUNT];
} Scene;

/* The global singleton itself - declared once here (same convention as
 * include/game/GameState.h's own inline global declarations) so every
 * .c file that includes this header gets it for free, rather than each
 * repeating its own local `extern Scene *g_scene;`. Set
 * once by MainLoop (`g_scene = InitScene();`). */
extern Scene *g_scene;

f32 FindLowestNodeBottom(void);
void CopySceneSlotView(Scene *scene, s32 destSlot, s32 srcSlot);
SceneView *HandOverSceneView(Scene *scene, Actor *actor, s32 index, s32 copyCamera);
SceneView *StartSceneView(Scene *scene, Actor *owner, s32 index, s32 copyCamera);

/* Returns &scene->views[index]. */
SceneView *ActivateSceneView(Scene *scene, s32 index);

Actor *SpawnSceneModel(Scene *unused, char **msfPath, char *name);
void DrawDeferredNodes(Scene *mgr, Actor *node);
void DrawTransformedSubtree(Scene *mgr, Actor *parent, AlignedMtx44 *parentMtx);
void DrawRenderTree(Scene *mgr, Actor *node);
void DrawReflectedSceneFrame(Scene *scene, f32 *plane);
void DrawSceneFrame(Scene *scene);
void TickSceneFrame(Scene *scene, f32 dt);
void DetachFlaggedSceneNodes(Scene *scene, Actor *node);
void LoadStateScene(Scene *scene, char **path, BOOL mergeStaticNodes, void (*onLoaded)(void));

void ResetScene(Scene *scene);

Scene *InitScene(void);

BOOL GetSkyDomePosition(Vec *out);

#endif
