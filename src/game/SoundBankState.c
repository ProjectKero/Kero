#include <dolphin/types.h>
#include "musyx/musyx.h"
#include "game/SoundBankState.h"
#include "game/FadeMasterVolume.h"
#include <dolphin/os.h>
#include "game/SoundModeByte.h"
#include <string.h>
#include "game/InitMusicStreamState.h"
#include "game/MusicStreamState.h"
#include <dolphin/ar.h>
#include <dolphin/ai.h>
#include "game/InitSoundBankState.h"
#include "dolphin/ai/InitAudioDmaQueue.h"

/**
 * @note Address: 0x800CDDA4
 * @note Size: 0x40
 *
 * Fades the sound effects master volume to `volume` over `fadeMs` milliseconds.
 */
void FadeSeMasterVolume(s32 volume, s32 fadeMs) {
    g_songBankState.seVolume = volume;
    sndMasterVolume(volume, fadeMs, 0, 1);
}

/**
 * @note Address: 0x800CDDE4
 * @note Size: 0x40
 *
 * Fades the music master volume to `volume` over `fadeMs` milliseconds.
 */
void FadeBgmMasterVolume(s32 volume, s32 fadeMs) {
    g_songBankState.bgmVolume = volume;
    sndMasterVolume(volume, fadeMs, 1, 0);
}

/**
 * @note Address: 0x800CDE24
 * @note Size: 0x10
 *
 * Returns the applied sound mode (0 stereo, 1 mono).
 */
s32 GetSoundModeByte(void) {
    return g_songBankState.soundMode;
}

/**
 * @note Address: 0x800CDE34
 * @note Size: 0x48
 *
 * Applies sound mode `arg0` (0 stereo, 1 mono) to the mirror byte, the
 * OS (whose polarity is inverted) and MusyX's output mode.
 */
void SetSoundModeByte(s32 arg0) {
    g_songBankState.soundMode = (u8) arg0;
    OSSetSoundMode(arg0 ^ 1);
    sndOutputMode(!arg0);
}

/**
 * @note Address: 0x800CDE7C
 * @note Size: 0x3C
 *
 * Resets the music stream state and starts its state machine at phase 1
 * (open the stream file).
 */
void InitMusicStreamState(void) {
    memset(&g_musicStreamState, 0, sizeof(g_musicStreamState));
    g_musicStreamState.phase = 1;
}

/**
 * @note Address: 0x800CDEB8
 * @note Size: 0x238
 *
 * Starts the sound system, called once at boot with (Z_Malloc,
 * Z_Free): initializes AR/ARQ/AI and MusyX, applies the console's
 * sound mode, silences then fades up both master volumes, and installs
 * the standard reverb and chorus as studio 0's aux effects. The sound
 * mode and volume setters above are inlined here, each rematerializing
 * g_songBankState's address.
 *
 * NonMatching: retail keeps g_songBankState's address in r31 across the
 * whole function and saves four registers; ours saves six.
 */
void InitSoundBankState(void *(*alloc)(u32), void (*free)(void *)) {
    memset(&g_songBankState, 0, sizeof(g_songBankState));
    g_songBankState.busy = 1;

    g_songBankState.allocFn = alloc;
    g_songBankState.freeFn = free;
    g_songBankState.hooks.malloc = alloc;
    g_songBankState.hooks.free = free;

    ARInit(g_songBankState.arStackIndices, 8);
    ARQInit();
    AIInit(0);
    sndSetHooks(&g_songBankState.hooks);

    sndInit(0x3C, 0x28, 0x14, 1, 0, 0xC00000);

    g_songBankState.soundMode = OSGetSoundMode() ^ 1;
    SetSoundModeByte(g_songBankState.soundMode);

    FadeBgmMasterVolume(0, 0);
    FadeSeMasterVolume(0, 0);

    g_songBankState.flagA = 0;
    g_songBankState.reverb.tempDisableFX = FALSE;
    g_songBankState.reverb.time = 3.0f;
    g_songBankState.reverb.preDelay = 0.1f;
    g_songBankState.reverb.damping = 0.5f;
    g_songBankState.reverb.coloration = 0.5f;
    g_songBankState.reverb.mix = 0.8f;

    g_songBankState.chorus.baseDelay = 15;
    g_songBankState.chorus.variation = 0;
    g_songBankState.chorus.period = 500;

    g_songBankState.listenerOwner = NULL;
    g_songBankState.listenerFrontSurround = 80.0f;
    g_songBankState.listenerBackSurround = 70.0f;
    g_songBankState.listenerSoundSpeed = 3.0f;
    g_songBankState.emitterComp = 0.5f;

    sndAuxCallbackPrepareReverbSTD(&g_songBankState.reverb);
    sndAuxCallbackPrepareChorus(&g_songBankState.chorus);
    sndSetAuxProcessingCallbacks(0, sndAuxCallbackReverbSTD, &g_songBankState.reverb, 0xFF, 0,
                                 sndAuxCallbackChorus, &g_songBankState.chorus, 0xFF, 0);

    sndVolume(0x7F, 0x64, 0xFF);
    FadeBgmMasterVolume(0x7F, 0x1F4);
    FadeSeMasterVolume(0x7F, 0x1F4);

    g_songBankState.flagA = 0x7F;
    g_songBankState.busy = 0;
}
