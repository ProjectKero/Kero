#include <dolphin/types.h>
#include "game/InvokeTaskCallback.h"

/**
 * @note Address: 0x8013EBD0
 * @note Size: 0xC8
 *
 * Real identity: zlib 1.1.3's own `inflate_blocks_reset(s, z, c)` (see
 * src/zlib/infblock.c) - an exact field-by-field structural match:
 * `ctx0` is really `s` (inflate_blocks_statef*), `ctx1` is really `z`
 * (z_streamp), `outPrevResult` is really `c` (the check-value-out
 * param - `if (c != Z_NULL) *c = s->check;`, `ctx0+0x3C` = s->check).
 * `ctx0`'s phase(+0)=s->mode; phase 4/5 = BTREE/DTREE in zlib's own
 * `inflate_block_mode` enum, matching `ZFREE(z, s->sub.trees.blens)`
 * (ctx1+0x24=z->zfree, ctx1+0x28=z->opaque, ctx0+0xC=s->sub.trees.blens);
 * phase 6 = CODES, matching `inflate_codes_free(s->sub.decode.codes, z)`
 * (ctx0+4=s->sub.decode.codes, routed through
 * game/InvokeTaskCallback.c's MaybeInvokeTaskCallback rather than an
 * inlined 2-arg ZFREE - structurally consistent since z->zfree really
 * does live at that exact ctx1+0x24 offset, though not yet independently
 * confirmed as MaybeInvokeTaskCallback's own full identity). Then
 * `s->mode=TYPE(0); s->bitk=0; s->bitb=0; s->read=s->write=s->window;`
 * (ctx0+0x1C=bitk, ctx0+0x20=bitb, ctx0+0x28=window mirrored into
 * ctx0+0x34/+0x30=read/write), and if `s->checkfn` (ctx0+0x38) is set,
 * `z->adler = s->check = (*s->checkfn)(0L, Z_NULL, 0);` (result stored
 * to both ctx0+0x3C=s->check and ctx1+0x30=z->adler, z_stream's own
 * real adler field offset). 2 real `bl` callers found (0x8013C7C8 -
 * inflate's own BLOCKS-case success path calling
 * `inflate_blocks_reset(z->state->blocks, z, &z->state->sub.check.was)`;
 * 0x8013CB68 - inflate_blocks_new's own tail, folded into inflateInit_,
 * calling `inflate_blocks_reset(s, z, Z_NULL)` right after allocation).
 * Kept here under its original hand-modeled name/signature rather than
 * moved into src/zlib/infblock.c this pass (a real zlib-source port of
 * infblock.c is prepared but not yet wired up - see that file for the
 * verbatim real body once it lands). True 100% (raw-byte verified) - the
 * rename is a pure identity correction, no behavior change.
 */
void inflate_blocks_reset(void *ctx0, void *ctx1, s32 *outPrevResult) {
    s32 (*callback1)(s32, s32);
    s32 (*callback2)(s32, s32, s32);
    s32 phase;
    s32 shared;
    s32 result;

    if (outPrevResult != NULL) {
        *outPrevResult = *(s32 *) ((u8 *) ctx0 + 0x3C);
    }

    phase = *(s32 *) ctx0;
    if (phase == 4 || phase == 5) {
        callback1 = *(s32 (**)(s32, s32)) ((u8 *) ctx1 + 0x24);
        callback1(*(s32 *) ((u8 *) ctx1 + 0x28), *(s32 *) ((u8 *) ctx0 + 0xC));
    }
    if (*(s32 *) ctx0 == 6) {
        MaybeInvokeTaskCallback(*(s32 *) ((u8 *) ctx0 + 4), ctx1);
    }

    *(s32 *) ctx0 = 0;
    *(s32 *) ((u8 *) ctx0 + 0x1C) = 0;
    *(s32 *) ((u8 *) ctx0 + 0x20) = 0;

    shared = *(s32 *) ((u8 *) ctx0 + 0x28);
    *(s32 *) ((u8 *) ctx0 + 0x34) = shared;
    *(s32 *) ((u8 *) ctx0 + 0x30) = shared;

    callback2 = *(s32 (**)(s32, s32, s32)) ((u8 *) ctx0 + 0x38);
    if (callback2 != NULL) {
        result = callback2(0, 0, 0);
        *(s32 *) ((u8 *) ctx0 + 0x3C) = result;
        *(s32 *) ((u8 *) ctx1 + 0x30) = result;
    }
}
