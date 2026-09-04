#ifndef _GAME_WORKERTHREAD
#define _GAME_WORKERTHREAD

#include <dolphin/types.h>

/* The worker-thread lifecycle cluster (game/WorkerThread.c, all 4
 * functions address-contiguous in retail, all real ctx+0x2B8
 * handle-based): create the thread, resume it, poll whether it's still
 * running, and tear it down. */
void *MaybeCreateWorkerThread(s32 arg);
s32 MaybeResumeWorkerThread(void *ctx);
BOOL MaybeIsWorkerThreadRunning(u8 *block);
void MaybeDestroyWorkerThread(void *ctx);

#endif
