#ifndef GAME_CARDWORKERTHREAD_H
#define GAME_CARDWORKERTHREAD_H

#include <dolphin/types.h>
#include <dolphin/os/OSThread.h>

s32 MaybeStartCardWorkerThread(u8 *stackBase, u32 stackSize, OSPriority priority);
void *MaybeCardWorkerThreadMain(void *arg);

#endif
