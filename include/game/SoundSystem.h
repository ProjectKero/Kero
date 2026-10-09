#ifndef GAME_SOUNDSYSTEM_H
#define GAME_SOUNDSYSTEM_H

#include <dolphin/types.h>
#include "musyx/musyx.h"
#include "game/FadeMasterVolume.h"
#include <dolphin/dvd.h>
#include <dolphin/mtx.h>
#include <musyx/musyx.h>
#include "game/SongBank.h"
#include "game/AmbientSoundChannel.h"
#include "game/SoundBankState.h"
#include "game/MusicStreamState.h"

void RemoveSoundListener(void);
void UpdateSoundListener(void *owner, Vec *pos, Vec *heading, Vec *up, f32 dt);
SND_VOICEID AddEmitterWithParams(s32 fxid, SND_EMITTER *emitter, Vec *pos, s32 maxVol, SND_PARAMETER_INFO *para, f32 maxDis);
void StartSfxEmitter(s32 fxId, SND_EMITTER *emitter, Vec *pos, s32 volume, f32 maxDistance);
void PlaySfxAtPosition(s32 fxId, Vec *pos, s32 volume, f32 maxDistance);
BOOL ForwardToSndFXKeyOff(SND_VOICEID vid);
s32 ForwardToSndFXStartEx(s32 arg0, s32 arg1, s32 arg2);
bool ForwardToSndFXChorus(SND_VOICEID vid, s32 chorus);
bool ForwardToSndFXReverb(SND_VOICEID vid, s32 reverb);
bool ForwardToSndFXModulation(SND_VOICEID vid, s32 modulation);
bool ForwardToSndFXPitchBend(SND_VOICEID vid, s32 pitchBend);
bool ForwardToSndFXSurroundPanning(SND_VOICEID vid, s32 surroundPanning);
bool ForwardToSndFXPanning(SND_VOICEID vid, s32 panning);
bool ForwardToSndFXVolume(SND_VOICEID vid, s32 volume);
BOOL ForwardToGetMarkerStateBit(SND_EMITTER *em);
void UpdateSoundEmitter(void *arg0, f32 *vecA, f32 *vecB, u32 arg3);
void ForwardToSndRemoveEmitter(SND_EMITTER *emitter);


s32 AcquireSoundChannel(s32 channel);
void ReleaseSoundChannel(s32 channel);
void SetSoundChannelVolume(s32 channel, s32 volume, s32 fadeMs);

/* Fills entry `index`'s arrangement and ids, leaving its handle alone.
 * The ids are s32: LoadSongBank passes the source words untruncated. */
void SetSongBankEntry(s32 index, s32 groupId, s32 songId, void *arrangement);

/* Lazily allocates (via the function pointer at g_songBankState+0x0, called
 * with `count * sizeof(SongBankEntry)` as its own single argument -
 * presumably Z_Malloc or an equivalent wrapper, real target not
 * independently confirmed) and zero-initializes a `count`-entry
 * SongBankEntry table if g_songBankState+0x464 (the cached table pointer)
 * isn't already set, then sets every entry's own `handle` field to -1.
 * No-op if the table already exists (a real once-only guard, not a fresh
 * decompile guess - retail never re-allocates or re-zeroes on a 2nd
 * call). Sole known caller: LoadSongBank(16).
 */
void InitSongBankTable(s32 count);

void SetMusicStreamVolumeRamp(s32 targetVolume, s32 durationMs);

/* Real no-op stub - see game/PreloadMusicFile.c's own doc comment for why
 * this is 1-arg despite doing nothing. */
void PreloadMusicFile(s32 value);

void RequestMusicStreamStart(void *filename, s32 flags);
void CancelMusicStream(void);
void UpdateMusicStreamState(void);
void HandleDvdCancelStreamCallback(s32 result, struct DVDCommandBlock *block);
void OnMusicStreamPrepared(s32 result, DVDFileInfo *info);
void FadeSeMasterVolume(s32 volume, s32 fadeMs);
void FadeBgmMasterVolume(s32 volume, s32 fadeMs);
s32 GetSoundModeByte(void);
void SetSoundModeByte(s32 arg0);
void InitMusicStreamState(void);
void InitSoundBankState(void *(*alloc)(u32), void (*free)(void *));

s32 GetTopSoundGroup(void);
/* Pops the top group (callers pass its id, which the pop doesn't need). */
void PopSoundGroup(s32 groupId);
/* Pushes an ambient track's loaded sound data; returns its stack index. */
s32 PushSoundGroup(s32 trackId, void *data);

extern SoundBankState g_songBankState;
extern MusicStreamState g_musicStreamState;

#endif
