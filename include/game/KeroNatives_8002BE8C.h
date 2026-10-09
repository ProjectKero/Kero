#ifndef GAME_KERONATIVES_8002BE8C_H
#define GAME_KERONATIVES_8002BE8C_H

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpIsSlimyInSecondPose(KeroFiber *dest, void *stackRaw);
void OpAnimateSlimyToSecondPose(KeroFiber *unused, void *ctx);
void OpAnimateSlimyToFirstPose(KeroFiber *unused, void *ctx);
void OpDecrementActorCounterByte0x1D_1(KeroFiber *unused, void *ctx);
void OpIncrementActorCounterByte0x1D_1(KeroFiber *unused, void *ctx);
void OpInitSlimy(KeroFiber *dest, void *stackRaw);
void OpCountActorChainLength(KeroFiber *dest, void *stackRaw);
void OpSetTinyTeeLaunchSpread(KeroFiber *dest, void *stackRaw);

#endif
