#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002A3E0
 * @note Size: 0xC
 *
 * True 100%. Reached only through g_actorInitValueHandlers, 0-arg (no
 * `list` use). Forwards the global byte lbl_8029C156 into dest->result -
 * neighbors the unlock-flag cluster (game/ApplyUnlockMask.c,
 * game/SetUnlockRecordFlag3.c) address-wise, suggesting an
 * unlock-related state byte, but not independently confirmed. Graduated
 * out of the sweep pile.
 */
void MaybeForwardUnlockByte0x156(ActorEventRecord *dest) {
    extern u8 lbl_8029C156;

    dest->result = lbl_8029C156;
}
