#ifndef GAME_KERONATIVES_8002BD84_H
#define GAME_KERONATIVES_8002BD84_H

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpDecrementActorCounterByte0x1D_5(KeroFiber *unused, void *ctx);
void OpIncrementActorCounterByte0x1D_5(KeroFiber *unused, void *ctx);
void OpInitBlizzardMonster(KeroFiber *dest, void *stackRaw);
void OpSetSlimyBounceSpeed(KeroFiber *record, void *stack);

#endif
