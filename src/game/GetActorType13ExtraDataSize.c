#include <dolphin/types.h>
#include "game/GetActorType13ExtraDataSize.h"

/**
 * @note Address: 0x800CC688
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Always returns the constant 0x84. Confirmed sole caller is
 * game/ActorTree.c, which uses this as actor type 13's extra-data
 * buffer size (a per-type dispatch that's 0 for most types, a fixed
 * 0x120 for type 8, this dynamic-looking-but-constant value for type
 * 13).
 */
s32 GetActorType13ExtraDataSize(void) {
    return 0x84;
}
