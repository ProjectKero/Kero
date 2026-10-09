#ifndef GAME_KERONATIVES_8002AE94_H
#define GAME_KERONATIVES_8002AE94_H

#include <dolphin/types.h>
#include "game/KeroVM.h"

void OpSetScenePositionFromRotatedOffset(KeroFiber *record, void *stack);
void OpSpawnActorExtended1(KeroFiber *record, void *stack);
void OpSoundParams4(KeroFiber *dest, void *stackRaw);
void OpSpawnActorWithColor1(KeroFiber *dest, void *stackRaw);
void OpSoundParams3(KeroFiber *dest, void *stackRaw);
void OpSpawnPositionedSfxActor(KeroFiber *record, void *stack);
void OpSpawnPositionedSfxEmitterActor(KeroFiber *dest, void *stackRaw);
void OpSpawnSfxActor(KeroFiber *record, void *stack);
void OpSpawnSfxEmitterActor(KeroFiber *dest, void *stackRaw);
void OpPlaySfxAtActorOffsetA(KeroFiber *record, void *stack);
void OpPlaySfxAtActorOffsetB(KeroFiber *record, void *stack);
void OpPlaySfxAtActorA(KeroFiber *record, void *stack);
void OpPlaySfxAtActorB(KeroFiber *record, void *stack);
void OpSetSfxChorus(KeroFiber *dest, void *stackRaw);
void OpSetSfxReverb(KeroFiber *dest, void *stackRaw);
void OpSetSfxModulation(KeroFiber *dest, void *stackRaw);
void OpSetSfxPitchBend(KeroFiber *dest, void *stackRaw);
void OpSetSfxSurroundPanning(KeroFiber *dest, void *stackRaw);
void OpSetSfxPanning(KeroFiber *dest, void *stackRaw);
void OpSetSfxVolume(KeroFiber *dest, void *stackRaw);
void OpSwappedToInvokeSoundFnWithCriticalSection(KeroFiber *dest, void *stackRaw);
void OpPlaySfxPanned(KeroFiber *dest, void *stackRaw);
void OpStartSfx(KeroFiber *dest, void *stackRaw);
void OpPlayUISound(KeroFiber *unused, void *ctx);
void OpKeyOffSfxVoice(KeroFiber *unused, void *ctx);
void OpRemoveSoundListener(KeroFiber *record, void *stack);
void OpAttachType8ControllerActor(KeroFiber *dest, void *stackRaw);
void OpHitSnake(KeroFiber *dest, void *stackRaw);
void OpSetFrogTeleporterTextures(KeroFiber *dest, void *stackRaw);
void OpSetFrogTeleporterLaunchSpread(KeroFiber *dest, void *stackRaw);
void OpHitFrogTeleporter(KeroFiber *dest, void *stackRaw);
void OpSetFrogTeleporterOrbitRadius(KeroFiber *record, void *stack);
void OpSetFrogTeleporterLaunch(KeroFiber *dest, void *stackRaw);
void OpDecrementActorCounterByte0x1E_2(KeroFiber *unused, void *ctx);
void OpIncrementActorCounterByte0x1E_2(KeroFiber *unused, void *ctx);
void OpInitFrogTeleporter(KeroFiber *dest, void *stackRaw);
void OpReleaseActorTree(KeroFiber *dest, void *stackRaw);
void OpSetNumberPopupMode(KeroFiber *dest, void *stackRaw);
void OpSpawnNumberPopup(KeroFiber *dest, void *stackRaw);
void OpSpawnActorCode0F(KeroFiber *dest, void *stackRaw);
void OpSetSnakeLaunch(KeroFiber *dest, void *stackRaw);
void OpDecrementActorCounterByte0x1D_3(KeroFiber *unused, void *ctx);
void OpIncrementActorCounterByte0x1D_3(KeroFiber *unused, void *ctx);
void OpInitSnake(KeroFiber *dest, void *stackRaw);

#endif
