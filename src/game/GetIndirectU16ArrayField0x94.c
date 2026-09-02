#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *lbl_8029C038;

/**
 * @note Address: 0x80026BD0
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Byte-for-byte identical
 * shape to game/GetIndirectU16ArrayField0x46.c, reading offset +0x94
 * instead - re-derived as index+74's own element (`index*2 + 0x94 ==
 * (index+74)*2 + 0`, remainder 0).
 */
void MaybeGetIndirectU16ArrayField0x94(ActorEventRecord *dest, s32 *list) {
    if (lbl_8029C038 != NULL) {
        u16 *arr = (u16 *) lbl_8029C038;
        dest->result = arr[list[-1] + 74];
    } else {
        dest->result = 0;
    }
}
