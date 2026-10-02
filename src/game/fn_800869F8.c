#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/InitActorCode35.h"
#include "game/RenderSlotFlags.h"

extern u8 lbl_802641C0[0x18];

/**
 * @note Address: 0x8008699C
 * @note Size: 0x5C
 * @note Match: 97.96% (fuzzy)
 *
 * Calls InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_35), sets the new
 * extra-data's own +0x20 byte to 3, then appends `ctx` itself into
 * lbl_802641C0 (this file's own already-landed sibling fn_800869F8
 * resets the same struct) at `+4 + count*4` (count is the registry's
 * own +1 byte field, used as the index BEFORE being incremented). Was
 * previously unclaimed; confirmed 1 real caller (game/
 * ActorEventHandlerCluster_8002D440.c). Real struct/field names
 * unconfirmed - kept as raw offsets.
 *
 * NonMatching, 8/23 insns (raw_bytes_match): retail allocates
 * base-pointer/count as r5/r4, this compile gets r4/r5 - tried a named
 * `u8 *base` local (both declared-early and inline) and rewriting the
 * final store as `&lbl_802641C0[4 + count*4]`, neither changed the
 * allocation (one variant even regressed the `add` operand order).
 * Confirmed register-alloc tiebreak, not reachable via source reordering.
 */
void InitActorCode35(s32 value) {
    void *ctx = (void *) value;
    u8 *extraData;
    u8 count;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_35);

    extraData = *(void **) ((u8 *) ctx + 0x74);
    *(u8 *) (extraData + 0x20) = 3;

    count = lbl_802641C0[1];
    lbl_802641C0[1] = count + 1;
    *(void **) (lbl_802641C0 + count * 4 + 4) = ctx;
}

/**
 * @note Address: 0x800869F8
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Resets lbl_802641C0's own bytes: +0x1 first, then the 5 contiguous s32
 * words spanning +0x4..+0x18 (the rest of the struct), then +0x0 last -
 * real write order confirmed via disasm, not address order. Sits inside a
 * large still-mostly-unclaimed gap (0x80086658-0x80086D90+) alongside
 * several sibling functions not yet decompiled. Real struct/field names
 * and caller unconfirmed.
 */
void fn_800869F8(void) {
    lbl_802641C0[1] = 0;
    *(s32 *) (lbl_802641C0 + 4) = 0;
    *(s32 *) (lbl_802641C0 + 8) = 0;
    *(s32 *) (lbl_802641C0 + 0xC) = 0;
    *(s32 *) (lbl_802641C0 + 0x10) = 0;
    *(s32 *) (lbl_802641C0 + 0x14) = 0;
    lbl_802641C0[0] = 0;
}
