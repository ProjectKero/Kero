#ifndef GAME_KERONATIVES_8002B998_H
#define GAME_KERONATIVES_8002B998_H

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpDecrementActorCounterByte0x1D_4(KeroFiber *unused, void *ctx);
void OpIncrementActorCounterByte0x1D_4(KeroFiber *unused, void *ctx);
void OpSpawnActorCopy(KeroFiber *dest, void *stackRaw);
void OpSpawnActorCode0FWithTextures(KeroFiber *dest, void *stackRaw);
void OpSpawnScaledActorCopy(KeroFiber *dest, void *stackRaw);
void OpDecrementActorCounterByte0x1E_1(KeroFiber *unused, void *ctx);
void OpIncrementActorCounterByte0x1E_1(KeroFiber *unused, void *ctx);
void OpInitCloud(KeroFiber *dest, void *stackRaw);
void OpSetActorSubStateAnglesAt0x44(KeroFiber *dest, void *stackRaw);
void OpSetProjectileVelocity(KeroFiber *dest, void *stackRaw);
void OpSpawnSmushyEmitter(KeroFiber *dest, void *stackRaw);
void OpDecrementActorCounterByte0x1D_2(KeroFiber *unused, void *ctx);
void OpIncrementActorCounterByte0x1D_2(KeroFiber *unused, void *ctx);
void OpInitSmushy(KeroFiber *dest, void *stackRaw);

#endif
