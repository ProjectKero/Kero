#include <dolphin/types.h>
#include "game/fn_800CDE7C.h"


/**
 * @note Address: 0x800CCF74
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Transparent void(void) forwarder to fn_800CDE7C (not independently
 * decompiled). Confirmed caller is game/GameBoot.c's boot-sequence
 * dispatch table (case 7).
 */
void Thunk_800CCF74(void) {
    fn_800CDE7C();
}
