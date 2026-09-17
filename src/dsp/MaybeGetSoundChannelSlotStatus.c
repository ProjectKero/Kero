#include <dolphin/types.h>
#include "dsp/MaybeGetSoundChannelSlotStatus.h"

extern u8 lbl_8027D870[]; /* shared sound-channel/slot status table, real 0x100-byte size
                            * confirmed at its own definition (game/PersistentGameState.c) -
                            * 0x20-byte stride per channel, u16 entries per slot within a
                            * channel's own row (same layout dsp/MaybeAllocateSoundObject.c's
                            * own M2C_FIELD accesses already establish). */

/**
 * @note Address: 0x8010A038
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Reads `lbl_8027D870`'s per-channel/per-slot u16 status entry at
 * `channel*0x20 + slot*2`. Low 8 bits of each argument select the
 * channel/slot.
 */
u16 MaybeGetSoundChannelSlotStatus(s32 channel, s32 slot) {
    return *(u16 *) (lbl_8027D870 + (u8) channel * 0x20 + (u8) slot * 2);
}
