#include <dolphin/types.h>
#include "game/MaybeReleaseSoundObject.h"

/* Same sound-object active/pending list heads as dsp/MaybeAllocateSoundObject.c's
 * own header comment. */
extern void *lbl_8029C5A4;
extern void *lbl_8029C5A0;

/**
 * @note Address: 0x80103CD4
 * @note Size: 0x90
 * @note Match: 100% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Walks the
 * active list (lbl_8029C5A4), then the pending list (lbl_8029C5A0),
 * releasing (via MaybeReleaseSoundObject) every node whose own +0xA
 * u16 field equals `group` - a "release all sound objects tagged with
 * this group ID" batch cleanup, using the node's own +0xC field as the
 * release handle. No caller found yet; real struct/field/function
 * names beyond this confirmed shape are unconfirmed.
 */
void fn_80103CD4(u16 group) {
    void *node = lbl_8029C5A4;

    while (node != NULL) {
        if (*(u16 *) ((u8 *) node + 0xA) == group) {
            MaybeReleaseSoundObject(*(s32 *) ((u8 *) node + 0xC));
        }
        node = *(void **) node;
    }

    node = lbl_8029C5A0;
    while (node != NULL) {
        if (*(u16 *) ((u8 *) node + 0xA) == group) {
            MaybeReleaseSoundObject(*(s32 *) ((u8 *) node + 0xC));
        }
        node = *(void **) node;
    }
}
