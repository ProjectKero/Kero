#include <dolphin/types.h>
#include "musyx/musyx.h"
#include "game/SoundListener.h"
#include "game/SoundBankState.h"
#include <dolphin/mtx.h>
#include "game/AddEmitterWithParams.h"
#include "game/StartSfxEmitter.h"
#include "game/InvokeMarker.h"
#include <musyx/musyx.h>
#include "game/LevelExitSoundCategoryThunks.h"

/**
 * @note Address: 0x800CD52C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Transparent forwarder to the real musyx sndCheckEmitter(SND_EMITTER*)
 * (src/musyx/runtime/snd3d.c) - a previous investigation pass wrongly
 * attributed this to a nonexistent game/GetMarkerStateBit.c file with a
 * fabricated (void*)->s32 signature; ground-truth disasm confirms the
 * real `bl` target is musyx's own sndCheckEmitter at 0x801196F8. r3 is
 * simply forwarded through untouched from this function's own entry
 * (this thunk's own real caller/em pointer not independently confirmed). */
#include "game/ForwardToGetMarkerStateBit.h"
#include <dolphin/types.h>
#include "game/ForwardToSndRemoveEmitter.h"
/* game/SoundGroupStack.h is not included: its callers see PushSoundGroup
 * with an s32 id (they pass the full word unmasked), but the definition
 * takes a u16 (retail masks it with clrlwi on entry). */
s32 GetTopSoundGroup(void);
void PopSoundGroup(s32 groupId);
s32 PushSoundGroup(u16 trackId, void *data);
#include "doom/z_zone.h"
#include "game/AcquireSoundChannel.h"
#include "game/ReleaseSoundChannel.h"
#include "game/SetSoundChannelVolume.h"
#include "game/SongBank.h"
#include <string.h>
#include "game/MusicStreamState.h"
#include "game/PreloadMusicFile.h"
#include "game/RequestMusicStreamStart.h"
#include <dolphin/dvd.h>
#include <dolphin/ai.h>
#include "game/UpdateMusicStreamState.h"
#include "game/HandleDvdCancelStreamCallback.h"
#include "game/OnMusicStreamPrepared.h"
#include "game/FadeMasterVolume.h"
#include <dolphin/os.h>
#include "game/SoundModeByte.h"
#include "game/InitMusicStreamState.h"
#include <dolphin/ar.h>
#include "game/InitSoundBankState.h"
#include "dolphin/ai/InitAudioDmaQueue.h"
#include "game/CancelMusicStream.h"
#include "game/ForwardToSndFXKeyOff.h"
#include "game/SetMusicStreamVolumeRamp.h"
#include "game/UpdateSoundEmitter.h"





/* An all-zero direction: the emitter faces nowhere. */


/* The header of an ambient track's sound data: the byte offsets of the
 * four parts sndPushGroup takes. The samples come last. */
typedef struct SoundGroupData {
    u32 unk00;
    u32 projectOffset;
    u32 sampleDirOffset;
    u32 poolOffset;
    u32 samplesOffset;
} SoundGroupData;

static inline void RemoveListener(SoundBankState *sound) {
    if (sound->listenerOwner != NULL) {
        sound->listenerOwner = NULL;
        sndRemoveListener(&sound->listener);
    }
}

/**
 * @note Address: 0x800CD028
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 *
 * Removes the game's 3D sound listener from MusyX, if it was added.
 */
void RemoveSoundListener(void) {
    RemoveListener(&g_songBankState);
}

/**
 * @note Address: 0x800CD068
 * @note Size: 0x198
 * @note Match: 100.00% (fuzzy)
 *
 * Places the game's 3D sound listener for `owner` at `pos`, facing
 * `heading` with `up` up (MusyX's y axis points the other way, so every y
 * is negated). While the owner stays the same the listener moves, with the
 * distance `pos` travelled since the last update, times `dt`, as its
 * velocity; a new owner replaces the listener with a motionless one, and a
 * NULL owner removes it.
 */
void UpdateSoundListener(void *owner, Vec *pos, Vec *heading, Vec *up, f32 dt) {
    SoundBankState *sound = &g_songBankState;
    SND_FVECTOR sndPos;
    SND_FVECTOR sndVelocity;
    SND_FVECTOR sndHeading;
    SND_FVECTOR sndUp;

    if (owner == NULL) {
        RemoveListener(sound);
        return;
    }

    sndHeading.x = heading->x;
    sndHeading.y = -heading->y;
    sndHeading.z = heading->z;
    sndUp.x = up->x;
    sndUp.y = -up->y;
    sndUp.z = up->z;
    sndPos.x = pos->x;
    sndPos.y = -pos->y;
    sndPos.z = pos->z;

    if (owner == sound->listenerOwner) {
        sndVelocity.x = dt * (pos->x - sound->listenerPos.x);
        sndVelocity.y = -(dt * (pos->y - sound->listenerPos.y));
        sndVelocity.z = dt * (pos->z - sound->listenerPos.z);
        sndUpdateListener(&sound->listener, &sndPos, &sndVelocity, &sndHeading, &sndUp, 0x7F, NULL);
    } else {
        RemoveListener(sound);
        sound->listenerOwner = owner;
        sndVelocity.x = sndVelocity.y = sndVelocity.z = 0.0f;
        sndAddListenerEx(&sound->listener, &sndPos, &sndVelocity, &sndHeading, &sndUp, sound->listenerFrontSurround,
                         sound->listenerBackSurround, sound->listenerSoundSpeed, sound->listenerVolPosOffset, 1,
                         0x7F, NULL);
    }

    sound->listenerPos.x = pos->x;
    sound->listenerPos.y = pos->y;
    sound->listenerPos.z = pos->z;
}

/**
 * @note Address: 0x800CD200
 * @note Size: 0x90
 *
 * Adds the 3D sound `fxid` to `emitter` at `pos`, with its y negated, no
 * facing (an all-zero direction), all flags set (0xF), volume `maxVol`, the
 * game's emitter compensation and the parameters `para`; `maxDis` is its
 * range. Returns the voice id.
 *
 * NonMatching: first cut; retail interleaves the two vectors' stores and the
 * argument setup differently.
 */
SND_VOICEID AddEmitterWithParams(s32 fxid, SND_EMITTER *emitter, Vec *pos, s32 maxVol, SND_PARAMETER_INFO *para, f32 maxDis) {
    SND_FVECTOR position;
    SND_FVECTOR direction;

    direction = g_paraEmitterSfxDir;
    position.x = pos->x;
    position.y = -pos->y;
    position.z = pos->z;
    return sndAddEmitterPara(emitter, &position, &direction, maxDis, g_songBankState.emitterComp, 0xF, fxid, maxVol, 0, NULL, para);
}

/**
 * @note Address: 0x800CD290
 * @note Size: 0x8C
 * @note Match: 100.00% (fuzzy)
 *
 * Starts sound effect `fxId` on the caller-owned 3D emitter `emitter` at
 * `pos` (Y flipped into MusyX's axes), audible up to `maxDistance`.
 */
void StartSfxEmitter(s32 fxId, SND_EMITTER *emitter, Vec *pos, s32 volume, f32 maxDistance) {
    SND_FVECTOR adjustedPos;
    SND_FVECTOR dir = g_emitterSfxDir;

    adjustedPos.x = pos->x;
    adjustedPos.y = -pos->y;
    adjustedPos.z = pos->z;

    sndAddEmitter(emitter, &adjustedPos, &dir, maxDistance, g_songBankState.emitterComp, 0xF, fxId, volume, 0, NULL);
}

/**
 * @note Address: 0x800CD31C
 * @note Size: 0x8C
 * @note Match: 100.00% (fuzzy)
 *
 * Plays sound effect `fxId` once at `pos` (a game-space position; MusyX's
 * Y axis points the other way) through MusyX's 3D emitter system, audible
 * up to `maxDistance` (callers pass 100 or 20).
 */
void PlaySfxAtPosition(s32 fxId, Vec *pos, s32 volume, f32 maxDistance) {
    SND_FVECTOR adjustedPos;
    SND_FVECTOR dir = g_positionSfxDir;

    adjustedPos.x = pos->x;
    adjustedPos.y = -pos->y;
    adjustedPos.z = pos->z;

    sndAddEmitter(NULL, &adjustedPos, &dir, maxDistance, g_songBankState.emitterComp, 0, fxId, volume, 0, NULL);
}

/**
 * @note Address: 0x800CD3A8
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to MusyX sndFXKeyOff.
 */
BOOL ForwardToSndFXKeyOff(SND_VOICEID vid) {
    return sndFXKeyOff(vid);
}

/* Function-call wrappers around MusyX's sndFXStartEx and sndFX* control
 * macros. */

/**
 * @note Address: 0x800CD3C8
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Retail-contiguous with game/ForwardToSndFXKeyOff.c's
 * ForwardToSndFXKeyOff (ends exactly where this starts) -
 * same level-exit sound-cleanup thunk cluster. Masks its args and
 * forwards to `sndFXStartEx`
 * (game/sndFXStartEx.c, now landed) with a
 * hardcoded 4th argument of 0. Kept on a local narrower (u16, u8, u8,
 * s32) extern rather than the real header's plain s32 signature -
 * switching to the shared header regresses this call site to 7 real
 * diffs (a real `clrlwi`-style narrowing this call site's own register
 * widths don't need), same convention as
 * game/ForwardToInvokeSoundFnWithCriticalSectionCategory0x40.c's own
 * documented reasoning for the sibling
 * ForwardToSndFXStartEx call there. Sole confirmed
 * caller: ForwardSwappedToInvokeSoundFnWithCriticalSection below.
 */
s32 ForwardToSndFXStartEx(s32 arg0, s32 arg1, s32 arg2) {
    return sndFXStartEx(arg0, arg1, arg2, 0);
}

/**
 * @note Address: 0x800CD3F8
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to sndFXCtrl with a hardcoded category id of
 * 0x5D.
 */
bool ForwardToSndFXChorus(SND_VOICEID vid, s32 chorus) {
    return sndFXChorus(vid, chorus);
}

/**
 * @note Address: 0x800CD424
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to sndFXCtrl with a hardcoded category id of
 * 0x5B.
 */
bool ForwardToSndFXReverb(SND_VOICEID vid, s32 reverb) {
    return sndFXReverb(vid, reverb);
}

/**
 * @note Address: 0x800CD450
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to sndFXCtrl14 with a hardcoded category id of
 * 0x1 and a 16-bit masked 2nd argument.
 */
bool ForwardToSndFXModulation(SND_VOICEID vid, s32 modulation) {
    return sndFXModulation(vid, modulation);
}

/**
 * @note Address: 0x800CD47C
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to sndFXCtrl14 with a hardcoded category id of
 * 0x80 and a 16-bit masked 2nd argument.
 */
bool ForwardToSndFXPitchBend(SND_VOICEID vid, s32 pitchBend) {
    return sndFXPitchBend(vid, pitchBend);
}

/**
 * @note Address: 0x800CD4A8
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to sndFXCtrl with a hardcoded category id of
 * 0x83 and an 8-bit masked 2nd argument.
 */
bool ForwardToSndFXSurroundPanning(SND_VOICEID vid, s32 surroundPanning) {
    return sndFXSurroundPanning(vid, surroundPanning);
}

/**
 * @note Address: 0x800CD4D4
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to sndFXCtrl with a hardcoded category id of
 * 0xA and an 8-bit masked 2nd argument.
 */
bool ForwardToSndFXPanning(SND_VOICEID vid, s32 panning) {
    return sndFXPanning(vid, panning);
}

/**
 * @note Address: 0x800CD500
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to sndFXCtrl with a hardcoded category id of
 * 0x7 and an 8-bit masked 2nd argument.
 */
bool ForwardToSndFXVolume(SND_VOICEID vid, s32 volume) {
    return sndFXVolume(vid, volume);
}

BOOL ForwardToGetMarkerStateBit(SND_EMITTER *em) {
    return sndCheckEmitter(em);
}

/**
 * @note Address: 0x800CD54C
 * @note Size: 0x68
 * @note Match: 100.00% (fuzzy)
 *
 * Copies 2 Vec3s into local stack buffers with their own Y component negated,
 * then forwards `arg0` unchanged (never touched anywhere in this function's
 * own body - a live-through passthrough) plus those 2 locals, `arg3` masked
 * to a byte, and a literal 0 into the still-unclaimed sndUpdateEmitter. Real
 * struct/field/function names and the Y-negation's real meaning (a
 * coordinate-system flip of some kind) are unconfirmed.
 */
void UpdateSoundEmitter(void *arg0, f32 *vecA, f32 *vecB, u32 arg3) {
    f32 localA[3];
    f32 localB[3];
    u8 clean = (u8) arg3;

    localA[0] = vecA[0];
    localA[1] = -vecA[1];
    localA[2] = vecA[2];

    localB[0] = vecB[0];
    localB[1] = -vecB[1];
    localB[2] = vecB[2];

    sndUpdateEmitter((SND_EMITTER *) arg0, (SND_FVECTOR *) localA, (SND_FVECTOR *) localB, clean, NULL);
}

void ForwardToSndRemoveEmitter(SND_EMITTER *emitter) {
    sndRemoveEmitter(emitter);
}

/**
 * @note Address: 0x800CD5D4
 * @note Size: 0x2C
 *
 * The group id on top of the sound group stack, or -1 when it is empty.
 */
s32 GetTopSoundGroup(void) {
    SoundBankState *state = &g_songBankState;

    if (state->groupStackDepth != 0) {
        return state->groupStack[state->groupStackDepth - 1].groupId;
    }
    return -1;
}

/**
 * @note Address: 0x800CD600
 * @note Size: 0x60
 *
 * Pops the top sound group and frees its data.
 */
void PopSoundGroup(s32 groupId) {
    SoundGroupRecord *record = &g_songBankState.groupStack[g_songBankState.groupStackDepth - 1];

    g_songBankState.groupStackDepth--;

    sndPopGroup();
    g_songBankState.freeFn(record->data);
}

/**
 * @note Address: 0x800CD660
 * @note Size: 0xBC
 *
 * Pushes ambient track `trackId`'s sound data as a MusyX sound group,
 * then shrinks `data` to end where the samples begin (MusyX has copied
 * them out). Returns the new record's stack index.
 *
 * NonMatching: retail computes the (u16) group id argument before the
 * register saves and moves it into r4 afterwards; ours computes it
 * straight into r4.
 */
s32 PushSoundGroup(u16 trackId, void *data) {
    SoundGroupData *header = data;
    SoundGroupRecord *record;
    u8 index = g_songBankState.groupStackDepth;

    record = &g_songBankState.groupStack[index];
    g_songBankState.groupStackDepth++;

    record->groupId = trackId;
    record->project = (u8 *) header + header->projectOffset;
    record->sampleDir = (u8 *) header + header->sampleDirOffset;
    record->pool = (u8 *) header + header->poolOffset;
    record->samples = (u8 *) header + header->samplesOffset;
    sndPushGroup(record->project, trackId, record->samples, record->sampleDir, record->pool);
    record->data = Z_Realloc(data, header->samplesOffset);
    return index;
}

/* A song "channel" is an index into g_songBankState.songTable; these start,
 * stop and fade that song's MusyX sequence. */

/**
 * @note Address: 0x800CD71C
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Lazily allocates a sound object for SongBankEntry[channel] if it isn't
 * already playing, then returns the entry's
 * current handle either way - the freshly acquired one, or the
 * already-allocated one if this call was a no-op.
 */
s32 AcquireSoundChannel(s32 channel) {
    SongBankEntry *entry = &g_songBankState.songTable[channel];
    u32 handle = entry->handle;

    if (handle == SND_SEQ_ERROR_ID) {
        entry->playPara.flags = SND_PLAYPARA_VOLUME;
        entry->playPara.volume.time = 0;
        entry->playPara.volume.target = 0x7F;
        handle = sndSeqPlayEx(entry->groupId, entry->songId, entry->arrangement, &entry->playPara, 0);
        entry->handle = handle;
    }
    return handle;
}

/**
 * @note Address: 0x800CD798
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Releases SongBankEntry[channel]'s sound object (if currently allocated)
 * and resets its handle back to the "not allocated" sentinel.
 */
void ReleaseSoundChannel(s32 channel) {
    SongBankEntry *entry = &g_songBankState.songTable[channel];

    if (entry->handle != SND_SEQ_ERROR_ID) {
        sndSeqStop(entry->handle);
        entry->handle = SND_SEQ_ERROR_ID;
    }
}

/**
 * @note Address: 0x800CD7EC
 * @note Size: 0x74
 *
 * Fades song `channel` to `volume` (0-256) over `fadeMs` milliseconds, if
 * it is playing; fading to 0 pauses it.
 */
void SetSoundChannelVolume(s32 channel, s32 volume, s32 fadeMs) {
    SongBankEntry *entry = &g_songBankState.songTable[channel];

    if (entry->handle != SND_SEQ_ERROR_ID) {
        sndSeqVolume((volume * 0x7F) >> 8, fadeMs, entry->handle,
                     (volume != 0) ? SND_SEQVOL_CONTINUE : SND_SEQVOL_PAUSE);
    }
}

/**
 * @note Address: 0x800CD860
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * The music/song-bank table. See game/SongBank.h for the full writeup.
 */
void SetSongBankEntry(s32 index, s32 groupId, s32 songId, void *arrangement) {
    SongBankEntry *table = g_songBankState.songTable;
    SongBankEntry *entry = &table[index];

    entry->arrangement = arrangement;
    entry->groupId = groupId;
    entry->songId = songId;
}

/**
 * @note Address: 0x800CD884
 * @note Size: 0x13C
 * @note Match: 100% (fuzzy)
 *
 * Allocates the song table with room for `count` entries, once, and marks
 * every entry as having no sequence (SND_SEQ_ERROR_ID). The size is
 * computed before the check, as in retail.
 */
void InitSongBankTable(s32 count) {
    s32 size = count * sizeof(SongBankEntry);
    s32 i;

    if (g_songBankState.songTable == NULL) {
        g_songBankState.songTable = g_songBankState.allocFn(size);
        memset(g_songBankState.songTable, 0, size);
        for (i = 0; i < count; i++) {
            g_songBankState.songTable[i].handle = SND_SEQ_ERROR_ID;
        }
    }
}

/**
 * @note Address: 0x800CD9C0
 * @note Size: 0x68
 * @note Match: 95.19% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap, address-
 * contiguous with the already-landed game/RequestMusicStreamStart.c
 * (0x800CDA2C) - sets a new music-stream volume-ramp target. Converts
 * `durationMs` to a frame count at 30 fps (`durationMs * 30 / 1000`);
 * if that's 0, jumps the ramp's own +0xE "current" field straight to
 * `targetVolume` (scaled to the same Q8 0-0x7F00 fixed-point range
 * RequestMusicStreamStart.c uses) with a 0 +0x12 "step", otherwise
 * leaves +0xE alone and instead computes +0x12 as the per-frame step
 * magnitude needed to reach the target over that many frames
 * (`ceil(abs(targetVolume - current) / frames)`). Either way, +0x10
 * "target" is set to `targetVolume` unconditionally. Real caller
 * confirmed: game/ForwardTwoValues35Target.c's ForwardToSetMusicStreamVolumeRamp (the
 * target of OpSetMusicStreamVolumeRamp, an actor-event opcode) forwards its
 * own 2 argSlot values here unchanged - an earlier pass had
 * mischaracterized both as dead/ignored (see that file's own doc
 * comment for the correction). Real struct/field names beyond what's
 * cited above are unconfirmed.
 *
 * NonMatching: register numbering only (which register holds the cached
 * `g_musicStreamState` base and which `frames`). The step's delta uses
 * `targetVolume << 8` unmasked, unlike the two stores of the Q8 value.
 */
void SetMusicStreamVolumeRamp(s32 targetVolume, s32 durationMs) {
    MusicStreamState *base = &g_musicStreamState;
    u32 frames = (u32) (durationMs * 30) / 1000u;

    if (frames == 0) {
        base->current = (u16) (((u8) targetVolume) << 8);
        base->step = 0;
    } else {
        u32 framesMinus1 = frames - 1;
        s32 delta = (targetVolume << 8) - (s32) base->current;
        s32 absDelta = (delta < 0) ? -delta : delta;

        base->step = (u16) (((u32) absDelta + framesMinus1) / frames);
    }
    base->target = (u16) (((u8) targetVolume) << 8);
}

/**
 * @note Address: 0x800CDA28
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub. Real canonical signature is 1-arg - the function is
 * a total no-op regardless, but its sole real caller (game/PreloadMusicTrack.c)
 * genuinely sets up 1 real argument before calling it.
 */
void PreloadMusicFile(s32 value) {
}

/**
 * @note Address: 0x800CDA2C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Requests a new music stream: stores `filename` into the music-stream
 * state's own +8 filename pointer, splits `flags`' own low 2 bits
 * into +1 (bit 0) and +2 (bit 1, left unshifted), sets the +3 request
 * flag, and initializes both the +0xe "current" and +0x10 "target"
 * ramp fields to 0x7F00 (full volume, no ramp-in).
 */
void RequestMusicStreamStart(void *filename, s32 flags) {
    MusicStreamState *state = &g_musicStreamState;

    state->filename = filename;
    state->rateFlagLow = (u8) (flags & 1);
    state->rateSelect = (u8) (flags & 2);
    state->requestFlag = 1;
    state->target = 0x7F00;
    state->current = 0x7F00;
}

/**
 * @note Address: 0x800CDA60
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * No argument used - sets g_musicStreamState's own +4 byte field to the
 * constant 1.
 */
void CancelMusicStream(void) {
    g_musicStreamState.cancelFlag = 1;
}

/* The music volume, from whichever of the BGM and SE levels the stream
 * uses. */
static inline u8 GetMusicStreamVolume(void) {
    SoundBankState *bank = &g_songBankState;

    return (g_musicStreamState.rateSelect != 0) ? bank->bgmVolume : bank->seVolume;
}

/**
 * @note Address: 0x800CDA74
 * @note Size: 0x294
 * @note Match: 100% (fuzzy)
 *
 * One frame of the DVD music stream: ramps `current` toward `target` by
 * `step`, then runs the stream's phase: 1 opens the requested file, 2
 * prepares the stream (or aborts on a cancel or new request), 3 plays,
 * setting the AI stream volume from `current` and the music volume each
 * frame, 4 fades out over `pendingRetry` frames, 5 cancels the stream and
 * 6 closes the file and returns to phase 1.
 */
void UpdateMusicStreamState(void) {
    MusicStreamState *state = &g_musicStreamState;
    s32 target;
    s32 current;

    current = state->current;
    target = state->target;

    if (current < target) {
        s32 step = state->step;
        current += step;
        if (current > target) {
            current = target;
        }
        state->current = current;
    } else if (current > target) {
        s32 step = state->step;
        current -= step;
        if (current < target) {
            current = target;
        }
        state->current = current;
    }

    switch (state->phase) {
    case 0:
        break;

    case 1:
        if (state->requestFlag == 0) {
            break;
        }
        if (!DVDOpen((char *) state->filename, &state->fileInfo)) {
            break;
        }
        state->requestFlag = 0;
        state->pendingRetry = 0x20;
        state->phase = 2;
        break;

    case 2:
        if (state->cancelFlag != 0 || state->requestFlag != 0) {
            state->cancelFlag = 0;
            state->phase = 6;
        } else {
            state->phase = 0;
            if (!DVDPrepareStreamAsync(&state->fileInfo, 0, 0, OnMusicStreamPrepared)) {
                state->phase = 2;
            }
        }
        break;

    case 3:
        if (state->cancelFlag != 0 || state->requestFlag != 0) {
            state->cancelFlag = 0;
            state->phase = 4;
        } else {
            s32 vol = (state->current * GetMusicStreamVolume()) / 32512;
            AISetStreamVolLeft(vol);
            AISetStreamVolRight(vol);
        }
        break;

    case 4:
        if (state->pendingRetry == 0) {
            state->phase = 5;
        } else {
            s32 vol = (state->pendingRetry * (state->current * GetMusicStreamVolume())) / 0xFE000;

            state->pendingRetry--;
            AISetStreamVolLeft(vol);
            AISetStreamVolRight(vol);
        }
        break;

    case 5:
        state->phase = 0;
        if (!DVDCancelStreamAsync(&state->fileInfo.cb, HandleDvdCancelStreamCallback)) {
            state->phase = 5;
        }
        break;

    case 6:
        AISetStreamPlayState(0);
        DVDClose(&state->fileInfo);
        state->phase = 1;
        break;
    }
}

/**
 * @note Address: 0x800CDD08
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Real DVDCBCallback (matches its type exactly) - this project's sole real
 * caller (game/UpdateMusicStreamState.c) passes it directly to
 * DVDCancelStreamAsync. Sets g_musicStreamState's own +0 dispatch-case field
 * to 6 if the cancel succeeded (`result == 0`), or 5 otherwise -
 * transitioning the music-stream state machine once the cancel command
 * completes. `block` is unused.
 */
void HandleDvdCancelStreamCallback(s32 result, struct DVDCommandBlock *block) {
    MusicStreamState *state = &g_musicStreamState;

    if (result == 0) {
        state->phase = 6;
        return;
    }
    state->phase = 5;
}

/**
 * @note Address: 0x800CDD30
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
 *
 * Real DVDCBCallback (matches its type exactly) - this project's sole real
 * caller (game/UpdateMusicStreamState.c) passes it directly to
 * DVDPrepareStreamAsync. On success (`result == 0`): starts playback
 * (AISetStreamPlayState(1)), and if g_musicStreamState's own +1 rate-select
 * flag is CLEAR (0), immediately requests an end-of-stream stop
 * (DVDStopStreamAtEndAsync(&info->cb, NULL)) - then sets the
 * dispatch-case field to 3. On failure: sets it to 2 instead.
 */
void OnMusicStreamPrepared(s32 result, DVDFileInfo *info) {
    MusicStreamState *state = &g_musicStreamState;

    if (result == 0) {
        AISetStreamPlayState(1);
        if (state->rateFlagLow == 0) {
            DVDStopStreamAtEndAsync(&info->cb, NULL);
        }
        state->phase = 3;
        return;
    }
    state->phase = 2;
}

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
