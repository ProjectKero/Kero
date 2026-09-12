#include <dolphin/types.h>

extern u8 g_debugMarkerEnabled;
extern void *lbl_8029C5D8; /* real shape unconfirmed - base of a 0x404-byte-stride per-voice record array */
extern s32 fn_8011219C(void); /* still-undecompiled, see game/MaybeGetValidVoiceIndex.c's own comment */
extern void fn_80111314(void *record); /* still-undecompiled */

/**
 * @note Address: 0x80109248
 * @note Size: 0x88
 *
 * First-time decompile of a previously fully-unclaimed gap. Gated by
 * g_debugMarkerEnabled (returns 0 immediately if clear). Walks a
 * chain of per-voice records (lbl_8029C5D8, 0x404-byte stride,
 * indexed by the low byte of a "voice index"-shaped value starting at
 * fn_8011219C()'s own return, following each record's own +0xEC
 * "next index" field, terminating at -1 via the same
 * `(idx + 0x10000) == 0xFFFF` idiom game/MaybeGetValidVoiceIndex.c's
 * own comment already documents). For each record whose own +0xF4
 * field equals the current (full, unmasked) index value, calls the
 * still-undecompiled fn_80111314(record) and sets the return value to
 * 1. Real struct/field/function names beyond this confirmed shape are
 * unconfirmed; no caller found yet.
 */
s32 fn_80109248(void) {
    s32 result = 0;
    s32 idx;

    if (g_debugMarkerEnabled) {
        idx = fn_8011219C();
        while ((u32) (idx + 0x10000) != 0xFFFF) {
            u8 *record = (u8 *) lbl_8029C5D8 + (u8) idx * 0x404;

            if ((u32) idx == *(u32 *) (record + 0xF4)) {
                fn_80111314(record);
                result = 1;
            }
            idx = *(s32 *) ((u8 *) lbl_8029C5D8 + (u8) idx * 0x404 + 0xEC);
        }
    }
    return result;
}
