#ifndef _GAME_WORKERTHREAD
#define _GAME_WORKERTHREAD

#include <dolphin/types.h>
#include <dolphin/os.h>

/* The combined block CreateWorkerThread allocates: a 0x4000-byte
 * stack followed by an inline OSThread (0x318 bytes). The thread's
 * stackBase/stackSize
 * (`OSCreateThread(&block->thread, ..., &block->thread, 0x4000, ...)`)
 * make the stack exactly `block->stack`, growing down from
 * `&block->thread`. The block is 0x4340 bytes: 0x28 bytes of trailing
 * margin follow the thread. */
typedef struct WorkerThreadBlock {
    u8 stack[0x4000];
    OSThread thread;
    u8 pad[0x28];
} WorkerThreadBlock;

/* The level loader thread (LoadLevelThread, kept in LevelData.workerThread):
 * create it, resume it, poll whether it's still running, and tear it down. */
struct LevelData;
WorkerThreadBlock *CreateWorkerThread(struct LevelData *level);
s32 ResumeWorkerThread(struct LevelData *level);
BOOL IsWorkerThreadRunning(WorkerThreadBlock *block);
void DestroyWorkerThread(struct LevelData *level);

#endif
