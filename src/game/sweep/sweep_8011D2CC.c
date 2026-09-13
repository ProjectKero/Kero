/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/fn_8011D2CC.h"
#include "dsp/fn_80106BCC.h"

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
 * is this frequency" or similar), but not confirmed.
 *
 * UPDATE (same pass): disassembled fn_80106BCC directly (it's tiny, 0x34
 * bytes/13 instructions) rather than waiting for a future pass. Real
 * behavior: `lbz r0, 0x122(r3)` (arg1's own +0x122 byte - clamped to a
 * default of 8 if it reads 0xFF), `lbz r0, 0x123(r3)` (a 2nd byte, used
 * unclamped), then a genuine 2D table lookup: `row = clamped_0x122_byte
 * * 64` selects a 64-byte (16-word) row in a table based at 0x8027D970,
 * and `col = raw_0x123_byte * 4` selects a word within that row -
 * `return table[row + col]`. So "reference rate" is really "look up a
 * u32 from a 2D table of rates, indexed by [bank/instrument id from
 * +0x122 (default id 8), pitch-class/note index from +0x123]" - a real,
 * concrete rate/frequency table, not a computed value. This strongly
 * supports the "pitch/playback-rate" reading of the whole cluster (a
 * per-note base frequency lookup feeding fn_8011D2DC's ratio math), but
 * the table's own contents (16 columns x N rows of u32 at 0x8027D970,
 * in .data) weren't decoded further - that would be the next concrete
 * step to fully pin down the domain, though note the table itself lives
 * in .bss (0x8027D970 falls after .data's own end at 0x802624C4, inside
 * the .bss range) - it's zero at load and populated at runtime by some
 * not-yet-found init/load routine, so its real values can't be read
 * directly from the DOL; this is consistent with it being loaded from a
 * streamed sound-bank resource rather than a compiled-in constant.
 *
 * GRADUATED 2026-09-13: fn_80106BCC landed as its own real file
 * (dsp/fn_80106BCC.c), TRUE 100%, confirming the row count too - the
 * table's real size (0x240 = 9 rows x 0x40 bytes) matches the id-clamp
 * default of 8 exactly (valid row indices 0-8). fn_8011D2CC/fn_8011D2DC/
 * fn_8011D324 remain here, not yet independently graduated. */
void fn_8011D2CC(s32 *arg0) {

    *arg0 <<= 8;

}

void fn_8011D2DC(u32 *arg0, s32 arg1) {
    *arg0 = (u32) (((u32) (*arg0 << 0x10) / fn_80106BCC(arg1)) * 0x3E8) >> 5U;

}

u32 fn_8011D324(u32 arg0) {

    return arg0 >> 8U;

}

