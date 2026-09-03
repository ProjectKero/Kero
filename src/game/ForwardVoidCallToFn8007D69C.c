#include <dolphin/types.h>

extern void fn_8007D69C(void);

/**
 * @note Address: 0x8002D730
 * @note Size: 0x20
 *
 * Transparent void(void) forwarder to fn_8007D69C (not independently
 * decompiled). Sandwiched among the g_actorInitValueHandlers-adjacent
 * ForwardXXX wrapper cluster around 0x8002D5xx-0x8002D7xx. No
 * confirmed caller found. True 100%. Graduated out of the sweep pile.
 */
void Thunk_8002D730(void) {
    fn_8007D69C();
}
