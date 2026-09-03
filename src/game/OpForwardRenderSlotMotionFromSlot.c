#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern void MaybeInitRenderSlotMotion(void *ctx, f32 a, f32 b, f32 c, f32 d);

/* Unconfirmed scale-factor pair (.sdata2, likely a unit-conversion ratio
 * applied to one of the forwarded motion floats) - not independently
 * identified yet. */
extern f32 lbl_8029CFE8;
extern f32 lbl_8029CFEC;

/**
 * @note Address: 0x8002F114
 * @note Size: 0x58
 *
 * Real logic 100% confirmed via ground-truth disasm. Looks up
 * lbl_80262AD8[list[-5] - 1] (same render-slot-handle array
 * game/ForwardTableLookupScaledFloat1.c's own comment documents) and
 * forwards it plus 4 already-float argSlots to MaybeInitRenderSlotMotion,
 * scaling the third one (list[-3]) by lbl_8029CFE8/lbl_8029CFEC first.
 */
void MaybeForwardRenderSlotMotionFromSlot(ActorEventRecord *dest, s32 *list) {
    f32 *listF = (f32 *) list;
    f32 scaled = (lbl_8029CFE8 * listF[-3]) / lbl_8029CFEC;

    MaybeInitRenderSlotMotion((void *) lbl_80262AD8[list[-5] - 1], listF[-4], scaled, listF[-2], listF[-1]);
}
