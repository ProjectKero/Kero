#ifndef GAME_KERONATIVES_8002ABA8_H
#define GAME_KERONATIVES_8002ABA8_H

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpPreloadMusicTrack(KeroFiber *unused, void *ctx);
void OpSetMusicStreamVolumeRamp(KeroFiber *dest, void *stackRaw);

#endif
