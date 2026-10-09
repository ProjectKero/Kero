#ifndef GAME_KERONATIVES_8002F1A0_H
#define GAME_KERONATIVES_8002F1A0_H

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpPlaceActorsAtRandomCandidates(KeroFiber *owner, void *stack);
void OpPushCandidateActor(KeroFiber *owner, void *stack);

#endif
