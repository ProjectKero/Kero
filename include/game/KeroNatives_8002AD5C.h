#ifndef GAME_KERONATIVES_8002AD5C_H
#define GAME_KERONATIVES_8002AD5C_H

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpResetConfigThreshold(KeroFiber *unused, void *ctx);
void OpSetConfigStateWord(KeroFiber *dest, void *stackRaw);
void OpGetConfigStateWord(KeroFiber *dest, void *stackRaw);
void OpResetConfigStateByte(KeroFiber *unused, void *ctx);
void OpGetConfigStateWord0x4(KeroFiber *dest, void *stackRaw);
void OpResetConfigState(KeroFiber *dest, void *stackRaw);

#endif
