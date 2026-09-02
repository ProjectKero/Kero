#include <dolphin/types.h>

/**
 * @note Address: 0x8002864C
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches this translation exactly).
 * Real first arg (r3) is dead - writes the f32 at `end`-4 (a stack-
 * relative request block field) into `*(void**)(end-8)`'s own +0x2c
 * field. Part of a small cluster of byte-identical shapes at
 * different target offsets (see this file's siblings). No direct bl
 * callers found - likely function-pointer-table referenced. Real
 * struct/field names unconfirmed.
 */
void MaybeSetIndirectFloatField0x2C(s32 unused, u8 *end) {
    *(f32 *) (*(u8 **) (end - 8) + 0x2c) = *(f32 *) (end - 4);
}

/**
 * @note Address: 0x8002865C
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches this translation exactly).
 * Real first arg (r3) is dead - writes the f32 at `end`-4 (a stack-
 * relative request block field) into `*(void**)(end-8)`'s own +0x28
 * field. Part of a small cluster of byte-identical shapes at
 * different target offsets (see this file's siblings). No direct bl
 * callers found - likely function-pointer-table referenced. Real
 * struct/field names unconfirmed.
 */
void MaybeSetIndirectFloatField0x28(s32 unused, u8 *end) {
    *(f32 *) (*(u8 **) (end - 8) + 0x28) = *(f32 *) (end - 4);
}
