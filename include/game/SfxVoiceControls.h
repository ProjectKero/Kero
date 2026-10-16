#ifndef _GAME_SFXVOICECONTROLS
#define _GAME_SFXVOICECONTROLS

#include <dolphin/types.h>
#include <musyx/musyx.h>

/* The signature is 2-arg, not 0 ("ZeroArg" in the name is a stale
 * misnomer from before a real caller was found) - confirmed via
 * KeroNatives_8002AE94, which already calls these with 2 real argSlot values
 * (stack[-2]/stack[-1]). Each one silently forwards both straight through to
 * its own real 2-arg LevelExitSoundCategoryThunks.h target via register
 * residency - receiving them as real named parameters and passing them
 * through compiles identically (a value already in the right register costs
 * nothing to "forward"), so this is the honest canonical shape, not just the
 * 0-arg tail-call shape retail disasm ALSO shows for these specific
 * functions' own bodies in isolation. */
void SetSfxChorus(SND_VOICEID vid, s32 value);
void SetSfxReverb(SND_VOICEID vid, s32 value);
void SetSfxModulation(SND_VOICEID vid, s32 value);
void SetSfxPitchBend(SND_VOICEID vid, s32 value);
void SetSfxSurroundPanning(SND_VOICEID vid, s32 value);
void SetSfxPanning(SND_VOICEID vid, s32 value);
void SetSfxVolume(SND_VOICEID vid, s32 value);

/* ConfigureSpawnedSfxActor: real canonical signature is 2-arg (void*, f32) - the
 * function is a total no-op regardless, but its widest real caller
 * (KeroNatives_8002AE94) sets up both args as
 * real, deliberately-loaded values. */
void ConfigureSpawnedSfxActor(void *a, f32 b);

#endif
