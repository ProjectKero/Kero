#include <dolphin/types.h>
#include <string.h>
#include "game/Message.h"
#include "game/WidgetRecord.h"

/* Local extern rather than game/GameHeap.h's own `u32`(=`unsigned long`)-
 * typed prototype - real disasm cross-check (decomp-permuter search)
 * confirms this call site needs the `unsigned int` parameter type to
 * reproduce retail's exact register allocation, an identical-width but
 * distinct-typedef tie-break (see kero_mwcc_typedef_register_alloc
 * memory). */
#include "game/GameHeap.h"

/* The shared resource-load-record manager - see
 * game/ResetResourceRecordManager.c's own extern comment for the full
 * allocation-time layout (`u8 count` header at +0, an active-record
 * bitset byte at +1, a cached resource-slot pointer at +4, `count`
 * fixed-stride 0xD0-byte records starting at +0x10). */
extern u8 *lbl_8029C188;

extern const f32 lbl_8029EDA0; /* 1.0f - real value confirmed via direct DOL float read */
extern const f32 lbl_8029EDBC; /* 0.0f - real value confirmed via direct DOL float read */
extern const f32 lbl_8029EDC8; /* 2.0f - real value confirmed via direct DOL float read; same pooled literal as game/fn_800BB594.c's own +0x74 "rate" default */

/**
 * @note Address: 0x800BB0F4
 * @note Size: 0x16C
 * @note Match: 97.36% (fuzzy)
 *
 * NonMatching, 8/92 insns: a pure register-renaming tiebreak around
 * `maskedCols`/`cols2`/`cellCount`/`bufSize` (retail keeps a different
 * subset live across the `GetFontAtlas`/`GameHeapAlloc` calls). Tried
 * moving the `y`-field store earlier (right after `x`, before the
 * `maskedCols`/`cols2` computations) - zero effect on the compiled
 * bytes either way, so not landed (kept the more readable field-order-
 * matching original). Not chased further.
 *
 * Allocates and initializes one "widget"/"record" from the shared
 * resource-load-record manager `lbl_8029C188` - the real callee behind every
 * "AllocWidgetRecord-allocated UI widget" reference already documented
 * project-wide (game/CharacterSelectState.c, game/SaveSlotSelectState.c,
 * game/MaybeInitSaveScreenState.c, game/MaybeUpdateCourseSelectSelection.c,
 * game/UpdateAttractModeDialogPhase.c, game/fn_8006F690.c, and the 2
 * table-driven actor-event callers game/ActorEventHandlerCluster_80135220.c /
 * game/ActorEventLowOpCluster_80135394.c).
 *
 * Scans the manager's own `count` (+0) capacity against its own
 * active-record bitset (+1) for the first unset bit; if every slot is
 * already in use, returns NULL. Otherwise marks that slot's bit used,
 * zeroes the whole 0xD0-byte record, and initializes it as a text/
 * message-capable widget:
 *   - +0x0/+0x2: the caller's own `x`/`y` screen position, truncated to
 *     s16
 *   - +0x10: `((cols & 0x7f) << 1)` truncated to u8 - a doubled column
 *     count (glyph-grid width for the message typewriter - see
 *     game/AdvanceMessageTypewriter.c's own self+0x0/self+0x10 doc, since
 *     that function's own `arg0` is this exact record pointer, confirmed
 *     via game/fn_800BB594.c's `AdvanceMessageTypewriter(record+0x10, ...)`
 *     call using ITS OWN 0-based record-walk framing, i.e. numerically
 *     the same record this function returns)
 *   - +0x11: `rows` truncated to u8
 *   - +0x18/+0x1a: the shared `GetFontAtlas(0)` context's own
 *     `measureCellWidth`/`measureCellHeight` fields, copied in verbatim
 *   - +0x4/+0x6: a rounded-up-to-16 pixel box width/height, computed
 *     from those same cell metrics times `cols<<1`/`rows` respectively,
 *     plus a fixed 0x20 byte header/padding allowance
 *   - +0x8/+0xc: 0.0f (`lbl_8029EDBC`)
 *   - +0x1c/+0x1d: a default 0x10/0x10 (later overwritten per-widget by
 *     every real caller - see e.g. game/CharacterSelectState.c's own
 *     "+0x1C/+0x1D/+0x20/+0x38" comment)
 *   - +0x15: this record's own bit index into the manager's bitset
 *     (consumed by game/FreeRecordHeapBuffers.c/game/
 *     ToggleRecordFlagAndTeardown.c to clear that same bit on release)
 *   - +0x68: 1.0f (`lbl_8029EDA0`)
 *   - +0x24: a fresh `GameHeapAlloc(cols*rows*8)` glyph-pointer-grid
 *     buffer (`cols*rows` slots, 8 bytes each), zeroed - the same buffer
 *     game/AdvanceMessageTypewriter.c's own self+0x24 doc describes as
 *     "row-major array of resolved glyph-table-entry pointers", and the
 *     same one game/FreeRecordHeapBuffers.c/game/
 *     ToggleRecordFlagAndTeardown.c free back via their own +0x24 field
 *   - +0x7a: `cols*rows` (the glyph-grid's own cell count)
 *   - +0x20: a default 0x2000 flags value
 *   - +0x38: -1 (sentinel - "no texture/index allocated yet")
 *   - +0x64: 2.0f (`lbl_8029EDC8`) - the same pooled literal
 *     game/fn_800BB594.c's own +0x74 "rate" field default uses (this
 *     record's +0x64 is numerically that same +0x74 field once viewed
 *     through fn_800BB594.c's own 0x10-lower 0-based record framing)
 *   - +0x1e: 2
 *
 * Returns the new record pointer, or NULL if the manager has no free slot.
 * Real struct/field names beyond what's cross-confirmed above are still
 * unconfirmed - kept as raw offset casts, matching every other file in this
 * same record cluster (game/FreeRecordHeapBuffers.c,
 * game/ToggleRecordFlagAndTeardown.c, game/fn_800BB594.c).
 *
 * The `if (!maskedCols && !maskedCols) {}` below is a confirmed-necessary but
 * semantically-empty register-allocation perturbation - removing it regresses
 * the match; no real basis for it in retail's own source is claimed.
 */
WidgetRecord *AllocWidgetRecord(s32 x, s32 y, s32 cols, s32 rows) {
    u8 *mgr = lbl_8029C188;
    s32 count = mgr[0];
    s32 i;

    for (i = 0; i < count; i++) {
        if (!(mgr[1] & (1 << i))) {
            u8 *record = mgr + 0x10 + i * 0xD0;
            FontAtlasContext *atlas;
            s32 cols2;
            s32 maskedCols;
            s32 cellCount;
            s32 bufSize;
            s32 tmp;

            mgr[1] |= (1 << i);
            memset(record, 0, 0xD0);

            *(s16 *) (record + 0x0) = (s16) x;
            maskedCols = (cols & 0x7f) << 1;
            cols2 = cols << 1;
            *(s16 *) (record + 0x2) = (s16) y;
            record[0x10] = (u8) maskedCols;
            record[0x11] = (u8) rows;
            if (!maskedCols && !maskedCols) {
                /* empty - see file's own top comment */
            }
            record[0x1f] = 0;

            atlas = (FontAtlasContext *) GetFontAtlas(0);
            cellCount = cols * rows;
            *(u16 *) (record + 0x18) = atlas->measureCellWidth;
            *(u16 *) (record + 0x1a) = atlas->measureCellHeight;

            bufSize = cellCount << 3;

            tmp = (*(s16 *) (record + 0x18) * cols2 + 0xf) & ~0xf;
            tmp += 0x20;
            *(u16 *) (record + 0x4) = (u16) tmp;

            tmp = (rows * *(s16 *) (record + 0x1a) + 0xf) & ~0xf;
            tmp += 0x20;
            *(u16 *) (record + 0x6) = (u16) tmp;

            *(f32 *) (record + 0x8) = lbl_8029EDBC;
            *(f32 *) (record + 0xc) = lbl_8029EDBC;
            record[0x1d] = 0x10;
            record[0x1c] = 0x10;
            record[0x15] = (u8) i;
            *(f32 *) (record + 0x68) = lbl_8029EDA0;

            *(void **) (record + 0x24) = GameHeapAlloc(bufSize);
            memset(*(void **) (record + 0x24), 0, bufSize);

            *(u16 *) (record + 0x7a) = (u16) cellCount;
            *(u16 *) (record + 0x20) = 0x2000;
            *(s32 *) (record + 0x38) = -1;
            *(f32 *) (record + 0x64) = lbl_8029EDC8;
            record[0x1e] = 2;

            return (WidgetRecord *) record;
        }
    }

    return NULL;
}
