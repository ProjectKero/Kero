#include <dolphin/types.h>
#include "game/GameHeap.h"
#include "m2c_macros.h"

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
        temp_r3 = (u32) Z_Realloc((void *) M2C_FIELD(arg0, u32 *, 0x14), temp_r4 * M2C_FIELD(arg0, s32 *, 0));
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
                allocResult = (u32) Z_Realloc((void *) M2C_FIELD(arg0, u32 *, 0x14), newCapacity * M2C_FIELD(arg0, s32 *, 0));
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

/**
 * @note Address: 0x8012F3A4
 * @note Size: 0xD8
 *
 * Same "indexed array" struct family as the 2 siblings above (+0 stride,
 * +4 capacity, +8 count, +0xC chunk size, +0x14 base ptr) - reserves
 * `n` more elements by growing the count from its current +8 by `n`
 * (not to an absolute count, unlike MaybeGrowIndexedElementArray), using
 * the identical chunk-rounding/Z_Realloc-or-GameHeapAlloc growth logic,
 * then returns a pointer to the START of the newly-appended region
 * (`basePtr + oldCount*stride`) rather than a plain status code. Growth
 * only happens if the new count would exceed the current capacity.
 * Returns NULL only if the underlying allocate/reallocate call fails.
 * TRUE 100% - reused MaybeGrowIndexedElementArray's own already-
 * confirmed rounding-expression shape (`(count+chunk-1)/chunk` split
 * into its own statement, `newCapacity * chunk` operand order) verbatim.
 * Needed local declaration order `newCapacity, oldCount, newCount,
 * chunk` (not source-usage order) to match retail's real r29/r30/r31
 * register assignment for the 3 values that must survive the
 * Z_Realloc/GameHeapAlloc call - any other order tried left a
 * register-swap residual.
 */
void *MaybeAppendIndexedElementArray(void *arg0, u32 n) {
    u32 newCapacity;
    u32 oldCount;
    u32 newCount;
    u32 chunk;
    u32 allocResult;
    s32 ok;

    oldCount = M2C_FIELD(arg0, u32 *, 8);
    newCount = oldCount + n;
    if (newCount > oldCount) {
        if (newCount > (u32) M2C_FIELD(arg0, u32 *, 4)) {
            chunk = M2C_FIELD(arg0, u32 *, 0xC);
            newCapacity = (newCount + chunk - 1) / chunk;
            newCapacity = newCapacity * chunk;
            if ((u32) M2C_FIELD(arg0, u32 *, 0x14) != 0U) {
                allocResult = (u32) Z_Realloc((void *) M2C_FIELD(arg0, u32 *, 0x14), newCapacity * M2C_FIELD(arg0, s32 *, 0));
            } else {
                allocResult = (u32) GameHeapAlloc(newCapacity * M2C_FIELD(arg0, s32 *, 0));
            }
            if (allocResult == 0U) {
                ok = 0;
            } else {
                M2C_FIELD(arg0, u32 *, 4) = newCapacity;
                M2C_FIELD(arg0, u32 *, 0x14) = allocResult;
                goto block_8;
            }
        } else {
block_8:
            M2C_FIELD(arg0, u32 *, 8) = newCount;
            goto block_9;
        }
    } else {
block_9:
        ok = 1;
    }
    if (ok != 0) {
        return (void *) (M2C_FIELD(arg0, u32 *, 0x14) + M2C_FIELD(arg0, s32 *, 0) * oldCount);
    }
    return NULL;
}
