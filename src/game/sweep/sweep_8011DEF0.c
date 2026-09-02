/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/SlotRecord.h>

extern void fn_801181BC(SlotRecord *record);

void Thunk_8011DEF0(s32 arg0) {
    fn_801181BC(&g_slotRecords[arg0]);
}
