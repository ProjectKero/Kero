#include <dolphin/types.h>
#include "game/ApplyCustomizationEntry.h"

/**
 * @note Address: 0x80069BDC
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Empty in this build. OpApplyCustomizationEntry passes it the player
 * customization block (LevelData + 0x808), a resolved script entry and the
 * level; the arguments are set up but never read.
 */ // FIXME: fuse candidate?
/**
 * @note Match: 100%
 */
void ApplyCustomizationEntry(s32 a, void *b, s32 c) {
}
