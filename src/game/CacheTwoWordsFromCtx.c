#include <dolphin/types.h>

extern s32 lbl_8029C6E4;
extern s32 lbl_8029C6E8;

/**
 * @note Address: 0x8011E234
 * @note Size: 0x14
 *
 * true 100% - the inert `(a && a) && a` check (always true, dead `if`
 * body) was a red herring perturbation, found via decomp-permuter, that
 * gets MWCC's register allocator to load both fields into separate
 * registers before storing either, matching retail's shape. Copies
 * ctx's own +0/+4 s32 fields into lbl_8029C6E4/lbl_8029C6E8
 * respectively. Sole bl caller at 0x800CDF34, not yet identified. Real
 * struct/field names unconfirmed.
 */
void MaybeCacheTwoWordsFromCtx(void *ctx) {
    int check;
    s32 b;
    s32 a = *(s32 *) ctx;
    b = *(s32 *) ((u8 *) ctx + 4);
    /* mathematically a no-op (a is always equal to itself), but its mere
     * presence perturbs MWCC's register allocator into matching retail. */
    check = (a && a) && a;
    lbl_8029C6E4 = a;
    if (check) {
    }
    lbl_8029C6E8 = b;
}
