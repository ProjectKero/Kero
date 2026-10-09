#ifndef GAME_KERONATIVES_8002A730_H
#define GAME_KERONATIVES_8002A730_H

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpInitActorSubStateType3(KeroFiber *dest, void *stackRaw);
void OpApplyActorInitValue35(KeroFiber *unused, void *ctx);
void OpSetActorExtraDataByteFlag0x10(KeroFiber *unused, void *ctx);
void OpSpawnPositionedEmitter(KeroFiber *dest, void *stackRaw);

#endif
