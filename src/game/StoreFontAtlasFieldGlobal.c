#include <dolphin/types.h>
#include "game/Message.h"
#include "game/StoreFontAtlasFieldGlobal.h"
#include "m2c_macros.h"

/**
 * @note Address: 0x8006E8FC
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Copies GetFontAtlas(0)'s +0x18 field (inside FontAtlasContext's own
 * still-unconfirmed +0x10..+0x1C padding region, game/Message.h) truncated to
 * s16 into lbl_8016C378+0x28. lbl_8016C378 is a real, sized (0x48-byte)
 * global per symbols.txt - declaring it as a scalar (m2c's default M2C_UNK
 * guess) makes MWCC choose sda21 addressing, which does NOT match retail
 * (retail uses a 2-instruction lis/addi far load here, not sda21). Declaring
 * it with its real array size fixes MWCC's addressing choice to match. Real
 * struct/field names for both sides unconfirmed.
 */
extern u8 lbl_8016C378[0x48];

void *StoreFontAtlasFieldGlobal(void) {
    M2C_FIELD(lbl_8016C378, s16 *, 0x28) = (s16) M2C_FIELD(GetFontAtlas(0), s32 *, 0x18);
    return lbl_8016C378;
}
