#ifndef _GAME_SFXVOICECONTROLS
#define _GAME_SFXVOICECONTROLS

#include <musyx/musyx.h>
#include "game/Actor.h"

struct Actor;

/* Each sets one control of a playing sound-effect voice, forwarding both
 * arguments to its SetSfxVoice* counterpart (SoundSystem.h). The script
 * natives call them with stack[-2]/stack[-1]. */
void SetSfxChorus(SND_VOICEID vid, s32 value);
void SetSfxReverb(SND_VOICEID vid, s32 value);
void SetSfxModulation(SND_VOICEID vid, s32 value);
void SetSfxPitchBend(SND_VOICEID vid, s32 value);
void SetSfxSurroundPanning(SND_VOICEID vid, s32 value);
void SetSfxPanning(SND_VOICEID vid, s32 value);
void SetSfxVolume(SND_VOICEID vid, s32 value);

/* ConfigureSpawnedSfxActor does nothing; the script natives pass it an
 * actor and a float. */
void ConfigureSpawnedSfxActor(struct Actor *unused1, f32 unused2);

#endif
