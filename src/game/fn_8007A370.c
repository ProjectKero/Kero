#include <dolphin/types.h>
#include <dolphin/os/OSThread.h>
#include "game/fn_8007A370.h"
#include "game/fn_8007A32C.h"

/**
 * @note Address: 0x8007A32C
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * If `a`'s own +0x2e84 word is nonzero, cancels the OSThread embedded
 * at `a`'s own +0x2e88 via OSCancelThread, then clears +0x2e84 to 0 -
 * the "stop/cancel" counterpart of this file's own fn_8007A370
 * ("resume"), same struct/offsets, same shape as game/AudioDecodeThreadStart.c's
 * own AudioDecodeThreadCancel/AudioDecodeThreadStart pair. Was previously unclaimed,
 * address-contiguous right before that sibling; sole real caller at
 * 0x8007b9c4, itself still fully unclaimed.
 */
void fn_8007A32C(void *a) {
    if (*(s32 *) ((u8 *) a + 0x2e84) != 0) {
        OSCancelThread((OSThread *) ((u8 *) a + 0x2e88));
        *(s32 *) ((u8 *) a + 0x2e84) = 0;
    }
}

/**
 * @note Address: 0x8007A370
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * If `a`'s own +0x2e84 word is nonzero, resumes the OSThread embedded
 * at `a`'s own +0x2e88 via OSResumeThread (return value discarded) -
 * same shape as game/AudioDecodeThreadStart.c's own function, different struct/
 * offset. Was previously unclaimed; sole real caller at 0x8007bd14,
 * itself still fully unclaimed. Real struct/field names beyond the
 * confirmed OSResumeThread call unconfirmed - kept as raw offsets.
 */
void fn_8007A370(void *a) {
    if (*(s32 *) ((u8 *) a + 0x2e84) != 0) {
        OSResumeThread((OSThread *) ((u8 *) a + 0x2e88));
    }
}
