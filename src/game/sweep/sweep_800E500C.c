/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): reads element
 * field +0x88 (arg0[34]) of the SAME 2-element, 0x110-stride array the
 * already-landed game/GetArrayField0xB8.c's MaybeGetArrayField0xB8
 * documents (lbl_8026B000, 0x220 bytes total / 0x110 = 2 elements) -
 * confirmed by disassembling and landing the real "acquire" function
 * every one of this getter's 5 callers uses to obtain `arg0`:
 * dolphin/card/CARDBios_800E3704.c (__CARDGetControlBlock, TRUE 100%): `p = lbl_8026B000 +
 * index*0x110` (byte-identical base-address computation to
 * MaybeGetArrayField0xB8's own), with real validation (index must be
 * 0/1 and element+0x10C must be nonzero, else return -0x80), a lock
 * check (element[0]==0 -> error -3, element[1]==-1 -> error -1, else
 * claim it: element[1]=-1, element[0xD0]=0), all wrapped in a real
 * critical section (OSDisableInterrupts/OSRestoreInterrupts - NOT the
 * unnamed fn_800D32E4/fn_800D330C an earlier pass's comment guessed;
 * those addresses are already-landed SDK functions under those real
 * names). Sibling fn_800E5410 (sweep_800E5410.c) reads the adjacent
 * field +0x84 (arg0[33]) of the same element. This reads as a real
 * 2-slot resource-acquire pool (structurally similar to this project's
 * own MaybeAcquireSoundChannel pattern - game/AmbientSoundChannel.c)
 * but the resource's real-world meaning (2 players? 2 DVD/worker-thread
 * queues?) still isn't confirmed - __CARDGetControlBlock's own 14 callers are all
 * still undecompiled; decompiling one would likely settle it and name
 * this whole cluster, including MaybeGetArrayField0xB8 itself. */
s32 fn_800E500C(s32 *arg0) {

    return arg0[34];

}

