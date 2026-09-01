/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/os.h>

OSMessage fn_8007A46C(s32 arg0) {
    OSMessage sp8;

    OSReceiveMessage((OSMessageQueue *)(arg0 + 0x1A70), &sp8, OS_MESSAGE_BLOCK);

    return sp8;
}

