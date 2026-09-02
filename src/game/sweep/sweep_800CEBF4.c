/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/Message.h"
#include "game/GameHeap.h"

void MaybeSetTextWindowBuffer(s32 *arg0, s32 arg1) {
    *arg0 = (s32) SetTextBuffer(arg1);
}

/* Real body has exactly ONE bl to GameHeapFree (0x80128134) - the stray
 * `M2C_UNK GameHeapFree();` line below is m2c's raw K&R-declaration
 * artifact, not a second call. That one real call passes its own
 * incoming argument straight through with no r3 setup at all (unlike
 * GameHeapFree's other 8 real call sites, all "GameHeapFree(ptr);
 * ptr=0;") - genuinely takes a dead pass-through parameter, same class
 * as game/AmbientSoundChannel.c's MaybeGetAmbientSoundChannel and
 * game/GameBoot.c's FlushTextRingSegment1/2 elsewhere in this project.
 * Real caller not yet found (likely referenced by address via a
 * function-pointer table, no direct `bl` site in the whole DOL). */
void Thunk_800CEC28(void *ptr) {
    GameHeapFree(ptr);
}

