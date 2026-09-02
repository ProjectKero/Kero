#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/* Auto-integrated by tools/m2c_sweep.py: byte-exact match confirmed by
 * objdiff against the retail DOL. Real name/struct layout unconfirmed -
 * treat "fn_"/dest/list as placeholders, not verified beyond the offsets
 * this function itself touches. */
void MaybeForwardExtraDataField0x4WithFallback(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    if (extraData != NULL) {
        dest->result = *(s32 *) ((u8 *) extraData + 4);
    } else {
        dest->result = 0;
    }
}
