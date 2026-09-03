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
 *
 * Transparent void(void) forwarder to the confirmed
 * MaybeGetMarkerStateBit (game/GetMarkerStateBit.c) - this IS that
 * file's own previously-unidentified "only one direct bl caller found
 * (0x800CD538)" (0x800CD538 is the `bl` instruction inside this thunk's
 * own body). True 100%, graduated out of the sweep pile.
 */
void Thunk_800CD52C(void) {
    MaybeGetMarkerStateBit();
}
