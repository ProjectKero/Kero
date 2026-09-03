#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern u8 lbl_80262520[0xa0];
extern u8 lbl_802624E0[0x40];
extern s32 fn_800B9B10(s32 index);
extern void fn_8013F684(void *a, s32 b);
extern void fn_8013F718(void *a, s32 b, f32 c, f32 d, f32 e, f32 f);
extern void fn_8013F710(void *a, s32 b);
extern f32 lbl_8029CFCC;
extern f32 lbl_8029CFD0;
extern f32 lbl_8029CF98; /* 0.0f, see e.g. ClearChannelFlagAndResetFloat0x48.c */
extern f32 lbl_8029CFD4;

/**
 * @note Address: 0x8002A078
 * @note Size: 0x98
 *
 * Entry 440 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. Clears `lbl_80262520`'s
 * active flag, calls `fn_8013F684(lbl_802624E0, fn_800B9B10(5))`,
 * `fn_8013F718(lbl_802624E0, list[-1], lbl_8029CFCC, lbl_8029CFD0,
 * lbl_8029CF98, lbl_8029CFD4)`, then `fn_8013F710(lbl_802624E0, 1)`.
 * If `lbl_802624E0`'s active flag came back exactly 1, also sets bit 0
 * of its own `unk3` byte. True 100%.
 */
void fn_8002A078(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    lbl_80262520[0] = 0;
    fn_8013F684(lbl_802624E0, fn_800B9B10(5));
    fn_8013F718(lbl_802624E0, args[-1], lbl_8029CFCC, lbl_8029CFD0, lbl_8029CF98, lbl_8029CFD4);
    fn_8013F710(lbl_802624E0, 1);

    if (lbl_802624E0[0] == 1) {
        lbl_802624E0[3] |= 1;
    }
}
