/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
extern void Nop_80069BDC(s32 a, s32 b, s32 c);

void Thunk_8002AD0C(ActorEventRecord *dest, s32 *list) {
    Nop_80069BDC((s32) g_levelData + 0x808, ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-1]) + 4, (s32) g_levelData);
}
