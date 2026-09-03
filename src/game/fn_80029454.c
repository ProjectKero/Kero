#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern f32 lbl_8029CF98; /* 0.0f, see e.g. ActorEventHandlerCluster_8002772C.c */

/**
 * @note Address: 0x80029454
 * @note Size: 0x4C
 *
 * Entry 32 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `scale = g_actorManager->
 * unkc->unk160`; `inner = ((void*)list[-5])->unk74`. Stores `list[-4]`
 * verbatim into `inner->unk10`, `scale * list[-3]` into `inner->unk14`,
 * `list[-2]` verbatim into `inner->unk18`, `scale * list[-1]` into
 * `inner->unk1c` (scale re-read fresh both times), and zeroes
 * `inner->unk8`.
 *
 * NonMatching, close (11/0x4C bytes, register assignment only -
 * f0/f1/f2 rotate differently than retail for the same values/order):
 * a scheduling tie-break not resolved by the constant-load-position
 * variants tried, not chased further.
 */
void fn_80029454(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *renderState = *(u8 **) ((u8 *) g_actorManager + 0xc);
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) args[-5] + 0x74);

    {
        f32 zero = lbl_8029CF98;

        *(s32 *) (inner + 0x10) = args[-4];
        *(f32 *) (inner + 0x14) = *(f32 *) (renderState + 0x160) * *(f32 *) &args[-3];
        *(s32 *) (inner + 0x18) = args[-2];
        *(f32 *) (inner + 0x1c) = *(f32 *) (renderState + 0x160) * *(f32 *) &args[-1];
        *(f32 *) (inner + 0x8) = zero;
    }
}
