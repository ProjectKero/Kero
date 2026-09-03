#include <dolphin/types.h>
#include <string.h>

extern void *GameHeapAlloc(u32 size);
extern const f32 kScaleOne;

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
