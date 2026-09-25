#include <dolphin/types.h>

extern u8 lbl_8016D8C8[0x18];

/**
 * @note Address: 0x80083178
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Setter for lbl_8016D8C8's own +8 f32 field. Sole bl caller at 0x8002DD3C,
 * not yet identified.
 */
void MaybeSetSharedFloatField0x8(f32 value) {
    *(f32 *) (lbl_8016D8C8 + 8) = value;
}

/**
 * @note Address: 0x80083188
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to MaybeSetSharedFloatField0x8 above, offset +4
 * instead.
 */
void MaybeSetSharedFloatField0x4(f32 value) {
    *(f32 *) (lbl_8016D8C8 + 4) = value;
}

/**
 * @note Address: 0x80083198
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub, not an unclaimed function.
 */
void Nop_80083198(void) {
}

#include <dolphin/mtx.h>
#include "game/fn_8008319C.h"
#include "game/fn_8012CEC0.h"

extern u8 lbl_80166450[0x28]; /* shared identity-matrix-shaped constant table -
                                * same symbol game/UpdateSwingCorridorMovementState.c's
                                * own extern comment documents; this call reads
                                * its own +0xc entry. */

/**
 * @note Address: 0x8008319C
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Calls fn_8012CEC0(a, a, &scratch, lbl_80166450+0xc) where `scratch`
 * is a local, never-initialized 0xc-byte stack buffer. `b`/`c`/`v1`/
 * `v2` are genuinely never read anywhere in this function's own body
 * (confirmed via ground-truth disasm) - the caller's own 6 floats
 * built into `v1`/`v2` are entirely dead setup at this specific call
 * site. Was previously unclaimed; confirmed 1 real caller (game/
 * ActorEventHandlerCluster_8002C040.c). Real struct/field names
 * unconfirmed - kept as raw offsets.
 */
void fn_8008319C(s32 a, s32 b, s32 c, Vec *v1, Vec *v2) {
    f32 scratch[3];

    fn_8012CEC0((void *) a, (void *) a, scratch, lbl_80166450 + 0xc);
}
