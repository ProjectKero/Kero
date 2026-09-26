#include <dolphin/types.h>
#include <dolphin/os/OSThread.h>
#include <dolphin/os/OSMessage.h>
#include "game/fn_8007A644.h"
#include "game/fn_8007A600.h"
#include "game/fn_8007A674.h"

extern void *fn_8007A4F4(void *);  /* thread entry point, still-undecompiled */

/**
 * @note Address: 0x8007A600
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * If `a`'s own +0x710 word is nonzero, cancels the OSThread embedded
 * at `a`'s own +0x718 via OSCancelThread, then clears +0x710 to 0 -
 * the "stop/cancel" counterpart of this file's own fn_8007A644
 * ("resume"), same shape as game/AudioDecodeThreadStart.c's own AudioDecodeThreadCancel/
 * AudioDecodeThreadStart pair and game/fn_8007A370.c's own fn_8007A32C/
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
 * same shape as game/AudioDecodeThreadStart.c/game/fn_8007A370.c, different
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

/**
 * @note Address: 0x8007A674
 * @note Size: 0x98
 * @note Match: 100.00% (fuzzy)
 *
 * Creates the OSThread embedded at `a`'s own +0x718
 * (OSCreateThread(thread, fn_8007A4F4, a, a+0x1a30, 0x1000, priority,
 * 1)). If creation fails, returns 0. On success, initializes 3
 * OSMessageQueue structs (a+0x1a30/a+0x1a50/a+0x1a70, each with a
 * 10-entry message array at a+0x1a90/a+0x1ab8/a+0x1ae0), sets `a`'s
 * own +0x710 flag to 1, and returns 1. Real caller unconfirmed; the
 * pre-existing lack of a header suggests it's reached only via a
 * still-unidentified indirect call. Real struct/field names beyond
 * the confirmed OSCreateThread/OSMessageQueue calls unconfirmed - kept
 * as raw offsets.
 */
s32 fn_8007A674(void *a, s32 priority) {
    u8 *aB = (u8 *) a;

    if (OSCreateThread((OSThread *) (aB + 0x718), fn_8007A4F4, a,
            aB + 0x1a30, 0x1000, priority, 1) == 0) {
        return 0;
    }

    OSInitMessageQueue((OSMessageQueue *) (aB + 0x1a30), (void **) (aB + 0x1a90), 10);
    OSInitMessageQueue((OSMessageQueue *) (aB + 0x1a50), (void **) (aB + 0x1ab8), 10);
    OSInitMessageQueue((OSMessageQueue *) (aB + 0x1a70), (void **) (aB + 0x1ae0), 10);

    *(s32 *) (aB + 0x710) = 1;

    return 1;
}
