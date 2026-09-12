#include <dolphin/types.h>

extern void *BinarySearch(void *key, void *table, s32 count, s32 stride, s32 (*compare)(void *, void *));

extern u8 lbl_8028AE78[0xC]; /* real shape unconfirmed - used here as a scratch BinarySearch key record */
extern u8 lbl_80281058[0xC00]; /* real shape unconfirmed - BinarySearch table, 0xC-byte stride, matches CompareU16Field4C's own comment */
extern u16 lbl_8029C634; /* real role unconfirmed - BinarySearch element count */
extern void *lbl_8029C5F8; /* real role unconfirmed - caches the most recent BinarySearch result */

/**
 * @note Address: 0x8010CD9C
 * @note Size: 0x10
 *
 * A `BinarySearch` (game/BinarySearch.c) comparator callback: compares
 * the u16 field at offset +0x4 of both elements. Confirmed real caller:
 * fn_8010CDAC below (immediately follows this function in retail, now
 * fused into this same file). See game/CompareU16Field4A.c's own
 * comment for the full sibling list.
 */
s32 CompareU16Field4C(u16 *a, u16 *b) {
    return a[2] - b[2];
}

/**
 * @note Address: 0x8010CDAC
 * @note Size: 0x7C
 *
 * First-time decompile of a previously fully-unclaimed gap. Confirmed
 * real caller of game/CompareU16Field4C.c's own comparator (that
 * file's own comment already flags this exact address as its confirmed
 * caller). Sets the scratch key record's own +0x4 u16 field to `key`,
 * runs BinarySearch against lbl_80281058 (lbl_8029C634 elements,
 * stride 0xC), caches the result into lbl_8029C5F8, and - if found -
 * writes the found entry's own +0x6 u16 field into `*outField` and
 * returns the found entry's own +0x0 field re-read as a pointer (via
 * the freshly-updated lbl_8029C5F8 cache, not the already-live local -
 * the same "don't cache, re-read fresh" idiom this project has
 * confirmed elsewhere). Returns NULL if not found. Real struct/field
 * names and function name unconfirmed; no caller found yet.
 */
void *fn_8010CDAC(s16 key, u16 *outField) {
    void *result;

    *(s16 *) (lbl_8028AE78 + 4) = key;
    result = BinarySearch(lbl_8028AE78, lbl_80281058, lbl_8029C634, 0xC, (s32 (*)(void *, void *)) CompareU16Field4C);
    lbl_8029C5F8 = result;
    if (result != NULL) {
        *outField = *(u16 *) ((u8 *) result + 6);
        return *(void **) lbl_8029C5F8;
    }
    return NULL;
}

/**
 * @note Address: 0x8010CE28
 * @note Size: 0x10
 *
 * A `BinarySearch` (game/BinarySearch.c) comparator callback: compares
 * the u16 field at offset +0x0 of both elements. Confirmed real caller:
 * fn_8010CE38 (still undecompiled, immediately follows this function in
 * retail). See game/CompareU16Field4A.c's own comment for the full
 * sibling list. Address-contiguous with fn_8010CDAC above, fused into
 * this file.
 */
s32 CompareU16Field0B(u16 *a, u16 *b) {
    return *a - *b;
}
