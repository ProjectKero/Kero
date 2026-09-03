#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x800283E0
 * @note Size: 0x2C
 *
 * True 100%. Reached only through g_actorInitValueHandlers, 0-arg (no
 * `list` use). Reads the RenderState pointer off g_actorManager's own
 * +0xC field (see game/RenderState field naming work) and computes its
 * projection aspect ratio (+0x164/+0x160, scaled by the shared
 * lbl_8029CFAC/lbl_8029CFC0 constants) into dest->result. Graduated out
 * of the sweep pile - math reduction (aspect-ratio division) makes the
 * intent clear even though the RenderState field names aren't confirmed
 * beyond their offsets here.
 */
void MaybeForwardAspectRatio(ActorEventRecord *dest) {
    extern void *g_actorManager;
    extern f32 lbl_8029CFAC;
    extern f32 lbl_8029CFC0;

    void *renderState = *(void **) ((u8 *) g_actorManager + 0xC);

    *(f32 *) &dest->result = (lbl_8029CFC0 * *(f32 *) ((u8 *) renderState + 0x164))
        / (lbl_8029CFAC * *(f32 *) ((u8 *) renderState + 0x160));
}
