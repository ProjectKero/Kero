#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern u8 lbl_802639C0[0x130];

/**
 * @note Address: 0x8002EF84
 * @note Size: 0x4C
 *
 * Pure side-effecting write into the global lbl_802639C0 buffer: reads
 * lbl_80262AD8[list[-2]-1]'s own +0x14 field (a kind/type id) and
 * lbl_80262AD8[list[-1]-1]'s own +0x14 field, stores the first at
 * +0x60 and +0x64, the second at +0x62, and 3 (a mode/state flag) at
 * +0x72. `record` and its own fields are never touched.
 */
void fn_8002EF84(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u16 kindA = *(u16 *) ((u8 *) lbl_80262AD8[args[-2] - 1] + 0x14);

    *(u16 *) (lbl_802639C0 + 0x60) = kindA;

    {
        u16 kindB = *(u16 *) ((u8 *) lbl_80262AD8[args[-1] - 1] + 0x14);

        *(u16 *) (lbl_802639C0 + 0x62) = kindB;
    }

    *(u16 *) (lbl_802639C0 + 0x64) = kindA;
    *(u16 *) (lbl_802639C0 + 0x72) = 3;
}
