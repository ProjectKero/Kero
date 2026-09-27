#ifndef GAME_CARDWORKERTHREAD_H
#define GAME_CARDWORKERTHREAD_H

#include <dolphin/types.h>
#include <dolphin/os.h>

s32 StartCardWorkerThread(u8 *stackBase, u32 stackSize, OSPriority priority);
void *CardWorkerThreadMain(void *arg);

#endif
