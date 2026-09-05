/* MaybeAppendCurveSampleRef (real address 0x800A20D8, TRUE 100%): the true
 * final "sink" for the whole project's standing 44-byte "curve/range record
 * family" investigation (SweepCurveSample /
 * SweepPairKeyEntry, see game/sweep_data/sweep_data_8021B318.c's own header
 * for the family's confirmed byte layout, and game/fn_800A2114.c - the only
 * caller - for how 687 distinct record addresses get computed and handed
 * here one at a time).
 *
 * Ground-truth disasm (build/GKREB2/asm/auto_01_800A20D8_text.s, only 13
 * instructions) makes the mechanism completely unambiguous: this is a
 * bounds-checked, order-preserving "append a pointer" primitive, NOT a
 * copy/evaluate/accumulate of the 44-byte record's contents.
 *
 *   dest's u16 "count" field (+0x1A) is compared against its u16 "capacity"
 *   field (+0x18, set to 0x19==25 by every fn_800A2114 case that populates
 *   a list); if count >= capacity the list is full and this returns FALSE
 *   without touching dest. Otherwise it stores the raw `src` POINTER
 *   itself (NOT a copy of the SweepPairKeyEntry it points at) into dest's
 *   own pointer array at +0x20 + count*4, increments count, and returns
 *   TRUE.
 *
 * This means the record family's real role, at least via this call path,
 * is to be REFERENCED - collected into a small per-(record-type,language)
 * candidate list of up to 25 pointers - not copied or evaluated at this
 * point. UPDATE (found in a later session): the real code that walks
 * dest's pointer array afterward IS identified now - game/fn_800A1E9C.c
 * (logic 100% confirmed, NonMatching by a pure 2-register tie-break),
 * reached via game/fn_800085E0.c (one of the level's
 * per-frame `LevelSubStateFn` handlers). It reads 5 signed 16-bit fields
 * per referenced record as a timed-schedule/milestone gate (an elapsed-
 * frame-count comparison), not floats/colors - see that file's own header
 * for the full writeup, including an open discrepancy against
 * SweepCurveSample's currently declared field layout. Notably,
 * `dest` itself has NO vertex-buffer or color-buffer shape: besides the
 * capped pointer array, its only other fields (set by fn_800A2114, not by
 * this function) are two f32 "scale" values at +0x4/+0x8 (seeded with a
 * shared constant or a per-language fallback pair) and two more f32
 * constants at +0x10/+0x14 that are IDENTICAL across every record type -
 * i.e. dest looks like a bounded reference/descriptor list (a "curve to
 * evaluate later, built from up to 25 keyframe-like source records"), not
 * per-vertex position/color data for a rendered ribbon or trajectory arc.
 *
 * Confirmed via a whole-retail-.text `bl` scan (tools/elfutil.py
 * find_bl_callers against every text section in orig/GKREB2/sys/main.dol
 * for target 0x800A20D8): exactly 687 callers, ALL of them inside
 * fn_800A2114's own address range (0x800A2114-0x800A4AB0) - fn_800A2114 is
 * this function's ONLY caller anywhere in the retail binary, and it always
 * discards the return value (every list fn_800A2114 builds has well under
 * 25 entries, so the capacity check never actually trips there). */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_800A20D8.h"

BOOL MaybeAppendCurveSampleRef(void *dest, void *src) {
    u16 count = M2C_FIELD(dest, u16 *, 0x1A);
    u16 capacity = M2C_FIELD(dest, u16 *, 0x18);

    if (count < capacity) {
        void **entries = (void **)((u8 *)dest + 0x20);
        M2C_FIELD(dest, u16 *, 0x1A) = count + 1;
        entries[count] = src;
        return TRUE;
    }
    return FALSE;
}
