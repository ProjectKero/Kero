#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/SetSoundSourceEnableState.h"
#include "game/SetSoundSourceFieldSetters.h"
#include "game/SetSoundSourceParams.h"

extern BOOL MaybeTestFlagBit1(u32 *ptr);

/**
 * @note Address: 0x8009DB04
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Confirmed caller is OpSetActorResultFromGameStateThunk
 * (game/SetActorResultFromGameStateThunk.c), invoked for
 * GAME_STATE_SAVE_SCREEN. Tail-forwards MaybeTestFlagBit1's return
 * value, passing the s32 word at `g_saveSlotSelectState+0x1C`.
 */
s32 ForwardToMaybeTestFlagBit1ForGameStateSaveScreen(void) {
    return MaybeTestFlagBit1(*(u32 **) ((u8 *) g_saveSlotSelectState + 0x1C));
}


/**
 * @note Address: 0x8009DB2C
 * @note Size: 0x84
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to game/ConfigureSoundSource.c's
 * ConfigureSoundSource (same 5-call SetSoundSourceField.../
 * SetSoundSourceFontAtlasFields/MaybeSetSoundSourceParams/fn_8008AE90
 * sequence, same call order, different constants: 0xA here vs 0x12
 * there for SetSoundSourceField0x26, and this one reads its float
 * params from kSaveScreenSoundField8Default..kSaveScreenSoundField18Default
 * instead of kConfigureSoundField8Default..kConfigureSoundField18Default).
 * The handle here is `base+0x1C` where `base` (= g_saveSlotSelectState, cached
 * once into a local, matching retail) is the SAME global
 * ForwardToMaybeTestFlagBit1ForGameStateSaveScreen above reads (also at
 * +0x1C) to test a flag bit, and the same global
 * OpSetActorResultFromGameStateThunk
 * (game/SetActorResultFromGameStateThunk.c) associates with
 * GAME_STATE_SAVE_SCREEN. `base+0x1C` itself is deliberately re-read fresh
 * before each of the 7 calls below (not cached), matching retail and the same
 * "always re-fetch" tell ConfigureSoundSource's own comment documents for its
 * sibling field. Unlike ConfigureSoundSource, this one does NOT set/clear an
 * enable flag afterward - just runs the one-shot setup. Real name unconfirmed
 * beyond "movie state's own sound source init," not independently verified
 * against a screenshot/gameplay moment.
 */
void MaybeInitSaveScreenSoundSource(s32 enable) {
    extern const f32 kSaveScreenSoundField8Default;
    extern const f32 kSaveScreenSoundFieldCDefault;
    extern const f32 kSaveScreenSoundField14Default;
    extern const f32 kSaveScreenSoundField18Default;

    void *base = g_saveSlotSelectState;

    SetSoundSourceEnableState(*(void **) ((u8 *) base + 0x1C), enable);
    MaybeSetSoundSourceParams(*(void **) ((u8 *) base + 0x1C), kSaveScreenSoundField8Default, kSaveScreenSoundFieldCDefault);
    SetSoundSourceFontAtlasFields(*(void **) ((u8 *) base + 0x1C), 0);
    SetSoundSourceField0x26(*(s8 **) ((u8 *) base + 0x1C), 0xA);
    SetSoundSourceField0x10(*(s32 **) ((u8 *) base + 0x1C), 0xC800);
    SetSoundSourceField0x14(*(f32 **) ((u8 *) base + 0x1C), kSaveScreenSoundField14Default);
    SetSoundSourceField0x18(*(f32 **) ((u8 *) base + 0x1C), kSaveScreenSoundField18Default);
}
