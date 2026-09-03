/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): these 3
 * functions form a matched pair of fixed-point<->something conversions
 * (fn_8011D2CC: `<<8`, fn_8011D324: `>>8` - exact inverses of each
 * other, strongly suggesting one is "pack" and the other "unpack" for
 * the same value across some boundary, e.g. a save-file/network/DSP
 * fixed-point format vs an in-memory one), plus fn_8011D2DC, a genuine
 * rate/ratio computation: `(value << 16 / fn_80106BCC(bankOrVoice)) *
 * 1000 >> 5`, i.e. `value / referenceRate * 31.25` after fixed-point
 * scaling - the `* 1000 >> 5` (equivalent to `* 31.25`) is an odd
 * constant that doesn't match any standard audio sample-rate ratio I
 * could place with confidence.
 *
 * Address range (0x8010xxxx-0x8011xxxx) is deep in the sound-engine
 * region (SlotRecord's RampState/dsp/ cluster lives nearby - see
 * include/game/SlotRecord.h, include/game/RampState.h), and
 * fn_8011D2CC/fn_8011D2DC/fn_8011D324 all have their own multiple
 * (5-10) bl callers scattered across 0x8010930C-0x80110F94, but every
 * single one of those callers is itself still undecompiled - none give
 * an independently-landed name to borrow context from. fn_80106BCC
 * (the "reference rate" getter) has exactly ONE caller (fn_8011D2DC
 * itself) and is also undecompiled, no help there either.
 * Best guess: pitch/playback-rate percentage conversion for the DSP
 * voice system (fn_8011D2DC computing "what percent of some base rate
 * is this frequency" or similar), but not confirmed. Next step if
 * revisited: decompile fn_80106BCC (small, 0x34 bytes) first - it's the
 * cheapest of the undecompiled neighbors and likely reveals what
 * "reference rate" actually means here. */
void fn_8011D2CC(s32 *arg0) {

    *arg0 <<= 8;

}

void fn_8011D2DC(u32 *arg0, s32 arg1) {
    u32 fn_80106BCC(s32);                               /* static */

    *arg0 = (u32) (((u32) (*arg0 << 0x10) / fn_80106BCC(arg1)) * 0x3E8) >> 5U;

}

u32 fn_8011D324(u32 arg0) {

    return arg0 >> 8U;

}

