#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *lbl_8029C074;
extern void fn_800ABF1C(void *a, s32 b, s32 c, s32 d);

/**
 * @note Address: 0x8002CEB0
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm. Byte-for-byte identical
 * shape to game/ForwardGlobalThreeValues1.c, forwarding to fn_800ABF1C
 * instead. Target not independently landed.
 */
void MaybeForwardGlobalThreeValues2(ActorEventRecord *dest, s32 *list) {
    fn_800ABF1C(lbl_8029C074, list[-3], list[-2], list[-1]);
}
