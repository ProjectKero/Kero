#include <dolphin/types.h>

/**
 * @note Address: 0x8012B5B0
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Reads ctx's own +8 field as a pointer to an array of s32, and
 * returns its `index`'th element. 2 direct bl callers found (both
 * nearby, 0x8012B4B0/0x8012B53C), neither yet identified. Real
 * struct/field names unconfirmed.
 */
s32 MaybeGetIndirectArrayWord(void *ctx, s32 index) {
    return (*(s32 **) ((u8 *) ctx + 8))[index];
}
