#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern f32 kOneThirtieth;
extern void fn_8005AD1C(s32 a, f32 b);

/**
 * @note Address: 0x8002E4A8
 * @note Size: 0x60
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_8005AD1C instead.
 */
void MaybeForwardTableLookupScaledFloat6(ActorEventRecord *dest, s32 *list) {
    fn_8005AD1C(lbl_80262AD8[list[-2] - 1], kOneThirtieth * (f32) list[-1]);
}
