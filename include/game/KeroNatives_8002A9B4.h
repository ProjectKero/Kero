#ifndef GAME_KERONATIVES_8002A9B4_H
#define GAME_KERONATIVES_8002A9B4_H

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpGivePlayerItem(KeroFiber *record, void *stack);
void OpAddItemToInventory(KeroFiber *record, void *stack);
void OpGetLastThrownItem(KeroFiber *dest, void *stackRaw);

#endif
