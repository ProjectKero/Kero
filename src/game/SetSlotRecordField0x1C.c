#include <dolphin/types.h>
#include <game/SlotRecord.h>
#include "game/SetSlotRecordField0x1C.h"

/**
 * @note Address: 0x8011D570
 * @note Size: 0x14
 * @note Match: 100%
 *
 * true 100% - real struct-array subscript (see game/SlotRecord.h; the
 * fact this fixes MWCC's addressing-mode codegen is itself evidence
 * retail declared g_slotRecords as this typed array, not raw bytes -
 * see kero_indexed_load_store_plateau memory). Setter for `index`'th
 * element's own +0x1C s32 field. Part of a small cluster of accessors
 * into the same 0xF4-byte record (see siblings
 * GetSlotRecordField0x9C.c/0x90.c/0x70.c/SetSlotRecordField0xA0.c). 5
 * direct bl callers found, none yet identified. Real struct/field
 * names unconfirmed.
 */
void MaybeSetSlotRecordField0x1C(s32 index, s32 value) {
    g_slotRecords[index].field0x1C = value;
}
