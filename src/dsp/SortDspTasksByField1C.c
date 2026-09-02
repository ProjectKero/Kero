#include <dolphin/types.h>

/**
 * @note Address: 0x80115C68
 * @note Size: 0x258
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
 * `MaybeIntegrateDspParamDeltas`/`MaybeQuantizeDspAccumulatorStep` also
 * touch - almost certainly sorting active DSP voices/tasks by some
 * priority/deadline value at +0x1C before building the DSP command
 * buffer. Real struct/field names not confirmed, hence the Maybe prefix
 * and raw offset cast.
 */
void MaybeSortDspTasksByField1C(void **arr, s32 lo, s32 hi) {
    s32 store;
    s32 mid;
    s32 i;
    void *tmp;
    s32 innerStoreL;
    s32 innerStoreR;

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

        innerStoreL = lo;
        for (i = lo + 1; i <= store - 1; i++) {
            if (*(u32 *) ((u8 *) arr[i] + 0x1C) < *(u32 *) ((u8 *) arr[lo] + 0x1C)) {
                innerStoreL++;
                tmp = arr[innerStoreL];
                arr[innerStoreL] = arr[i];
                arr[i] = tmp;
            }
        }
        tmp = arr[lo];
        arr[lo] = arr[innerStoreL];
        arr[innerStoreL] = tmp;

        MaybeSortDspTasksByField1C(arr, lo, innerStoreL - 1);
        MaybeSortDspTasksByField1C(arr, innerStoreL + 1, store - 1);
    }

    if (store + 1 < hi) {
        mid = ((store + 1) + hi) / 2;
        tmp = arr[store + 1];
        arr[store + 1] = arr[mid];
        arr[mid] = tmp;

        innerStoreR = store + 1;
        for (i = store + 2; i <= hi; i++) {
            if (*(u32 *) ((u8 *) arr[i] + 0x1C) < *(u32 *) ((u8 *) arr[store + 1] + 0x1C)) {
                innerStoreR++;
                tmp = arr[innerStoreR];
                arr[innerStoreR] = arr[i];
                arr[i] = tmp;
            }
        }
        tmp = arr[store + 1];
        arr[store + 1] = arr[innerStoreR];
        arr[innerStoreR] = tmp;

        MaybeSortDspTasksByField1C(arr, store + 1, innerStoreR - 1);
        MaybeSortDspTasksByField1C(arr, innerStoreR + 1, hi);
    }
}
