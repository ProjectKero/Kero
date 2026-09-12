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
 * NonMatching: real logic/control-flow/offsets confirmed via disasm
 * cross-check (loop-rotation shape matches once written as a `while`
 * loop instead of a `for(;;) { if(...) break; }` infinite loop - the
 * latter compiled to a non-rotated loop, a real structural gap now
 * closed). Remaining 25/26 real word diffs are a register-allocation
 * tie: retail moves the incoming `handle` into its own register and
 * reuses the original register for the masked key throughout, this
 * compile does the opposite - tried forcing the split via an explicit
 * `origHandle` local, byte-identical output either way. Not chased
 * further.
 */
s32 MaybeResolveSoundHandle(s32 handle) {
    void *node = lbl_8029C5A4;
    s32 key = handle & 0x7FFFFFFF;

    while (node != NULL) {
        if ((u32) *(s32 *) ((u8 *) node + 0xC) == (u32) key) {
            return (*(u8 *) ((u8 *) node + 9) & ~0x80000000) | (handle & 0x80000000);
        }
        node = *(void **) node;
    }

    node = lbl_8029C5A0;
    while (node != NULL) {
        if ((u32) *(s32 *) ((u8 *) node + 0xC) == (u32) key) {
            return (*(u8 *) ((u8 *) node + 9) & ~0x80000000) | (handle & 0x80000000);
        }
        node = *(void **) node;
    }
    return -1;
}
