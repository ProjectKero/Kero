#include <dolphin/types.h>
#include "game/OrBitsIntoNoteBankTable.h"

extern u32 lbl_8028E2F0[0x80]; /* real 2D bitmask table, flat-indexed as [note*16 + bank] (8 notes x 16 banks), see game/PersistentGameState.c's own declaration */

/**
 * @note Address: 0x8011B4AC
 * @note Size: 0x24
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. OR's
 * `result`'s bits into the shared lbl_8028E2F0 table's own
 * `[note*16 + bank]` entry. Sole real caller (game/
 * ActorEventEffectRecordCluster_8010F5F0.c) only reaches this when
 * `result`'s own top bit (0x80000000) is set - a "global"/broadcast
 * flag path, as opposed to the normal per-record `result` OR'd directly
 * into a local field.
 */
void OrBitsIntoNoteBankTable(u8 bank, u8 note, s32 result) {
    u32 *entry = (u32 *) ((u8 *) lbl_8028E2F0 + note * 0x40 + bank * 4);

    *entry |= result;
}
