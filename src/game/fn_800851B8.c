#include <dolphin/types.h>
#include "game/fn_800851B8.h"

extern void *g_actorManager;

/**
 * @note Address: 0x800851B8
 * @note Size: 0x28
 * @note Match: 74.00% (fuzzy)
 *
 * NonMatching: same D-form-vs-indexed-addressing register/instruction-
 * selection tiebreak documented across several sibling landings this
 * session (retail keeps a materialize-then-immediate-offset deref,
 * this reassociates into a combined-immediate lwzx/lfsx) - 8/10-
 * instruction residual, accepted as an honest tiebreak.
 *
 * Reads `a`'s own +0x14 halfword id, uses it to index an 8-byte-stride
 * array at `g_actorManager->0x4c`, dereferences that entry's own +0x8
 * pointer, and returns the float at that pointed-to object's own
 * `b*0x18 + 0x54` offset. Was previously unclaimed; both real call
 * sites (fn_800530D8, fn_80053310) themselves still fully unclaimed.
 * Real struct/field names unconfirmed - kept as raw offsets.
 */
f32 fn_800851B8(void *a, s32 b) {
    s32 byteOffset = b * 0x18;
    u16 id = *(u16 *) ((u8 *) a + 0x14);
    u8 *table = *(u8 **) ((u8 *) g_actorManager + 0x4c);
    u8 *entry = table + id * 8;

    return *(f32 *) (*(u8 **) (entry + 8) + byteOffset + 0x54);
}
