#include <dolphin/types.h>
#include "game/fn_800CC418.h"
#include "game/Nop_800CDA28.h"
#include "game/sweep_800CC44C.h"
#include "game/MusicTrackTable.h"
#include "game/RequestMusicStreamStart.h"

extern u8 lbl_8016D930[0x78]; /* real .data table, 8-byte stride, 15 entries -
                                * game/fn_800CC418.c reads each entry's own +4
                                * field, indexed by `value`. Real struct/
                                * element-type name unconfirmed. */

/**
 * @note Address: 0x800CC418
 * @note Size: 0x34
 * @note Match: 83.46% (fuzzy)
 *
 * Looks up `lbl_8016D930[value]`'s own +4 field (an 8-byte-stride
 * table, confirmed via ground-truth disasm) and forwards it to the
 * real no-op Nop_800CDA28. Was previously unclaimed, address-
 * contiguous right before this file's own function below; confirmed 1
 * real caller (game/ActorEventHandlerCluster_8002ABA8.c), passing a
 * dead load from `ctx-4`. Real struct/field/table-element names
 * unconfirmed - kept as raw offsets.
 */
void fn_800CC418(s32 value) {
    Nop_800CDA28(*(s32 *) (lbl_8016D930 + value * 8 + 4));
}

/**
 * @note Address: 0x800CC44C
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Starts music track `track` with only its table flags' bit 0.
 */
void fn_800CC44C(s32 track) {
    MusicTrackEntry *entry = &lbl_80167938[track];

    RequestMusicStreamStart(entry->filename, entry->flags & 1);
}

/**
 * @note Address: 0x800CC488
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Starts music track `track` with its table flags' bit 0 plus bit 1.
 */
void fn_800CC488(s32 track) {
    MusicTrackEntry *entry = &lbl_80167938[track];

    RequestMusicStreamStart(entry->filename, (entry->flags & 1) | 2);
}

/**
 * @note Address: 0x800CC4C8
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Starts music track `track` with its table flags unchanged.
 */
void fn_800CC4C8(s32 track) {
    MusicTrackEntry *entry = &lbl_80167938[track];

    RequestMusicStreamStart(entry->filename, entry->flags);
}
