/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeSetAsyncDvdRead(void) {
    extern s32 g_useSyncDvdRead;

    g_useSyncDvdRead = 0;

}

void MaybeSetDvdReadMode(s32 useSync) {
    extern s32 g_useSyncDvdRead;

    g_useSyncDvdRead = useSync;

}

