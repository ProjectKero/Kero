/* NOT pikmin2's real AIRegisterDMACallback after all - that identity is
 * now confirmed to be dolphin/ai/ai.c's own AIRegisterDMACallback
 * (0x800DF690), verified via rigorous disasm cross-check against
 * AIInit's own store sequence (__AIS_Callback/__AID_Callback/
 * __CallbackStack land at 0x8029C400/0x8029C404/0x8029C408 respectively,
 * confirmed independently again by __AIDHandler's own reads of the same
 * 3 addresses). This function's own storage (lbl_8029C440) is a
 * DIFFERENT address, past the end of pikmin2's own ai.c static-data
 * block entirely - so this is either a distinct real SDK function this
 * project hasn't identified yet, or a Kero-specific addition. Real
 * identity/name reopened - previously assumed (not verified) to be
 * AIRegisterDMACallback; see kero_ai_callback_misidentification memory. */
#include <dolphin/types.h>
#include <dolphin/ai.h>
#include <dolphin/os.h>

extern AIDCallback lbl_8029C440;

/**
 * @note Address: 0x800DFF78
 * @note Size: 0x44
 */
AIDCallback fn_800DFF78(AIDCallback callback) {
    AIDCallback old;
    s32 enabled;

    old = lbl_8029C440;
    enabled = OSDisableInterrupts();
    lbl_8029C440 = callback;
    OSRestoreInterrupts(enabled);
    return old;
}
