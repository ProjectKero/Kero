#ifndef GAME_RESOLVEDCOURSEHANDLE_H
#define GAME_RESOLVEDCOURSEHANDLE_H

#include <dolphin/types.h>

/* Per-course "spawn template" record - the shared record type consumed by
 * ResolvedCourseHandle's own `templates` array (+0x180). Confirmed via 3
 * independent per-template spawn loops that all read the SAME 7 sub-fields
 * the SAME way (game/WorldHubStateInit.c's carousel-planet spawn loop,
 * game/LevelStateAttractMode.c's/game/LevelStateStrokePlay.c's scene-entity
 * spawn loops, and game/ResultsState.c's character-scene loop, which only
 * consumes the position/angle sub-fields):
 *  - kind: selects which per-course-kind descriptor row (g_courseSelectModels-style
 *    tables) to spawn from.
 *  - actorField0x17: copied verbatim into the spawned actor's own +0x17
 *    byte.
 *  - packedSlot: bit-packed into the spawned actor's own +0x1a halfword
 *    (shifted left 6, masked into bits 0x3fc0/0xffc0 depending on caller);
 *    when non-zero AND <= 0x280, ALSO used directly as a 1-based render-
 *    slot index into `g_renderSlotHandleTable` (`g_renderSlotHandleTable[packedSlot - 1] = actor`).
 *  - actorFlags: OR'd into the spawned actor's own +0x10 flags word.
 *  - actorField0x18: copied (as a signed halfword) into the spawned actor's
 *    own +0x18 field; a further +0x800000/+0x00800000 actor flags bit gets
 *    set when this value is >= 0.
 *  - x/y/z: the actor's fixed carousel/scene position, copied into the
 *    actor's own +0x38/+0x3c/+0x40 fields.
 *  - yRotation: this entry's fixed Y-axis carousel rotation angle, fed to
 *    game/BuildRotationMatrices.c's own `fn_801420F8` (Mtx44Identity +
 *    SinCosPoly) to build the actor's own render-transform submatrix.
 *
 * 0x18 (24) bytes/entry - confirmed via every consumer's own `i * 0x18`
 * stride and via `(0x3C0 - 0x180) / 0x18 == 24` dividing evenly. */
typedef struct CourseTemplateEntry {
    u8 kind;             /* +0x00 */
    u8 actorField0x17;   /* +0x01 */
    u16 packedSlot;      /* +0x02 */
    u16 actorFlags;      /* +0x04 */
    s16 actorField0x18;  /* +0x06 */
    f32 x;               /* +0x08 */
    f32 y;                /* +0x0C */
    f32 z;                /* +0x10 */
    f32 yRotation;        /* +0x14 */
} CourseTemplateEntry;

/* Per-zone environment descriptor - 3 raw words, real per-word meaning
 * unconfirmed. Confirmed shape only: a 0xC-byte-stride table of these at
 * ResolvedCourseHandle's own +0x15C (3 entries, ending exactly at +0x180
 * where `templates` begins), indexed by 2 separate caller-supplied byte
 * indices (byte-identical shape confirmed independently in both
 * game/LevelStateAttractMode.c and game/LevelStateStrokePlay.c) and bulk-
 * copied (3 words each) into 2 destination slots in the level's own scene
 * context blob. */
typedef struct CourseZoneRecord {
    s32 word0; /* +0x0 - real meaning unconfirmed */
    s32 word1; /* +0x4 - real meaning unconfirmed */
    s32 word2; /* +0x8 - real meaning unconfirmed */
} CourseZoneRecord;

/* Per-slot environment/theme record - confirmed shape only: a 0x48-byte-
 * stride array of 3 of these at ResolvedCourseHandle's own +0x70 (ending
 * exactly at +0x148 where the post-array f32 pair begins). Confirmed via
 * game/fn_800AD458.c: for each of the first 3 entries whose own `active`
 * flag is set, the ENTIRE 0x48-byte entry (flag included) is bulk-copied
 * onto a resolved object's own +0x70 field and that object's own +0x44
 * flags word gets 0x8000 OR'd in. The bytes past the flag are never
 * independently read/written by name anywhere in the project - kept as
 * plain padding rather than a guessed sub-layout. */
typedef struct CourseThemeRecord {
    u32 active;  /* +0x00 - nonzero => this entry is live; also the first
                  * 4 bytes of the 0x48-byte blob bulk-copied elsewhere */
    u8 pad04[0x40]; /* +0x04 - unconfirmed; copied wholesale along with
                      * `active` but never independently accessed */
    u32 flags;      /* +0x44 - fn_800AD458 sets bit 0x8000 on its copies */
} CourseThemeRecord;

/**
 * Shared "resolved course handle" blob (real backing storage:
 * game/DolphinRuntimeState.c, .bss, 0x3C0 = 960 bytes; was an opaque
 * `u8 lbl_80262718[0x3C0]` byte array). Holds the CURRENTLY SELECTED
 * course's resolved gameplay/scenery/fog parameters - populated by
 * GAME_STATE_WORLD_HUB's own init (game/WorldHubStateInit.c) and
 * consumed throughout actual gameplay by every level-state family (Champion
 * Mode's game/DrawChampionSceneFrame.c/fn_800AD458.c, Attract Mode, Stroke Play, the
 * Results screen, and a wide swath of the aim/turn dispatch-table
 * cluster (game/UpdateChampionSwingPhase.c and 10 siblings) that all forward its own
 * `courseEventId` field straight through), not just the course-select
 * carousel screen itself. 18 consuming files total, confirmed via a full
 * project-wide grep-and-inspect audit (2026-09-12).
 *
 * Field-by-field:
 *  - field50: an `s16` gated `>= 0` and, if so, forwarded verbatim as the
 *    already-landed `fn_80134D70` (game/fn_80134D70.h)'s own `b` (event/
 *    hit-reaction id) argument - see game/fn_800AD458.c. Real deeper
 *    identity beyond "an event id, sometimes -1 meaning none" unconfirmed.
 *  - courseCount: per-currently-selected-world course count - the loop
 *    bound EVERY `templates` consumer uses (richly confirmed, the
 *    project's original documented field for this blob).
 *  - slotCount: a SEPARATE small count (<=5), paired with `slotIds` -
 *    bounds a per-slot `fn_8013A4D4` setup loop in game/fn_800AD458.c,
 *    also fed as a bool into the matching `fn_8013AFCC` finalize call.
 *  - slotIds: 5 raw u16 ids, one per `fn_8013A4D4` slot (game/fn_800AD458.c
 *    only) - real per-id meaning unconfirmed.
 *  - hazardSoundSlot: an `s16` id, gated `!= 0`, forwarded verbatim as
 *    `fn_80134D70`'s own `b` argument at 12 confirmed call sites across
 *    11 files (the aim/turn dispatch cluster, Attract Mode, Stroke Play,
 *    and both course-select hint-menu substeps) - the SAME "event/hit-
 *    reaction id" shape `fn_80134D70` already documents for
 *    game/FinishHitReaction.c/game/ObjectTriggerCheck.c's own `trigger`-id
 *    argument. Named from game/DispatchActorMovementState.c's own already-landed doc
 *    comment, which explicitly calls this "the level's hazard sound slot"
 *    (`lbl_80262718.0x6A`) and gates a hazard-collision accumulator on it
 *    being set; ANOTHER consumer's own file-local comment independently
 *    guesses "hint seen flag" for the same field, but the shared shape
 *    reused verbatim by 10 gameplay-unrelated call sites (attract mode,
 *    stroke play, the aim/turn cluster) makes the richer, more specific
 *    "hazard sound slot" name from DispatchActorMovementState.c's own analysis the better
 *    fit project-wide (per this project's own "use the richest confirmed
 *    usage" naming convention).
 *  - field6C: an `s32`, copied verbatim into `scene->0x8` by
 *    game/fn_800AD458.c only - pointer/handle-shaped, real identity
 *    unconfirmed.
 *  - themeRecords: see CourseThemeRecord above.
 *  - field148/field14C: 2 raw `f32`s, forwarded as the last 2 arguments to
 *    the already-landed `fn_8012D48C` (game/sweep/sweep_8012D48C.c) by
 *    game/fn_800AD458.c only - real meaning unconfirmed.
 *  - fogStartZ/fogEndZ/fogColor: a global fog-zone descriptor applied once
 *    per Champion-mode draw frame (game/DrawChampionSceneFrame.c) via
 *    SetRenderOption(RENDER_OPTION_FOG_START_Z/FOG_END_Z/FOG_COLOR) -
 *    fogEndZ doubles as the enable gate (fog is only turned on when
 *    `fogEndZ > 0.0f`).
 *  - zones: see CourseZoneRecord above.
 *  - templates: see CourseTemplateEntry above - the project's original
 *    richly-documented per-course spawn-template array, bounded by
 *    `courseCount` (though the storage itself holds up to 24 entries).
 *
 * pad20/pad38/pad52/pad56/pad64 are genuinely unconfirmed byte ranges - no
 * consuming file anywhere in the project accesses any offset inside them -
 * kept as plain byte padding rather than invented fields/names, per this
 * project's own standing rule (kero_data_structure_not_just_bytes): don't
 * guess a name/type for bytes with no confirmed access site.
 *
 * +0x00-0x34 (formerly all of unconfirmed `pad0`): 5 confirmed
 * count/offset/size triples, found via game/ResolveCourseHandle.c (the real
 * per-course/state "resolve the raw DVD blob into this struct, then build
 * derived scene-side tables from it" step, invoked by the already-
 * landed game/fn_800AD458.c). Each triple describes one variable-length
 * trailing section of the SAME raw blob this struct's own first 0x3C0
 * bytes are bulk-copied from (self-describing container format, same
 * general idea as game/ParseResourceBlobAndComputeBounds.c's `blob`
 * parameter, which shares several of the exact same helper calls -
 * AppendTextureCacheEntry/AddTexObjCacheEntry - and per-record stride idioms):
 *  - poolNodeInitRecord{Count,Offset,Extra}: fed straight into the still-
 *    undecompiled fn_800A1878 (count/data-pointer/extra, plus a 4th,
 *    unrelated bias value from scene->shapeTable's own +4 field)
 *    to build scene->poolNodeListHead.
 *  - shapeRecord{Count,Offset,Size}: a `u32 offsetTable[count+1]` (16-
 *    byte aligned) followed immediately by `count` variable-length shape
 *    records (per-record real size = offsetTable[i+1]-offsetTable[i]);
 *    each record is appended into scene->shapeTable via the
 *    already-landed AppendTableEntry8, then either zeroed at its own
 *    +0x2A/+0x2C or (if a field0x50-derived bias is positive) has that
 *    bias added into each of its own variable-count +0x20 sub-array
 *    entries' +0xE u16 field - result cached at scene->field0x68.
 *  - indexFixupRecord{Count,Offset}: `count` raw records, each resolved
 *    via the still-undecompiled AppendTextureCacheEntry(scene->field0x50,
 *    record) into a result whose own +0x1E count gates adding a
 *    generation-like bias (scene->field0x54's own +4 field) into
 *    every one of that many non-negative signed 16-bit slots in the
 *    result's own +0x20 sub-array (0x28-byte stride, +8 sub-offset) -
 *    the EXACT same idiom game/ParseResourceBlobAndComputeBounds.c's own
 *    pass 2 already documents for an near-identical record shape.
 *  - texCacheRecord{Count,Offset,Size}: `count` variable-size records
 *    (each one's own +8 field is its real byte size, +0x20-byte header),
 *    each registered via the still-undecompiled
 *    AddTexObjCacheEntry(scene->field0x54, record+0x20, record) - the
 *    SAME call shape game/ParseResourceBlobAndComputeBounds.c's own pass
 *    1 uses - result cached at scene->field0x6C.
 *  - eventScriptBlob{Offset,Size}: passed whole (no per-record loop here)
 *    to the still-undecompiled fn_80134BC4(scene->eventRecords,
 *    blob) - per include/game/ActorEventRecord.h's own doc comment, THIS
 *    is the real actor-event bytecode container format
 *    (`u32 entryCount; u32 offsetTable[entryCount]; u32 codeWordCount;
 *    s16 codes[codeWordCount]; ...`).
 * ambientTrackSlot2/3 (within the old `pad64` range) are 2 more newly-
 * confirmed u16 fields, each gated `!= 0xFFFF` and, if so, ALSO forwarded
 * as `LoadAndPlayAmbientTrackFromDvd`'s own 2nd argument (the same
 * "value reused as both the gate and the argument" idiom used elsewhere
 * in this project).
 */
typedef struct ResolvedCourseHandle {
    u32 poolNodeInitRecordCount;       /* +0x00 */
    u32 poolNodeInitRecordOffset;      /* +0x04 */
    u32 poolNodeInitRecordExtra;       /* +0x08 */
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
    s16 field50;                       /* +0x50 */
    u8 pad52[2];                       /* +0x52 - unconfirmed */
    u8 courseCount;                    /* +0x54 */
    u8 slotCount;                      /* +0x55 */
    u8 pad56[4];                       /* +0x56 - unconfirmed */
    u16 slotIds[5];                    /* +0x5A */
    u8 pad64[2];                       /* +0x64 - unconfirmed */
    u16 ambientTrackSlot2;             /* +0x66 - gated `!= 0xFFFF`, also LoadAndPlayAmbientTrackFromDvd(2, .)'s own 2nd arg */
    u16 ambientTrackSlot3;             /* +0x68 - gated `!= 0xFFFF`, also LoadAndPlayAmbientTrackFromDvd(3, .)'s own 2nd arg */
    s16 hazardSoundSlot;               /* +0x6A */
    s32 field6C;                       /* +0x6C */
    CourseThemeRecord themeRecords[3]; /* +0x70 */
    f32 field148;                      /* +0x148 */
    f32 field14C;                      /* +0x14C */
    f32 fogStartZ;                     /* +0x150 */
    f32 fogEndZ;                       /* +0x154 - also the fog-enable gate */
    u32 fogColor;                      /* +0x158 */
    CourseZoneRecord zones[3];         /* +0x15C */
    CourseTemplateEntry templates[24]; /* +0x180 */
} ResolvedCourseHandle;

extern ResolvedCourseHandle g_resolvedCourseHandle;

#endif
