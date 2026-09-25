#include <dolphin/types.h>
#include "game/fn_800CD5D4.h"
#include "game/SoundBankState.h"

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
