#include <dolphin/types.h>
#include <dolphin/os/OSThread.h>
#include "game/fn_8007A644.h"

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
