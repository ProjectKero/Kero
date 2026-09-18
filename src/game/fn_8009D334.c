#include <dolphin/types.h>
#include <dolphin/card.h>
#include "game/fn_8009D334.h"

/**
 * @note Address: 0x8009D334
 * @note Size: 0xB0
 * @note Match: 38.07% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap, already
 * referenced by name from several already-landed callers (this
 * project's own shared include/game/fn_8009D334.h). Polls
 * `CARDProbeEx(channel, &memSize, &sectorSize)` and classifies the
 * result: CARD_RESULT_WRONGDEVICE -> 2; CARD_RESULT_READY -> caches
 * `memSize`/`sectorSize` into `a`'s own `+channel*4+0x7C`/`+0x84`
 * fields and returns 1; CARD_RESULT_FATAL_ERROR/NOCARD/BUSY -> 3;
 * anything else (CARD_RESULT_UNLOCKED, or any other error code) -> 0.
 * Real struct/field names beyond this confirmed shape are
 * unconfirmed.
 *
 * NonMatching, 32/44 real word diffs (176 vs our 192 bytes) - real
 * logic/control-flow/offsets 100% confirmed via disasm cross-check.
 * The final `if (result < CARD_RESULT_FATAL_ERROR) return 0; else if
 * (result >= CARD_RESULT_NOCARD) return 3; else return 0;` comparison
 * is where the whole gap lives: retail compiles it as 2 plain
 * branches (matching every earlier comparison in this same function),
 * but this compiles to a branchless `subc`/`subfe`/`and`-style bit
 * trick instead - tried an if-chain, a ternary, and a `switch`, all
 * converged on the same (or a worse) branchless form. A genuine MWCC
 * -O4 peephole that recognizes "compare against a constant, return one
 * of 2 small integer constants" and always synthesizes it branchlessly
 * regardless of surface C phrasing - not reproducible via C-level
 * restructuring the way the earlier comparisons in this same function
 * are. Not chased further.
 */
s32 fn_8009D334(void *a, s32 channel) {
    s32 memSize;
    s32 sectorSize;
    s32 result = CARDProbeEx(channel, &memSize, &sectorSize);

    if (result == CARD_RESULT_WRONGDEVICE) {
        return 2;
    }
    if (result >= 0) {
        if (result == CARD_RESULT_READY) {
            *(s32 *) ((u8 *) a + channel * 4 + 0x7C) = memSize;
            *(s32 *) ((u8 *) a + channel * 4 + 0x84) = sectorSize;
            return 1;
        }
        return 0;
    }
    if (result == CARD_RESULT_FATAL_ERROR) {
        return 3;
    }
    if (result < CARD_RESULT_FATAL_ERROR) {
        return 0;
    } else if (result >= CARD_RESULT_NOCARD) {
        return 3;
    } else {
        return 0;
    }
}
