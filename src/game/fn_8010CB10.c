#include <dolphin/types.h>
#include "game/BinarySearch.h"
#include "game/CompareU16Field4A.h"
#include "game/fn_8010CB10.h"


typedef struct {
    u16 count;
    u16 selector;
} CategoryEntry;

extern CategoryEntry lbl_80286658[0x200]; /* real shape unconfirmed - category table, 4-byte stride: {count, selector} per game/PersistentGameState.c's own array declaration (0x800/4) */
extern u8 lbl_80286E58[0x4000]; /* real shape unconfirmed - concatenated per-category sub-tables, 8-byte stride, selected via lbl_80286658's own +2 selector field */
extern s32 lbl_8029C61C; /* real role unconfirmed - caches the most recent BinarySearch result */
extern u8 lbl_8029C620[8]; /* real role unconfirmed - scratch BinarySearch key record, same 8-byte stride as lbl_80286E58's own sub-table entries */
extern s32 lbl_8029C628; /* real role unconfirmed - caches the category index */
extern s32 lbl_8029C62C; /* real role unconfirmed - caches the category's own selector field */

/**
 * @note Address: 0x8010CB10
 * @note Size: 0x8C
 * @note Match: 69.14% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Confirmed
 * real caller of game/CompareU16Field4A.c's own comparator (that
 * file's own comment already flags this exact address as its confirmed
 * caller). A 2-level lookup: `key`'s own bits 6-15 select a category
 * entry from `lbl_80286658` (4-byte stride: +0 count, +2 selector);
 * if that category's count is nonzero, sets the scratch key record's
 * own +0x4 field to `key`, then runs BinarySearch against the
 * category's own sub-table (`lbl_80286E58 + selector*8`, `count`
 * entries, stride 8), caching the category index/selector/result into
 * lbl_8029C628/lbl_8029C62C/lbl_8029C61C. Returns the found entry's own
 * leading s32 field, or 0 if not found (or the category's own count
 * was 0). Real struct/field names and function name unconfirmed.
 * Confirmed real callers: game/fn_801101C0.c (the master (ctx,event)
 * dispatcher for this whole gap), 6 call sites (cases 0x2/0x3/0x6/0xA/
 * 0x13/0x28); and game/AllocAndInitSlotRecord.c (1 call site, `arg0` - its own
 * incoming parameter, passed through untouched since function entry) -
 * both match this file's own confirmed 1-arg (u16 key) / s32-return
 * signature exactly.
 *
 * NonMatching: real logic/control-flow/offsets confirmed via disasm
 * cross-check (correct 140-byte length, same branch shape). 17/35 real
 * word diffs: retail reads the category's own `count` field via
 * indexed addressing (table base + byte-offset held in 2 separate
 * registers, `lhzx`), while this compiles to add-then-displacement
 * (materialize the full entry pointer first, then `lhz`) instead - the
 * same class of register/instruction-selection tie this project
 * documents elsewhere. Tried a raw offset-cast form, a shared pointer
 * local, and a real 2-field struct array (this file's current form) -
 * MWCC's -O4 optimizer produced the identical add-then-displacement
 * output regardless. The rest of the diffs are just this same choice
 * rippling through later instruction scheduling. Not chased further.
 */
s32 fn_8010CB10(u16 key) {
    s32 index = (key >> 6) & 0x3FF;
    u16 count;
    s32 *result;

    lbl_8029C628 = index;
    count = lbl_80286658[index].count;
    if (count != 0) {
        CategoryEntry *entry = &lbl_80286658[index];
        s32 selector = entry->selector;

        *(u16 *) (lbl_8029C620 + 4) = key;
        lbl_8029C62C = selector;
        result = BinarySearch(lbl_8029C620, lbl_80286E58 + selector * 8, count, 8, (s32 (*)(void *, void *)) CompareU16Field4A);
        lbl_8029C61C = (s32) result;
        if (result != NULL) {
            return *result;
        }
    }
    return 0;
}
