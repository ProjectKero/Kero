#include <dolphin/types.h>
#include "game/ActorInitValueSecondHopTargets.h"


/**
 * @note Address: 0x8002B5E8
 * @note Size: 0x20
 *
 * Transparent void(void) forwarder to Thunk_800CBD38 (game/sweep/
 * sweep_800CBD38.c - not independently landed, m2c's type info there is
 * still unconfirmed/M2C_UNK). Sandwiched between
 * MaybeForwardActorInitValue36.c and MaybeForwardTwoValuesResult2 in
 * retail's own layout but does not itself match either of those
 * shapes - no direct `bl` caller found. True 100%. Graduated out of the
 * sweep pile.
 */
void Thunk_8002B5E8(void) {
    Thunk_800CBD38();
}
