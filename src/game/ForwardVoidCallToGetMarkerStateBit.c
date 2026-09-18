#include <dolphin/types.h>

/* Real callee is MaybeGetMarkerStateBit (game/GetMarkerStateBit.c),
 * signature `s32 MaybeGetMarkerStateBit(void *ctx)`. This call site
 * passes zero explicit arguments - a real, historical arg-count
 * mismatch (same class as this project's MaybeTestFlagBit1 precedent,
 * see game/ForwardActorResultFromGameStateResults.c's own comment): r3
 * is simply forwarded through untouched from this function's own
 * entry, so whatever THIS thunk's own (unconfirmed) real caller left in
 * r3 becomes MaybeGetMarkerStateBit's `ctx`. Not fixable without
 * changing this file's own already-confirmed codegen, so the extern
 * below deliberately keeps the mismatched void(void) shape. */
extern s32 MaybeGetMarkerStateBit(void);

/**
 * @note Address: 0x800CD52C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Transparent void(void) forwarder to MaybeGetMarkerStateBit
 * (game/GetMarkerStateBit.c).
 */
void ForwardToMaybeGetMarkerStateBit(void) {
    MaybeGetMarkerStateBit();
}
