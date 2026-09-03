#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x800297D4
 * @note Size: 0x44
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. `list[-2]` is an "actor" pointer; NULL
 * checks its own `+0x74` extra-data pointer (same buffer
 * game/AllocExtraBuffer.c manages, returns immediately if NULL, unlike
 * the unchecked setters in the other SetActorExtraData*.c files),
 * stores `list[-1]` into the buffer's own `+0xC0` field, then also
 * updates a sign flag in the buffer's first word: clears bit
 * `0x40000000` if `list[-1] >= 0`, sets it otherwise (an
 * `oris`/`rlwinm` pair in retail, not a real shift/rotate - just how
 * MWCC compiles "clear one specific bit"). TRUE 100%, confirmed via
 * raw_bytes_match.
 */
void OpSetActorExtraDataIntFieldWithSignFlag0xC0(ActorEventRecord *dest, s32 *list) {
    void *extraData = *(void **) ((u8 *) ARG(s32, 2) + 0x74);

    if (extraData == NULL) {
        return;
    }

    *(s32 *) ((u8 *) extraData + 0xC0) = list[-1];

    if (ARG(s32, 1) >= 0) {
        *(u32 *) extraData &= ~0x40000000;
    } else {
        *(u32 *) extraData |= 0x40000000;
    }
}
