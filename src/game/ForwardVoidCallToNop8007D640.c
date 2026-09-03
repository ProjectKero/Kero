#include <dolphin/types.h>

extern void Nop_8007D640(void);

/**
 * @note Address: 0x8002D6E0
 * @note Size: 0x20
 *
 * Transparent void(void) forwarder to the confirmed no-op
 * Nop_8007D640 (game/Nop_8007D640.c). Sandwiched among the
 * g_actorInitValueHandlers-adjacent ForwardXXX wrapper cluster around
 * 0x8002D5xx-0x8002D7xx. No confirmed caller found. True 100%.
 * Graduated out of the sweep pile.
 */
void Thunk_8002D6E0(void) {
    Nop_8007D640();
}
