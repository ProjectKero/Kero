#include <dolphin/types.h>
#include "game/fn_8007D644.h"

extern u8 lbl_80263F10[0x238]; /* real 0x38-byte-stride record array, see game/DolphinRuntimeState.c's own extern */

/**
 * @note Address: 0x8007D644
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Real signature confirmed via game/ActorEventHandlerCluster_8002D488.c's
 * own OpForwardThreeValues2 caller
 * (`fn_8007D644(list[-3], list[-2], list[-1])`). Indexes the
 * 0x38-byte-stride lbl_80263F10 array by `a`; sets bit 0 of the
 * record's own +0x2 u16 flags field, writes `c` into a byte at
 * `record + b`'s own +0x5 offset, writes the record's own +0x4 u16
 * value (and that value plus `c`) into 2 bytes at a separate
 * `record + (b-1)*2` offset (+0x18/+0x17 respectively), then adds `c`
 * into the record's own +0x4 field in place.
 *
 * The `one`/`byteIdx`/`loByte` locals and the `fn_8007D644_FieldPtr`
 * helper are artificial register-allocator perturbations with no
 * confirmed basis in retail's real source - kept only because they
 * reproduce retail's exact register assignment byte-for-byte.
 */
static inline u16 *fn_8007D644_FieldPtr(u8 *base, int offset) {
    return (u16 *) (base + offset);
}

void fn_8007D644(s32 a, s32 b, s32 c) {
    u8 loByte;
    u8 *record = lbl_80263F10 + a * 0x38;
    int one;
    int byteIdx;

    one = 1;
    *fn_8007D644_FieldPtr(record, 2) |= one;
    byteIdx = b + 5;
    record[byteIdx] = (u8) c;
    (record + (b - one) * 2)[0x18] = (u8) *fn_8007D644_FieldPtr(record, 4);
    loByte = (u8) *fn_8007D644_FieldPtr(record, 4);
    (record + (b - one) * 2)[0x17] = loByte + c;
    *(u16 *) (record + 4) += c;
}
