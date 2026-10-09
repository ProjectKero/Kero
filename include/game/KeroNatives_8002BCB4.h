#ifndef GAME_KERONATIVES_8002BCB4_H
#define GAME_KERONATIVES_8002BCB4_H

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpSpawnMeshParticleBurstActor(KeroFiber *dest, void *stackRaw);
void OpSetParticleRotateHook(KeroFiber *dest, void *stackRaw);
void OpSetActorSubStateAnglesAt0x80(KeroFiber *dest, void *stackRaw);

#endif
