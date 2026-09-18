#include <dolphin/types.h>
#include "game/SetSoundSourceEnableState.h"
#include "game/SetSoundSourceFieldSetters.h"
#include "game/SetSoundSourceParams.h"


extern void *lbl_8029C0D8;
extern const f32 kConfigureSoundField8Default;
extern const f32 kConfigureSoundFieldCDefault;
extern const f32 kConfigureSoundField14Default;
extern const f32 kConfigureSoundField18Default;

/**
 * @note Address: 0x8006FEE4
 * @note Size: 0xB4
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8006F794_text.s).
 * Configures a sound source handle (lbl_8029C0D8+0x13CC) with a cluster of
 * still-unported setters (loop mode? pan/volume/pitch defaults from
 * kConfigureSoundField8Default..kConfigureSoundField18Default), then sets or clears flag bit 4 on
 * lbl_8029C0D8+4 depending on whether `enable` is nonzero. True 100% -
 * the +0x13CC handle field must be re-read fresh before each of the 7
 * calls (retail does), not cached in a local (same "always re-fetch" tell
 * as game/RenderSlotLink.c, this time on a plain integer field).
 */
void ConfigureSoundSource(u32 enable) {
    u8 *state = lbl_8029C0D8;

    SetSoundSourceEnableState(*(s32 *) (state + 0x13CC), enable);
    MaybeSetSoundSourceParams(*(void **) (state + 0x13CC), kConfigureSoundField8Default, kConfigureSoundFieldCDefault);
    SetSoundSourceFontAtlasFields(*(void **) (state + 0x13CC), 0);
    SetSoundSourceField0x26(*(s8 **) (state + 0x13CC), 0x12);
    SetSoundSourceField0x10(*(s32 **) (state + 0x13CC), 0xC800);
    SetSoundSourceField0x14(*(f32 **) (state + 0x13CC), kConfigureSoundField14Default);
    SetSoundSourceField0x18(*(f32 **) (state + 0x13CC), kConfigureSoundField18Default);

    if (enable != 0) {
        *(s32 *) (state + 4) |= 4;
    } else {
        *(s32 *) (state + 4) &= ~4;
    }
}
