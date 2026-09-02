/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_800A62EC(s32 a, s32 b, void *c);
extern void *g_actorManager;

void MaybeForwardSpawnActorFromPool(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_800A62EC(*(s32 *) ((u8 *) g_actorManager + 0x58), list[-1], g_actorManager);
}
