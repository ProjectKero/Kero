#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/ScaleRecord.h"

extern const f32 kScaleOne;

/**
 * @note Address: 0x800A4AB0
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to ConditionalHeapFree
 * (game/ConditionalHeapFree.c), just at a different address.
 */
void MaybeConditionalHeapFree2(void *ptr) {
    if (ptr != 0) {
        GameHeapFree(ptr);
    }
}

/**
 * @note Address: 0x800A4AD8
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Allocates and zero-initializes a real `ScaleRecord` (0x88 bytes, see
 * game/ScaleRecord.h for the full confirmed field layout and lifecycle
 * writeup), then sets its `capacity` to 0x19 (25) and its `scaleX`/ `scaleY`
 * to 1.0f each. Real logic:s, auto_01_800901FC_text.s,
 * auto_01_80094F40_text.s) in addition to the many already-landed
 * `ScaleRecord *ctx->...` allocation sites project-wide
 * (game/LevelStateAttractMode.c/LevelStateStrokePlay.c/ResultsState.c).
 */
ScaleRecord *AllocScaleRecord(void) {
    ScaleRecord *record = (ScaleRecord *) GameHeapAlloc(sizeof(ScaleRecord));

    if (record != NULL) {
        memset(record, 0, sizeof(ScaleRecord));
        record->capacity = 0x19;
        record->scaleY = kScaleOne;
        record->scaleX = kScaleOne;
    }
    return record;
}
