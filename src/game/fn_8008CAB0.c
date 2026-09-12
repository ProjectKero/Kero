#include <dolphin/types.h>
#include "game/RenderSlotFlags.h"

/* Locally re-declared with a real 2-arg (ctx, code) shape confirmed by this
 * file's own disasm - disagrees with the existing single-arg
 * include/game/fn_8002F628.h (itself confirmed true 100% at its own sole
 * caller, game/ActorEventHandlerCluster_8002C040.c's 1-arg getter-dispatch
 * shape). fn_8002F628 itself is still undecompiled; not including the
 * header here to avoid a real prototype conflict until its own body is
 * landed and either signature is confirmed authoritative. */
extern s32 fn_8002F628(void *ctx, s32 code);

/**
 * @note Address: 0x8008CAB0
 * @note Size: 0x6C
 * @note Match: 80%
 *
 * Calls fn_8003E6B8(arg0, 0x40), then ORs bits 0x20000040 into arg0's
 * own +0x10 flags word, merges 2 into the low 6 bits of arg0's own
 * +0x1B byte, calls fn_8002F628(arg0, 2) and caches its result into
 * arg0's own +0x74 substruct's own +0x84 field, and returns arg0. Real
 * struct/field names and function name unconfirmed; no caller found
 * yet.
 *
 * NonMatching, 24/30 instructions identical (2 residuals): (1) retail
 * reuses the same r4=2 value for both the +0x1B bitfield merge (a real
 * `rlwimi` register-merge) and the fn_8002F628 call argument, but MWCC
 * here always constant-folds the literal `2` into a standalone
 * `clrrwi`+`ori` immediate sequence instead, regardless of whether the
 * source shares one local variable between both uses or not; (2) a
 * `mr r3,arg0` / `lwz sub,arg0+0x74` instruction-order scheduling swap.
 * Neither closed by any source rephrasing tried. Also pending
 * fn_8002F628's own real signature (see the extern comment above) -
 * real args/flow otherwise confirmed via disasm cross-check (m2c's own
 * first-cut guess had dropped a leading arg from both calls:
 * fn_8003E6B8's real header already takes 2 args, and this fn_8002F628
 * call site's own r3/r4 setup shows 2 args too, contradicting the
 * single-arg header confirmed elsewhere).
 */
void *fn_8008CAB0(void *arg0) {
    void *sub;

    fn_8003E6B8(arg0, 0x40);
    sub = *(void **) ((u8 *) arg0 + 0x74);
    *(s32 *) ((u8 *) arg0 + 0x10) |= 0x20000040;
    *(u8 *) ((u8 *) arg0 + 0x1B) = (*(u8 *) ((u8 *) arg0 + 0x1B) & ~0x3F) | 2;
    *(s32 *) ((u8 *) sub + 0x84) = fn_8002F628(arg0, 2);
    return arg0;
}
