#ifndef _GAME_FORWARDTWOVALUESHANDLERCLUSTER_800CB970
#define _GAME_FORWARDTWOVALUESHANDLERCLUSTER_800CB970

#include <dolphin/types.h>
#include <musyx/musyx.h>

/* Real signature is 2-arg, not 0 ("ZeroArg" in the name is a stale
 * misnomer from before a real caller was found) - confirmed via
 * game/ActorEventHandlerCluster_8002AE94.c, which already calls these
 * with 2 real argSlot values (stack[-2]/stack[-1]). Each one silently
 * forwards both straight through to its own real 2-arg
 * LevelExitSoundCategoryThunks.h target via register residency -
 * receiving them as real named parameters and passing them through
 * compiles identically (a value already in the right register costs
 * nothing to "forward"), so this is the honest canonical shape, not
 * just the 0-arg tail-call shape ground-truth disasm ALSO shows for
 * these specific functions' own bodies in isolation. */
void ForwardTwoArgsToSndFXChorus(SND_VOICEID vid, s32 value);
void ForwardTwoArgsToSndFXReverb(SND_VOICEID vid, s32 value);
void ForwardTwoArgsToSndFXModulation(SND_VOICEID vid, s32 value);
void ForwardTwoArgsToSndFXPitchBend(SND_VOICEID vid, s32 value);
void ForwardTwoArgsToSndFXSurroundPanning(SND_VOICEID vid, s32 value);
void ForwardTwoArgsToSndFXPanning(SND_VOICEID vid, s32 value);
void ForwardTwoArgsToSndFXVolume(SND_VOICEID vid, s32 value);

/* ConfigureSpawnedSfxActor: real canonical signature is 2-arg (void*, f32) - the
 * function is a total no-op regardless, but its widest real caller
 * (game/ActorEventHandlerCluster_8002AE94.c) sets up both args as
 * real, deliberately-loaded values. */
void ConfigureSpawnedSfxActor(void *a, f32 b);

#endif
