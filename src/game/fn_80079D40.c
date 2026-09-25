#include <dolphin/types.h>
#include <dolphin/os/OSThread.h>
#include "game/fn_80079D40.h"
#include "game/fn_80079CFC.h"

/**
 * @note Address: 0x80079CFC
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * If `a`'s own +0x1b08 word is nonzero, cancels the OSThread embedded
 * at `a`'s own +0x1b10 via OSCancelThread, then clears +0x1b08 to 0 -
 * the "stop/cancel" counterpart of this file's own fn_80079D40
 * ("resume"), same struct/offsets. Was previously unclaimed,
 * address-contiguous right before that sibling; sole real caller at
 * 0x8007b9d8, itself still fully unclaimed.
 */
void fn_80079CFC(void *a) {
    if (*(s32 *) ((u8 *) a + 0x1b08) != 0) {
        OSCancelThread((OSThread *) ((u8 *) a + 0x1b10));
        *(s32 *) ((u8 *) a + 0x1b08) = 0;
    }
}

/**
 * @note Address: 0x80079D40
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * If `a`'s own +0x1b08 word is nonzero, resumes the OSThread embedded
 * at `a`'s own +0x1b10 via OSResumeThread (return value discarded).
 * Was previously unclaimed; sole real caller at 0x8007bd28, itself
 * still fully unclaimed. Real struct/field names beyond the confirmed
 * OSResumeThread call unconfirmed - kept as raw offsets.
 */
void fn_80079D40(void *a) {
    if (*(s32 *) ((u8 *) a + 0x1b08) != 0) {
        OSResumeThread((OSThread *) ((u8 *) a + 0x1b10));
    }
}
