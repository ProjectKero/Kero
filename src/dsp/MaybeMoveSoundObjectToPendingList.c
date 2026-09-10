#include <dolphin/types.h>
#include "m2c_macros.h"

/* Same sound-object record/list-field layout as dsp/MaybeAllocateSoundObject.c's
 * own header comment: +0x0/+0x4 are the active-list next/indirect-prev
 * pair ("prev" stored as a pointer TO WHATEVER SLOT POINTS HERE, not a
 * plain node pointer), +0x8 the u8 state byte. lbl_8029C5A4 is the
 * active-list head, lbl_8029C5A0 the "pending" list head - this is the
 * exact mirror of the inline unlink-from-pending/push-to-active block in
 * dsp/MaybeDispatchSoundObjectEvent.c (lines ~196-213 there), moving a
 * record the other direction and setting state 2 ("pending") instead of
 * 1 ("active"). */
extern void *lbl_8029C5A0;
extern void *lbl_8029C5A4;

/**
 * @note Address: 0x80103744
 * @note Size: 0x64
 *
 * TRUE 100% - confirmed via raw_bytes_match. Unlinks `rec` from the
 * active sound-object list (lbl_8029C5A4), updating the active-list head
 * if `rec` was itself the head, then pushes `rec` onto the front of the
 * pending-activation list (lbl_8029C5A0) and sets its state byte to 2.
 * The pending-list push needed `lbl_8029C5A0` cached into a local for
 * the store+null-check pair (one shared load) while the dereference
 * inside the branch re-reads the global fresh - matching retail's own
 * 2-vs-1-load split exactly.
 */
void MaybeMoveSoundObjectToPendingList(void *rec) {
    void **nn = M2C_FIELD(rec, void **, 0x4);

    if (nn != NULL) {
        *nn = M2C_FIELD(rec, void **, 0x0);
    } else {
        lbl_8029C5A4 = M2C_FIELD(rec, void **, 0x0);
    }
    if (M2C_FIELD(rec, void **, 0x0) != NULL) {
        M2C_FIELD(M2C_FIELD(rec, void **, 0x0), void **, 0x4) = M2C_FIELD(rec, void **, 0x4);
    }
    {
        void *pendingHead = lbl_8029C5A0;
        M2C_FIELD(rec, void **, 0x0) = pendingHead;
        if (pendingHead != NULL) {
            M2C_FIELD(lbl_8029C5A0, void **, 0x4) = rec;
        }
    }
    M2C_FIELD(rec, void **, 0x4) = NULL;
    lbl_8029C5A0 = rec;
    M2C_FIELD(rec, u8 *, 0x8) = 2;
}
