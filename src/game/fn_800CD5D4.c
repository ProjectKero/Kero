#include <dolphin/types.h>
#include "game/fn_800CD5D4.h"
#include "game/fn_800CD600.h"
#include "game/SoundBankState.h"
#include "musyx/musyx.h"

/**
 * @note Address: 0x800CD5D4
 * @note Size: 0x2C
 * @note Match: 87.73% (fuzzy)
 *
 * NonMatching: same register-allocation/D-form-vs-indexed-addressing
 * tiebreak documented across several sibling landings this session -
 * 5/11-instruction residual, accepted as an honest tiebreak.
 *
 * Reads a byte counter at `g_songBankState`'s own `+0xC8` (currently
 * modeled as unused padding in include/game/SoundBankState.h - this is
 * real evidence that byte is actually a live count field, not padding;
 * not renamed here since no other confirmed consumer/writer of it has
 * been found yet). If 0, returns -1. Otherwise returns the (zero-
 * extended) halfword at `g_songBankState + count*0x18 + 0x32C` - an
 * offset that falls inside/just past the struct's own `engine` field
 * (include/game/SoundResampleEngine.h), suggesting a real small array
 * embedded there whose exact shape is unconfirmed. Was previously
 * unclaimed; 6 real call sites, all within game/*.c functions
 * clustered around 0x800CC938-0x800CCCF8 that are themselves still
 * fully unclaimed. Kept as raw offsets pending that array's real shape.
 */
s32 fn_800CD5D4(void) {
    u8 *base = (u8 *) &g_songBankState;
    u8 count = base[0xC8];

    if (count != 0) {
        return *(u16 *) (base + count * 0x18 + 0x32C);
    }

    return -1;
}

/**
 * @note Address: 0x800CD600
 * @note Size: 0x60
 * @note Match: 62.04% (fuzzy)
 *
 * NonMatching: MWCC defers the record-pointer multiply/add until after
 * the sndPopGroup() call (keeping only `count` alive across it) where
 * retail keeps the full pointer alive in a callee-saved register across
 * the call instead - tried several local-variable restructurings
 * (register hints, computation-order changes), none reproduced
 * retail's exact register-liveness choice. 21/29-instruction, 8-byte-
 * size residual - accepted as an honest tiebreak; already updated
 * this file's own update_match_note comment for fn_800CD5D4 too.
 *
 * "Pop" operation on the same 0x18-byte-stride record array as this
 * file's own fn_800CD5D4 (indexed by `g_songBankState->0xC8`): reads
 * the counter, decrements it (storing back), calls sndPopGroup() (a
 * real musyx SDK function - retail's own leftover `r3` at that call
 * site is not a real argument, confirmed via musyx.h's own real
 * `bool sndPopGroup(void)` signature), then frees the popped record's
 * own `+0x1C` pointer field via `g_songBankState.freeFn`. Was
 * previously unclaimed, address-contiguous right after this file's own
 * fn_800CD5D4; 6 real call sites confirmed (0x800ccd14 and 5
 * siblings), all themselves still fully unclaimed.
 */
void fn_800CD600(void) {
    register u8 *base = (u8 *) &g_songBankState;
    register u8 *record;
    u8 count = (u8) (base[0xC8] - 1);

    record = base + count * 0x18 + 0x344;
    base[0xC8] = count;

    sndPopGroup();

    g_songBankState.freeFn(*(void **) (record + 4));
}
