#include <dolphin/types.h>

extern void fn_8010A114(void);

/**
 * @note Address: 0x800CD3A8
 * @note Size: 0x1C
 *
 * Transparent void(void) forwarder to fn_8010A114 (not independently
 * decompiled). Confirmed caller is game/LevelExitDebugFlagAndSoundThunks.c's
 * Thunk_800CC520. True 100%. Graduated out of the sweep pile.
 */
void Thunk_800CD3A8(void) {
    fn_8010A114();
}
