/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

extern s32 fn_8009888C(s32 a, s32 b, s32 c);

void MaybeForwardLevelDataParams3(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_8009888C((s32) g_levelData, list[-2], list[-1]);
}

extern s32 fn_800988C4(s32 a);

void MaybeForwardLevelDataParams2(ActorEventRecord *dest) {
    dest->result = fn_800988C4((s32) g_levelData);
}

extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
extern s32 fn_800988F8(s32 a, s32 b, s32 c, f32 d, f32 e);
extern f32 lbl_8029CFAC;
extern f32 lbl_8029CFB0;

void MaybeForwardLevelDataParams1(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_800988F8((s32) g_levelData,
        ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-4]),
        list[-3],
        (lbl_8029CFAC * *(f32 *) &list[-2]) / lbl_8029CFB0,
        *(f32 *) &list[-1]);
}
