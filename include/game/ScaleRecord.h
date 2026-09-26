#ifndef GAME_SCALERECORD_H
#define GAME_SCALERECORD_H

#include <dolphin/types.h>
#include "game/CurveKey.h"

/**
 * Heap-allocated (NOT global) 0x88-byte "curve/range reference descriptor"
 * used throughout the game's Champion/Attract Mode/Stroke Play/Results UI
 * banner code (was an opaque `void*`/`s32*`-cast pointer, addressed at a
 * per-context `+0x85F4` field in `LevelState*`/`fn_8000*`-family files, and
 * at `+0x13BC..+0x13C8` - a 4-entry array, one per player - in
 * `ResultsState*.c`). Allocated via `AllocScaleRecord`
 * (game/ConditionalHeapFree2.c), freed via `MaybeConditionalHeapFree2`
 * (a plain `GameHeapFree` wrapper).
 *
 * Built/rebuilt by `fn_800A2114` (game/fn_800A2114.c), which - for every
 * "record type" it actually recognizes (its own switch on `type`, NOT
 * every value 0-25: type 0 and a handful of other values fall through
 * with NO case, see below) - `memset`s the WHOLE 0x88 bytes to 0 first
 * (confirmed via ground-truth disasm at every recognized case), then
 * reseeds `scaleX`/`scaleY`/`unk10`/`unk14`/`capacity` and hands a fixed,
 * per-(type,language[,arg2]) list of `CurveKey`-family array
 * element addresses to `MaybeAppendCurveSampleRef`
 * (game/fn_800A20D8.c) one at a time - a bounds-checked APPEND of the raw
 * record POINTER into `records` (never a copy/evaluation of the pointee),
 * before finally stamping `type` with its own `type` argument as the very
 * last store (read back via `GetScaleRecordType`, game/GetScaleRecordType.c).
 *
 * IMPORTANT lifecycle correction (independently re-verified against
 * `fn_800A2114`'s own disasm-confirmed body, not just AllocScaleRecord's):
 * `elapsed` does NOT reliably survive a rebuild. `AllocScaleRecord` zeroes
 * the whole 0x88 bytes once at allocation time (and separately seeds
 * `scaleX`/`scaleY`/`capacity`, matching its own confirmed disasm), but
 * EVERY recognized case inside `fn_800A2114` re-`memset`s the whole record
 * to 0 again before repopulating it - i.e. calling `fn_800A2114` to switch
 * a record to a NEW recognized type also resets its running `elapsed`
 * accumulator back to 0.0f, not just its curve-reference list. Callers that
 * guard a `fn_800A2114` call with `GetScaleRecordType(record) != type`
 * (e.g. game/fn_8000E3A4.c) rely on this: while the type is unchanged, the
 * record (and its `elapsed` accumulator) is left alone. Type 0 (and every
 * other value fn_800A2114's own switch has no case for) is the ONE
 * exception: those calls skip the memset/reseed entirely and only stamp
 * `type` - a cheap "mark as type 0 / idle" without disturbing whatever
 * state (including `elapsed` and `records`) was already there.
 *
 * `elapsed` itself is never written by `fn_800A2114` beyond that shared
 * zero-fill; it's incremented by `AccumulateOptionalFloat`
 * (game/AccumulateOptionalFloat.c) every frame from each of this record's
 * real per-frame update call sites (game/LevelStateUpdate.c/
 * LevelStateUpdateAttractMode.c/LevelStateUpdateStrokePlay.c/
 * ResultsStateUpdate.c), independent of the curve/descriptor subsystem -
 * see `IsScaleRecordFinished`'s own doc comment (game/IsScaleRecordFinished.c) for how it's
 * later converted to an elapsed FRAME COUNT and used as a per-record
 * "checkpoint" schedule gate.
 *
 * Every field below is confirmed via a project-wide audit of every file
 * that reads/writes a `ScaleRecord` byte offset directly (both via the
 * `+0x85F4` single-record field and the `+0x13BC..+0x13C8` 4-entry array):
 *  - elapsed: see the lifecycle note above. Read back (cast to `f32*`) by
 *    `IsScaleRecordFinished`'s own `M2C_FIELD(arg0, f32*, 0x0)` and
 *    ResultsStateUpdate.c's `(f32*) scaleRecords[j]`.
 *  - scaleX/scaleY: CONFIRMED "a scale-like x/y pair" (AllocScaleRecord's
 *    own doc comment) - AllocScaleRecord itself always seeds both to
 *    `kScaleOne` (1.0f); `fn_800A2114` does the same at the top of every
 *    recognized case, then frequently overwrites them again afterward with
 *    a per-(type,language) constant or fallback pair (`lbl_8029EC70`/
 *    `lbl_8029EC74`/`lbl_8029EC78`/`lbl_8029EC80`/.../`lbl_8014C9A0`-derived
 *    values, or left at 1.0f for several types). No confirmed reader
 *    anywhere in the project - only ever written.
 *  - unk10/unk14: a further f32 pair, ALWAYS written together right after
 *    scaleX/scaleY by every recognized `fn_800A2114` case (usually
 *    `lbl_8029EC68`/`lbl_8029EC6C`, but e.g. `lbl_8029EC88`/`lbl_8029EC88`
 *    for types 15-20, or `lbl_8029EC7C` for type 3's language-2 branch) -
 *    a real, confirmed-written per-type constant pair, but with NO
 *    confirmed reader anywhere in the project - real semantic meaning
 *    unconfirmed (kept `unk10`/`unk14`, not padding, matching this
 *    project's `FadeState.unk10`-style convention for "written but never
 *    read" fields).
 *  - capacity: always written as the literal 0x19 (25) by both
 *    AllocScaleRecord and every recognized `fn_800A2114` case; read back
 *    by `MaybeAppendCurveSampleRef` as the bound for `count`.
 *  - count: incremented by `MaybeAppendCurveSampleRef` each time it
 *    successfully appends a pointer; read back by `IsScaleRecordFinished` as the
 *    real bound for its own `records` walk.
 *  - type: written by `fn_800A2114`'s own very last store (its `type`
 *    argument, unconditionally - even for the type-0-and-friends
 *    "no case" fallthrough); read back by `GetScaleRecordType` and by
 *    `IsScaleRecordActive` (`!= 0` check).
 *  - records: a capped (up to 25) array of raw pointers into the
 *    `CurveKey`-family data (game/sweep_data/sweep_data_8017BC5C.c
 *    and siblings) - NOT a copy of each 44-byte record, just its address
 *    (`MaybeAppendCurveSampleRef` stores `src` itself). Walked by
 *    `IsScaleRecordFinished`, which dereferences each entry and checks 5 signed
 *    16-bit fields per referenced record as a timed-schedule gate - see
 *    that function's own doc comment for the still-open discrepancy
 *    against CurveKey's own currently-declared field layout.
 *    Declared `void *` (not a richer pointer type) since no consumer
 *    anywhere dereferences an entry as anything but raw bytes at fixed
 *    offsets.
 *
 * pad0C and pad1E are genuinely unconfirmed byte ranges - no consuming
 * file anywhere in the project accesses any offset inside them - kept as
 * plain byte padding rather than invented fields/names, per this
 * project's own standing rule (kero_data_structure_not_just_bytes).
 * pad84 (the last 4 bytes, past all 25 `records` slots) is likewise
 * genuinely unconfirmed - `capacity` is always 25, not 26, so this trailing
 * slot is never populated by any confirmed writer.
 */
typedef struct ScaleRecord {
    f32 elapsed;      /* +0x00 */
    f32 scaleX;       /* +0x04 */
    f32 scaleY;       /* +0x08 */
    u8 pad0C[4];      /* +0x0C - unconfirmed */
    f32 unk10;        /* +0x10 - confirmed written, no confirmed reader, see above */
    f32 unk14;        /* +0x14 - confirmed written, no confirmed reader, see above */
    u16 capacity;     /* +0x18 - always 0x19 (25) */
    u16 count;        /* +0x1A */
    u16 type;         /* +0x1C */
    u8 pad1E[2];      /* +0x1E - unconfirmed */
    CurveChannel *records[25]; /* +0x20..+0x84: each points at a set of 5 channels */
    u8 pad84[4];      /* +0x84 - unconfirmed */
} ScaleRecord; /* 0x88 bytes */

#endif
