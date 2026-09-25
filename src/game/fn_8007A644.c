#include <dolphin/types.h>
#include <dolphin/os/OSThread.h>
#include "game/fn_8007A644.h"
#include "game/fn_8007A600.h"

/**
 * @note Address: 0x8007A600
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * If `a`'s own +0x710 word is nonzero, cancels the OSThread embedded
 * at `a`'s own +0x718 via OSCancelThread, then clears +0x710 to 0 -
 * the "stop/cancel" counterpart of this file's own fn_8007A644
 * ("resume"), same shape as game/fn_80079D40.c's own fn_80079CFC/
 * fn_80079D40 pair and game/fn_8007A370.c's own fn_8007A32C/
 * fn_8007A370 pair. Was previously unclaimed, address-contiguous right
 * before that sibling; sole real caller at 0x8007b9bc, itself still
 * fully unclaimed.
 */
void fn_8007A600(void *a) {
    if (*(s32 *) ((u8 *) a + 0x710) != 0) {
        OSCancelThread((OSThread *) ((u8 *) a + 0x718));
        *(s32 *) ((u8 *) a + 0x710) = 0;
    }
}

/**
 * @note Address: 0x8007A644
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * If `a`'s own +0x710 word is nonzero, resumes the OSThread embedded
 * at `a`'s own +0x718 via OSResumeThread (return value discarded) -
 * same shape as game/fn_80079D40.c/game/fn_8007A370.c, different
 * struct/offset. Was previously unclaimed; sole real caller at
 * 0x8007bd3c (sequential with those 2 siblings' own callers at
 * 0x8007bd14/0x8007bd28), itself still fully unclaimed. Real struct/
 * field names beyond the confirmed OSResumeThread call unconfirmed -
 * kept as raw offsets.
 */
void fn_8007A644(void *a) {
    if (*(s32 *) ((u8 *) a + 0x710) != 0) {
        OSResumeThread((OSThread *) ((u8 *) a + 0x718));
    }
}
