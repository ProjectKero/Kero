#include <dolphin/types.h>

extern void fn_8007D358(void);

/**
 * @note Address: 0x8002D68C
 * @note Size: 0x20
 *
 * Transparent void(void) forwarder to fn_8007D358 (not independently
 * decompiled). Sandwiched among the g_actorInitValueHandlers-adjacent
 * ForwardXXX wrapper cluster around 0x8002D5xx-0x8002D7xx - its
 * trailing sibling MaybeForwardValueToDestField0x10_12 graduated out
 * to game/ForwardValueToDestField0x10_12.c. No confirmed caller found.
 * True 100%. Graduated out of the sweep pile.
 */
void Thunk_8002D68C(void) {
    fn_8007D358();
}
