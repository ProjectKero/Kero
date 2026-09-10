#include <dolphin/types.h>
#include "game/GameHeap.h"
#include "m2c_macros.h"

u32 Z_Realloc(u32, s32);                          /* extern, was fn_80127D5C, now landed - see game/Z_Realloc.c */

/**
 * @note Address: 0x8012F26C
 * @note Size: 0x88
 *
 * TRUE 100% - confirmed via raw_bytes_match (objdiff-cli's side-by-side
 * display shows several branch-offset "mismatches" that are display
 * artifacts only, since this .o isn't linked yet). Same "indexed array"
 * struct family as MaybeGetIndexedElementPtr/MaybeFreeIndexedElementArray
 * (game/GetIndexedElementPtr.c: +0 stride, +8 count, +0x14 base ptr) -
 * this one additionally reads +4, a capacity field neither of those
 * functions touches. Shrinks the array down to its current count: if
 * count is already less than capacity, either frees the base ptr
 * outright (count==0) or reallocates it smaller via Z_Realloc(basePtr,
 * count*stride) (now landed, see game/Z_Realloc.c) and updates
 * capacity+basePtr on success. Returns 1 on success/no-op, 0 only if the
 * reallocate call fails. No caller found yet - kept the m2c-original
 * `goto`/labeled-block shape verbatim; every attempt to write it as
 * plain early-returns instead changed MWCC's codegen (see
 * kero_single_exit_point_pattern memory class).
 */
s32 MaybeShrinkIndexedElementArray(void *arg0) {
    u32 temp_r3;
    u32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, u32 *, 8);
    if (temp_r4 < (u32) M2C_FIELD(arg0, u32 *, 4)) {
        if (temp_r4 == 0) {
            GameHeapFree((void *) M2C_FIELD(arg0, u32 *, 0x14));
            M2C_FIELD(arg0, u32 *, 0x14) = 0U;
            return 1;
        }
        temp_r3 = Z_Realloc(M2C_FIELD(arg0, u32 *, 0x14), temp_r4 * M2C_FIELD(arg0, s32 *, 0));
        if (temp_r3 == 0U) {
            return 0;
        }
        M2C_FIELD(arg0, u32 *, 4) = (u32) M2C_FIELD(arg0, u32 *, 8);
        M2C_FIELD(arg0, u32 *, 0x14) = temp_r3;
        goto block_6;
    }
block_6:
    return 1;
}

/**
 * @note Address: 0x8012F2F4
 * @note Size: 0xB0
 *
 * Same "indexed array" struct family as MaybeGetIndexedElementPtr /
 * MaybeFreeIndexedElementArray / MaybeShrinkIndexedElementArray above
 * (game/GetIndexedElementPtr.c: +0 stride, +4 capacity, +8 count, +0x14
 * base ptr) - the growth counterpart to MaybeShrinkIndexedElementArray,
 * additionally reading +0xC, a chunk-size field neither of those
 * siblings touch. Only grows: a no-op unless `count` exceeds the current
 * +8. If `count` also exceeds the current capacity (+4), rounds a new
 * capacity up to the next multiple of the +0xC chunk size and grows the
 * backing buffer (via Z_Realloc if +0x14 already holds a live pointer,
 * GameHeapAlloc otherwise), updating capacity+basePtr on success. Either
 * way, +8 is set to `count`. Returns 1 on success/no-op, 0 only if the
 * allocate/reallocate call fails. Kept the m2c-original goto/labeled-
 * block shape verbatim, same as MaybeShrinkIndexedElementArray above
 * (plain early-returns instead changes MWCC's codegen). TRUE 100% -
 * confirmed via raw_bytes_match. The chunk-rounding expression needed
 * `(count + chunk - 1) / chunk` split into its own statement before
 * `* chunk` (both as `newCapacity * chunk`, not `chunk * newCapacity`)
 * to get MWCC to divwu directly into the final register and reuse it as
 * the mullw destination, matching retail exactly.
 */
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
