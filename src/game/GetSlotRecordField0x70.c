#include <dolphin/types.h>
#include <game/SlotRecord.h>

/**
 * @note Address: 0x8011D97C
 * @note Size: 0x14
 *
 * true 100% - real struct-array subscript (see game/SlotRecord.h).
 * Getter for `index`'th element's own +0x70 u16 field. Sole bl caller
 * at 0x801140B8, not yet identified.
 */
u16 MaybeGetSlotRecordField0x70(s32 index) {
    return lbl_8029C6B4[index].field0x70;
}
