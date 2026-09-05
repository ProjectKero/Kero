#include <dolphin/types.h>
#include "game/fn_8007D718.h"
#include "game/fn_8007F544.h"


extern s32 g_frameUpdateSuspended;
extern s32 lbl_8029C100;

/**
 * @note Address: 0x8007D6CC
 * @note Size: 0x4C
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8007D644_text.s).
 * Per-frame update for a "VS setup" game state (real state index
 * unconfirmed). Same shape as MaybeUpdatePicwickState/
 * MaybeUpdateBottleCapState - see game/PicwickState_2.c's own comment. The
 * matching exit handler for this state hasn't been found/landed yet, so
 * unlike its 2 siblings this file has no existing counterpart (though a
 * MaybeInitVsSetupState is referenced by game/AmbientSoundChannel.c's own
 * comment - not yet cross-checked against this file). True 100%.
 */
void MaybeUpdateVsSetupState(s32 arg) {
    s32 stateId = lbl_8029C100;

    fn_8007F544(lbl_8029C100, arg);
    if (g_frameUpdateSuspended == 0) {
        fn_8007D718(stateId);
    }
}
