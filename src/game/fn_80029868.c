#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_8012C2B0(s32 a, s32 b);
extern f32 lbl_8029CFB4;

/**
 * @note Address: 0x80029868
 * @note Size: 0x50
 *
 * Entry 188 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. Identical to fn_80029818.c except the final op
 * clears bit 0x40000000 of `inner->unk0` instead of setting it.
 *
 * NonMatching, extremely close (2/0x50 bytes) - same `li r0,-1` vs
 * `lbl_8029CFB4` scheduler tie-break as fn_80029818.c.
 */
void fn_80029868(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *inner = *(void **) ((u8 *) (void *) args[-2] + 0x74);

    fn_8012C2B0(args[-2], args[-1]);

    {
        s32 negone = -1;
        f32 c = lbl_8029CFB4;

        *(s32 *) ((u8 *) inner + 0xc0) = negone;
        *(f32 *) ((u8 *) inner + 0xc4) = c;
    }
    *(u32 *) inner &= ~0x40000000;
}
