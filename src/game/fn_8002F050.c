#include <dolphin/types.h>
#include <string.h>
#include <game/ActorEventRecord.h>

extern u8 lbl_802639C0[0x130];
extern f32 lbl_8029D004;
extern f32 lbl_8029D008;
extern void fn_80140690(f32 a);
extern void fn_80140A30(f32 a);

/**
 * @note Address: 0x8002F050
 * @note Size: 0x54
 *
 * Neither `record` nor `list` is read. Zeroes the global lbl_802639C0
 * buffer, calls fn_80140690 and fn_80140A30 (both still unnamed, no
 * args/return used here), then stores lbl_8029D004/lbl_8029D008 into
 * lbl_802639C0's own +0x78 field.
 *
 * NOT byte-matched (11 words, 4 bytes shorter here): retail loads
 * lbl_8029D004 ONCE before both calls and reuses that same live f1
 * register for the final division, implying its compiler could see
 * (same-TU visibility) that fn_80140690/fn_80140A30 don't clobber f1;
 * this compile, correctly per the EABI (f1 is caller-saved), reloads
 * the constant fresh at each use. Logic/values believed correct,
 * exact call signatures not independently confirmed.
 */
void fn_8002F050(ActorEventRecord *record, void *list) {
    memset(lbl_802639C0, 0, sizeof(lbl_802639C0));
    fn_80140690(lbl_8029D004);
    fn_80140A30(lbl_8029D008);
    *(f32 *) (lbl_802639C0 + 0x78) = lbl_8029D004 / lbl_8029D008;
}
