#include <dolphin/types.h>

/**
 * @note Address: 0x80140098
 * @note Size: 0x8
 *
 * Sets a widget's own +1 byte field to `mode`. Confirmed callers
 * (game/HubTransitionAwaitSaveSlotSelectLoad.c, game/OptionsLanguageSetting.c,
 * game/LevelStateUpdate.c, all cross-referenced against
 * game/HubTransition.c's own writeup) always pass the shared loading/
 * progress-bar widget `g_colorFadeWidget`, paired with MaybeSetColorFadeWidgetThresholds's own
 * widget setup call. Real field meaning (a mode/state byte)
 * unconfirmed beyond the offset/width. True 100%. Graduated out of
 * the sweep pile.
 */
void fn_80140098(u8 *widget, s32 mode) {
    widget[1] = mode;
}
