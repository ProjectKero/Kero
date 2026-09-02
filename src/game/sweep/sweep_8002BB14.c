/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_800438AC(s32 a, s32 b, s32 c, u16 d, u16 e, u16 f);

void MaybeForwardSpawnParamsWithChannels(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_800438AC(list[-6], list[-5], list[-4],
        *(u16 *) ((u8 *) (void *) list[-3] + 0x14),
        *(u16 *) ((u8 *) (void *) list[-2] + 0x14),
        *(u16 *) ((u8 *) (void *) list[-1] + 0x14));
}
