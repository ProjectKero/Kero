#include <dolphin/types.h>
#include <dolphin/os.h>

extern u32 g_maybeDvdDriverState[];

/* fn_800AE4CC (0x800AE4CC, size 0x214) is still fully unclaimed - the
 * new thread's own entry point, real signature unconfirmed. */
extern void fn_800AE4CC(void *param);

/**
 * @note Address: 0x800AE6E0
 * @note Size: 0x74
 *
 * First-time decompile of a previously fully-unclaimed gap. Starts a
 * real OS thread running fn_800AE4CC, using g_maybeDvdDriverState's
 * own +0x10 bytes as the OSThread control block, the array itself as
 * the thread's param, and its own +0x4328 bytes as a 0x4000-byte stack
 * (g_maybeDvdDriverState is declared `u32[0x10CA]` = 0x4328 bytes,
 * exactly matching this stack-base offset - the whole rest of the
 * array is real stack memory for this thread). Sets the array's own
 * leading u32 "started" flag to 1 unconditionally, then resumes the
 * new thread and returns 1 on success, or 0 if OSCreateThread failed.
 * No caller found yet; real struct/field/function names unconfirmed.
 */
s32 fn_800AE6E0(void) {
    u8 *state = (u8 *) g_maybeDvdDriverState;

    *(u32 *) state = 1;
    if (OSCreateThread((OSThread *) (state + 0x10), fn_800AE4CC, state, state + 0x4328, 0x4000, 0x1E, 1)) {
        OSResumeThread((OSThread *) (state + 0x10));
        return 1;
    }
    return 0;
}
