#ifndef GAME_ACTORMANAGER_H
#define GAME_ACTORMANAGER_H

#include <dolphin/types.h>
#include "game/RenderSlotKeyTable.h"
#include "game/TexObjCache.h"
#include "game/ActorMarkerQueue.h"
#include <dolphin/mtx.h>
#include "game/ActorEventRecord.h"
#include "game/AlignedMtx44.h"
#include "game/CollisionNode.h"
#include "game/PlaneOutcode.h"
#include "game/TrackedObj.h"

/* The global scene singleton (`g_scene`, allocated once by
 * game/InitScene.c and torn down/reset by
 * game/ResetScene.c - both files' own ground-truth-disasm
 * comments are this struct's primary evidence source, cross-checked
 * against every one of the 160+ other src/game/ files that touch this
 * global via a raw offset cast). Total size 0xEF0 bytes, confirmed
 * exactly by InitScene's own `GameHeapAlloc(0xEF0)` call AND by
 * the header (0x70 bytes) + 4*sizeof(SceneView) (4*0x3A0 =
 * 0xE80) arithmetic both landing on the same total.
 *
 * Field-by-field evidence (see each field's own comment for the specific
 * confirming file(s)); genuinely unconfirmed gaps are named `padN`.
 *
 * NAMING CONFLICT NOTE (resolved): an earlier pass mis-identified +0x10
 * as a "collision tree root" root pointer, based on it being passed to
 * QueryCollisionTreeRange by a handful of collision-adjacent files
 * (AllocRenderSlotFromKey.c/FindNearestSteppableNodeY.c/
 * InitRenderSlotFromTemplate.c/ResolveActorSweepCollision.c). That is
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
    Vec eye;     /* +0x00 */
    Vec right;   /* +0x0C: up x forward */
    Vec up;      /* +0x18 */
    Vec forward; /* +0x24 */
} SceneCamera;

typedef struct SceneView {
    /* 0x3A0-byte render/UI viewport widget, set up by the shared sequence
     * in game/SceneCamera.h; only the fields below
     * are individually confirmed. */
    SceneCamera camera;      /* +0x000 */
    Plane planes[6];         /* +0x030: view clip planes */
    Mtx44 viewMtx;           /* +0x090: built from `camera` (BuildCameraViewMtx) */
    AlignedMtx44 modelMtx;   /* +0x0D0: node matrices are built here before drawing */
    u8 pad110[0x150 - 0x110];
    struct CollisionNode *lastDrawnNode; /* +0x150: whose matrix is loaded in `modelMtx` */
    void *drawStream;        /* +0x154 */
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
    s32 focusActive;         /* +0x1E0: set once the focus fields below are filled */
    u8 pad1E4[0x1F0 - 0x1E4];
    Vec focusDir;            /* +0x1F0: eye -> focus node's box centre, normalized */
    u8 pad1FC[0x200 - 0x1FC];
    Vec focusEye;            /* +0x200: the eye position focusDir was taken from */
    u8 pad20C[0x210 - 0x20C];
    Vec focusNormal;         /* +0x210: -focusDir */
    f32 focusPlaneD;         /* +0x21C */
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
    u8 pad31C[0x334 - 0x31C];
    f32 unk334;              /* +0x334..+0x34C: reset by StartSceneViewFollow */
    f32 unk338;
    f32 unk33C;
    f32 unk340;
    f32 unk344;
    f32 unk348;
    f32 unk34C;
    u8 pad350[0x3A0 - 0x350];
} SceneView;

/* g_scene->shapeTable: a counted array (AllocCountedWordArray,
 * filled by AppendTableEntry8) of the shape records an actor's `param2`
 * or a CollisionNode's `shapeIndex` selects. */
typedef struct ShapeTableEntry {
    void *shape;
    s32 unk4;
} ShapeTableEntry;

typedef struct ShapeTable {
    s32 capacity;
    s32 count;
    ShapeTableEntry entries[];
} ShapeTable;

/* The record a ShapeTableEntry points at; only its texture id and its
 * 0x18-byte element array (fn_800851B8) are mapped so far. */
typedef struct ShapeElement {
    f32 value;
    u8 pad4[0x14];
} ShapeElement;

typedef struct ShapeRecord {
    u8 pad0[0x2E];
    u16 textureId;           /* +0x2E: its BindTextTexture id */
    u8 pad30[0x54 - 0x30];
    ShapeElement elements[];
} ShapeRecord;

typedef struct Scene {
    f32 elapsedTime;  /* +0x00: frame deltas accumulated by TickChampionSceneFrame */
    f32 frameDt;      /* +0x04: this frame's delta, set by TickChampionSceneFrame */
    /* +0x08: confirmed real scalar (u32-width) - game/fn_800AD458.c (the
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
     * game/AllocRenderSlotFromKey.c). */
    void *poolNodeListHead;
    /* +0x14: head of a THIRD, DISTINCT `CollisionNode *` linked list (own
     * `next`/`flags`/`shapeIndex`/`extentMin`/`extentMax`/`pos` fields all
     * confirmed via full instruction cross-check), separate from field0x18
     * below - walked by both game/fn_800B0384.c (landed 2026-09-17, once
     * field0x18's own list is exhausted) and game/fn_800AFFB4.c (a
     * point-vs-footprint/height-band classifier). An earlier pass had
     * mistyped this as a plain `s32 field0x14`; its only other real use,
     * game/fn_800AD458.c's own per-course/state loader, just zeroes it
     * alongside field0x18/spawnQueueBHead/spawnQueueAHead at load time
     * (harmless for a null pointer either way), so the scalar-vs-pointer
     * distinction never showed up there. Real purpose of the node LIST
     * itself (who links onto it) still unconfirmed - only the shape of
     * its own nodes is. */
    CollisionNode *field0x14;
    /* +0x18: head of a second, DISTINCT linked list (own node fields:
     * +0x4 next, +0x24/+0x3C both f32) - see game/ScanMaxActorHeight.c/
     * game/fn_800B0384.c, both real readers (fn_800B0384.c treats it as a
     * full CollisionNode list, same shape as field0x14 above); zeroed by
     * game/fn_800AD458.c at course load (alongside field0x14/
     * spawnQueueBHead/spawnQueueAHead). Real node struct/list purpose
     * beyond that unconfirmed. */
    void *field0x18;
    /* +0x1C: pointer to a collision/ground-probe context object, DISTINCT
     * from poolNodeListHead above - passed as the first argument to
     * FindNearestNodeAndStoreResult/PushSphereOutOfOctree/FindNearestNodeAndCacheResult/fn_800C98C0 across ~16 files
     * (e.g. game/UpdateGroundLedgeProbeMovementState.c, game/UpdateCorridorGroundNormalMovementState.c, game/UpdateSwingCorridorMovementState.c,
     * game/fn_80035650.c, game/fn_8004ADBC.c, game/NewGameSetup.c,
     * game/SetupBallisticPowerTurnState.c); also directly dereferences its own +0x370
     * field in a couple of these. Set by game/fn_800AD458.c (the per-
     * course/state actor-data loader) to a newly-built "owner" node
     * (AllocAndInitAabbObject()) covering every type-3 pool node from the root Actor
     * list, or NULL if the course has none / `arg2` was 0 - real
     * struct/name still unconfirmed beyond that. */
    void *field0x1C;
    /* +0x20: singly-linked spawn-queue list head ("B") - nodes pushed via
     * `node->4 = head; head = node` after UnlinkPoolNode (see
     * game/ActorEventHandlerCluster_80028B24.c's OpQueueActorSpawnB).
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
    CollisionNode *focusNode;
    /* +0x2C: base of an inline pointer array (NOT a separate allocation -
     * game/ActorEventHandlerCluster_80028B24.c's
     * OpSetSceneSlotAndMaskField0x10 indexes this FIELD LOCATION
     * itself as `((void**)(g_scene+0x2c))[slot] = actor`, storing
     * directly into the struct rather than through a pointed-to array).
     * Only index [0] is independently confirmed read back (as "pool" in
     * game/UpdateGroundProbeMovementState.c, whose own +0x8 field is a real float constant
     * per game/sweep/sweep_800B7C14.c's "g_scene->+0x2C->+0x8"
     * comment - i.e. 2 pointer-hops: this field's slot [0], then that
     * pointee's own +0x8). Real element count N unconfirmed - modeled
     * here as a single confirmed slot plus an explicit unconfirmed-length
     * pad rather than guessing N. */
    void *field0x2C[1];
    u8 pad30[0xC]; /* unconfirmed - covers the rest of field0x2C's real
                     * (unknown) length up to the next confirmed field */
    CollisionNode *deferredNodes; /* +0x3C: type-5 nodes DrawRenderTree defers, linked through resultNext */
    /* +0x40: pointer to a separate 0xC0-byte heap object (see
     * game/SkyDome.h - real name still unconfirmed, working name
     * only) - more than just a Vec3 holder (renamed from
     * trackedVec3Obj, which overclaimed its whole identity). Its
     * destructor (game/ReleaseSkyDome.c) is now decoded; the constructor
     * (game/CreateSkyDome.c) and 2 setup functions (game/ResetSkyDome.c/
     * game/SetSkyDomeTexture.c) are not yet, so the struct's own unconfirmed
     * fields may still be incomplete. game/InitScene.c stores
     * this SAME field via an `s32` cast (`CreateSkyDome(...)`'s return) -
     * same "s32 that's really a pointer" legacy convention documented
     * elsewhere in this project (e.g. game/DrawChampionTrailMarkerDecal.c's
     * own comment), not a real type conflict. */
    SkyDome *skyDome;
    /* +0x44: the shared, global 4-slot ActorEventRecord pool - "every
     * actor/trigger in the game shares this SAME 4-slot record pool" per
     * include/game/ActorEventRecord.h's own top comment. Confirmed exact
     * size via game/InitScene.c's own
     * `AllocActorEventRecords(4)` call (4 * sizeof(ActorEventRecord)
     * == 4 * 0x42C == 0x10B0 bytes, released via ResetActorEventRecords in
     * game/ResetScene.c). Read via
     * `fn_80134D70(g_scene->eventRecords, trigger->0x18, ...)` at
     * ~240 combined call sites (e.g. game/FinishHitReaction.c,
     * game/DispatchChampionBallMarker.c). */
    ActorEventRecordManager *eventRecords;
    /* +0x48: the global actor pool array - 0x400 slots, 0x80-byte stride
     * (AllocCounted128ByteArray(0x400) in game/InitScene.c,
     * released via ReleaseAllPoolNodesInArray in
     * game/ResetScene.c). game/ActorTree.c/
     * game/AllocActorSlot.c pull slots from this exact array. */
    void *actorPool;
    /* +0x4C: allocated via AllocCountedWordArray(0x200) in
     * game/InitScene.c, released via ResetShapeTable in
     * game/ResetScene.c. */
    ShapeTable *shapeTable;
    /* +0x50: the scene's texture bindings (see SetTexBindingCacheBase) */
    struct TexBindingCache *texBindingCache;
    /* +0x54: the scene's loaded textures (g_renderState.texObjCache while
     * it is active) */
    TexObjCache *texObjCache;
    /* +0x58: the global actor-spawn-record table - header (count at own
     * +4, `ActorSpawnRecord[]` entries starting at own +0xC, confirmed
     * via game/AllocNextZeroedTableEntry.c) allocated via AllocCountedArray(0x40)
     * in game/InitScene.c, released via ZeroSubObjectField4 in
     * game/ResetScene.c. Forwarded to the shared spawn helper
     * GetBoundsCheckedTableEntry by game/SetActorSpawnRecordFlagBit0x8000.c and the
     * OpForwardSpawnActorFromPool actor-event opcode handler. */
    void *spawnRecordTable;
    /* +0x5C: the shared stream buffer - AllocStreamBuffer() in
     * game/InitScene.c (no release counterpart found in
     * ResetScene). Read/cleared directly by
     * game/UpdateBottleCapGallery.c (ClearStreamBuffer/
     * fn_8012DD0C). */
    void *streamBuffer;
    /* +0x60: the render-slot-by-key lookup table - AllocCounted48ByteArray(0x80)
     * in game/InitScene.c, released via ResetRenderSlotLookupTable in
     * game/ResetScene.c. Looked up via LookupRenderSlotKeyRecordFast/
     * LookupRenderSlotKeyRecordSlow/InsertRenderSlotKeyRecordFast/InsertRenderSlotKeyRecordSlow in game/AllocRenderSlotFromKey.c. */
    RenderSlotKeyTable *renderSlotLookupTable;
    ActorMarkerQueue *markerQueue;   /* +0x64 */
    /* +0x68 / +0x6C: both lazily-allocated pointers, freed via
     * GameHeapFree (each only if non-NULL, then nulled) by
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

#endif
