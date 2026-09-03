#include <dolphin/types.h>

extern void fn_801087D0(void *a, s32 kind, s32 c);

/**
 * @note Address: 0x801089C8
 * @note Size: 0x28
 *
 * Transparent forwarding wrapper: `a` passes straight through untouched
 * (retail never sets up r3 itself) to fn_801087D0(a, 2, 0). Sibling of
 * fn_80108920/fn_80108984 (both unclaimed, not yet ported), which call
 * the same fn_801087D0 with kind=0/kind=1 pairs instead - fn_801087D0
 * itself dispatches on a 0-3 "kind" selector into one of 4 embedded
 * doubly-linked-list entries at fixed offsets of `a`
 * (game/PersistentGameState.c's lbl_8027E404 0xc-byte-stride table).
 * Real struct/field names beyond that are unconfirmed; no caller found
 * yet.
 *
 * NonMatching: logic/operands are fully correct (confirmed via full
 * instruction diff - same `li r4,2`/`li r5,0`/`bl fn_801087D0`
 * sequence, same registers), but retail uses a 0x10-byte stack frame
 * (LR saved at 0x14(r1)) while every structural variant tried here
 * (parameter type/count changes, dummy locals, volatile locals, a
 * pre-call dereference, tail-call form) compiles to MWCC's natural
 * minimum 0x8-byte frame (LR at 0xc(r1)) instead - a stack-frame-
 * padding difference, not a logic gap. Not chased further; no
 * combination of source-level nudges tried moved this specific
 * residual.
 */
void InvokeListEntryKind2(void *a) {
    fn_801087D0(a, 2, 0);
}
