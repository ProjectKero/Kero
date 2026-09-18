#include <dolphin/types.h>
#include "game/GameHeap.h"
#include "game/FreeIndexedElementArray.h"
#include "game/GetIndexedElementPtr.h"

/**
 * @note Address: 0x8012F520
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Generic "indexed array" accessor: if `index` is within bounds (< the
 * count at +8), returns `basePtr(+0x14) + stride(+0) * index`; otherwise
 * returns NULL. An extremely widely used helper - 34 direct `bl` callers
 * found, scattered across many unrelated address ranges - so this is a
 * shared utility, not tied to one subsystem. Real struct/field names
 * unconfirmed (kept as raw offsets rather than guessing a struct shape
 * from only 3 fields).
 */
void *MaybeGetIndexedElementPtr(void *ctx, u32 index) {
    u32 *fields = (u32 *) ctx;

    if (fields[2] >= index) {
        return (void *) (*(s32 *) ((u8 *) ctx + 0x14) + (s32) fields[0] * (s32) index);
    }
    return 0;
}

/**
 * @note Address: 0x8012F548
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm. Destructor counterpart to
 * MaybeGetIndexedElementPtr (game/GetIndexedElementPtr.c, same struct
 * family): frees the base pointer at +0x14 if non-NULL, then frees the
 * struct itself. 26 direct `bl` callers found, scattered across many
 * unrelated address ranges - the same widely shared utility.
 */
void MaybeFreeIndexedElementArray(void *ctx) {
    void *base = *(void **) ((u8 *) ctx + 0x14);

    if (base != 0) {
        GameHeapFree(base);
    }
    GameHeapFree(ctx);
}
