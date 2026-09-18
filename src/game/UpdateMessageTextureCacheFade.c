#include <dolphin/types.h>
#include "game/GetMessageTexCacheSlot.h"
#include "game/fn_8012D7E0.h"

extern u8 lbl_8029A810[0x1420]; /* MessageChannelParams - shared message/UI GX-state blob, see game/MessageChannelParams.c's own extern comment; own +0x1168 field is a message-texture-cache base, same access shape as game/CourseSelectStateInit.c/game/SetupLevelStateTurn.c */
extern f32 lbl_8029ED94; /* 255.0f - same shared sdata2 constant as game/FlushMessageTextureCacheEntry.c's own alpha-to-byte conversion */
extern f32 lbl_8029ED98; /* 1.0f - same shared sdata2 constant as game/FlushMessageTextureCacheEntry.c's own alpha-to-byte conversion */

/**
 * @note Address: 0x800B99C4
 * @note Size: 0xD4
 * @note Match: 91.32% (fuzzy)
 *
 * Stores `progress` into `entry`'s own +0 field, then calls
 * fn_8012D7E0(entry, a, b) (m2c's own first-cut guess had dropped this
 * call's leading `entry` argument entirely - a real 3-arg call, confirmed
 * via disasm: r3/`entry` is simply never re-set between function entry and
 * the `bl`, so it's still live from the caller). Looks up the shared
 * message-texture-cache slot for `entry`'s own +8 index (same
 * lbl_8029A810+0x1168 base as game/CourseSelectStateInit.c) and, if the
 * slot exists and its own +0x20 pointer is non-NULL, stores `alpha` into
 * the slot's own +0x14 field, writes `r`/`g` into the +0x20 target's own
 * +0xD/+0xE bytes, converts `alpha` to a byte via the same
 * `(s8)(255.0f*(1.0f-alpha))` shape as game/FlushMessageTextureCacheEntry.c,
 * and stores that byte into both the slot's own +3 and +0xF fields plus
 * resets its own +4 field to -1. Always returns 1. Real struct/field
 * names and function name unconfirmed; no caller found yet.
 *
 * `unused` (r5) is a genuine dead 3rd parameter - never referenced in the
 * body, but its register slot must still exist in the signature or every
 * downstream parameter shifts down one register and stops matching;
 * confirmed by the disasm's own r8/r9 source registers for `r`/`g`
 * (which only line up if r5 is consumed by something, here nothing).
 *
 * NonMatching - real logic/args/field-offsets all confirmed via disasm
 * cross-check (fuzzy_match_percent high); the only residual is 2 of the 3
 * final independent `lfs` loads (the 2 shared sdata2 float constants and
 * the reloaded `alpha` field) getting scheduled in a different relative
 * order than retail - no source-level rephrasing tried here (including a
 * literal port of FlushMessageTextureCacheEntry.c's own already-landed
 * expression shape) changes it; accepted register/scheduling tiebreak.
 */
s32 UpdateMessageTextureCacheFade(void *entry, s32 progress, s32 unused, s32 a, s32 b, s8 r, s8 g, f32 alpha) {
    void *slot;

    *(s32 *) entry = progress;
    fn_8012D7E0(entry, a, b);
    slot = GetMessageTexCacheSlot(*(void **) (lbl_8029A810 + 0x1168), *(s32 *) ((u8 *) entry + 8));
    if (slot != NULL && *(void **) ((u8 *) slot + 0x20) != NULL) {
        s8 byteVal;
        f32 delta;

        *(f32 *) ((u8 *) slot + 0x14) = alpha;
        *(s8 *) ((u8 *) *(void **) ((u8 *) slot + 0x20) + 0xD) = r;
        *(s8 *) ((u8 *) *(void **) ((u8 *) slot + 0x20) + 0xE) = g;
        delta = lbl_8029ED98 - *(f32 *) ((u8 *) slot + 0x14);
        byteVal = (s8) (lbl_8029ED94 * delta);
        *(s8 *) ((u8 *) slot + 3) = byteVal;
        *(s8 *) ((u8 *) slot + 0xF) = byteVal;
        *(s32 *) ((u8 *) slot + 4) = -1;
    }
    return 1;
}
