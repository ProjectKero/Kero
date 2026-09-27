#ifndef GAME_INITSOUNDBANKSTATE_H
#define GAME_INITSOUNDBANKSTATE_H

#include <dolphin/types.h>

void InitSoundBankState(void *(*alloc)(u32), void (*free)(void *));

#endif
