#include <dolphin/types.h>

extern s32 lbl_8029C6E4;
extern s32 lbl_8029C6E8;

/**
 * @note Address: 0x8011E234
 * @note Size: 0x14
 *
 * NonMatching: real logic 100% correct (confirmed via ground-truth
 * disasm). Retail loads both fields into separate registers (r4, r0)
 * before storing either; this compile interleaves load-store-load-
 * store reusing r0 for both - tried forcing two named locals, which
 * only reordered which field loads first without matching retail's
 * shape, so the simpler interleaved form was kept. A register-
 * scheduling tie-break, not chased further. Copies ctx's own +0/+4
 * s32 fields into lbl_8029C6E4/lbl_8029C6E8 respectively. Sole bl
 * caller at 0x800CDF34, not yet identified. Real struct/field names
 * unconfirmed.
 */
void MaybeCacheTwoWordsFromCtx(void *ctx) {
    lbl_8029C6E4 = *(s32 *) ctx;
    lbl_8029C6E8 = *(s32 *) ((u8 *) ctx + 4);
}
