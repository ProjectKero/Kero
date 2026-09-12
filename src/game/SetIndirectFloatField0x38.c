#include <dolphin/types.h>

/**
 * @note Address: 0x80029A30
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Writes the f32 at `end`-4 into `*(void**)(end-8)`'s own +0x38
 * field. The first argument is dead.
 */
void MaybeSetIndirectFloatField0x38(s32 unused, u8 *end) {
    *(f32 *) (*(u8 **) (end - 8) + 0x38) = *(f32 *) (end - 4);
}
