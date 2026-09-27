#include <dolphin/types.h>
#include <string.h>
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/AppendTextureCacheEntry.h"

extern const f32 lbl_8029FDA0; /* 255.0f */
extern const f32 lbl_8029FDA4; /* 1.0f */

/**
 * @note Address: 0x8012D560
 * @note Size: 0xF8
 * @note Match: 99.52% (fuzzy)
 *
 * Appends one new entry to `base`'s own message-texture-cache array
 * (the same `count`/`capacity` fields and `index*0x24+0x14`-stride
 * slot layout as game/GetTextureCacheSlot.c's own accessor - calls it
 * here for the new slot's own pointer). If the cache is already full
 * (`base`'s own `+0x4` count >= `+0x0` capacity), returns -1.
 * Otherwise: bumps the count, copies `src`'s own leading 0x20 bytes
 * into the new slot, and if the copied `+0x1e` byte ("recordCount")
 * is non-zero, claims that many 0x28-byte records from `base`'s own
 * shared pool (`+0x10` array base, `+0xc` running allocation index)
 * and copies them into `src`'s own `+0x20` buffer, storing the claimed
 * range's start pointer into the slot's own `+0x20` field (0 if
 * `recordCount` was 0). Finally converts the slot's own `+0x14` float
 * (already copied in, presumably a normalized 0-1 scale/alpha) to a
 * 0-255 byte via `(1.0f - value) * 255.0f`, storing it at BOTH the
 * slot's own `+0x3` and `+0xf` byte fields. Returns the new entry's
 * INDEX (the pre-increment count), not a pointer - see
 * AppendTextureCacheEntry below for the pointer-returning twin
 * (otherwise identical body). Real struct/field names beyond the
 * confirmed count/capacity/stride shared with GetTextureCacheSlot are
 * unconfirmed - kept as raw offsets, same bar as game/fn_8012D7E0.c's
 * own sibling cluster. ~3 real callers found via static analysis
 * (game/fn_8012D7E0.c, game/fn_8013A4D4.c, game/ResetFontAtlas.c), all
 * already calling this by name via the pre-existing header.
 *
 * NonMatching: 6/62 raw diffs, a pure r3/r4 register-allocation
 * tiebreak in the `recordCount != 0` block (`dst`/`poolBase` land in
 * the opposite registers from retail) - tried swapping the 2 locals'
 * declaration order and inlining `dst`, neither changed it; not
 * chased further (permuter candidate).
 */
void *AppendTextureCacheEntryIndex(void *base, void *src) {
    u8 *b = (u8 *) base;
    s32 result = -1;
    s32 count = *(s32 *) (b + 0x4);
    s32 capacity = *(s32 *) (b + 0x0);

    if (count < capacity) {
        u8 *slot = b + count * 0x24 + 0x14;
        u8 *recordCount;

        *(s32 *) (b + 0x4) = count + 1;
        result = count;
        memcpy(slot, src, 0x20);

        recordCount = slot + 0x1e;
        if (*recordCount != 0) {
            u8 *poolBase = *(u8 **) (b + 0x10);

            *(u8 **) (slot + 0x20) = poolBase + *(s32 *) (b + 0xc) * 0x28;
            *(s32 *) (b + 0xc) = *(s32 *) (b + 0xc) + *recordCount;
            memcpy((u8 *) src + 0x20, *(u8 **) (slot + 0x20), *recordCount * 0x28);
        } else {
            *(u8 **) (slot + 0x20) = NULL;
        }

        {
            u8 byte = (u8) (s32) ((lbl_8029FDA4 - *(f32 *) (slot + 0x14)) * lbl_8029FDA0);
            slot[0x3] = byte;
            slot[0xf] = byte;
        }
    }

    return (void *) result;
}

/**
 * @note Address: 0x8012D658
 * @note Size: 0xEC
 * @note Match: 99.49% (fuzzy)
 *
 * Identical body to AppendTextureCacheEntryIndex above, differing
 * only in the return value (the slot POINTER itself, not the pre-
 * increment index) - see that function's own doc comment for the
 * full behaviour. ~1 real caller found via static analysis (game/
 * ParseResourceBlobAndComputeBounds.c), already calling this by name
 * via the pre-existing header. Same 6/59 raw-diff r3/r4 tiebreak as
 * its sibling above.
 */
void *AppendTextureCacheEntry(void *base, void *src) {
    u8 *b = (u8 *) base;
    void *result = NULL;
    s32 count = *(s32 *) (b + 0x4);
    s32 capacity = *(s32 *) (b + 0x0);

    if (count < capacity) {
        u8 *slot = b + count * 0x24 + 0x14;
        u8 *recordCount;

        *(s32 *) (b + 0x4) = count + 1;
        result = slot;
        memcpy(slot, src, 0x20);

        recordCount = slot + 0x1e;
        if (*recordCount != 0) {
            u8 *poolBase = *(u8 **) (b + 0x10);

            *(u8 **) (slot + 0x20) = poolBase + *(s32 *) (b + 0xc) * 0x28;
            *(s32 *) (b + 0xc) = *(s32 *) (b + 0xc) + *recordCount;
            memcpy((u8 *) src + 0x20, *(u8 **) (slot + 0x20), *recordCount * 0x28);
        } else {
            *(u8 **) (slot + 0x20) = NULL;
        }

        {
            u8 byte = (u8) (s32) ((lbl_8029FDA4 - *(f32 *) (slot + 0x14)) * lbl_8029FDA0);
            slot[0x3] = byte;
            slot[0xf] = byte;
        }
    }

    return result;
}
