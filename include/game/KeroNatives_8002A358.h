#ifndef GAME_KERONATIVES_8002A358_H
#define GAME_KERONATIVES_8002A358_H

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpGetStrokePlayGrade(KeroFiber *dest, void *stackRaw);
void OpGetStrokePlayThrowKind(KeroFiber *dest, void *stack);
void OpSetStrokePlayThrowKind(KeroFiber *unused, void *ctx);
void OpUnlockByte0x156(KeroFiber *dest, void *stack);
void OpStartChampionOrStrokePlayPreset(KeroFiber *record, void *stack);
void OpStartNewGameSetup(KeroFiber *dest, void *stack);
void OpStartNewGameSetupWithSeed(KeroFiber *dest, void *stack);
void OpInitDirtClod(KeroFiber *dest, void *stackRaw);
void OpCheckMusicEnabled(KeroFiber *dest, void *stack);

#endif
