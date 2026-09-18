#include <dolphin/types.h>
#include "game/ScaleRecord.h"
#include "game/GetScaleRecordType.h"

/**
 * @note Address: 0x800A210C
 * @note Size: 0x8
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap (was
 * game/sweep/sweep_800A210C.c). Reads back the `type` tag fn_800A2114
 * stores after (re)building a ScaleRecord's curve-sample-reference list
 * (see fn_800A2114.c's own header for the full writeup, and
 * game/ScaleRecord.h for the real struct) - lets callers cheaply check
 * "is this ScaleRecord already built as type N" before paying to rebuild
 * it (see the 4 real call sites in game/fn_8000E3A4.c, all
 * `GetScaleRecordType(record) != <type>` guards immediately followed by
 * `fn_800A2114(record, <type>, ...)` on failure). `record` is the pointer
 * this project already calls a "ScaleRecord" (see
 * game/ConditionalHeapFree2.c's AllocScaleRecord) - NOT a plain integer
 * id, correcting a stale caller-side declaration that had mis-typed this
 * same pointer as `s32 bannerId`.
 */
u16 GetScaleRecordType(ScaleRecord *record) {
    return record->type;
}
