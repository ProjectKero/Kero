#ifndef GAME_RESOLVEDCOURSEHANDLE_H
#define GAME_RESOLVEDCOURSEHANDLE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/RenderPipelineState.h"

/* Per-course "spawn template" record - the shared record type consumed by
 * ResolvedCourseHandle's own `templates` array (+0x180). Read the same
 * way by 3 per-template spawn loops (InitWorldHubState's carousel-planet spawn loop,
 * attract mode's, stroke play's scene-entity
 * spawn loops, and ResultsState's character-scene loop, which only
 * consumes the position/angle sub-fields):
 *  - kind: selects which per-course-kind descriptor row (g_courseSelectModels-style
 *    tables) to spawn from.
 *  - actorSubtype: copied verbatim into the spawned actor's own +0x17
 *    byte.
 *  - packedSlot: bit-packed into the spawned actor's own +0x1a halfword
 *    (shifted left 6, masked into bits 0x3fc0/0xffc0 depending on caller);
 *    when non-zero AND <= 0x280, ALSO used directly as a 1-based render-
 *    slot index into `g_actorTable` (`g_actorTable[packedSlot - 1] = actor`).
 *  - actorFlags: OR'd into the spawned actor's own +0x10 flags word.
 *  - actorEventIndex: copied into the spawned node's own s16 eventIndex
 *    (+0x18); ACTOR_FLAG_HAS_EVENT gets set when that is >= 0.
 *  - x/y/z: the actor's fixed carousel/scene position, copied into the
 *    actor's own +0x38/+0x3c/+0x40 fields.
 *  - yRotation: this entry's fixed Y-axis carousel rotation angle, fed to
 *    `RotYToMtx44` (Mtx44Identity +
 *    SinCosPoly) to build the actor's own render-transform submatrix.
 *
 * 0x18 (24) bytes/entry. */
typedef struct CourseTemplateEntry {
    u8 kind;             /* +0x00 */
    u8 actorSubtype;   /* +0x01 */
    u16 packedSlot;      /* +0x02 */
    u16 actorFlags;      /* +0x04 */
    u16 actorEventIndex;  /* +0x06 */
    f32 x;               /* +0x08 */
    f32 y;                /* +0x0C */
    f32 z;                /* +0x10 */
    f32 yRotation;        /* +0x14 */
} CourseTemplateEntry;

/* A zone's position - a 0xC-byte-stride table of them sits at
 * ResolvedCourseHandle's +0x15C (3 entries, ending where `templates` begins);
 * the level copies two of them, picked by LevelData.startZone/aimZone, to its
 * startPos and aimTarget. */
typedef Vec CourseZoneRecord;

/**
 * The resolved course handle (stored in game/DolphinRuntimeState.c, 0x3C0
 * bytes). Holds the currently selected course's resolved gameplay, scenery
 * and fog parameters - filled by GAME_STATE_WORLD_HUB's init
 * (InitWorldHubState) and read throughout gameplay by every level-state
 * family (Champion Mode's DrawSceneFrame/LoadStateScene, Attract
 * Mode, Stroke Play, the Results screen, and the aim/turn dispatch-table
 * handlers (UpdateChampionSwingPhase and 10 siblings), which forward its
 * `courseEventId` field), not just the course-select carousel.
 *
 * Field-by-field:
 *  - startEventId: an `s16` gated `>= 0` and, if so, passed as StartKeroEvent's
 *    `b` (event/hit-reaction id) argument - see LoadStateScene. Beyond "an
 *    event id, -1 meaning none" its meaning is unknown.
 *  - courseCount: the selected world's course count - the loop bound every
 *    `templates` consumer uses.
 *  - slotCount: how many sky dome textures `slotIds` holds (<=5); the sky
 *    dome is shown only if it's nonzero (LoadStateScene, game/Scene.c).
 *  - slotIds: the sky dome's texture ids, one per SetSkyDomeTexture slot
 *    (four quarters, then the top cap).
 *  - courseEventId: an `s16` id, gated `!= 0`, passed as StartKeroEvent's
 *    `b` argument by the aim/turn dispatch handlers, Attract Mode, Stroke
 *    Play and the world hub menus - the same event/
 *    hit-reaction id EatFly and CheckObjectTrigger pass.
 *    DispatchFrogMovementState gates a timed event accumulator on it
 *    being set.
 *  - sceneRenderParam: an `s32`, copied into `scene->0x8` by LoadStateScene only -
 *    pointer/handle-shaped, meaning unknown.
 *  - lights: the course's lights (a zero type marks an unused slot),
 *    added to the scene enabled by LoadStateScene.
 *  - depthNear/depthFar: 2 raw `f32`s, forwarded as the last 2 arguments to
 *    the `SetSceneViewDepthRange` (game/SceneCamera.c) by
 *    LoadStateScene only - meaning unknown.
 *  - fogStartZ/fogEndZ/fogColor: a global fog-zone descriptor applied once
 *    per Champion-mode draw frame (DrawSceneFrame) via
 *    SetRenderOption(RENDER_OPTION_FOG_START_Z/FOG_END_Z/FOG_COLOR) -
 *    fogEndZ doubles as the enable gate (fog is only turned on when
 *    `fogEndZ > 0.0f`).
 *  - zones: see CourseZoneRecord above.
 *  - templates: see CourseTemplateEntry above - the per-course spawn
 *    templates, bounded by `courseCount` (the storage holds up to 24).
 *
 * pad20/pad38/pad52/pad56/pad64 are never read or written.
 *
 * +0x00-0x34: five count/offset/size triples, read by
 * game/CatalogDisplay.c (which LoadStateScene calls to resolve the raw
 * DVD blob into this struct and build the scene's tables from it). Each
 * triple describes one variable-length trailing section of the same raw
 * blob this struct's first 0x3C0 bytes are copied from (a self-describing
 * container, like game/ModelKeyLookup.c's `blob`, which
 * uses the same AppendTextureCacheEntry/AddTexObjCacheEntry helpers):
 *  - poolNodeInitRecord{Count,Offset,Size}: `count` 0x44-byte
 *    PoolNodeInitRecords (game/LoadPoolNodeTree.h), fed to
 *    LoadPoolNodeTree with scene->shapeTable's count as the shape-index
 *    bias to build scene->poolNodeListHead.
 *  - shapeRecord{Count,Offset,Size}: a `u32 offsetTable[count+1]` (16-
 *    byte aligned) followed immediately by `count` variable-length shape
 *    records (per-record size =offsetTable[i+1]-offsetTable[i]);
 *    each record is appended into scene->shapeTable via the
 *    AppendShapeTableEntry, then either zeroed at its own
 *    +0x2A/+0x2C or (if a texBindingCache-derived bias is positive) has that
 *    bias added into each of its own variable-count +0x20 sub-array
 *    entries' +0xE u16 field - result cached at scene->shapeBlob.
 *  - indexFixupRecord{Count,Offset}: `count` raw records, each resolved
 *    via AppendTextureCacheEntry(scene->texBindingCache,
 *    record) into a result whose own +0x1E count gates adding a
 *    generation-like bias (scene->texObjCache->count) into
 *    every one of that many non-negative signed 16-bit slots in the
 *    result's own +0x20 sub-array (0x28-byte stride, +8 sub-offset), as
 *    game/ModelKeyLookup.c's pass 2 does.
 *  - texCacheRecord{Count,Offset,Size}: `count` variable-size records
 *    (each one's own +8 field is its byte size, +0x20-byte header),
 *    each registered via
 *    AddTexObjCacheEntry(scene->texObjCache, record+0x20, record), as
 *    game/ModelKeyLookup.c's pass 1 does - result
 *    cached at scene->texCacheBlob.
 *  - eventScriptBlob{Offset,Size}: passed whole to
 *    LoadKeroScripts(scene->vm, blob) - the script container described in
 *    include/game/KeroVM.h (`u32 entryCount; u32 offsetTable[entryCount];
 *    u32 codeWordCount; s16 codes[codeWordCount]; ...`).
 * ambientTrackSlot2/3 are u16 fields, each gated `!= 0xFFFF` and, if so,
 * passed as LoadAndPlayAmbientTrackFromDvd's 2nd argument.
 */
typedef struct ResolvedCourseHandle {
    u32 poolNodeInitRecordCount;       /* +0x00 */
    u32 poolNodeInitRecordOffset;      /* +0x04 */
    u32 poolNodeInitRecordSize;        /* +0x08 */
    u32 shapeRecordCount;              /* +0x0C */
    u32 shapeRecordOffset;             /* +0x10 */
    u32 shapeRecordSize;               /* +0x14 */
    u32 indexFixupRecordCount;         /* +0x18 */
    u32 indexFixupRecordOffset;        /* +0x1C */
    u8 pad20[4];                       /* +0x20 - unconfirmed */
    u32 texCacheRecordCount;           /* +0x24 */
    u32 texCacheRecordOffset;          /* +0x28 */
    u32 texCacheRecordSize;            /* +0x2C */
    u32 eventScriptBlobOffset;         /* +0x30 */
    u32 eventScriptBlobSize;           /* +0x34 */
    u8 pad38[0x18];                    /* +0x38 - unconfirmed */
    s16 startEventId;                  /* +0x50 */
    u8 pad52[2];                       /* +0x52 - unconfirmed */
    u8 courseCount;                    /* +0x54 */
    u8 slotCount;                      /* +0x55 */
    u8 pad56[4];                       /* +0x56 - unconfirmed */
    u16 slotIds[5];                    /* +0x5A */
    u8 pad64[2];                       /* +0x64 - unconfirmed */
    u16 ambientTrackSlot2;             /* +0x66 - gated `!= 0xFFFF`, also LoadAndPlayAmbientTrackFromDvd(2, .)'s own 2nd arg */
    u16 ambientTrackSlot3;             /* +0x68 - gated `!= 0xFFFF`, also LoadAndPlayAmbientTrackFromDvd(3, .)'s own 2nd arg */
    s16 courseEventId;               /* +0x6A */
    s32 sceneRenderParam;              /* +0x6C */
    LightDesc lights[3];               /* +0x70 */
    f32 depthNear;                     /* +0x148 */
    f32 depthFar;                      /* +0x14C */
    f32 fogStartZ;                     /* +0x150 */
    f32 fogEndZ;                       /* +0x154 - also the fog-enable gate */
    u32 fogColor;                      /* +0x158 */
    CourseZoneRecord zones[3];         /* +0x15C */
    CourseTemplateEntry templates[24]; /* +0x180 */
} ResolvedCourseHandle;

extern ResolvedCourseHandle g_resolvedCourseHandle;

/* The message passed to the course script's event (StartKeroEvent(vm,
 * courseEventId, message, value), StartCourseEvent): its first argument, the
 * value being the second. The per-second messages fire once per whole second
 * the player spends in that ride, with the seconds as the value (0 for
 * COURSE_EVENT_TUBE_RIDE_SECOND). */
typedef enum CourseEventMessage {
    COURSE_EVENT_START = 0,                /* a turn starts (value: turns taken); in the world hub, a menu popup closed (value: its result) */
    COURSE_EVENT_SWIM_SECOND = 1,          /* each second swimming (MOVEMENT_POSE_SPLASH_DOWN or MOVEMENT_POSE_SWIM) */
    COURSE_EVENT_WALL_SPLAT = 2,           /* the frog splats on a wall (MOVEMENT_POSE_WALL_SPLAT); the scripts award a small score and tire the frog unless a Frog Guard is up */
    COURSE_EVENT_CONVEYOR_SECOND = 3,      /* each second on a conveyor belt */
    COURSE_EVENT_DINO_BIRD_RIDE = 4,       /* every two seconds riding a dino bird */
    COURSE_EVENT_FLYING_WHALE_SECOND = 5,  /* each second riding a flying whale */
    COURSE_EVENT_SALAMANDER_SECOND = 6,    /* each second carried by a salamander */
    COURSE_EVENT_TUBE_RIDE_SECOND = 7,     /* each second riding a Tube actor (TickTube) */
    COURSE_EVENT_LAVA_BOUNCE = 8,          /* the frog bounces off lava */
    COURSE_EVENT_SHOT_LOST = 9,            /* the shot is lost */
    COURSE_EVENT_TUBE_POSE_SECOND = 10     /* each second in MOVEMENT_POSE_TUBE */
} CourseEventMessage;

#endif
