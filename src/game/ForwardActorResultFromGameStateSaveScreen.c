#include <dolphin/types.h>
#include "game/SetSoundSourceEnableState.h"
#include "game/SetSoundSourceFieldSetters.h"
#include "game/SetSoundSourceParams.h"

/* Real signature is MaybeTestFlagBit1(u32 *ptr) (game/TestFlagBit1.c) -
 * see game/ForwardActorResultFromGameStateResults.c's own extern
 * declaration for why this call site's own s32 prototype is a real,
 * unfixable historical mismatch, not a bug. */
extern s32 MaybeTestFlagBit1(u32 value);

/**
 * @note Address: 0x8009DB04
 * @note Size: 0x28
 *
 * Confirmed caller is OpSetActorResultFromGameStateThunk
 * (game/SetActorResultFromGameStateThunk.c), invoked for
 * GAME_STATE_SAVE_SCREEN. Tail-forwards MaybeTestFlagBit1's return value,
 * passing the s32 word at `lbl_8029C168+0x1C`. True 100%. Graduated
 * out of the sweep pile (split from the former sweep_8009DB04.c - its
 * contiguous sibling fn_8009DB2C, a movie sound-source-init routine, has
 * now also graduated below).
 */
s32 Thunk_8009DB04(void) {
    extern void *lbl_8029C168;
    return MaybeTestFlagBit1(*(u32 *) ((u8 *) lbl_8029C168 + 0x1C));
}


/**
 * @note Address: 0x8009DB2C
 * @note Size: 0x84
 *
 * Confirmed via ground-truth disasm - byte-identical shape to
 * game/ConfigureSoundSource.c's MaybeConfigureSoundSource (same 5-call
 * SetSoundSourceField.../SetSoundSourceFontAtlasFields/
 * MaybeSetSoundSourceParams/fn_8008AE90 sequence, same call order,
 * different constants: 0xA here vs 0x12 there for
 * SetSoundSourceField0x26, and this one reads its float params from
 * kSaveScreenSoundField8Default..kSaveScreenSoundField18Default instead of kConfigureSoundField8Default..kConfigureSoundField18Default).
 * The handle here is `base+0x1C` where `base` (= lbl_8029C168, cached
 * once into a local, matching retail) is the SAME global Thunk_8009DB04
 * above reads (also at +0x1C) to test a flag bit, and the same global
 * OpSetActorResultFromGameStateThunk
 * (game/SetActorResultFromGameStateThunk.c) associates with
 * GAME_STATE_SAVE_SCREEN. `base+0x1C` itself is deliberately re-read fresh
 * before each of the 7 calls below (not cached), matching retail and
 * the same "always re-fetch" tell MaybeConfigureSoundSource's own
 * comment documents for its sibling field. Unlike
 * MaybeConfigureSoundSource, this one does NOT set/clear an enable flag
 * afterward - just runs the one-shot setup. True 100%. Real name
 * unconfirmed beyond "movie state's own sound source init," not
 * independently verified against a screenshot/gameplay moment.
 */
void MaybeInitSaveScreenSoundSource(s32 enable) {
    extern void *lbl_8029C168;
    extern const f32 kSaveScreenSoundField8Default;
    extern const f32 kSaveScreenSoundFieldCDefault;
    extern const f32 kSaveScreenSoundField14Default;
    extern const f32 kSaveScreenSoundField18Default;

    void *base = lbl_8029C168;

    SetSoundSourceEnableState(*(s32 *) ((u8 *) base + 0x1C), enable);
    MaybeSetSoundSourceParams(*(void **) ((u8 *) base + 0x1C), kSaveScreenSoundField8Default, kSaveScreenSoundFieldCDefault);
    SetSoundSourceFontAtlasFields(*(void **) ((u8 *) base + 0x1C), 0);
    SetSoundSourceField0x26(*(s8 **) ((u8 *) base + 0x1C), 0xA);
    SetSoundSourceField0x10(*(s32 **) ((u8 *) base + 0x1C), 0xC800);
    SetSoundSourceField0x14(*(f32 **) ((u8 *) base + 0x1C), kSaveScreenSoundField14Default);
    SetSoundSourceField0x18(*(f32 **) ((u8 *) base + 0x1C), kSaveScreenSoundField18Default);
}
