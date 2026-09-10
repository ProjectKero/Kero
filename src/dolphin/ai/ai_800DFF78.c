/* Real Dolphin SDK function (dolphin/ai/ai.c in pikmin2's identical SDK
 * build - see kero_pikmin2_sdk_match memory), landed standalone since this
 * range isn't byte-contiguous with dolphin/ai/ai.c's own claimed range. */
#include <dolphin/types.h>
#include <dolphin/ai.h>
#include <dolphin/os.h>

/* Real storage is retail's static __AID_Callback (dolphin/ai/ai.c), still
 * opaque u8[4] inside game/OSInternalStateGap4b.c's .sbss catch-all - not
 * graduated out yet (would need physically splitting that file's claim). */
extern AIDCallback lbl_8029C440;

/**
 * @note Address: 0x800F6864 (pikmin2)
 * @note Size: 0x44
 */
AIDCallback AIRegisterDMACallback(AIDCallback callback) {
    AIDCallback old;
    s32 enabled;

    old = lbl_8029C440;
    enabled = OSDisableInterrupts();
    lbl_8029C440 = callback;
    OSRestoreInterrupts(enabled);
    return old;
}
