#include <dolphin/types.h>

/* Real effect is just `arr[store + 1]`, re-expressed as an inline helper
 * call - found by decomp-permuter as the fix for a residual register-
 * rotation gap (see this file's own UPDATE comment below). Behaviorally
 * identical to indexing `arr` directly at each site (this always
 * re-reads `arr[store+1]` fresh, never caches it, so it stays correct
 * across the intervening swaps that mutate `arr[store+1]` itself) - the
 * only effect is on which registers MWCC allocates across the 3 call
 * sites. No confirmed evidence retail's own source used a matching
 * named helper; kept only because it's the closest verified byte match
 * found, not presented as plausible retail source shape. */
static inline void *NextElem(void **arr, s32 idx) {
    return arr[idx + 1];
}

/**
 * @note Address: 0x80115C68
 * @note Size: 0x258
 * @note Match: 99.23% (fuzzy)
 *
 * Confirmed via ground-truth disasm (m2c's own reconstruction lost track
 * of a register across the recursive calls and invented a bogus 4th
 * argument - re-derived the real 3-argument recursive calls directly
 * from raw instructions instead, see kero_undecompiled_leads memory for
 * the general "verify a call site's argument shape against the callee's
 * own disasm" lesson this reconfirms).
 *
 * A recursive quicksort over `arr[lo..hi]` (an array of struct pointers),
 * comparing each element's own `+0x1C` field (u32, unsigned compare).
 * Structure: partitions the WHOLE range once (Lomuto-style: pivot =
 * arr[mid] swapped into arr[lo], scan lo+1..hi, swap anything less than
 * the pivot into a growing `store` prefix, then swap the pivot into
 * arr[store]) - then, rather than immediately recursing on the two
 * resulting halves, partitions EACH half exactly once more inline (same
 * Lomuto step, fresh pivot per half) before finally recursing 4-way on
 * the resulting quarters. This manually unrolls one level of recursion
 * (2 partitions inline before any real function call) - a real, if
 * unusual, quicksort variant, not an artifact of decompilation.
 *
 * Called 3 times from fn_80115EC0 on the same per-voice/per-task array
 * `MaybeIntegrateDspParamDeltas`/`QuantizeDspAccumulatorStep` also
 * touch - almost certainly sorting active DSP voices/tasks by some
 * priority/deadline value at +0x1C before building the DSP command
 * buffer. Real struct/field names not confirmed, hence the Maybe prefix
 * and raw offset cast.
 *
 * UPDATE 2026-09-04: 2 real fixes stacked on top of the existing
 * `-use_lmw_stmw off` fix, closing 80/604 raw diffs down to 34/600 (the
 * previously-documented 4-byte length mismatch vs retail is now fully
 * gone - this compiles to exactly retail's real 0x258/600 bytes):
 * (1) local declaration order (an exhaustive 720-permutation search over
 * all 6 locals' declaration order alone got 80 diffs down to 74, with
 * `store` moved after `innerStoreL`/`i`/`tmp`/`mid` - MWCC's register
 * allocator visibly keys off declaration order, not just use order, same
 * lever already catalogued project-wide); (2) the left/right inner-
 * partition's 2 store-index locals (`innerStoreL`/`innerStoreR` before
 * this fix) are a real `s32 innerStore[2]` ARRAY, not 2 independent
 * scalars - a decomp-permuter run (16,000+ iterations, base score 1010)
 * found this shape directly (score 205, confirmed via raw_bytes_match:
 * 74 -> 34 real diffs) and it's later re-confirmed as this file's own new
 * declaration-order floor too (a fresh exhaustive search over the 5
 * remaining locals with the array in place found no ordering beats 34).
 * This fits the project's established "a codegen-SHAPE fix is evidence of
 * retail's real type" pattern: the left partition writes/reads only
 * `innerStore[0]` and the right only `innerStore[1]`, never crossing, so
 * this remains semantically identical to 2 independent scalars but gives
 * MWCC's allocator the same 2 stack slots retail's own array apparently
 * used. Residual 34 diffs are still the same class as before - pure
 * register-number rotation (e.g. r10 vs r12, r7 vs r9) across the same 4
 * near-duplicate partition blocks.
 *
 * UPDATE 2026-09-06: decomp-permuter (genetic mode, base score 205)
 * found a 3rd real fix on top of the above 2, closing 34/600 down to
 * 21/600 raw diffs (99.23% fuzzy): the right-half partition's 3 READS
 * of `arr[store + 1]` (never the 2 WRITE-target uses on the same
 * expression) go through the `NextElem` helper above instead of
 * indexing `arr` directly inline at each site - see that helper's own
 * comment for why this is behaviorally inert (always re-reads fresh,
 * never caches) and why it's flagged as an unconfirmed structural
 * guess rather than presented as retail's real source shape. Residual
 * 21 diffs remain the same class as before - pure register-number
 * rotation across the same partition blocks, not chased further this
 * session.
 *
 * RECHECKED 2026-09-10: tried wrapping the 2 remaining direct
 * `arr[store + 1] = ...` WRITE sites (the ones NextElem's own comment
 * says were deliberately left alone) through a matching `NextElemPtr`
 * helper returning `&arr[idx + 1]` - regressed badly (604/604 bytes,
 * fully diverged, not just a register rotation) rather than improving;
 * reverted. Confirms the write sites are a real boundary, not an
 * oversight. Still a confirmed plateau.
 */
void MaybeSortDspTasksByField1C(void **arr, s32 lo, s32 hi) {
    s32 mid;
    s32 i;
    void *tmp;
    s32 innerStore[2];
    s32 store;

    if (lo >= hi) {
        return;
    }

    mid = (lo + hi) / 2;
    tmp = arr[lo];
    arr[lo] = arr[mid];
    arr[mid] = tmp;

    store = lo;
    for (i = lo + 1; i <= hi; i++) {
        if (*(u32 *) ((u8 *) arr[i] + 0x1C) < *(u32 *) ((u8 *) arr[lo] + 0x1C)) {
            store++;
            tmp = arr[store];
            arr[store] = arr[i];
            arr[i] = tmp;
        }
    }
    tmp = arr[lo];
    arr[lo] = arr[store];
    arr[store] = tmp;

    if (lo < store - 1) {
        mid = (lo + (store - 1)) / 2;
        tmp = arr[lo];
        arr[lo] = arr[mid];
        arr[mid] = tmp;

        innerStore[0] = lo;
        for (i = lo + 1; i <= store - 1; i++) {
            if (*(u32 *) ((u8 *) arr[i] + 0x1C) < *(u32 *) ((u8 *) arr[lo] + 0x1C)) {
                innerStore[0]++;
                tmp = arr[innerStore[0]];
                arr[innerStore[0]] = arr[i];
                arr[i] = tmp;
            }
        }
        tmp = arr[lo];
        arr[lo] = arr[innerStore[0]];
        arr[innerStore[0]] = tmp;

        MaybeSortDspTasksByField1C(arr, lo, innerStore[0] - 1);
        MaybeSortDspTasksByField1C(arr, innerStore[0] + 1, store - 1);
    }

    if (store + 1 < hi) {
        mid = ((store + 1) + hi) / 2;
        tmp = NextElem(arr, store);
        arr[store + 1] = arr[mid];
        arr[mid] = tmp;

        innerStore[1] = store + 1;
        for (i = store + 2; i <= hi; i++) {
            if (*(u32 *) ((u8 *) arr[i] + 0x1C) < *(u32 *) ((u8 *) NextElem(arr, store) + 0x1C)) {
                innerStore[1]++;
                tmp = arr[innerStore[1]];
                arr[innerStore[1]] = arr[i];
                arr[i] = tmp;
            }
        }
        tmp = NextElem(arr, store);
        arr[store + 1] = arr[innerStore[1]];
        arr[innerStore[1]] = tmp;

        MaybeSortDspTasksByField1C(arr, store + 1, innerStore[1] - 1);
        MaybeSortDspTasksByField1C(arr, innerStore[1] + 1, hi);
    }
}
