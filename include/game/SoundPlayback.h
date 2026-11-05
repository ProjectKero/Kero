#ifndef GAME_SOUNDWRAPPERS_H
#define GAME_SOUNDWRAPPERS_H

#include <dolphin/types.h>
#include "musyx/musyx.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Scene.h"

/* Unloads whatever ambient track channel `channelIndex` has loaded. */
void StopAmbientTrack(s32 channelIndex);

void ReleaseAmbientTrack(s32 trackId);
s32 FindAmbientTrackChannel(s32 trackId);
s32 FindChannelForTrack(s32 trackId);

s32 LoadAndPlayAmbientTrackFromDvd(s32 channel, s32 trackIndex);

s32 PlayAmbientTrack(s32 channel, s32 trackIndex);

void StopMusicStream(void);
BOOL StopSfx(SND_VOICEID vid);
s32 PlaySfxPannedAtVolume(s32 sfxId, s32 pan, s32 volume);

void PreloadMusicTrack(s32 value);
void PlayStreamTrackAsSe(s32 track);
void PlayStreamTrackAsBgm(s32 track);
void PlayStreamTrack(s32 track);

void PlaySfxPanned(s32 sfxId, s32 pan);

/* Real canonical return type is s32, not void: PlaySfx is a genuine
 * tail call to StartSfxVoice (itself s32-returning) - see
 * game/InvokeMarkerCallbackE.c's own doc comment. */
s32 PlaySfx(s32 sfxId);

void PlaySfxAtVolume(s32 sfxId, s32 volume);

void PlayUISound(s32 soundId);

Actor *SpawnPositionedSfxActor(s32 fxid, Actor *parent, f32 x, f32 y, f32 z, f32 range, s32 maxVol, s32 tag);
Actor *SpawnSfxActor(s32 fxid, Actor *parent, f32 range, s32 maxVol, s32 tag);
Actor *SpawnPositionedSfxEmitterActor(s32 fxid, Actor *parent, f32 x, f32 y, f32 z, f32 range);
Actor *SpawnSfxEmitterActor(s32 sfxId, Actor *initData, f32 maxDistance);

/* PlaySfxAtPosition at full volume. A's third argument is unused; callers
 * still pass a real value. */
void PlaySfxAtPositionA(s32 fxId, Vec *pos, f32 maxDistance, s32 unused);

void PlaySfxAtPositionB(s32 fxId, Vec *pos, f32 maxDistance);
void TickPositionedSoundEmitter(Scene *scene, Actor *actor);

/* Boot stage 7: starts the music stream (InitMusicStreamState). */
void InitMusicStream(void);

/* GetAppliedSoundMode through a forwarder. */
s32 GetSoundMode(void);

/* A no-op hook UpdateLevelState calls with 0. */
void OnLevelMessageClosed(s32 message);

void InitSoundBankAndAmbientChannels(void);

void SetSoundMode(s32 mode);

s32 GetSfxEmitterExtraDataSize(void);

void SetBgmVolume(s32 level);

/* Master volume for each Options-menu volume setting. */
extern s8 g_volumeLevels[4];

void SetSeVolume(s32 level);

#endif
