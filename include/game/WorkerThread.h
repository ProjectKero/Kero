#ifndef _GAME_WORKERTHREAD
#define _GAME_WORKERTHREAD

#include <dolphin/types.h>
#include <dolphin/os.h>

/* Real combined block MaybeCreateWorkerThread allocates: a 0x4000-byte
 * stack followed by an inline OSThread (sizeof(OSThread) == 0x318,
 * per OSThread.h's own field layout), which the thread's own
 * stackBase/stackSize
 * (`OSCreateThread(&block->thread, ..., &block->thread, 0x4000, ...)`)
 * confirms: the stack occupies exactly `block->stack`, growing down
 * from `&block->thread`. Retail's real GameHeapAlloc/memset size is
 * 0x4340, 0x28 bytes past stack+thread (0x4318) - confirmed via disasm
 * to be real trailing margin, not padding the compiler would insert on
 * its own, so it's declared explicitly as `pad` below (sizeof(this
 * struct) == 0x4340 exactly). */
typedef struct WorkerThreadBlock {
    u8 stack[0x4000];
    OSThread thread;
    u8 pad[0x28];
} WorkerThreadBlock;

/* The worker-thread lifecycle cluster (game/WorkerThread.c, all 4
 * functions address-contiguous in retail, all real ctx+0x2B8
 * handle-based): create the thread, resume it, poll whether it's still
 * running, and tear it down. */
WorkerThreadBlock *MaybeCreateWorkerThread(s32 arg);
s32 MaybeResumeWorkerThread(void *ctx);
BOOL MaybeIsWorkerThreadRunning(WorkerThreadBlock *block);
void MaybeDestroyWorkerThread(void *ctx);

#endif
