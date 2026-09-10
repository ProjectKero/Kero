#include <dolphin/types.h>

/**
 * @note Address: 0x8011D228
 * @note Size: 0xA4
 *
 * A generic, project-wide binary search: standard 1-based `lo`/`hi`
 * bounds (`lo=1, hi=count`), `mid=(lo+hi)/2`, element address computed
 * as `table + (mid-1)*stride`, `compare(key, elem)` decides which half
 * to keep (0 = found, return the element pointer; <0 = search the low
 * half; >0 = search the high half), returns NULL if never found.
 * Confirmed via ground-truth disasm - uses MWCC's _savegpr_24/
 * _restgpr_24 runtime helpers (a plain register-count artifact of using
 * r24-r31, not application logic).
 *
 * Discovered while investigating a cluster of 5 near-identical
 * `s32(u16*, u16*)` two-field-subtraction comparators in
 * game/sweep/sweep_8010CB00.c and its 4 siblings (sweep_8010CB9C.c/
 * sweep_8010CCD4.c/sweep_8010CD9C.c/sweep_8010CE28.c) - each is
 * immediately followed in retail by a small still-undecompiled wrapper
 * (fn_8010CB10/fn_8010CBAC/fn_8010CCE4/fn_8010CD40/fn_8010CDAC/
 * fn_8010CE38) that loads a specific per-wrapper table base/stride and
 * calls this function with that comparator - i.e. this is the shared
 * search engine behind (at least) 6 real call sites, each searching a
 * different sorted table. None of those 6 wrapper functions are
 * independently landed yet, so the tables' own real contents/meaning
 * remain unconfirmed.
 *
 * TRUE 100% (2026-09-10, rawdiff-confirmed IDENTICAL, 81.59% -> 100%).
 * 3 real fixes: (1) this file needed `-use_lmw_stmw off` (extra_cflags)
 * - retail's real prologue/epilogue calls the `_savegpr_24`/`_restgpr_24`
 * runtime helpers for its r24-r31 range, the opposite of this project's
 * `-use_lmw_stmw on` cflags_base default (inline stmw/lmw), same class
 * of fix as dsp/SortDspTasksByField1C.c; (2) restructuring the `while
 * (lo <= hi)` loop as `if (count != 0) { ... do { ... } while (lo <=
 * hi); }` reproduced retail's real upfront `count == 0` fast-exit check
 * before the loop's first iteration; (3) `stride * (mid - 1)` instead of
 * `(mid - 1) * stride` matches retail's real `mullw` operand order.
 * 41/41 instructions, 164 bytes both sides.
 */
void *BinarySearch(void *key, void *table, s32 count, s32 stride, s32 (*compare)(void *, void *)) {
    if (count != 0) {
        s32 lo = 1;
        s32 hi = count;

        do {
            s32 mid = (lo + hi) >> 1;
            u8 *elem = (u8 *) table + stride * (mid - 1);
            s32 cmp = compare(key, elem);

            if (cmp == 0) {
                return elem;
            }
            if (cmp < 0) {
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        } while (lo <= hi);
    }

    return NULL;
}
