#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern f32 kOneThirtieth;
extern void fn_80060DE8(s32 a, f32 b);

/**
 * @note Address: 0x8002E10C
 * @note Size: 0x60
 *
 * Real logic 100% correct, confirmed via ground-truth disasm. Looks up
 * lbl_80262AD8[list[-2] - 1] (a real .bss array, 0xA00 bytes = 640
 * s32 elements) and forwards it plus list[-1] converted to float and
 * scaled by kOneThirtieth (~1/30, likely a frames-to-seconds
 * conversion at 30fps) to a 2-arg target. The float conversion
 * compiles to MWCC's standard int-to-double bit-trick (Gekko's FPU
 * has no hardware int-to-float instruction) - confirmed this is
 * exactly what a plain `(f32) list[-1]` cast produces here, not
 * something written out by hand in the original source; register
 * ASSIGNMENT matches retail exactly (needed `kOneThirtieth * x`, not
 * `x * kOneThirtieth`, to get the fmuls operand order right - same
 * finding as game/ForwardScaledAngleParams1.c). Remaining gap:
 * retail schedules the array-base `addi` and the scale constant's
 * `lfs` earlier (right after the array base's `lis`) than this
 * compile does (both deferred until closer to their first real use) -
 * a pure list-scheduling tie, same class as the `__GXData`-load-
 * scheduling gap elsewhere in this project; not chased further here.
 * Target not independently landed.
 */
void OpForwardTableLookupScaledFloat1(ActorEventRecord *dest, s32 *list) {
    fn_80060DE8(lbl_80262AD8[ARG(s32, 2) - 1], kOneThirtieth * (f32) ARG(s32, 1));
}
