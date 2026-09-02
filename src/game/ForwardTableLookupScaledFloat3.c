#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern f32 kOneThirtieth;
extern void fn_80060E58(s32 a, f32 b);

/**
 * @note Address: 0x8002E1CC
 * @note Size: 0x60
 *
 * Real logic 100% correct, confirmed via ground-truth disasm.
 * Byte-for-byte identical shape to game/ForwardTableLookupScaledFloat1.c
 * (see that file for the full write-up and the remaining
 * list-scheduling gap), forwarding to fn_80060E58 instead.
 */
void MaybeForwardTableLookupScaledFloat3(ActorEventRecord *dest, s32 *list) {
    fn_80060E58(lbl_80262AD8[list[-2] - 1], kOneThirtieth * (f32) list[-1]);
}
