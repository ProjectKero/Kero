#ifndef GAME_CARDWORKERTHREAD_H
#define GAME_CARDWORKERTHREAD_H

#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/CardWorkerState.h"

s32 StartCardWorkerThread(u8 *stackBase, u32 stackSize, OSPriority priority);
void *CardWorkerThreadMain(void *arg);

extern OSThread g_cardWorkerThread;
/* Real globals (.bss). Real storage/definitions live in game/DolphinRuntimeState.c. */
extern CardWorkerState g_cardWorkerState;

#endif
