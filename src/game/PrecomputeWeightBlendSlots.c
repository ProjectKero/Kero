#include <dolphin/types.h>
#include <string.h>
#include "game/fn_800A8E64.h"
#include "game/IndexedElementArray.h"

extern const f32 kFltMax; /* FLT_MAX - AABB min-init constant */
extern const f32 kNegFltMax; /* -FLT_MAX - AABB max-init constant */

/* Not yet decompiled (real single-arg "allocate one pool element" helper,
 * already-confirmed real 1-arg shape via game/DrawChampionSceneFrame.c-class callers
 * project-wide) - out of this claim's own scope. */

/* Real sibling, immediately after this function in the same
 * previously-unclaimed blob - tail-called with this function's own
 * `temp_r21` (arg0->0x380's own 0x14 field) as a 7th argument. Out of
 * this claim's own scope. */

/**
 * @note Address: 0x800A8390
 * @note Size: 0xAD4
 * @note Match: 47.33% (fuzzy)
 *
 * Real setup/precompute pass for the render-slot weight-blend struct
 * (`arg1`) game/DrawWeightBlendedColorAttributes.c later draws from - shares that function's
 * own `+0x2D4`/`+0x54`/`+0x94`/`+0x194`/`+0x1D4` fields. Builds a 64-bit
 * "which weight slots are used" bitmask (`arg1->0x38`/`0x3C`) by walking
 * `arg3` (arg2 triangle records, 0x20-byte stride) and `arg5` (arg4 quad
 * records, 0x24-byte stride), each record's own weight-index byte fields
 * incrementing a per-index use-count array (`arg0->0x37C`, size
 * `arg0->0x378`) and OR-ing `1ULL << weightIndex` into the mask (real
 * `__shl2i` 64-bit variable-shift helper call, not the 4-argument call
 * m2c's own raw output guessed - the real args are just the 64-bit
 * constant 1 and a single shift-amount register, the extra 2 "arguments"
 * m2c inferred are unrelated leftover-register reads).
 *
 * Compacts the use-count array in place into a dense 1-based slot index
 * (`weightSlotCount`), bails with 0 if it exceeds 255. Computes an AABB
 * (`arg1->0x20..0x34`) over every used source vertex (`arg0->0x380->0x14`,
 * 0x24-byte-stride records, copied via `PushIndexedElement(arg0->0x394)`-
 * allocated pool elements). Then, for each of the 64 possible weight
 * slots actually in the mask: allocates+fills one triangle-weight record
 * per matching `arg3` entry (pool `arg0->0x38C`) into
 * `arg1[slot]->0x54`/`(arg1+slot*4)->0x94`, and one quad-weight record
 * per matching `arg5` entry (pool `arg0->0x390`) into
 * `arg1[slot]->0x194`/`(arg1+slot*4)->0x1D4`. Finishes by setting
 * `arg1->0x44/0x48/0x4A` and tail-calling the sibling `fn_800A8E64`.
 *
 * Confirmed via full ground-truth disasm - real field offsets/loop
 * shapes match m2c's own clean (zero-`M2C_ERROR`) translation exactly;
 * only the `__shl2i` dead-argument artifact needed fixing. NonMatching:
 * real field/struct names beyond the confirmed offsets are unconfirmed,
 * and the many large unrolled-by-8 counting loops are not expected to
 * land register-exact on a first pass.
 */
s32 PrecomputeWeightBlendSlots(void *arg0, void *arg1, s16 arg2, void *arg3, s16 arg4, void *arg5) {
    u8 *a0 = (u8 *) arg0;
    u8 *a1 = (u8 *) arg1;
    u32 *useCounts = *(u32 **) (a0 + 0x37C);
    s32 srcCount = *(s32 *) (a0 + 0x378);
    u32 mask0 = 0; /* arg1->0x3C, low 32 bits (slots 0-31) */
    u32 mask1 = 0; /* arg1->0x38, high 32 bits (slots 32-63) */
    s32 slotCount;
    s32 i;
    u8 *rec;
    void *vtxBase;

    memset(useCounts, 0, srcCount * 4);

    rec = (u8 *) arg3;
    for (i = 0; i < (s32) arg2; i++) {
        u16 idx0 = *(u16 *) (rec + 0);
        u16 idx1 = *(u16 *) (rec + 2);
        u16 idx2 = *(u16 *) (rec + 4);
        u16 weightIdx = *(u16 *) (rec + 0xC);
        u64 bit;

        useCounts[idx0]++;
        useCounts[idx1]++;
        useCounts[idx2]++;
        bit = (u64) 1 << weightIdx;
        mask0 |= (u32) bit;
        mask1 |= (u32) (bit >> 32);
        rec += 0x20;
    }

    rec = (u8 *) arg5;
    for (i = 0; i < (s32) arg4; i++) {
        u16 idx0 = *(u16 *) (rec + 0);
        u16 idx1 = *(u16 *) (rec + 2);
        u16 idx2 = *(u16 *) (rec + 4);
        u16 idx3 = *(u16 *) (rec + 6);
        u16 weightIdx = *(u16 *) (rec + 0x10);
        u64 bit;

        useCounts[idx0]++;
        useCounts[idx1]++;
        useCounts[idx2]++;
        useCounts[idx3]++;
        bit = (u64) 1 << weightIdx;
        mask0 |= (u32) bit;
        mask1 |= (u32) (bit >> 32);
        rec += 0x24;
    }

    slotCount = 0;
    for (i = 0; i < srcCount; i++) {
        if (useCounts[i] != 0) {
            slotCount++;
            useCounts[i] = slotCount;
        }
    }

    *(u32 *) (a1 + 0x3C) = mask0;
    *(u32 *) (a1 + 0x38) = mask1;
    if (slotCount > 0xFF) {
        return 0;
    }

    *(f32 *) (a1 + 0x20) = kFltMax;
    *(f32 *) (a1 + 0x24) = kFltMax;
    *(f32 *) (a1 + 0x28) = kFltMax;
    *(f32 *) (a1 + 0x2C) = kNegFltMax;
    *(f32 *) (a1 + 0x30) = kNegFltMax;
    *(f32 *) (a1 + 0x34) = kNegFltMax;
    *(s32 *) (a1 + 0x2D4) = *(s32 *) (*(u8 **) (a0 + 0x394) + 8);

    vtxBase = *(void **) (*(u8 **) (a0 + 0x380) + 0x14);
    {
        u8 *src = (u8 *) vtxBase;
        for (i = 0; i < srcCount; i++) {
            if (useCounts[i] != 0) {
                f32 *dst = (f32 *) PushIndexedElement(*(void **) (a0 + 0x394));
                f32 x, y, z;

                memcpy(dst, src, 0x24);
                x = dst[0];
                if (*(f32 *) (a1 + 0x20) > x) {
                    *(f32 *) (a1 + 0x20) = x;
                }
                y = dst[1];
                if (*(f32 *) (a1 + 0x24) > y) {
                    *(f32 *) (a1 + 0x24) = y;
                }
                z = dst[2];
                if (*(f32 *) (a1 + 0x28) > z) {
                    *(f32 *) (a1 + 0x28) = z;
                }
                x = dst[0];
                if (*(f32 *) (a1 + 0x2C) < x) {
                    *(f32 *) (a1 + 0x2C) = x;
                }
                y = dst[1];
                if (*(f32 *) (a1 + 0x30) < y) {
                    *(f32 *) (a1 + 0x30) = y;
                }
                z = dst[2];
                if (*(f32 *) (a1 + 0x34) < z) {
                    *(f32 *) (a1 + 0x34) = z;
                }
            }
            src += 0x24;
        }
    }

    for (i = 0; i < 0x40; i++) {
        u64 bit = (u64) 1 << i;
        u32 bitLo = (u32) bit;
        u32 bitHi = (u32) (bit >> 32);

        if (((mask1 & bitLo) | (mask0 & bitHi)) != 0) {
            u8 *tri = (u8 *) arg3;
            u8 *quad;
            s32 triOut = 0;
            s32 quadOut = 0;
            u8 *slotByte = a1 + i;
            u8 *slotPtr = a1 + i * 4;
            s32 j;

            *(s32 *) (slotPtr + 0x94) = *(s32 *) (*(u8 **) (a0 + 0x38C) + 8);
            for (j = 0; j < (s32) arg2; j++) {
                if (i == (s32) *(u16 *) (tri + 0xC)) {
                    s8 *out = (s8 *) PushIndexedElement(*(void **) (a0 + 0x38C));
                    triOut++;
                    out[0] = (s8) ((u8) useCounts[*(u16 *) (tri + 0)] - 1);
                    out[1] = (s8) ((u8) useCounts[*(u16 *) (tri + 2)] - 1);
                    out[2] = (s8) ((u8) useCounts[*(u16 *) (tri + 4)] - 1);
                }
                tri += 0x20;
            }
            *(u8 *) (slotByte + 0x54) = (u8) triOut;

            quad = (u8 *) arg5;
            *(s32 *) (slotPtr + 0x1D4) = *(s32 *) (*(u8 **) (a0 + 0x390) + 8);
            for (j = 0; j < (s32) arg4; j++) {
                if (i == (s32) *(u16 *) (quad + 0x10)) {
                    s8 *out = (s8 *) PushIndexedElement(*(void **) (a0 + 0x390));
                    quadOut++;
                    out[0] = (s8) ((u8) useCounts[*(u16 *) (quad + 0)] - 1);
                    out[1] = (s8) ((u8) useCounts[*(u16 *) (quad + 2)] - 1);
                    out[2] = (s8) ((u8) useCounts[*(u16 *) (quad + 4)] - 1);
                    out[3] = (s8) ((u8) useCounts[*(u16 *) (quad + 6)] - 1);
                }
                quad += 0x24;
            }
            *(u8 *) (slotByte + 0x194) = (u8) quadOut;
        }
    }

    *(s16 *) (a1 + 0x44) = (s16) slotCount;
    *(s16 *) (a1 + 0x48) = arg2;
    *(s16 *) (a1 + 0x4A) = arg4;
    return fn_800A8E64(arg0, arg1, arg2, arg3, arg4, arg5, vtxBase);
}
