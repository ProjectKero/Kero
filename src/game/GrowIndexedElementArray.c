#include <dolphin/types.h>
#include "game/GameHeap.h"
#include "m2c_macros.h"

/**
 * @note Address: 0x8012F2F4
 * @note Size: 0xB0
 *
 * Same "indexed array" struct family as MaybeGetIndexedElementPtr /
 * MaybeFreeIndexedElementArray / MaybeShrinkIndexedElementArray
 * (game/GetIndexedElementPtr.c / game/ShrinkIndexedElementArray.c: +0
 * stride, +4 capacity, +8 count, +0x14 base ptr) - the growth
 * counterpart to MaybeShrinkIndexedElementArray, additionally reading
 * +0xC, a chunk-size field neither of those siblings touch. Only grows:
 * a no-op unless `count` exceeds the current +8. If `count` also exceeds
 * the current capacity (+4), rounds a new capacity up to the next
 * multiple of the +0xC chunk size and grows the backing buffer (via
 * Z_Realloc if +0x14 already holds a live pointer, GameHeapAlloc
 * otherwise), updating capacity+basePtr on success. Either way, +8 is
 * set to `count`. Returns 1 on success/no-op, 0 only if the
 * allocate/reallocate call fails. Kept the m2c-original goto/labeled-
 * block shape verbatim, same as MaybeShrinkIndexedElementArray (see that
 * file's own comment - plain early-returns instead changes MWCC's
 * codegen). TRUE 100% - confirmed via raw_bytes_match. The chunk-rounding
 * expression needed `(count + chunk - 1) / chunk` split into its own
 * statement before `* chunk` (both as `newCapacity * chunk`, not `chunk *
 * newCapacity`) to get MWCC to divwu directly into the final register and
 * reuse it as the mullw destination, matching retail exactly.
 */
u32 Z_Realloc(u32, s32);                          /* extern - see game/Z_Realloc.c */

s32 MaybeGrowIndexedElementArray(void *arg0, u32 count) {
    u32 chunk;
    u32 newCapacity;
    u32 allocResult;

    if (count > (u32) M2C_FIELD(arg0, u32 *, 8)) {
        if (count > (u32) M2C_FIELD(arg0, u32 *, 4)) {
            chunk = M2C_FIELD(arg0, u32 *, 0xC);
            newCapacity = (count + chunk - 1) / chunk;
            newCapacity = newCapacity * chunk;
            if ((u32) M2C_FIELD(arg0, u32 *, 0x14) != 0U) {
                allocResult = Z_Realloc(M2C_FIELD(arg0, u32 *, 0x14), newCapacity * M2C_FIELD(arg0, s32 *, 0));
            } else {
                allocResult = (u32) GameHeapAlloc(newCapacity * M2C_FIELD(arg0, s32 *, 0));
            }
            if (allocResult == 0U) {
                return 0;
            }
            M2C_FIELD(arg0, u32 *, 4) = newCapacity;
            M2C_FIELD(arg0, u32 *, 0x14) = allocResult;
            goto block_8;
        }
block_8:
        M2C_FIELD(arg0, u32 *, 8) = count;
        goto block_9;
    }
block_9:
    return 1;
}
