#include <dolphin/types.h>

/**
 * @note Address: 0x8011CE30
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * Remaps byte codes 0x80-0x88 to other byte values; everything else passes
 * through unchanged.
 */
u8 RemapExtendedCharCode(u8 code) {
    switch (code) {
    case 0x80:
        return 0x80;
    case 0x81:
        return 0x82;
    case 0x82:
        return 0xA0;
    case 0x83:
        return 0xA1;
    case 0x84:
        return 0x83;
    case 0x85:
        return 0x84;
    case 0x86:
        return 0xA2;
    case 0x87:
        return 0xA3;
    case 0x88:
        return 0xA4;
    default:
        return code;
    }
}
