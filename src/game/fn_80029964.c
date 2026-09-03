#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];

typedef struct {
    u16 high10 : 10;
    u16 low6 : 6;
} PackedField1A;

/**
 * @note Address: 0x80029964
 * @note Size: 0x40
 *
 * Entry 27 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `base = list[-2]`; if
 * non-NULL, packs `list[-1]` into the top 10 bits of `base->unk1a` (a
 * real bitfield - confirmed via the exact `rlwimi` MWCC emits). If
 * `list[-1] <= 0x280` (640, likely a screen-width bound), also stores
 * `list[-2]` (re-read fresh) into `lbl_80262AD8[list[-1] - 1]`.
 * True 100%.
 */
void fn_80029964(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    s32 base = args[-2];

    if (base != 0) {
        u32 val = (u32) args[-1];

        ((PackedField1A *) ((u8 *) (void *) base + 0x1a))->high10 = (u16) val;

        if (val <= 0x280) {
            lbl_80262AD8[val - 1] = args[-2];
        }
    }
}
