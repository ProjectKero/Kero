/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. Needed real types for
 * m2c's 2 M2C_UNK guesses: g_renderState is the project's known
 * message/UI GX-state blob (see game/AttachMessageTextureCacheEntry.c and
 * others). */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/thp/ThpPlayer.h"
#include "game/RenderPipelineState.h"


void fn_800BEC88(void *arg0) {

    M2C_FIELD(arg0, s32 *, 8) = ThpPlayerDrawCurrentFrame(M2C_FIELD(arg0, ThpPlayer **, 0xC), &g_renderState.renderMode, M2C_FIELD(arg0, s32 *, 0x1C), M2C_FIELD(arg0, s32 *, 0x20), M2C_FIELD(arg0, s32 *, 0x24), M2C_FIELD(arg0, s32 *, 0x28));

}
