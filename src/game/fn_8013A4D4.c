#include <dolphin/types.h>
#include <string.h>
#include "game/fn_8013A4D4.h"
#include "game/GetTextureCacheSlot.h"
#include "game/fn_8012D560.h"

/**
 * @note Address: 0x8013A4D4
 * @note Size: 0xE4
 * @note Match: 95.53% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap - one of 2
 * `TrackedObj` setup functions (game/TrackedObj.h; see
 * game/fn_800AD458.c's own `fn_8013A4D4(actorManager->trackedObj, ...)`
 * loop). `c` selects one of `a`'s own 6 virtual cache slots: index 5
 * maps to `unk68`, indices 0-4 map to `texCacheSlots[c]` - the 2
 * fields are contiguous in memory but retail's own code explicitly
 * special-cases index 5 rather than treating them as one 6-element
 * array, reproduced faithfully here.
 *
 * If the selected slot already holds a valid (>=0) cache index, looks
 * up its entry via GetTextureCacheSlot(b, slot) and stores `d`
 * into that entry's own +0x20 field. Otherwise builds a 0x48-byte
 * scratch "texSetupCtx" record (real field names/full shape
 * unconfirmed - same struct game/ResetFontAtlas.c's own
 * fn_8012D560(messageTexCacheBase, texSetupCtx) call takes) with a
 * handful of fixed default fields plus `d` at its own +0x30, calls
 * fn_8012D560(b, &record, (void*)1) (3-arg canonical - see
 * include/game/fn_8012D560.h; the retail site's r5=1 is a stale value
 * from its own byte stores, reproduced here to keep the call well-formed),
 * and stores the result into the slot.
 * Finishes by setting `a->unk24` to 1 and OR-ing bit `c` into
 * `a->unk50` (a per-slot "in use" bitmask).
 *
 * NonMatching, 26 real word diffs (stale count from an earlier pass
 * corrected), all confined to the final 2 statements - every earlier
 * structural element (branch targets, the scratch-record field
 * offsets/ordering, the GetTextureCacheSlot double-indirection) is
 * confirmed byte-for-byte correct. Retail materializes the literal `1`
 * into 2 separate registers (one reused
 * for both the shift and the `unk24` store, the other seemingly dead)
 * and computes `unk50 |= 1 << c` before storing `unk24 = 1` - a
 * decomp-permuter run (~90k genetic iterations across 3 rounds) closed
 * an earlier 5-word residual in the scratch-record construction (a
 * real register-reuse ordering issue, now fixed) and confirmed the
 * statement order above, but did not find any valid variant
 * reproducing retail's extra dead register load; several hand-written
 * variants (a second named local for the literal, an explicitly
 * unused local) didn't reproduce it either. Likely a genuine -O4
 * scheduling artifact not reachable via source-level permutation.
 */
void fn_8013A4D4(TrackedObj *a, s32 b, s32 c, u16 d) {
    u8 *rec31;
    s32 *slot;
    s32 val;
    s16 flags2;

    if (c == 5) {
        slot = &a->unk68;
    } else {
        slot = &a->texCacheSlots[c];
    }

    val = *slot;
    if (val < 0) {
        u8 rec[0x48];
        u16 flags;

        memset(rec, 0, 0x48);
        *(s32 *) (rec + 0) = -1;
        flags = *(u16 *) (rec + 0x1C);
        flags2 = flags | 0x14a;
        *(u16 *) (rec + 0x1C) = flags2;
        *(u8 *) (rec + 0x1E) = 1;
        *(u16 *) (rec + 0x28) = d;
        *(u8 *) (rec + 0x2E) = 0;
        rec31 = (u8 *) (rec + 0x31);
        *(u8 *) (rec + 0x2D) = 0;
        *(u8 *) (rec + 0x30) = 1;
        *(u8 *) (rec + 0x2F) = 1;
        *rec31 = 0;

        *slot = (s32) fn_8012D560((void *) b, rec, (void *) 1);
    } else {
        u8 *entry = (u8 *) GetTextureCacheSlot((void *) b, val);
        u8 *inner = *(u8 **) (entry + 0x20);
        *(u16 *) (inner + 8) = d;
    }

    a->unk50 |= 1 << c;
    a->unk24 = 1;
}
