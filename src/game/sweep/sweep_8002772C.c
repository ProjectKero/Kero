#include <dolphin/types.h>

/* Auto-integrated by tools/m2c_sweep.py: byte-exact match confirmed by
 * objdiff against the retail DOL. Real name/struct layout unconfirmed -
 * treat "fn_"/arg0/arg1 as placeholders, not verified beyond the offsets
 * this function itself touches. */
void MaybeForwardExtraDataField0x4WithFallback(void *arg0, void *arg1) {
    void *temp = *(void **) ((u8 *) (*(void **) ((u8 *) arg1 - 4)) + 0x74);

    if (temp != NULL) {
        *(s32 *) ((u8 *) arg0 + 0x10) = *(s32 *) ((u8 *) temp + 4);
    } else {
        *(s32 *) ((u8 *) arg0 + 0x10) = 0;
    }
}
