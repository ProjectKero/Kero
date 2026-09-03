/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/SlotRecord.h>

extern void MaybeUnlinkTaskFromChannelList(SlotRecord *record);

void Thunk_8011DDF4(s32 arg0) {
    MaybeUnlinkTaskFromChannelList(&g_slotRecords[arg0]);
}
