#include <dolphin/types.h>
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/SoundSystem.h"
#include "musyx/musyx.h"
#include "game/PlaySfx.h"
#include "game/SoundMode.h"
#include <stddef.h>
#include "game/AssetTables.h"
#include "doom/z_zone.h"
#include "game/LoadLevelThread.h"
#include "game/StreamBuffer.h"
#include "game/AmbientSoundChannel.h"
#include "game/AmbientTrack.h"
#include "game/SoundGlue.h"
#include <string.h>

s8 g_volumeLevels[4] = {0, 60, 100, 127};
#pragma inline_depth(5)
#pragma inline_depth reset

/**
 * @note Address: 0x800CD024
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Does nothing; takes (and ignores) the level message argument its caller
 * LevelStateUpdate sets up.
 */
void OnLevelMessageClosed(s32 message) {
}

/**
 * @note Address: 0x800CD004
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Returns the applied sound mode byte (GetAppliedSoundMode).
 */
s32 GetSoundMode(void) {
    return GetAppliedSoundMode();
}

/**
 * @note Address: 0x800CCF94
 * @note Size: 0x70
 * @note Match: 100%
 *
 * Called once from MainLoop, at boot. Registers Z_Malloc/
 * Z_Free as the heap-allocator callbacks for InitSoundBankState
 * (the sound-engine init), then zeroes
 * the whole 8-slot g_ambientSoundChannelState array and resets every
 * slot's own `loadedTrackId` field to -1 (no track loaded).
 */
void InitSoundBankAndAmbientChannels(void) {
    s32 i;

    InitSoundBankState(Z_Malloc, Z_Free);
    memset(g_ambientSoundChannelState, 0, sizeof(g_ambientSoundChannelState));
    for (i = 0; i < 8; i++) {
        g_ambientSoundChannelState[i].loadedTrackId = -1;
    }
}

/**
 * @note Address: 0x800CCF74
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Forwards to InitMusicStreamState. Called from GameBoot's boot-sequence
 * dispatch table (case 7).
 */
void InitMusicStream(void) {
    InitMusicStreamState();
}

/**
 * @note Address: 0x800CCEAC
 * @note Size: 0xC8
 * @note Match: 100%
 *
 * Which of the 8 ambient channels has `trackId` loaded, or -1.
 */
s32 FindChannelForTrack(s32 trackId) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (trackId == g_ambientSoundChannelState[i].loadedTrackId) {
            return i;
        }
    }
    return -1;
}

/**
 * @note Address: 0x800CCDE4
 * @note Size: 0xC8
 * @note Match: 100%
 *
 * Which ambient channel has `trackId` loaded, or -1 if none; callers load
 * the track when it isn't.
 */
s32 FindAmbientTrackChannel(s32 trackId) {
    return FindChannelForTrack(trackId);
}

/**
 * @note Address: 0x800CC850
 * @note Size: 0x594
 * @note Match: 100%
 *
 * Unloads ambient track `trackId`: first any track whose sound group was
 * pushed on top of it (recursively), then its own group, then frees its
 * channel.
 */
void ReleaseAmbientTrack(s32 trackId) {
    if (trackId != -1) {
        s32 channel = FindChannelForTrack(trackId);

        if (channel != -1) {
            s32 top = GetTopSoundGroup();

            if (top != -1 && top != trackId) {
                ReleaseAmbientTrack(top);
            }
            PopSoundGroup(trackId);
            g_ambientSoundChannelState[channel].loadedTrackId = -1;
        }
    }
}

/**
 * @note Address: 0x800CC804
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Unloads whatever ambient track channel `channelIndex` has loaded.
 */
void StopAmbientTrack(s32 channelIndex) {
    s32 trackId = g_ambientSoundChannelState[channelIndex].loadedTrackId;

    if (trackId != -1) {
        ReleaseAmbientTrack(trackId);
        g_ambientSoundChannelState[channelIndex].loadedTrackId = -1;
    }
}

/**
 * @note Address: 0x800CC770
 * @note Size: 0x94
 * @note Match: 100%
 *
 * Starts sound bank `trackIndex` on ambient channel `channel` by loading it from the DVD:
 * returns -1 if the channel already has it; otherwise stops the channel's
 * track, records the new one, loads the bank and pushes it as a sound
 * group (PushSoundGroup's index), or returns -1 if the load fails.
 */
s32 LoadAndPlayAmbientTrackFromDvd(s32 channel, s32 trackIndex) {
    SfxBankEntry *track = &g_sfxBanks[trackIndex];
    s32 loadedSize;
    void *handle;

    if (track->id == g_ambientSoundChannelState[channel].loadedTrackId) {
        return -1;
    }

    StopAmbientTrack(channel);
    g_ambientSoundChannelState[channel].loadedTrackId = track->id;

    handle = LoadDvdAssetEntry(&track->path, &loadedSize);
    if (handle != NULL) {
        return PushSoundGroup(track->id, handle);
    }
    return -1;
}

/* g_ambientSoundChannelState is an 8-entry array (see
 * include/game/AmbientSoundChannelState.h): game/AmbientSoundChannel.c's
 * functions only touch slot [0]'s bytes 0-2, while this file uses each
 * channel's `loadedTrackId`. */

/**
 * @note Address: 0x800CC690
 * @note Size: 0xE0
 * @note Match: 100%
 *
 * Loads sound bank g_sfxBanks[trackIndex] onto ambient channel `channel`
 * and pushes it as a MusyX sound group, unless the channel already has
 * it. Returns the group's stack index, or -1. GameBoot calls it right
 * after the language-select confirm (channel 0 <- track 0x14, channel 1
 * <- track 0) to start the title-screen ambience.
 */
s32 PlayAmbientTrack(s32 channel, s32 trackIndex) {
    SfxBankEntry *track = &g_sfxBanks[trackIndex];
    void *scratch;
    u8 *data;
    s32 loadedSize;

    if (track->id == g_ambientSoundChannelState[channel].loadedTrackId) {
        return -1;
    }

    StopAmbientTrack(channel);
    g_ambientSoundChannelState[channel].loadedTrackId = track->id;

    /* Holds 4MB of heap free for the duration of the read. */
    scratch = Z_Malloc(0x400000);
    data = OpenAndReadDvdAudioStream(&track->path, &loadedSize);
    Z_Free(scratch);

    if (data != NULL) {
        u8 *compressed = data;

        data = DecompressLzBuffer(compressed, loadedSize, &loadedSize);
        Z_Free(compressed);
    }

    if (data != NULL) {
        return PushSoundGroup(track->id, data);
    }

    return -1;
}

/**
 * @note Address: 0x800CC688
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Always returns 0x84, actor type 13's extra-data buffer size. Its sole
 * caller is ActorTree's per-type size lookup (0 for most types, 0x120 for
 * type 8, this for type 13).
 */
s32 GetSfxEmitterExtraDataSize(void) {
    return 0x84;
}

/**
 * @note Address: 0x800CC658
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Fades the music to Options volume setting `level` over 20 ms.
 */
void SetBgmVolume(s32 level) {
    FadeBgmMasterVolume(g_volumeLevels[level], 20);
}

/**
 * @note Address: 0x800CC628
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Fades the sound effects to Options volume setting `level` over 20 ms.
 */
void SetSeVolume(s32 level) {
    FadeSeMasterVolume(g_volumeLevels[level], 20);
}

/**
 * @note Address: 0x800CC608
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Applies sound mode `mode` (ApplySoundMode). Callers: OptionsMenu's
 * Stereo/Mono options row, PicwickMenuGrid, SaveSlotSelectState and
 * game/HolePreviewStateCluster.c.
 */
void SetSoundMode(s32 mode) {
    ApplySoundMode(mode);
}

/**
 * @note Address: 0x800CC5E0
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Plays menu/UI sound `soundId` at full volume, centered - the same call
 * as PlaySfx, without returning the voice. Used by the menus (MainMenuState,
 * OptionsMenu, TitleScreenState) and the scripts (OpPlayUISound).
 */
void PlayUISound(s32 soundId) {
    StartSfxVoice(soundId, 0x7f, 0x40);
}

/**
 * @note Address: 0x800CC5BC
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Plays sound effect `sfxId` at `volume` (0-0x7F), centered, through
 * StartSfxVoice, which masks its 3 arguments to u16/u8/u8 and forwards
 * them plus a fixed 0 to sndFXStartEx - no position handling, unlike the
 * PlaySfxAtPosition family.
 */
void PlaySfxAtVolume(s32 sfxId, s32 volume) {
    StartSfxVoice(sfxId, volume, 0x40);
}

/**
 * @note Address: 0x800CC594
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Plays sound effect `sfxId` at full volume, centered, and returns its
 * voice (StartSfxVoice).
 */
s32 PlaySfx(s32 sfxId) {
    return StartSfxVoice(sfxId, 0x7f, 0x40);
}

/**
 * @note Address: 0x800CC56C
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Plays sound effect `sfxId` at full volume, panned to `pan` (0x40 is
 * centered) - PlaySfxAtVolume's counterpart for pan.
 */
void PlaySfxPanned(s32 sfxId, s32 pan) {
    StartSfxVoice(sfxId, 0x7f, pan);
}

/**
 * @note Address: 0x800CC540
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Forwards to StartSfxVoice (LevelExitSoundCategoryThunks) with its last
 * two arguments swapped.
 */
s32 PlaySfxPannedAtVolume(s32 sfxId, s32 pan, s32 volume) {
    return StartSfxVoice(sfxId, volume, pan);
}

/**
 * @note Address: 0x800CC520
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Stops voice `vid` (forwards to StopSfxVoice).
 */
BOOL StopSfx(SND_VOICEID vid) {
    return StopSfxVoice(vid);
}

/**
 * @note Address: 0x800CC500
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Stops the music stream (forwards to CancelMusicStream).
 * Callers are ExitLevelState (LevelStateExit) and
 * SoundTestState.
 */
void StopMusicStream(void) {
    CancelMusicStream();
}
