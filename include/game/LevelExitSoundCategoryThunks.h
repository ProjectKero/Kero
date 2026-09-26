#ifndef _GAME_LEVELEXITSOUNDCATEGORYTHUNKS
#define _GAME_LEVELEXITSOUNDCATEGORYTHUNKS

#include <dolphin/types.h>
#include <musyx/musyx.h>

s32 ForwardToSndFXStartEx(s32 arg0, s32 arg1, s32 arg2);
bool ForwardToSndFXChorus(SND_VOICEID vid, s32 chorus);
bool ForwardToSndFXReverb(SND_VOICEID vid, s32 reverb);
bool ForwardToSndFXModulation(SND_VOICEID vid, s32 modulation);
bool ForwardToSndFXPitchBend(SND_VOICEID vid, s32 pitchBend);
bool ForwardToSndFXSurroundPanning(SND_VOICEID vid, s32 surroundPanning);
bool ForwardToSndFXPanning(SND_VOICEID vid, s32 panning);
bool ForwardToSndFXVolume(SND_VOICEID vid, s32 volume);

#endif
