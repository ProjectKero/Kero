#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern void fn_80068DC0(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10, s32 a11,
                         s32 a12, s32 a13, s32 a14, s32 a15, s32 a16, s32 a17);

/**
 * @note Address: 0x8002DEB8
 * @note Size: 0x124
 *
 * Looks up 17 consecutive table entries lbl_80262AD8[list[-N]-1] and
 * forwards all of them to fn_80068DC0. Note the real argument order is
 * NOT a simple descending N=0x11..1 - retail swaps positions 2 and 3
 * (list[-0xF] then list[-0x10], not the other way round) confirmed via
 * ground-truth disasm register assignment (r3=table[list[-0x11]-1],
 * r4=table[list[-0xF]-1], r5=table[list[-0x10]-1], r6..r10 then
 * descending, remaining 9 args passed on the stack). No result stored.
 */
void fn_8002DEB8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_80068DC0(lbl_80262AD8[args[-0x11] - 1], lbl_80262AD8[args[-0xF] - 1], lbl_80262AD8[args[-0x10] - 1],
                lbl_80262AD8[args[-0xE] - 1], lbl_80262AD8[args[-0xD] - 1], lbl_80262AD8[args[-0xC] - 1],
                lbl_80262AD8[args[-0xB] - 1], lbl_80262AD8[args[-0xA] - 1], lbl_80262AD8[args[-9] - 1],
                lbl_80262AD8[args[-8] - 1], lbl_80262AD8[args[-7] - 1], lbl_80262AD8[args[-6] - 1],
                lbl_80262AD8[args[-5] - 1], lbl_80262AD8[args[-4] - 1], lbl_80262AD8[args[-3] - 1],
                lbl_80262AD8[args[-2] - 1], lbl_80262AD8[args[-1] - 1]);
}
