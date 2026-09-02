/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern f32 lbl_8029CFAC;
extern f32 lbl_8029CFC0;

void MaybeForwardAspectRatio(ActorEventRecord *dest) {
    void *renderState = *(void **) ((u8 *) g_actorManager + 0xC);

    *(f32 *) &dest->result = (lbl_8029CFC0 * *(f32 *) ((u8 *) renderState + 0x164))
        / (lbl_8029CFAC * *(f32 *) ((u8 *) renderState + 0x160));
}
