#include <dolphin/types.h>

extern u8 g_debugMarkerEnabled;
extern void MaybeEnterSoundCriticalSection(void);
extern void MaybeExitSoundCriticalSection(void);
extern void fn_80109248(void);

/**
 * @note Address: 0x80119BCC
 * @note Size: 0xA8
 *
 * If g_debugMarkerEnabled is set: enters the sound critical section,
 * and if `node`'s own +0x10 flags word has bit 0x10000 set, unlinks
 * `node` from a doubly-linked list (prev at +0x0, next at +0x4) -
 * updating the shared list-head lbl_8029C6D8 (same global
 * game/ResetDebugMarkerEventState.c resets to 0) when `node` was the
 * head - clears the low 16 bits of +0x10, and calls fn_80109248()
 * unless `node`'s own +0x3c field is exactly -1. Always exits the
 * critical section before returning. Returns 1 if g_debugMarkerEnabled
 * was set, 0 otherwise. Part of the same debug-marker event-list
 * system as game/DebugMarker.c/GetMarkerStateBit.c. Real struct/field
 * names beyond that are unconfirmed; no caller found yet. TRUE 100%
 * via raw_bytes_match - the +0x3c check needed an unsigned 0xffffffff
 * compare (not a signed `!= -1`) to reproduce retail's
 * addis+cmplwi "compare to -1" idiom (cmplwi's immediate can't encode
 * -1 directly, so MWCC adds 0x10000 first and compares the low 16 bits
 * to 0xffff instead - only true when the original value was exactly
 * -1/0xffffffff).
 */
s32 UnlinkDebugMarkerEventNode(void *node) {
    u8 *n = (u8 *) node;

    if (g_debugMarkerEnabled) {
        MaybeEnterSoundCriticalSection();
        if (*(s32 *) (n + 0x10) & 0x10000) {
            u8 *prev = *(u8 **) (n + 0x0);
            u8 *next;
            extern void *lbl_8029C6D8;

            if (prev != NULL) {
                *(u8 **) (prev + 0x4) = *(u8 **) (n + 0x4);
            }
            next = *(u8 **) (n + 0x4);
            if (next != NULL) {
                *(u8 **) (next + 0x0) = *(u8 **) (n + 0x0);
            } else {
                lbl_8029C6D8 = *(u8 **) (n + 0x0);
            }
            *(s32 *) (n + 0x10) = (u16) *(s32 *) (n + 0x10);
            if (*(u32 *) (n + 0x3c) != 0xffffffffU) {
                fn_80109248();
            }
        }
        MaybeExitSoundCriticalSection();
        return 1;
    }
    return 0;
}
