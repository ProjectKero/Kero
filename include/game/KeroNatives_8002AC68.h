#ifndef GAME_KERONATIVES_8002AC68_H
#define GAME_KERONATIVES_8002AC68_H

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpGetTimingPressError(KeroFiber *dest, void *stackRaw);
void OpStopTimingCountdown(KeroFiber *unused, void *ctx);
void OpSetTimingCountdownStep(KeroFiber *dest, void *stackRaw);
void OpStartTimingCountdown(KeroFiber *unused, void *ctx);
void OpApplyCustomizationEntry(KeroFiber *dest, void *stackRaw);

#endif
