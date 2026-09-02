#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern f32 kOneThirtieth;
extern void fn_80060E20(s32 a, f32 b);

/**
 * @note Address: 0x8002E16C
 * @note Size: 0x60
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_80060E20 instead.
 */
void MaybeForwardTableLookupScaledFloat2(ActorEventRecord *dest, s32 *list) {
    fn_80060E20(lbl_80262AD8[list[-2] - 1], kOneThirtieth * (f32) list[-1]);
}
