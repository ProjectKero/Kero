#ifndef GAME_KERONATIVES_8002F1E8_H
#define GAME_KERONATIVES_8002F1E8_H

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpLoadPickedActors(KeroFiber *dest, void *stackRaw);
void OpInitActorCollisionShapeAndLevelExitCallback(KeroFiber *record, void *stack);
void OpGetFlyKind(KeroFiber *dest, void *stackRaw);
void OpInitFly(KeroFiber *record, void *stack);
void OpSetYawSpinRate(KeroFiber *record, void *stack);

#endif
