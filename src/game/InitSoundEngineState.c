#include <dolphin/types.h>
#include <dolphin/os.h>
#include <string.h>

/* Real size confirmed via symbols.txt (0x418, matching this function's own
 * memset call exactly) - a persistent sound-engine state block, real
 * field layout unconfirmed beyond the +0x18 sub-struct this function
 * itself sets up. */
extern u8 lbl_80264280[0x418];

/* Current sound-engine sub-struct pointer (&lbl_80264280+0x18) and a
 * separate counter/flag, both set up by this function. Real field layout
 * of the pointed-to struct unconfirmed beyond offsets 0x3E/0xB6/0xB7/0xC8
 * this function itself writes. */
extern u8 *lbl_8029C038;
extern s32 lbl_8029C03C;

/* Settings byte array, already known elsewhere (game/LanguageSelectMenu.c
 * uses [5] for the active-language index) - bytes 0/1 read here as a
 * packed u16, bytes 2/3/4 read individually. */
extern u8 lbl_8029C060[8];

/**
 * @note Address: 0x8009A9A8
 * @note Size: 0x94
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8009A9A8_text.s).
 * Sound-engine state init: zeroes the persistent lbl_80264280 block, resets
 * a counter, points lbl_8029C038 at a sub-struct 0x18 bytes into that
 * block, and seeds that sub-struct's flags word (+0x3E) from
 * lbl_8029C060's first 2 bytes - OR'ing in bit 0 if OSGetSoundMode()
 * reports a non-default mode. Then copies lbl_8029C060[2]/[3]/[4] into 3
 * more sub-struct fields (+0xB6/+0xB7/+0xC8) - likely per-channel mix
 * settings loaded from the same settings table LanguageSelectMenu.c reads
 * its language index from. Not independently byte-diffed against retail
 * yet.
 */
void MaybeInitSoundEngineState(void) {
    u8 *state;

    memset(lbl_80264280, 0, 0x418);
    lbl_8029C03C = 0;

    state = lbl_80264280 + 0x18;
    lbl_8029C038 = state;
    *(u16 *) (state + 0x3E) = *(u16 *) lbl_8029C060;

    if (OSGetSoundMode() != 0) {
        state = lbl_8029C038;
        *(u16 *) (state + 0x3E) |= 1;
    }

    state = lbl_8029C038;
    state[0xB6] = lbl_8029C060[2];
    state = lbl_8029C038;
    state[0xB7] = lbl_8029C060[3];
    state = lbl_8029C038;
    state[0xC8] = lbl_8029C060[4];
}
