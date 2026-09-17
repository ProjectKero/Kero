#include <dolphin/types.h>
#include "game/fn_800A62B4.h"

typedef struct ActorSpawnRecord {
    u8 pad[0x44]; /* unconfirmed */
    u32 flags;    /* +0x44 - bit 0x8000 toggled by fn_800A62B4 */
    u8 pad2[0x60 - 0x48]; /* unconfirmed */
} ActorSpawnRecord;

/**
 * @note Address: 0x800A62B4
 * @note Size: 0x38
 * @note Match: 92.57143%
 *
 * Sets or clears bit 0x8000 of entry `b`'s own `flags` word (real local
 * offset +0x44, confirmed via game/GetBoundsCheckedTableEntry.c's own bounds-checked
 * accessor for the same table), based on whether `c` is nonzero. `a` is
 * the table base (header: counter at +4, `ActorSpawnRecord[]` entries
 * starting at +0xC, confirmed via game/AllocNextZeroedTableEntry.c) - `g_actorManager+0x58`
 * at its only known call site.
 *
 * NonMatching (92.57% fuzzy, up from an initial 73.57% raw-offset-cast
 * version once the table's real header/entry-stride structure was
 * confirmed via its 2 sibling functions). Remaining gap: retail hoists
 * the `+0xC` header adjustment ONCE before the if/else (shared setup),
 * then duplicates only the `b*0x60` entry offset + `+0x44` field load in
 * each branch; every C shape tried compiles the `+0xC` folded into each
 * branch's own field offset instead (0x50 = 0xC + 0x44) - tried a plain
 * `ActorSpawnRecord*` array-index form (current, best result), an
 * explicit `(base + b)->flags` pointer-arithmetic form (identical
 * codegen, no change), and a raw byte-pointer form with a separately
 * hoisted `+0xC` local (regressed to 66%, worse than the raw-cast
 * baseline). Same addressing-mode tie-break class already documented for
 * SetPositionVelocityRotateCallbackField/AppendToFieldArray.
 */
void fn_800A62B4(s32 a, s32 b, s32 c) {
    ActorSpawnRecord *records = (ActorSpawnRecord *) (a + 0xC);

    if (c != 0) {
        records[b].flags |= 0x8000;
    } else {
        records[b].flags &= ~0x8000;
    }
}
