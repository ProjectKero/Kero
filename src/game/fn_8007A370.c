#include <dolphin/types.h>
#include <dolphin/os/OSThread.h>
#include "game/fn_8007A370.h"

/**
 * @note Address: 0x8007A370
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * If `a`'s own +0x2e84 word is nonzero, resumes the OSThread embedded
 * at `a`'s own +0x2e88 via OSResumeThread (return value discarded) -
 * same shape as game/fn_80079D40.c's own function, different struct/
 * offset. Was previously unclaimed; sole real caller at 0x8007bd14,
 * itself still fully unclaimed. Real struct/field names beyond the
 * confirmed OSResumeThread call unconfirmed - kept as raw offsets.
 */
void fn_8007A370(void *a) {
    if (*(s32 *) ((u8 *) a + 0x2e84) != 0) {
        OSResumeThread((OSThread *) ((u8 *) a + 0x2e88));
    }
}
