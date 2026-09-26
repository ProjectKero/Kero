#include <dolphin/types.h>
#include "game/ConfigureSoundSource.h"
#include "game/ResultsScreenContext.h"
#include "game/SetSoundSourceEnableState.h"
#include "game/SetSoundSourceFieldSetters.h"
#include "game/SetSoundSourceParams.h"


extern const f32 kConfigureSoundField8Default;
extern const f32 kConfigureSoundFieldCDefault;
extern const f32 kConfigureSoundField14Default;
extern const f32 kConfigureSoundField18Default;

/**
 * @note Address: 0x8006FEE4
 * @note Size: 0xB4
 * @note Match: 100% (fuzzy)
 *
 * Configures a sound source handle (g_resultsScreenContext+0x13CC) with a cluster of
 * still-unported setters (loop mode? pan/volume/pitch defaults from
 * kConfigureSoundField8Default..kConfigureSoundField18Default), then sets or
 * clears flag bit 4 on g_resultsScreenContext+4 depending on whether `enable` is
 * nonzero. The +0x13CC handle field must be re-read fresh before each of the
 * 7 calls (retail does), not cached in a local (same "always re-fetch" tell
 * as game/RenderSlotLink.c, this time on a plain integer field).
 */
void ConfigureSoundSource(u32 enable) {
    ResultsScreenContext *state = g_resultsScreenContext;

    SetSoundSourceEnableState(state->soundSource, enable);
    MaybeSetSoundSourceParams(state->soundSource, kConfigureSoundField8Default, kConfigureSoundFieldCDefault);
    SetSoundSourceFontAtlasFields(state->soundSource, 0);
    SetSoundSourceField0x26(state->soundSource, 0x12);
    SetSoundSourceField0x10(state->soundSource, 0xC800);
    SetSoundSourceField0x14(state->soundSource, kConfigureSoundField14Default);
    SetSoundSourceField0x18(state->soundSource, kConfigureSoundField18Default);

    if (enable != 0) {
        state->flags |= 4;
    } else {
        state->flags &= ~4;
    }
}
