#include <dolphin/types.h>
#include "game/Nop_800CDA28.h"

/**
 * @note Address: 0x800CDA28
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub. Real canonical signature is 1-arg - the function is
 * a total no-op regardless, but its sole real caller (game/fn_800CC418.c)
 * genuinely sets up 1 real argument before calling it.
 */
void Nop_800CDA28(s32 value) {
}
