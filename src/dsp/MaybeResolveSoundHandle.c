#include <dolphin/types.h>

/* Same sound-object active/pending list heads as dsp/MaybeAllocateSoundObject.c's
 * own header comment. */
extern void *lbl_8029C5A4;
extern void *lbl_8029C5A0;

/**
 * @note Address: 0x80102C18
 * @note Size: 0x68
 *
 * First-time decompile of a previously fully-unclaimed gap. The exact
 * same "resolve a handle to its owning slot" search already documented
 * (and separately inlined/duplicated) as `ResolveSoundHandleToSlot`/
 * `ResolveSoundHandle` in dsp/MaybeDispatchSoundObjectEvent.c's own
 * comment - that file's own doc comment explicitly calls out "the same
 * rlwimi trick fn_80102C18 uses". Walks the active list (lbl_8029C5A4)
 * comparing each node's own +0xC field against `handle` with its own
 * top bit masked off; if exhausted, walks the pending list
 * (lbl_8029C5A0) the same way. The found node's own +0x9 byte is OR'd
 * with `handle`'s own original (unmasked) top bit to form the result,
 * or -1 if not found in either list. Real caller confirmed: fn_8010A3F8
 * (still unclaimed) calls this twice.
 *
 * TRUE 100% (was NonMatching: 25/26 real word diffs, after a real
 * structural fix - the loop needed writing as a `while` rather than a
 * `for(;;) { if(...) break; }` infinite loop, which had compiled to a
 * non-rotated loop). Closed via permuter: a register-allocation
 * perturbation with no confirmed basis in retail's real source - the
 * repeated `*(u8*)(node+9) & ~0x80000000` masked-byte read (identical
 * at both return sites) is factored into a tiny `static inline`
 * helper instead of being written out twice; same computation, same
 * 2 call sites, no reordering or value change. Verified byte-for-byte
 * identical to retail via elfutil.py rawdiff after a real
 * `ninja build/GKREB2/main.dol` rebuild.
 */

/* Permuter-found register-allocation perturbation (see doc comment
 * above) - not confirmed to reflect retail's real source shape. */
static inline s32 PermReadMaskedByte(void *node, s32 offset) {
    return *(u8 *) ((u8 *) node + offset) & ~0x80000000;
}

s32 MaybeResolveSoundHandle(s32 handle) {
    void *node = lbl_8029C5A4;
    s32 key = handle & 0x7FFFFFFF;

    while (node != NULL) {
        if ((u32) *(s32 *) ((u8 *) node + 0xC) == (u32) key) {
            return PermReadMaskedByte(node, 9) | (handle & 0x80000000);
        }
        node = *(void **) node;
    }

    node = lbl_8029C5A0;
    while (node != NULL) {
        if ((u32) *(s32 *) ((u8 *) node + 0xC) == (u32) key) {
            return PermReadMaskedByte(node, 9) | (handle & 0x80000000);
        }
        node = *(void **) node;
    }
    return -1;
}
