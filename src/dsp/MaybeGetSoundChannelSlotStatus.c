#include <dolphin/types.h>

extern u8 lbl_8027D870[]; /* shared sound-channel/slot status table, real 0x100-byte size
                            * confirmed at its own definition (game/PersistentGameState.c) -
                            * 0x20-byte stride per channel, u16 entries per slot within a
                            * channel's own row (same layout dsp/MaybeAllocateSoundObject.c's
                            * own M2C_FIELD accesses already establish). */

/**
 * @note Address: 0x8010A038
 * @note Size: 0x1C
 *
 * Real signature/callers not yet confirmed (no landed caller found
 * project-wide) - params inferred from the ABI/table-index usage. Reads
 * `lbl_8027D870`'s own per-channel/per-slot u16 status entry (same
 * `channel*0x20 + slot*2` byte-offset formula
 * dsp/MaybeAllocateSoundObject.c already establishes for writes to this
 * table, here as a getter). Low 8 bits of each argument select the
 * channel/slot (a `clrlslwi` mask, matching the table's own 256-entry-max
 * per axis).
 *
 * TRUE 100%.
 */
u16 MaybeGetSoundChannelSlotStatus(s32 channel, s32 slot) {
    return *(u16 *) (lbl_8027D870 + (u8) channel * 0x20 + (u8) slot * 2);
}
