#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern void fn_800776E8(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

/**
 * @note Address: 0x8002D9FC
 * @note Size: 0x74
 *
 * Looks up 6 consecutive table entries lbl_80262AD8[list[-N]-1] for
 * N=6..1 and forwards all 6 to fn_800776E8. No result stored.
 */
void fn_8002D9FC(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_800776E8(lbl_80262AD8[args[-6] - 1], lbl_80262AD8[args[-5] - 1], lbl_80262AD8[args[-4] - 1],
                lbl_80262AD8[args[-3] - 1], lbl_80262AD8[args[-2] - 1], lbl_80262AD8[args[-1] - 1]);
}
