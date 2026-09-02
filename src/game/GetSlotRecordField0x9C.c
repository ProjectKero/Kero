#include <dolphin/types.h>
#include <game/SlotRecord.h>

/**
 * @note Address: 0x8011D954
 * @note Size: 0x14
 *
 * true 100% - real struct-array subscript (see game/SlotRecord.h).
 * Getter for `index`'th element's own +0x9C byte field. Sole bl caller
 * at 0x801144AC, not yet identified.
 */
u8 MaybeGetSlotRecordField0x9C(s32 index) {
    return lbl_8029C6B4[index].field0x9C;
}
