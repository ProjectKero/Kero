#include <dolphin/mtx.h>
#include <stddef.h>
#include "game/Actor.h"
#include "game/SfxEmitterExtraData.h"
#include "game/SoundSystem.h"
#include "game/ActorTreeOps.h"
#include "game/PsVec.h"
#include "game/SoundPlayback.h"
#include "game/ActorPool.h"
#include "game/Scene.h"
#include "musyx/musyx.h"
#include "game/AssetTables.h"
#include <dolphin/types.h>
#include "doom/z_zone.h"
#include "game/LoadLevelThread.h"
#include "game/StreamBuffer.h"
#include <string.h>
#include "game/AmbientSoundChannelState.h"

s8 g_volumeLevels[4] = {0, 60, 100, 127};
/* Retail inlines this file five levels deep (ReleaseAmbientTrack). */
#pragma inline_depth(5)

/**
 * @note Address: 0x800CD024
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Does nothing; takes (and ignores) the level message argument its caller
 * UpdateLevelState sets up.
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
 * include/game/AmbientSoundChannelState.h): the ambient bus functions above
 * only touch slot [0]'s bytes 0-2, while the track functions below use each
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
    data = LoadStreamFile(&track->path, &loadedSize);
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
 * Applies sound mode `mode` (ApplySoundMode). Callers: UpdateSoundOptionsMenu
 * (the Stereo/Mono row), ExitSaveSlotSelectState and
 * InitHolePreviewState.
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
 * as PlaySfx, without returning the voice. Used by the menus, the aim input and the
 * scripts (OpPlayUISound).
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
 * Forwards to StartSfxVoice with its last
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
 * Callers are ExitLevelState (ExitLevelState) and
 * SoundTestState.
 */
void StopMusicStream(void) {
    CancelMusicStream();
}

/**
 * @note Address: 0x800CC4C8
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Starts music track `track` with its table flags unchanged.
 */
void PlayStreamTrack(s32 track) {
    MusicTrackEntry *entry = &g_musicTracks[track];

    RequestMusicStreamStart(entry->filename, entry->flags);
}

/**
 * @note Address: 0x800CC488
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Starts music track `track` with its table flags' bit 0 plus bit 1.
 */
void PlayStreamTrackAsBgm(s32 track) {
    MusicTrackEntry *entry = &g_musicTracks[track];

    RequestMusicStreamStart(entry->filename, (entry->flags & 1) | 2);
}

/**
 * @note Address: 0x800CC44C
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Starts music track `track` with only its table flags' bit 0.
 */
void PlayStreamTrackAsSe(s32 track) {
    MusicTrackEntry *entry = &g_musicTracks[track];

    RequestMusicStreamStart(entry->filename, entry->flags & 1);
}

/**
 * @note Address: 0x800CC418
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Looks up `g_musicTracks[value]`'s own `filename` field (the 76-track
 * music table, see game/AssetTables.c) and forwards it to
 * the no-op PreloadMusicFile. Called by OpPreloadMusicTrack.
 */
void PreloadMusicTrack(s32 value) {
    PreloadMusicFile((s32) g_musicTracks[value].filename);
}

/**
 * @note Address: 0x800CC2D4
 * @note Size: 0x144
 * @note Match: 100%
 *
 * Tick callback of a positioned sound effect actor (the kind
 * SpawnPositionedSfxEmitterActor makes). Works out the emitter's world position (the actor's
 * position plus those of the linked nodes it hangs off), derives its
 * velocity from the last tick's position, and updates the playing
 * emitter with both while it is still alive. Counts the timer down and
 * releases the actor when it runs out; a timer of exactly 0 never expires.
 */
void TickPositionedSoundEmitter(Scene *scene, Actor *actor) {
    SfxEmitterExtraData *extra = actor->extraData;
    Vec pos;
    Actor *node;
    f32 zero;

    pos.x = actor->pos.x;
    pos.y = actor->pos.y;
    pos.z = actor->pos.z;
    for (node = actor->parent; node != NULL; node = node->parent) {
        AddVecInPlace(&pos, &node->pos);
    }
    SubVec(&extra->velocity, &pos, &extra->lastPos);
    extra->lastPos.x = pos.x;
    extra->lastPos.y = pos.y;
    extra->lastPos.z = pos.z;
    ScaleVec(&extra->velocity, &extra->velocity, 1.0f / scene->frameDt);
    if (IsSfxEmitterActive(&extra->emitter)) {
        UpdateSoundEmitter(&extra->emitter, &pos.x, &extra->velocity.x, extra->volume);
    }
    zero = 0.0f;
    if (zero != extra->timer) {
        extra->timer -= scene->frameDt;
        if (extra->timer < zero) {
            ReleaseActor(g_scene->actorPool, actor);
        }
    }
}

/**
 * @note Address: 0x800CC2B0
 * @note Size: 0x24
 * @note Match: 100%
 *
 * A duplicate of PlaySfxAtPositionA, used throughout the game (130+
 * callers): forwards to PlaySfxAtPosition with a fixed 0x7F as its 3rd
 * argument.
 */
void PlaySfxAtPositionB(s32 fxId, Vec *pos, f32 maxDistance) {
    PlaySfxAtPosition(fxId, pos, 0x7F, maxDistance);
}

/**
 * @note Address: 0x800CC28C
 * @note Size: 0x24
 * @note Match: 100%
 *
 * A forwarding wrapper: `fxId`, `pos` and `maxDistance` pass straight
 * through to PlaySfxAtPosition, with a fixed 0x7F as its 3rd argument.
 * `unused` is not read. `maxDistance` passes on through
 * PlaySfxAtPosition/sndAddEmitter to AddEmitter's first float parameter,
 * stored at +0x2C of the record it builds.
 */
void PlaySfxAtPositionA(s32 fxId, Vec *pos, f32 maxDistance, s32 unused) {
    PlaySfxAtPosition(fxId, pos, 0x7F, maxDistance);
}

/**
 * @note Address: 0x800CC190
 * @note Size: 0xFC
 * @note Match: 100%
 *
 * Allocates a sound-emitter actor (`initData` is its init data) and starts sound
 * effect `sfxId` on its emitter at full volume, with `maxDistance` as the maximum
 * distance. The emitter sits at the actor's position, offset by its
 * linked node's position when it has one.
 */
Actor *SpawnSfxEmitterActor(s32 sfxId, Actor *initData, f32 maxDistance) {
    Actor *temp = AllocActor(ACTOR_TYPE_SOUND_EMITTER, initData, -1);
    Actor *actor;
    Actor *node;
    SfxEmitterExtraData *marker;
    Vec pos;

    if (temp != NULL) {
        actor = temp;
    } else {
        actor = NULL;
    }
    if (actor == NULL) {
        return NULL;
    }

    node = actor->parent;
    marker = actor->extraData;
    marker->maxDistance = (100.0f * maxDistance);

    if (node != NULL) {
        AddVec(&pos, &actor->pos, &node->pos);
    } else {
        pos.x = actor->pos.x;
        pos.y = actor->pos.y;
        pos.z = actor->pos.z;
    }

    marker->volume = 0x7F;
    StartSfxEmitter(sfxId, &marker->emitter, &pos, 0x7F, maxDistance);

    return actor;
}

/**
 * @note Address: 0x800CC04C
 * @note Size: 0x10C
 * @note Match: 100%
 *
 * SpawnSfxEmitterActor with a position: allocates a sound-emitter actor for
 * `parent`, puts it at (x, y, z) and starts sound effect `fxid` on its
 * emitter at full volume with `range` as the maximum distance. The
 * emitter sits at the actor's position, offset by its linked node's
 * position when it has one. Returns the actor, or NULL when none could be
 * allocated.
 */
Actor *SpawnPositionedSfxEmitterActor(s32 fxid, Actor *parent, f32 x, f32 y, f32 z, f32 range) {
    Actor *temp = AllocActor(ACTOR_TYPE_SOUND_EMITTER, parent, -1);
    Actor *actor;
    Actor *node;
    SfxEmitterExtraData *marker;
    Vec pos;

    if (temp != NULL) {
        actor = temp;
    } else {
        actor = NULL;
    }
    if (actor == NULL) {
        return NULL;
    }

    node = actor->parent;
    marker = actor->extraData;
    marker->maxDistance = (100.0f * range);
    actor->pos.x = x;
    actor->pos.y = y;
    actor->pos.z = z;
    if (node != NULL) {
        AddVec(&pos, &actor->pos, &node->pos);
    } else {
        pos.x = actor->pos.x;
        pos.y = actor->pos.y;
        pos.z = actor->pos.z;
    }
    marker->volume = 0x7F;
    StartSfxEmitter(fxid, &marker->emitter, &pos, 0x7F, range);
    return actor;
}

/**
 * @note Address: 0x800CBF34
 * @note Size: 0xF0
 * @note Match: 100%
 *
 * Spawns a sound-emitter actor for `parent` that plays sound effect `fxid`
 * from a position: the parent's plus the new actor's own, or just the new
 * actor's when it has no parent. Its extra data keeps 100 times `range` as an
 * integer (+0x0), the volume (+0x60) and `tag` (+0x5E), and holds the emitter
 * and its parameter block (+0x4, +0x54) that AddEmitterWithParams fills.
 * Returns the actor, or NULL when none could be allocated.
 */
Actor *SpawnSfxActor(s32 fxid, Actor *parent, f32 range, s32 maxVol, s32 tag) {
    Actor *temp = AllocActor(ACTOR_TYPE_SOUND_EMITTER, parent, -1);
    Actor *actor;
    Actor *node;
    SfxEmitterExtraData *marker;
    Vec pos;

    if (temp != NULL) {
        actor = temp;
    } else {
        actor = NULL;
    }
    if (actor == NULL) {
        return NULL;
    }

    node = actor->parent;
    marker = actor->extraData;
    marker->maxDistance = (100.0f * range);
    if (node != NULL) {
        AddVec(&pos, &actor->pos, &node->pos);
    } else {
        pos.x = actor->pos.x;
        pos.y = actor->pos.y;
        pos.z = actor->pos.z;
    }
    marker->volume = maxVol;
    marker->tag = tag;
    AddEmitterWithParams(fxid, &marker->emitter, &pos, maxVol, (SND_PARAMETER_INFO *) marker->params, range);
    return actor;
}

/**
 * @note Address: 0x800CBDD4
 * @note Size: 0x160
 * @note Match: 100%
 *
 * SpawnSfxActor with a position: spawns a sound-emitter actor for `parent`, puts it
 * at (x, y, z) and plays sound effect `fxid` from it at volume `maxVol`,
 * with `range` as the maximum distance and `tag` recorded in the extra data.
 * The emitter sits at the actor's position, offset by its linked node's
 * position when it has one. Returns the actor, or NULL when none could be
 * allocated.
 */
Actor *SpawnPositionedSfxActor(s32 fxid, Actor *parent, f32 x, f32 y, f32 z, f32 range, s32 maxVol, s32 tag) {
    Actor *temp = AllocActor(ACTOR_TYPE_SOUND_EMITTER, parent, -1);
    Actor *actor;
    Actor *node;
    SfxEmitterExtraData *marker;
    Vec pos;

    if (temp != NULL) {
        actor = temp;
    } else {
        actor = NULL;
    }
    if (actor == NULL) {
        return NULL;
    }

    node = actor->parent;
    marker = actor->extraData;
    marker->maxDistance = (100.0f * range);
    actor->pos.x = x;
    actor->pos.y = y;
    actor->pos.z = z;
    if (node != NULL) {
        AddVec(&pos, &actor->pos, &node->pos);
    } else {
        pos.x = actor->pos.x;
        pos.y = actor->pos.y;
        pos.z = actor->pos.z;
    }
    marker->volume = maxVol;
    marker->tag = tag;
    AddEmitterWithParams(fxid, &marker->emitter, &pos, maxVol, (SND_PARAMETER_INFO *) marker->params, range);
    return actor;
}

/**
 * @note Match: 100%
 */
void KeyOffSfxVoice(SND_VOICEID vid) {
    StopSfxVoice(vid);
}

/**
 * @note Match: 100%
 */
void RemoveActorSoundEmitter(Actor *actor) {
    RemoveSfxEmitter(&((SfxEmitterExtraData *) actor->extraData)->emitter);
}

/**
 * @note Match: 100%
 */
void UpdateSceneSoundListener(Scene *scene) {
    SceneView *view = scene->activeView;

    UpdateSoundListener(view, &view->camera.eye, &view->camera.forward, &view->camera.up, scene->frameDt);
}

/**
 * @note Address: 0x800CBD38
 * @note Size: 0xA0 (4 functions)
 * @note Match: 100%
 *
 * Sound wrappers called from script natives and the pool-node release hook:
 *  - RemoveSceneSoundListener from OpRemoveSoundListener;
 *  - KeyOffSfxVoice from OpKeyOffSfxVoice;
 *  - RemoveActorSoundEmitter from PoolNodeReleaseHook's type-0xD case.
 */
void RemoveSceneSoundListener(void) {
    RemoveSoundListener();
}

/* Makes the requested channel the active one and takes it
 * (AMBIENT_CHANNEL_PHASE_ACTIVE). */
static inline void StartRequestedAmbientChannel(AmbientSoundChannelState *state) {
    state->activeChannelPlus1 = state->requestedChannelPlus1;
    AcquireSoundChannel(state->requestedChannelPlus1 - 1);
    state->phase = AMBIENT_CHANNEL_PHASE_ACTIVE;
}

/* Fades the active channel out over a second
 * (AMBIENT_CHANNEL_PHASE_FADE_OUT). */
static inline void FadeOutAmbientChannel(AmbientSoundChannelState *state) {
    SetSoundChannelVolume(state->activeChannelPlus1 - 1, 0, 1000);
    g_ambientSoundFadeTimer = 0x1E;
    state->phase = AMBIENT_CHANNEL_PHASE_FADE_OUT;
}

/**
 * @note Address: 0x800CBC44
 * @note Size: 0xF4
 * @note Match: 100%
 *
 * Called once per frame from MainLoop. Runs the same ambient-channel
 * crossfade state machine as UpdateAmbientSoundChannel (acquire -> fade-out
 * -> release -> re-acquire on g_ambientSoundChannelState[0]) as its own
 * copy, then updates the music stream (UpdateMusicStreamState). `elapsed`
 * (the frame's VI-retrace tick count) is unused.
 */
void UpdateAmbientSoundChannelAndMusicStream(s32 elapsed) {
    AmbientSoundChannelState *state = &g_ambientSoundChannelState[0];

    switch (state->phase) {
    case AMBIENT_CHANNEL_PHASE_IDLE:
        if (state->requestedChannelPlus1 != 0) {
            StartRequestedAmbientChannel(state);
        }
        break;
    case AMBIENT_CHANNEL_PHASE_ACTIVE:
        if (state->activeChannelPlus1 != state->requestedChannelPlus1) {
            FadeOutAmbientChannel(state);
        }
        break;
    case AMBIENT_CHANNEL_PHASE_FADE_OUT:
        if (g_ambientSoundFadeTimer != 0) {
            g_ambientSoundFadeTimer -= 1;
            break;
        }
        ReleaseSoundChannel(state->activeChannelPlus1 - 1);
        state->activeChannelPlus1 = 0;
        state->phase = AMBIENT_CHANNEL_PHASE_IDLE;
        break;
    }

    UpdateMusicStreamState();
}

/**
 * @note Address: 0x800CBC24
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Called by the script native OpSetMusicStreamVolumeRamp; forwards both
 * values unchanged to SetMusicStreamVolumeRamp.
 */
void FadeMusicStreamVolume(s32 targetVolume, s32 durationMs) {
    SetMusicStreamVolumeRamp(targetVolume, durationMs);
}

/* An 8-entry array (see include/game/AmbientSoundChannelState.h). The
 * ambient bus functions (SetAmbientSoundChannel and the fades) only use
 * slot [0]'s `phase`/`activeChannelPlus1`/`requestedChannelPlus1`: which
 * physical channel the ambient bus is driving. Every channel's
 * `loadedTrackId` belongs to the track functions (FindAmbientTrackChannel,
 * PlayAmbientTrack, ...). */
AmbientSoundChannelState g_ambientSoundChannelState[8];

void *g_songBankBuffer;
/* Countdown (ticks) of the fade-out before ReleaseSoundChannel runs. */
u8 g_ambientSoundFadeTimer;

/**
 * @note Address: 0x800CBB88
 * @note Size: 0x9C
 * @note Match: 100%
 *
 * The music/song-bank loader. See game/SongBank.h for the full writeup. Sole
 * known caller: GameBoot's boot-sequence switch, case 6 (run once at
 * boot).
 */
void LoadSongBank(void) {
    s32 size;
    SongBankSourceEntry *table = g_songBankSources;
    s32 i;
    u8 *buf;

    InitSongBankTable(0x10);

    buf = LoadDvdAssetEntry(&g_songsPackPath, &size);
    if (buf != NULL) {
        u32 *offsets = (u32 *) buf;

        for (i = 0; i < 0x10; i++, table++) {
            SetSongBankEntry(i, table->groupId, table->songId, buf + offsets[i + 1]);
        }
    }

    g_songBankBuffer = buf;
}

/**
 * @note Address: 0x800CBB78
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Setter: called with 0 by nearly every game state's exit handler to stop
 * this state's ambient channel request. The first parameter is unused.
 */
void SetAmbientSoundChannel(s32 unused, s32 channelPlusOne) {
    g_ambientSoundChannelState[0].requestedChannelPlus1 = channelPlusOne;
}

/**
 * @note Address: 0x800CBB44
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Fades the ambient channel to `volume` over `fadeMs` (see
 * SetSoundChannelVolume). The first parameter is unused.
 */
void SetAmbientSoundChannelVolume(s32 unused, s32 volume, s32 fadeMs) {
    SetSoundChannelVolume(g_ambientSoundChannelState[0].activeChannelPlus1 - 1, volume, fadeMs);
}

/**
 * @note Address: 0x800CBA54
 * @note Size: 0xF0
 * @note Match: 100%
 *
 * Called by InitVsSetupState. UpdateAmbientSoundChannelAndMusicStream
 * (MainLoop's per-frame driver) has its own copy of this logic. Drives a single
 * persistent "ambient" sound channel through acquire -> (on a channel
 * change) fade-out -> release -> re-acquire, so switching requested
 * channels crossfades instead of cutting off abruptly.
 */
void UpdateAmbientSoundChannel(void) {
    AmbientSoundChannelState *state = &g_ambientSoundChannelState[0];

    switch (state->phase) {
    case AMBIENT_CHANNEL_PHASE_IDLE:
        if (state->requestedChannelPlus1 != 0) {
            StartRequestedAmbientChannel(state);
        }
        break;
    case AMBIENT_CHANNEL_PHASE_ACTIVE:
        if (state->activeChannelPlus1 != state->requestedChannelPlus1) {
            FadeOutAmbientChannel(state);
        }
        break;
    case AMBIENT_CHANNEL_PHASE_FADE_OUT:
        if (g_ambientSoundFadeTimer != 0) {
            g_ambientSoundFadeTimer -= 1;
            break;
        }
        ReleaseSoundChannel(state->activeChannelPlus1 - 1);
        state->activeChannelPlus1 = 0;
        state->phase = AMBIENT_CHANNEL_PHASE_IDLE;
        break;
    }
}

/**
 * @note Address: 0x800CBA50
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Does nothing. The *Ex sound-actor natives (OpSpawnSfxActorEx and
 * its siblings) call it as their tail.
 */
void ConfigureSpawnedSfxActor(Actor *unused1, f32 unused2) {
}

/**
 * @note Address: 0x800CBA30
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Called by OpSetSfxVolume; forwards both arguments to SetSfxVoiceVolume.
 */
void SetSfxVolume(SND_VOICEID vid, s32 value) {
    SetSfxVoiceVolume(vid, value);
}

/**
 * @note Address: 0x800CBA10
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Called by OpSetSfxPanning; forwards both arguments to SetSfxVoicePanning.
 */
void SetSfxPanning(SND_VOICEID vid, s32 value) {
    SetSfxVoicePanning(vid, value);
}

/**
 * @note Address: 0x800CB9F0
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Called by OpSetSfxSurroundPanning; forwards both arguments to
 * SetSfxVoiceSurroundPanning.
 */
void SetSfxSurroundPanning(SND_VOICEID vid, s32 value) {
    SetSfxVoiceSurroundPanning(vid, value);
}

/**
 * @note Address: 0x800CB9D0
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Called by OpSetSfxPitchBend; forwards both arguments to
 * SetSfxVoicePitchBend.
 */
void SetSfxPitchBend(SND_VOICEID vid, s32 value) {
    SetSfxVoicePitchBend(vid, value);
}

/**
 * @note Address: 0x800CB9B0
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Called by OpSetSfxModulation; forwards both arguments to
 * SetSfxVoiceModulation.
 */
void SetSfxModulation(SND_VOICEID vid, s32 value) {
    SetSfxVoiceModulation(vid, value);
}

/**
 * @note Address: 0x800CB990
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Called by OpSetSfxReverb; forwards both arguments to SetSfxVoiceReverb.
 */
void SetSfxReverb(SND_VOICEID vid, s32 value) {
    SetSfxVoiceReverb(vid, value);
}

/**
 * @note Address: 0x800CB970
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Called by OpSetSfxChorus; forwards both arguments to SetSfxVoiceChorus.
 */
void SetSfxChorus(SND_VOICEID vid, s32 value) {
    SetSfxVoiceChorus(vid, value);
}
