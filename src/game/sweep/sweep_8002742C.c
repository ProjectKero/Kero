/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);

void MaybeSetLevelDataField0x85F8(ActorEventRecord *dest, s32 *list) {
    *(s32 *) ((u8 *) g_levelData + 0x85F8) = ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-1]) + 4;
}
