#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <string.h>
#include <game/GameHeap.h>
#include <game/RenderPipelineState.h>
#include "game/fn_8012C4F0.h"
#include "game/fn_8012D658.h"
#include "game/fn_8012DA44.h"

/* This function's own 0x60-byte header, built fresh here and returned
 * directly as the whole handle (unlike game/InsertRenderSlotKeyRecordSlow.c's/
 * game/InsertRenderSlotKeyRecordFast.c's separate bump-pool-node + heap-copy split): the
 * caller's raw `data` blob is copied in immediately after this header, in
 * the SAME GameHeapAlloc allocation - the returned pointer IS both the
 * header and (at +0x60) the copied blob. Field names beyond the confirmed
 * offsets/roles below are unconfirmed; no real struct name found anywhere
 * else in this project. */
typedef struct ParsedBlobHeader {
    u8 flags;             /* 0x00 - bit 0 set if any record below (pass 3) was flagged 1 */
    u8 type;                /* 0x01 - always 3 */
    u16 recordCount;          /* 0x02 - copy of the raw blob's own record count (blob+0x18) */
    void **recordTable;        /* 0x04 - the raw blob's own record-offset table (blob+0x1C's target), fixed up in place to hold absolute pointers instead of blob-relative offsets (pass 3) */
    u32 extraCount;              /* 0x08 - copy of the raw blob's own trailing-table count (blob+0x28) */
    void **extraTable;             /* 0x0C - recordTable + recordCount, only set if extraCount != 0 */
    u8 unk10[0x48];
    u16 texCacheGeneration;          /* 0x58 - RenderState.texCacheBase array's own +4 word, truncated to u16 (see below) */
    u16 messageTexCacheGeneration;     /* 0x5A - RenderState.messageTexCacheBase array's own +4 word, truncated to u16 */
} ParsedBlobHeader; /* size 0x60 */

/* g_renderState - see include/game/RenderPipelineState.h's own RenderState
 * definition. This function only touches 2 confirmed fields:
 * texCacheBase (+0x116C, 0x40-byte-stride entries, see
 * game/GetTexCacheEntryPtr.c) and messageTexCacheBase (+0x1168, 0x24-byte-
 * stride entries, see game/GetMessageTexCacheSlot.c) - both real, already-
 * named fields confirmed elsewhere in this project, not a fresh guess. */
extern u8 lbl_8029A810[0x1420];

/* FLT_MAX / -FLT_MAX - identity elements for the elementwise min/max
 * (bounding-box) accumulation loop below. Confirmed by reading these two
 * raw words directly from the retail DOL's own .sdata2 (0x7F7FFFFF /
 * 0xFF7FFFFF, i.e. +FLT_MAX / -FLT_MAX). */
extern f32 lbl_8029FEF0;
extern f32 lbl_8029FEF4;

/* Still-undecompiled callees, both immediate text-cache-cluster neighbors
 * of already-confirmed helpers: fn_8012DA44 starts exactly where
 * GetTexCacheEntryPtr.c's GetTexCacheEntryPtr (0x8012DA30, size 0x14)
 * ends, and fn_8012D658 sits in the same run as GetMessageTexCacheSlot.c's
 * GetMessageTexCacheSlot (0x8012D54C) - strongly suggesting these are the
 * real "register/find an entry in that cache array" helpers those small
 * pure-offset-math getters serve, though neither body is decompiled yet.
 * Arg counts/types below are confirmed via disasm (m2c's own naive
 * guesses agreed with all 3 signatures). */

/**
 * @note Address: 0x8013B5C4
 * @note Size: 0x29C
 * @note Match: 92.29%
 *
 * first-time decompile. Sibling of game/InsertRenderSlotKeyRecordSlow.c/game/InsertRenderSlotKeyRecordFast.c
 * (same string-keyed hash-table cluster feeding game/AllocRenderSlotFromKey.c),
 * but with a very different shape: instead of hashing a `key` into a
 * bucket, this one parses a whole raw resource `data` blob (almost
 * certainly a message/text-layout resource, given it exclusively drives
 * `g_renderState`'s 2 texture-cache arrays - see below) into one fresh
 * combined allocation, and computes an axis-aligned bounding box
 * (`*outVecA`/`*outVecB`, elementwise min/max) over a table of records
 * inside it - very plausibly the on-screen box size for a piece of UI
 * text, feeding the same hint/message-widget family as
 * game/HubTransitionUpdate.c's `SetupHubTransitionHintWidget`.
 *
 * Allocates `(dataSize + 0x60 + 0xF) & ~0xF` bytes (own 0x60-byte header
 * rounded-up-to-16 combined with the caller's data, one allocation, not
 * game/InsertRenderSlotKeyRecordSlow.c's separate bump-pool-node + heap-copy split); on
 * failure returns NULL immediately (no side effects). Reads
 * `g_renderState.texCacheBase`/`g_renderState.messageTexCacheBase`
 * (`lbl_8029A810`'s own confirmed +0x116C/+0x1168 fields - see
 * include/game/RenderPipelineState.h), zero-fills its own header, memcpy's the
 * caller's blob in right after it, and caches each cache array's own +4
 * word (truncated to u16) into the header's own +0x58/+0x5A.
 *
 * The copied blob's own header (raw offsets, real field names/layout
 * unconfirmed) drives 3 separate passes: (1) `blob[0]` entries starting at
 * `blob+blob[1]`, each a variable-size record (`+0x20` header, sized by
 * its own `+8` field) forwarded whole to the still-undecompiled
 * `fn_8012DA44(texCacheBase, record+0x20, record)` - presumably
 * registering each one into the texture cache; (2) `blob[3]` entries
 * starting at `blob+blob[4]`, each looked up via the still-undecompiled
 * `fn_8012D658(messageTexCacheBase, record)`, which - if its result's own
 * `+0x1E` byte (a count) is nonzero - adds the cached `texCacheGeneration`
 * into every one of that many signed 16-bit slots (`0x28`-byte stride,
 * `+8` sub-offset) of the result's own `+0x20` sub-array, but only when a
 * slot's current value isn't already negative (plausibly relocating
 * glyph/texture-page indices to point past the entries pass 1 just
 * registered); (3) `blob[6]` records via a `blob[7]`-based offset table
 * (fixed up from blob-relative to absolute IN PLACE, first use only - this
 * is why the table can't be walked twice) - each record's own `+0xC`
 * byte's bit 0 gates whether it participates in the bounding box (bit
 * clear: calls `fn_8012C4F0(record, messageTexCacheGeneration)`, now
 * landed TRUE 100% - real behavior is NOT computing min/max (the earlier
 * guess here was wrong): it adds `messageTexCacheGeneration` into each
 * of `record`'s own variable-size sub-entries' `+0xE` u16 field, the
 * same class of index-fixup pass 2 above does for its own record type -
 * then folds `record`'s `Vec` at +0x0 into a running
 * elementwise MIN at `*outVecA` and its `Vec` at +0x10 into a running
 * elementwise MAX at `*outVecB`; bit set: instead ORs `6` into the
 * record's own `+0xC` byte and `1` into the header's own `+0x0` byte,
 * contributing nothing to the bounding box).
 *
 * Finishes by writing the header's own `type` (3), `recordCount` (copied
 * from `blob[6]`), `recordTable` (the now-fixed-up absolute pointer table
 * from pass 3), and `extraCount` (copied from `blob[10]`) - and, only if
 * `extraCount != 0`, `extraTable = recordTable + recordCount` (the very
 * next table packed right after the record table in the same blob).
 * Returns the header pointer (never NULL past the initial alloc check).
 *
 * NonMatching, verified via `elfutil.py diff --full` on a freshly rebuilt
 * object (87/170 raw instruction mismatches; raw_bytes_match confirms 86
 * real byte differences, not a display artifact) - but the compiled size
 * is byte-EXACT at 0x29C (668 bytes), and every mismatch is a pure
 * register-number/addressing-mode substitution (e.g. retail's `r24`/`r25`/
 * `r28`/`r30` vs this compile's `r25`/`r24`/`r30`/`r31` for the same 4
 * cross-call-surviving values, and retail computing the memcpy dest as a
 * fresh `node+0x60` at the call site vs this compile hoisting a `blob`
 * local first) - no control-flow, call-argument, or field-offset
 * differences at all; every `bl` target/branch/table lookup lines up
 * 1:1 with retail in the same relative order. Single-exit-point
 * restructuring (originally had an early `return NULL`, which retail
 * doesn't - it falls through to the same tail with `node` already NULL)
 * fixed the earlier 8-byte oversize down to an exact match; re-reading
 * (never caching) `blob`'s own count fields at the 3rd-pass loop bound
 * and the tail's header-field writes (matching retail's own repeated
 * reloads) fixed the earlier mtctr-vs-plain-loop shape mismatch in pass
 * 2's inner loop. Tried a real decomp-permuter run (tools/permuter_work,
 * GC/2.7 + `-use_lmw_stmw on`, matching this file's own `ninja -t
 * commands` flags) twice now: an initial ~14000-iteration run found a
 * score 1185 vs 1600 candidate previously (incorrectly) noted here as
 * "genuine, not fake." UPDATE 2026-09-06: a longer ~26000-iteration
 * re-run reconfirmed 1185 as the ceiling (never improved further), and
 * this time the candidate was actually applied to real source, rebuilt,
 * and checked against report.json - fuzzy_match_percent did NOT move at
 * all (92.29% before and after), despite the permuter's own score
 * improving and the compiled object genuinely differing byte-for-byte.
 * A real instance of this project's documented scorer-vs-ground-truth
 * gap (see kero_permuter_playbook's "never trust the printed score
 * alone" rule) - reverted, not landed. Not chased further.
 * Real struct/field names beyond `g_renderState`'s 2 already-confirmed
 * fields are unconfirmed, and `fn_8012DA44`/`fn_8012D658`'s own bodies
 * are still opaque `extern` calls (`fn_8012C4F0` now landed, see its
 * own file). Sole confirmed caller:
 * game/InsertRenderSlotKeyRecordFast.c (as `ParseResourceBlobAndComputeBounds(data, dataSize, &node->vecA,
 * &node->vecB)`).
 */
void *ParseResourceBlobAndComputeBounds(void *data, s32 dataSize, void *outVecA, void *outVecB) {
    void *texCacheBase;
    void *messageTexCacheBase;
    ParsedBlobHeader *node = (ParsedBlobHeader *) GameHeapAlloc((dataSize + 0x6F) & ~0xF);
    u8 *blob;
    s32 count;
    void **table;
    s32 i;

    if (node != NULL) {
    texCacheBase = *(void **) (lbl_8029A810 + 0x116C);
    messageTexCacheBase = *(void **) (lbl_8029A810 + 0x1168);

    memset(node, 0, 0x60);
    memcpy((u8 *) node + 0x60, data, dataSize);
    node->texCacheGeneration = (u16) *(s32 *) ((u8 *) texCacheBase + 4);
    blob = (u8 *) node + 0x60;
    node->messageTexCacheGeneration = (u16) *(s32 *) ((u8 *) messageTexCacheBase + 4);

    count = *(s32 *) ((u8 *) node + 0x60);
    if (count != 0) {
        u8 *entry = blob + *(s32 *) (blob + 0x4);

        for (i = 0; i < count; i++) {
            fn_8012DA44(texCacheBase, entry + 0x20, entry);
            entry += *(s32 *) (entry + 8) + 0x20;
        }
    }

    count = *(s32 *) (blob + 0xC);
    if (count != 0) {
        u8 *entry = blob + *(s32 *) (blob + 0x10);
        u16 generation = node->texCacheGeneration;

        for (i = 0; i < count; i++) {
            u8 *result = (u8 *) fn_8012D658(messageTexCacheBase, entry);

            /* `result`'s own +0x1E count is re-read fresh from memory for
             * the initial zero-check, the loop bound, AND the entry-
             * stepping below (3 separate loads in retail's own disasm,
             * never cached into a local) - same "re-read, don't cache a
             * struct field" convention as every other raw-cast access in
             * this project. */
            if (*(u8 *) (result + 0x1E) != 0) {
                s32 j;
                s32 off;

                for (j = 0, off = 0; j < *(u8 *) (result + 0x1E); j++, off += 0x28) {
                    u8 *base = *(u8 **) (result + 0x20);
                    s16 *slot = (s16 *) (base + off + 8);
                    if (*slot >= 0) {
                        *slot += generation;
                    }
                }
            }
            entry += *(u8 *) (result + 0x1E) * 0x28 + 0x20;
        }
    }

    {
        Vec *min = (Vec *) outVecA;
        Vec *max = (Vec *) outVecB;

        min->x = min->y = min->z = lbl_8029FEF0;
        max->x = max->y = max->z = lbl_8029FEF4;
    }

    /* Fixed-up-in-place absolute pointer table, computed once up front and
     * kept live in a register for the whole loop below (unlike the loop's
     * OWN bound, `blob`+0x18, which retail re-reads fresh every iteration
     * - see the loop condition). */
    table = (void **) (blob + *(s32 *) (blob + 0x1C));

    for (i = 0; i < *(s32 *) (blob + 0x18); i++) {
        u32 *slotAsWord = (u32 *) (table + i);
        u8 *record;
        u8 recFlags;

        *slotAsWord += (u32) blob;
        record = (u8 *) table[i];
        recFlags = *(record + 0xC);

        if (!(recFlags & 1)) {
            Vec *min = (Vec *) outVecA;
            Vec *max = (Vec *) outVecB;
            Vec *recMin = (Vec *) record;
            Vec *recMax = (Vec *) (record + 0x10);

            fn_8012C4F0(record, node->messageTexCacheGeneration);

            if (min->x > recMin->x) min->x = recMin->x;
            if (min->y > recMin->y) min->y = recMin->y;
            if (min->z > recMin->z) min->z = recMin->z;
            if (max->x < recMax->x) max->x = recMax->x;
            if (max->y < recMax->y) max->y = recMax->y;
            if (max->z < recMax->z) max->z = recMax->z;
        } else {
            *(record + 0xC) = recFlags | 6;
            node->flags |= 1;
        }
    }

    /* Every field below is re-read fresh from `blob`/`node` right here,
     * not reused from any local computed earlier (retail's own disasm
     * re-loads `blob`+0x18 AND `blob`+0x28 twice each, plus reloads
     * `node->recordTable` itself rather than keeping the `table` local
     * alive this far - only `table` survives as a register for the loop
     * above, none of these tail fields do). */
    node->type = 3;
    node->recordCount = (u16) *(s32 *) (blob + 0x18);
    node->recordTable = table;
    node->extraCount = *(u32 *) (blob + 0x28);
    if (*(u32 *) (blob + 0x28) != 0) {
        node->extraTable = (void **) node->recordTable + *(s32 *) (blob + 0x18);
    }
    }

    return node;
}
