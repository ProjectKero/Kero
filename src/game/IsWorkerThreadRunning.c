#include <dolphin/types.h>
#include <dolphin/os.h>

/**
 * @note Address: 0x800A0BB4
 * @note Size: 0x3C
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly:
 * `return OSIsThreadTerminated(block+0x4000) == 0;`, i.e. TRUE while the
 * thread is still running, FALSE once it has terminated or if the block
 * pointer itself is NULL). Takes the raw heap block base already
 * fetched from ctx's +0x2B8 field (see MaybeCreateWorkerThread /
 * MaybeResumeWorkerThread); both callers (0x800A080C, 0x800A0ACC) branch
 * past a completion step only while this returns TRUE, i.e. it gates
 * "wait for the worker thread to finish".
 */
BOOL MaybeIsWorkerThreadRunning(u8 *block) {
    if (block != NULL) {
        return OSIsThreadTerminated((OSThread *) (block + 0x4000)) == 0;
    }
    return FALSE;
}
