#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_8012C2B0(s32 a, s32 b);
extern f32 lbl_8029CFB4;

/**
 * @note Address: 0x80029818
 * @note Size: 0x50
 *
 * Entry 423 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `inner = ((void*)list[-2])->unk74`. Calls
 * `fn_8012C2B0(list[-2], list[-1])`, then sets `inner->unkc0` to -1,
 * `inner->unkc4` to `lbl_8029CFB4`, and sets bit 0x40000000 of
 * `inner->unk0`.
 *
 * NonMatching, extremely close (2/0x50 bytes: `li r0,-1` and the
 * `lbl_8029CFB4` float-constant load are swapped versus retail) - a
 * scheduler tie-break not resolved by any statement-order variant
 * tried, not chased further.
 */
void fn_80029818(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *inner = *(void **) ((u8 *) (void *) args[-2] + 0x74);

    fn_8012C2B0(args[-2], args[-1]);

    {
        s32 negone = -1;
        f32 c = lbl_8029CFB4;

        *(s32 *) ((u8 *) inner + 0xc0) = negone;
        *(f32 *) ((u8 *) inner + 0xc4) = c;
    }
    *(u32 *) inner |= 0x40000000;
}
