#include <dolphin/types.h>
#include <string.h>
#include "m2c_macros.h"
#include "game/ResolveCourseHandle.h"
#include "game/Scene.h"
#include "game/ResolvedCourseHandle.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/GameHeap.h"
#include "game/AppendTableEntry8.h"
#include "game/AppendTextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/fn_800A1878.h"
#include "game/fn_80134BC4.h"
#include "game/StopAmbientTrack.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/DolphinRuntimeState.h"

/* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment */

/**
 * @note Address: 0x800A150C
 * @note Size: 0x36C
 * @note Match: 96.50% (fuzzy)
 *
 * NonMatching: hoisting `shapeTable`'s own declaration above its
 * sibling `GameHeapAlloc` call (matching retail's real load-before-
 * call scheduling for that one field) closed 1 real diff (95.58%->
 * 96.50%). The remaining ~110-instruction gap is a pervasive register-
 * rotation tiebreak across the whole function (same locals, different
 * physical GPRs throughout) - not a quick declaration-order fix,
 * permuter candidate.
 *
 * First-time decompile of a previously fully-unclaimed gap - the real
 * per-course/state "resolve the raw DVD asset blob into g_resolvedCourseHandle,
 * then build every scene-side table derived from it" step, called
 * once at the very top of the already-landed game/fn_800AD458.c (the
 * per-course/state actor-data loader). Sole confirmed caller (via
 * `find_bl_callers` against build/orig_main.dol): game/fn_800AD458.c.
 *
 * Real 2-arg signature, NOT the previous 0-arg placeholder: `scene`
 * arrives "for free" (still live in r3 at the call site, never reloaded)
 * and `tableEntry` is a real, previously-dropped argument - retail's own
 * fn_800AD458 disasm shows r4 (its own `arg1`) untouched from function
 * entry all the way to this call, i.e. fn_800AD458's own `arg1` is
 * forwarded verbatim as this function's `tableEntry`, NOT genuinely dead
 * as an earlier pass of that file's doc comment claimed - see that file's
 * own corrected comment. Every real caller of fn_800AD458 passes
 * `g_stateAssetTable + N` as `arg1`, confirming `tableEntry` really is a
 * DVD asset-table entry pointer, matching LoadDvdAssetEntry's own
 * documented `tableEntry` parameter exactly (forwarded straight through,
 * never dereferenced by this function itself either).
 *
 * Real logic, in order:
 * 1) Frees scene's own +0x68/+0x6C fields if set (stale tables
 *    from a previously-loaded course), nulling each - the same
 *    "GameHeapFree(ptr); ptr = 0;" idiom game/ResetScene.c's
 *    own teardown uses for the SAME 2 fields (this is the load-time
 *    counterpart, not a duplicate of that teardown).
 * 2) Zeroes the whole 640-entry g_renderSlotHandleTable.
 * 3) Loads the raw course-data blob via LoadDvdAssetEntry(tableEntry,
 *    &rawSize) (the real LZ+zlib DVD-asset pipeline - see that file's own
 *    comment); `rawSize` is written but never read again here (an
 *    LoadDvdAssetEntry-required out-param, genuinely unused past the
 *    call, same "real but locally-dead" shape as this function's own
 *    `tableEntry` was from fn_800AD458's side before this fix).
 * 4) Reads 3 "generation"/bias words, one each from scene's own
 *    field0x54/field0x50/shapeTable sub-objects' own +4 field (all 3
 *    "Counted*Array"-style allocations per include/game/Scene.h) -
 *    used later as fix-up biases. This is the first confirmed external
 *    (non-Init/Reset) reader of scene->field0x54's own bytes.
 * 5) Bulk-copies the raw blob's first 0x3C0 bytes into g_resolvedCourseHandle
 *    (the struct's own OLD backing name was a bare `lbl_80262718[0x3C0]`
 *    byte array - see include/game/ResolvedCourseHandle.h). The struct's
 *    own newly-confirmed count/offset/size fields (formerly all
 *    unconfirmed `pad0`) describe up to 5 further variable-length
 *    sections of the SAME raw blob - see that header's own top comment
 *    for the full breakdown of each one (poolNodeInitRecord/shapeRecord/
 *    indexFixupRecord/texCacheRecord/eventScriptBlob). This function
 *    parses every one of them:
 *    a) poolNodeInitRecord{Count,Offset,Extra}, plus the shapeTable
 *       generation bias, forwarded to the still-undecompiled
 *       fn_800A1878 to build scene->poolNodeListHead (or NULL if
 *       the count is 0).
 *    b) indexFixupRecord{Count,Offset}: walks `count` raw records via the
 *       still-undecompiled AppendTextureCacheEntry(scene->field0x50, record) -
 *       the EXACT same call shape game/ParseResourceBlobAndComputeBounds.c's
 *       own pass 2 already documents for a near-identical record type -
 *       and, for each resolved result whose own +0x1E count is nonzero,
 *       adds the field0x54-derived bias into every one of that many
 *       non-negative signed 16-bit slots in the result's own +0x20
 *       sub-array (0x28-byte stride, +8 sub-offset).
 *    c) shapeRecord{Count,Offset,Size}: allocates+copies a
 *       `u32 offsetTable[count+1]` (16-byte aligned) followed by `count`
 *       variable-length shape records (real per-record size =
 *       offsetTable[i+1]-offsetTable[i]); each record is appended into
 *       scene->shapeTable via the already-landed AppendTableEntry8
 *       (TRUE 100%, see that file), then either zeroed at its own
 *       +0x2A/+0x2C (bit 0 of its own +0xC flags byte set) or, if the
 *       field0x50-derived bias is positive, has that bias added into
 *       every one of its own variable-count +0x20 sub-array entries' own
 *       +0xE u16 field. Result cached at scene->field0x68.
 *    d) texCacheRecord{Count,Offset,Size}: allocates+copies `count`
 *       variable-size records (each one's own +8 field is its real byte
 *       size, +0x20-byte header), each registered via the still-
 *       undecompiled AddTexObjCacheEntry(scene->field0x54, record+0x20,
 *       record) - the SAME call shape game/ParseResourceBlobAndComputeBounds.c's
 *       own pass 1 uses. Result cached at scene->field0x6C.
 *    e) eventScriptBlob{Offset,Size}: allocates+copies the whole blob
 *       (gated on `Size != 0`, no separate count - no per-record loop
 *       here) and passes it whole to the still-undecompiled
 *       fn_80134BC4(scene->eventRecords, blob) - per
 *       include/game/ActorEventRecord.h's own doc comment (found by
 *       tracing that function's only real writer), THIS is the real
 *       actor-event bytecode container format.
 * 6) Frees the raw blob (GameHeapFree).
 * 7) Adds the field0x54-derived bias into every one of
 *    g_resolvedCourseHandle's own `slotCount` `slotIds` entries - the
 *    SAME bias value used in step 5b above, confirmed via the same
 *    register staying live the whole function.
 * 8) Stops ambient-track channels 7 down to 2 (StopAmbientTrack, a real
 *    do-while - retail's own r21 starts at 7 unconditionally, no leading
 *    compare).
 * 9) Starts up to 2 new ambient tracks via LoadAndPlayAmbientTrackFromDvd:
 *    channel 2 if g_resolvedCourseHandle.ambientTrackSlot2 != 0xFFFF
 *    (that same field value is ALSO the call's own 2nd argument), then
 *    channel 3 the same way with ambientTrackSlot3 - 2 more newly-
 *    confirmed fields (were inside the old unconfirmed `pad64` range).
 * 10) Returns 1 unconditionally (every path reaches the same tail) -
 *     never checked by the sole real caller (a bare statement call), but
 *     modeled honestly to match retail's own `li r3, 1` epilogue.
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_800A150C_text.s) + full
 * ground-truth disasm cross-check. m2c's own raw reading had 2 real bugs
 * fixed by hand: it reported BOTH `scene` and `tableEntry` as
 * "read from unset register" (its own signature-inference heuristic
 * assumes a leaf-of-the-gap function takes 0 args when nothing ELSE in
 * the same .s file defines them - not evidence of a real 0-arg call, see
 * this project's own repeatedly-confirmed "dead-argument-forwarding"
 * gotcha), and it under-counted fn_800A1878's own real call to 5
 * arguments (dropping the `count` value, since m2c's window for "still
 * live before this call" heuristic didn't credit a register loaded
 * several instructions earlier for an unrelated null-check and then
 * reused unmodified - ground-truth disasm confirms r5 IS explicitly
 * still holding `poolNodeInitRecordCount` at the `bl`, alongside the 4
 * other consecutively-set r3/r4/r6/r7/r8 registers, for a real 6-argument
 * call).
 *
 * NonMatching, 95.58% fuzzy (byte-exact 876/876 bytes, objdiff-cli:
 * mnemonic/operand-structure-identical instruction-for-instruction,
 * every relocation target/call-order/field-offset lines up 1:1 with
 * retail) - the entire remaining gap is a whole-function register-number
 * substitution (e.g. retail's scene/ch/raw end up in r30/r31/r21,
 * this compile's own equally-valid allocation lands them in r31/r27/r26
 * instead), not a logic/structure difference. Closed most of an initial,
 * much larger gap (928 bytes/~28% fuzzy on the first pass) via 2 real
 * fixes: (1) an explicit `ResolvedCourseHandle *ch = &g_resolvedCourseHandle;`
 * local, reused everywhere instead of the bare global name, to stop MWCC
 * recomputing the `lis/addi g_resolvedCourseHandle@ha/@l` address pair
 * fresh at every one of its ~14 use sites; (2) hoisting
 * `scene->field0x50`/`field0x54` into per-block locals declared
 * right before their own loops (matching retail's own real "load once,
 * reuse across every iteration" shape) instead of re-reading the struct
 * field inline inside each loop body. A real decomp-permuter run
 * (genetic mode, `-j 18`, ~4500 iterations before being stopped) found
 * one candidate (score 1045, from a starting ~1200) that superficially
 * scores better under the permuter's own mnemonic-similarity metric by
 * hoisting `scene->shapeTable` into a single top-of-function local
 * reused for both `shapeTableGeneration`'s computation AND the later
 * `shapeRecordCount` block's own `AppendTableEntry8` list argument - but
 * applying it for real regresses the compiled size to 872 bytes (4 bytes
 * SHORTER than retail's real 876), proving retail genuinely DOES read
 * `scene->shapeTable` twice, independently, rather than caching it
 * across that whole span - a confirmed case of the permuter's own scorer
 * being fooled (per this project's own documented "never a correctness
 * oracle" caveat), not a real fix - tried, verified via a real rebuild,
 * and reverted. Not chased further given the size of the remaining
 * whole-function tie-break.
 */
s32 ResolveCourseHandle(Scene *scene, char **path) {
    /* Kept live in a register across the whole function (same as retail's
     * own r31) - referencing the global directly at every use site instead
     * would make MWCC recompute the `lis/addi g_resolvedCourseHandle@ha/@l`
     * address pair fresh each time instead of caching it once. */
    ResolvedCourseHandle *ch = &g_resolvedCourseHandle;
    s32 rawSize;
    void *raw;
    u32 indexBias;
    u32 field50Bias;
    u32 shapeTableGeneration;
    s32 i;

    if (scene->field0x68 != NULL) {
        GameHeapFree(scene->field0x68);
        scene->field0x68 = NULL;
    }
    if (scene->field0x6C != NULL) {
        GameHeapFree(scene->field0x6C);
        scene->field0x6C = NULL;
    }

    memset(g_renderSlotHandleTable, 0, 0xA00);

    raw = LoadDvdAssetEntry(path, &rawSize);

    indexBias = M2C_FIELD(scene->field0x54, u32 *, 4);
    field50Bias = M2C_FIELD(scene->field0x50, u32 *, 4);
    shapeTableGeneration = scene->shapeTable->count;

    memcpy(ch, raw, 0x3C0);

    if (ch->poolNodeInitRecordCount != 0) {
        scene->poolNodeListHead = fn_800A1878(scene->actorPool, 0,
            ch->poolNodeInitRecordCount,
            (u8 *) raw + ch->poolNodeInitRecordOffset,
            ch->poolNodeInitRecordExtra, shapeTableGeneration);
    } else {
        scene->poolNodeListHead = NULL;
    }

    if (ch->indexFixupRecordCount != 0) {
        u32 count = ch->indexFixupRecordCount;
        u8 *rec = (u8 *) raw + ch->indexFixupRecordOffset;
        void *field50 = scene->field0x50;

        for (i = 0; i < (s32) count; i++) {
            void *result = AppendTextureCacheEntry(field50, rec);

            if (M2C_FIELD(result, u8 *, 0x1E) != 0) {
                s32 j;
                s32 off;

                for (j = 0, off = 0; j < (s32) M2C_FIELD(result, u8 *, 0x1E); j++, off += 0x28) {
                    u8 *base = M2C_FIELD(result, u8 **, 0x20);
                    s16 *slot = (s16 *) (base + off + 8);

                    if (*slot >= 0) {
                        *slot += indexBias;
                    }
                }
            }
            rec += M2C_FIELD(result, u8 *, 0x1E) * 0x28 + 0x20;
        }
    }

    if (ch->shapeRecordCount != 0) {
        u32 count = ch->shapeRecordCount;
        u32 size = ch->shapeRecordSize;
        u8 *shapeBlobRaw = (u8 *) raw + ch->shapeRecordOffset;
        ShapeTable *shapeTable = scene->shapeTable;
        u8 *shapeBlob = (u8 *) GameHeapAlloc(size);
        u32 *offsetTable = (u32 *) shapeBlob;
        u8 *record;

        memcpy(shapeBlob, shapeBlobRaw, size);

        record = (u8 *) (((u32) shapeBlob + (count + 1) * 4 + 0xF) & ~0xF);
        for (i = 0; i < (s32) count; i++) {
            AppendTableEntry8(shapeTable, record);

            if (M2C_FIELD(record, u8 *, 0xC) & 1) {
                M2C_FIELD(record, u32 *, 0x2C) = 0;
                M2C_FIELD(record, u16 *, 0x2A) = 0;
            } else if ((s32) field50Bias > 0) {
                u8 *sub = record + 0x20;
                s32 j;

                for (j = 0; j < (s32) M2C_FIELD(record, u16 *, 0xE); j++) {
                    M2C_FIELD(sub, u16 *, 0xE) = (u16) (M2C_FIELD(sub, u16 *, 0xE) + field50Bias);
                    sub += M2C_FIELD(sub, u32 *, 0x20);
                }
            }
            record += offsetTable[i + 1] - offsetTable[i];
        }
        scene->field0x68 = shapeBlob;
    }

    if (ch->texCacheRecordCount != 0) {
        u32 count = ch->texCacheRecordCount;
        u32 size = ch->texCacheRecordSize;
        void *field54 = scene->field0x54;
        u8 *texCacheBlobRaw = (u8 *) raw + ch->texCacheRecordOffset;
        u8 *texCacheBlob = (u8 *) GameHeapAlloc(size);
        TexImageDesc *image;

        memcpy(texCacheBlob, texCacheBlobRaw, size);
        image = (TexImageDesc *) texCacheBlob;

        for (i = 0; i < (s32) count; i++) {
            AddTexObjCacheEntry(field54, image + 1, image);
            image = (TexImageDesc *) ((u8 *) image + image->size) + 1;
        }
        scene->field0x6C = texCacheBlob;
    }

    if (ch->eventScriptBlobSize != 0) {
        u32 size = ch->eventScriptBlobSize;
        u8 *eventBlobRaw = (u8 *) raw + ch->eventScriptBlobOffset;
        void *eventBlob = GameHeapAlloc(size);

        memcpy(eventBlob, eventBlobRaw, size);
        fn_80134BC4((u8 *) scene->eventRecords, (u8 *) eventBlob);
    }

    GameHeapFree(raw);

    for (i = 0; i < (s32) ch->slotCount; i++) {
        ch->slotIds[i] += indexBias;
    }

    i = 7;
    do {
        StopAmbientTrack(i);
        i--;
    } while (i >= 2);

    if (ch->ambientTrackSlot2 != 0xFFFF) {
        LoadAndPlayAmbientTrackFromDvd(2, ch->ambientTrackSlot2);
    }
    if (ch->ambientTrackSlot3 != 0xFFFF) {
        LoadAndPlayAmbientTrackFromDvd(3, ch->ambientTrackSlot3);
    }

    return 1;
}
