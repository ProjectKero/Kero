#include <dolphin/types.h>

extern void fn_800CDE34(void);

/**
 * @note Address: 0x800CC608
 * @note Size: 0x20
 *
 * Transparent void(void) forwarder to fn_800CDE34 (a stereo/mono mode
 * setter, not independently decompiled) - takes no real argument;
 * every confirmed caller (game/OptionsMenu.c) sets up a dead r3
 * before calling, matching retail's own bytes. True 100%. Graduated
 * out of the sweep pile.
 */
void Thunk_800CC608(void) {
    fn_800CDE34();
}
