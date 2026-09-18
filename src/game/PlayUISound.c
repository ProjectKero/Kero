#include <dolphin/types.h>
#include "game/LevelExitSoundCategoryThunks.h"

/**
 * @note Address: 0x800CC5E0
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm. Same ForwardToInvokeSoundFnWithCriticalSection target
 * (2026-09-10: real name, was fn_800CD3C8) and same fixed (0x7F, 0x40)
 * constants as fn_800CC594 (game/InvokeMarkerCallbackE.c), just under
 * its own real name - MaybePlayUISound's 1-arg `s32 soundId` signature
 * is already confirmed project-wide via its many callers
 * (game/MainMenuState.c, game/OptionsMenu.c, game/TitleScreenState.c,
 * game/OpForwardActorInitValue12.c, game/ActorEventHandlerCluster_80026F00.c's
 * OpPlayUISoundAndRouteLanguageIndexedSoundSource). ForwardToInvokeSoundFnWithCriticalSection's own
 * first parameter is therefore confirmed s32-wide - no clrlwi/extsb
 * truncation happens here at the call site, unlike what a genuine u16
 * parameter would force when passed an s32 argument.
 */
void MaybePlayUISound(s32 soundId) {
    ForwardToInvokeSoundFnWithCriticalSection(soundId, 0x7f, 0x40);
}
