#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern u8 lbl_80262520[0xa0];
extern u8 lbl_802624E0[0x40];

/**
 * @note Address: 0x80029FFC
 * @note Size: 0x7C
 *
 * Entry 214 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `list` is unused. Same "GrowState" progress
 * struct shape as GameBoot.c's `MaybeAdvanceGrowState` users
 * (`unk0` = active flag, `unk4`/`unk8` = progress/target floats):
 * if `lbl_80262520` is active, `record->result = (lbl_80262520+4 >=
 * lbl_80262520+8)`; else if `lbl_802624E0` is active, same compare on
 * it; else `record->result = 1`.
 *
 * NonMatching (24/0x7C bytes): logic/values confirmed correct, but
 * retail's true/false-branch merge point for each `>=` compare
 * generates a `b`-then-fallthrough shape our compile doesn't reproduce
 * (tried both a direct boolean assignment and explicit if/else-with-
 * return); not chased further.
 */
void fn_80029FFC(ActorEventRecord *record, void *list) {
    if (lbl_80262520[0] != 0) {
        if (*(f32 *) (lbl_80262520 + 4) >= *(f32 *) (lbl_80262520 + 8)) {
            record->result = 1;
        } else {
            record->result = 0;
        }
        return;
    }
    if (lbl_802624E0[0] != 0) {
        if (*(f32 *) (lbl_802624E0 + 4) >= *(f32 *) (lbl_802624E0 + 8)) {
            record->result = 1;
        } else {
            record->result = 0;
        }
        return;
    }
    record->result = 1;
}
