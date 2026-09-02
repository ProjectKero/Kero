#include <dolphin/types.h>
#include <game/SlotRecord.h>

/**
 * @note Address: 0x8011D990
 * @note Size: 0x14
 *
 * true 100% - real struct-array subscript (see game/SlotRecord.h).
 * Setter for `index`'th element's own +0xA0 byte field. 2 direct bl
 * callers found, neither yet identified.
 */
void MaybeSetSlotRecordField0xA0(s32 index, s8 value) {
    lbl_8029C6B4[index].field0xA0 = value;
}
