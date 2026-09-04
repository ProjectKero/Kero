#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"

extern void *GameHeapAlloc(u32 size);
extern const f32 kScaleOne;

/**
 * @note Address: 0x800A4AB0
 * @note Size: 0x28
 *
 * Confirmed via ground-truth disasm - byte-for-byte identical shape to
 * MaybeConditionalHeapFree (game/ConditionalHeapFree.c), just at a
 * different address. 7 direct `bl` callers found (0x8000CF84,
 * 0x800716E0, 0x800716EC, 0x800716F8, 0x80071704, 0x80094514,
 * 0x80097F6C), 4 of which are consecutive calls in one not-yet-landed
 * cleanup routine alongside MaybeConditionalHeapFree's own caller at
 * 0x80071710 - likely the same function freeing several different
 * pointers in a row.
 */
void MaybeConditionalHeapFree2(void *ptr) {
    if (ptr != 0) {
        GameHeapFree(ptr);
    }
}

/**
 * @note Address: 0x800A4AD8
 * @note Size: 0x58
 *
 * Allocates and zero-initializes a 0x88-byte record, then sets its
 * +0x18 s16 field to 0x19 and its +0x4/+0x8 f32 fields to 1.0f each
 * (a scale-like x/y pair). Real logic confirmed via ground-truth disasm;
 * semantic purpose of the record/fields is not yet known (3 unclaimed
 * callers found: auto_01_80070E44_text.s, auto_01_800901FC_text.s,
 * auto_01_80094F40_text.s).
 */
void *AllocScaleRecord(void) {
    void *record = GameHeapAlloc(0x88);

    if (record != NULL) {
        memset(record, 0, 0x88);
        *(s16 *)((u8 *)record + 0x18) = 0x19;
        *(f32 *)((u8 *)record + 8) = kScaleOne;
        *(f32 *)((u8 *)record + 4) = kScaleOne;
    }
    return record;
}
