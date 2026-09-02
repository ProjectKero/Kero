#include <dolphin/types.h>
#include <dolphin/os.h>

/**
 * @note Address: 0x800A0BF0
 * @note Size: 0x3C
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Recovers the OSThread created by MaybeCreateWorkerThread from ctx's
 * +0x2B8 field (the heap block base) by re-adding 0x4000, and resumes
 * it if the field is non-NULL. Sole caller is at 0x8000D410, right
 * after MaybeCreateWorkerThread's own result is stored into the same
 * field. Real struct/field names unconfirmed.
 */
s32 MaybeResumeWorkerThread(void *ctx) {
    u8 *block;

    block = *(u8 **) ((u8 *) ctx + 0x2B8);
    if (block != NULL) {
        OSResumeThread((OSThread *) (block + 0x4000));
        return 1;
    }
    return 0;
}
