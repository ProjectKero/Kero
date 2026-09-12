#include <dolphin/types.h>
#include "game/fn_8009D334.h"
#include "game/CardWorkerJobs.h"
#include "game/MaybeGetConfigField0x30.h"


/**
 * @note Address: 0x8009DF78
 * @note Size: 0xC4
 *
 * Address-contiguous with the already-landed game/fn_8009E03C.c, sharing
 * its exact fn_8009D334-family shape (see that file's own top comment
 * for the "anim" cluster this belongs to): first-time-init of arg0's
 * own +0x2 guard byte (calls MaybeSubmitCardUnmountJob(0) if +0x6C is set), then a
 * config-driven +0x6C flag clear/re-arm gated by MaybeGetConfigField0x30,
 * then polls fn_8009D334(arg0, 0) and updates a cached +0x68 state byte,
 * returning 1 only when the new state is 1 or 2. Real struct/field
 * names and function name unconfirmed; no caller found yet.
 *
 * TRUE 100% via raw_bytes_match - the 1/2 range check needed a `switch`
 * with an explicit `case 3: default: goto fail;` (not just `case 1:
 * case 2: return 1;` alone, nor a separate `if (newState >= 3)` gate
 * before the switch) to reproduce retail's real 2-instruction upper-
 * bound check (a `beq`+`bge` pair, not the single `bge` an equivalent
 * if-chain compiles to) - same general "switch reproduces retail's
 * extra branch" technique as fn_8009E03C.c, but needed the explicit
 * `case 3` arm too this time.
 */
s32 fn_8009DF78(void *arg0) {
    s32 newState;

    if (*(u8 *) ((u8 *) arg0 + 2) == 0) {
        if (*(u8 *) ((u8 *) arg0 + 0x6C) != 0) {
            MaybeSubmitCardUnmountJob(0);
        }
        *(u8 *) ((u8 *) arg0 + 2) = 1;
    }
    if (*(u8 *) ((u8 *) arg0 + 0x6C) != 0) {
        if (MaybeGetConfigField0x30() == 0) {
            *(u8 *) ((u8 *) arg0 + 0x6C) = 0;
            goto poll;
        }
        return -1;
    }
poll:
    newState = fn_8009D334(arg0, 0);
    if (newState == 0) {
        goto fail;
    }
    if (*(u8 *) ((u8 *) arg0 + 0x68) == newState) {
        goto fail;
    }
    *(u8 *) ((u8 *) arg0 + 0x68) = (u8) newState;
    switch (newState) {
    case 3:
    default:
        goto fail;
    case 1:
    case 2:
        return 1;
    }
fail:
    return -1;
}
