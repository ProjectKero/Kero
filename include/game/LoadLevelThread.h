#ifndef GAME_LOADLEVELTHREAD_H
#define GAME_LOADLEVELTHREAD_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

void *LoadLevelThread(void *arg);

extern char kLoadLevelThreadRodata[];

#endif
