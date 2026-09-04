#include <dolphin/types.h>
#include "game/InvokeTaskCallback.h"

typedef void *(*PoolAllocFunc)(s32 ctx, s32 a, s32 size);

/**
 * @note Address: 0x8013DB00
 * @note Size: 0x84
 *
 * Real identity: zlib 1.1.3's own `inflate_codes_new(bl, bd, tl, td, z)`
 * (see src/zlib/infcodes.c) - confirmed via an exact field-by-field
 * structural match, not just a plausible guess: `pool` is really `z`
 * (z_streamp), the "allocator at pool+0x20" is really `z->zalloc`
 * (offset 0x20 of z_stream, called via the real `ZALLOC(z,1,size)` macro
 * with `pool+0x28` really `z->opaque`), the "0x1C-byte node" is really
 * `sizeof(struct inflate_codes_state)` (mode(4)+len(4)+sub union(8) =
 * 0x10, then 2 packed `Byte` fields at +0x10/+0x11 padded up to a 4-byte
 * aligned pair of pointers at +0x14/+0x18 - exactly 0x1C total), the
 * "zeroed first word" is really `c->mode = START` (START == 0 in zlib's
 * own `inflate_codes_mode` enum), and `a`/`b`/`c`/`d` are really
 * `(Byte)bl`/`(Byte)bd`/`ltree`/`dtree` written to those exact same
 * offsets. This function is a real, direct `bl` callee of `inflate_blocks`
 * (0x8013DC7C, still undecompiled) - confirmed via disasm of that
 * function's own call sites. Kept here under its original hand-modeled
 * name/signature rather than moved into src/zlib/infcodes.c this pass
 * (a real zlib-source port of infcodes.c is prepared but not yet wired
 * up - see that file for the verbatim real body once it lands). True 100%
 * (raw-byte verified) - the rename is a pure identity correction, no
 * behavior change.
 */
void inflate_codes_new(s8 a, s8 b, s32 c, s32 d, void *pool) {
    PoolAllocFunc alloc = *(PoolAllocFunc *) ((u8 *) pool + 0x20);
    void *node = alloc(*(s32 *) ((u8 *) pool + 0x28), 1, 0x1C);

    if (node != NULL) {
        *(s32 *) node = 0;
        *(s8 *) ((u8 *) node + 0x10) = a;
        *(s8 *) ((u8 *) node + 0x11) = b;
        *(s32 *) ((u8 *) node + 0x14) = c;
        *(s32 *) ((u8 *) node + 0x18) = d;
    }
}

typedef void (*PoolReleaseFunc)(s32 ctx, void *item);
typedef s32 (*PoolQueryFunc)(s32 a, s32 b, s32 c);

/**
 * @note Address: 0x8013DB84
 * @note Size: 0xF8
 *
 * Real identity: zlib 1.1.3's own `inflate_blocks_free(s, z)` (see
 * src/zlib/infblock.c) with its own `inflate_blocks_reset(s, z, Z_NULL)`
 * call fully inlined in front of the 3 real `ZFREE` calls
 * (`ZFREE(z,s->window); ZFREE(z,s->hufts); ZFREE(z,s);` - the trailing
 * "releases +0x28, +0x24, and `channel` itself" 3 calls below, in that
 * exact order). `pool` is really `z` (z_streamp), `channel` is really `s`
 * (inflate_blocks_statef*), and every inlined inflate_blocks_reset field
 * matches exactly - state/phase(+0)=s->mode, +0xC=s->sub.trees.blens
 * (freed when mode is BTREE(4)/DTREE(5)), +4=s->sub.decode.codes (freed
 * via inflate_codes_free when mode is CODES(6) - the call routes through
 * MaybeInvokeTaskCallback/game/InvokeTaskCallback.c rather than an
 * inlined 2-arg ZFREE, structurally consistent since z->zfree really
 * does live at that exact ctx1+0x24 offset; not yet independently
 * confirmed whether that's a genuine inflate_codes_free identity for
 * MaybeInvokeTaskCallback itself or an incidental extra live register),
 * +0x1C=s->bitk, +0x20=s->bitb, +0x28=s->window/+0x34=s->read/
 * +0x30=s->write (the real `s->read=s->write=s->window` assignment),
 * +0x38=s->checkfn (the query callback, called with (0,0,0) matching
 * `(*s->checkfn)(0L,Z_NULL,0)`), +0x3C=s->check (the result, also
 * mirrored into `z->adler` at pool+0x30 - z_stream's own real adler
 * field offset). Called from inflateInit_ (0x8013C9AC, 2 sites: once in
 * the inflate_blocks_new failure path, once folded into inflateEnd's own
 * inlined-into-inflateInit_ tail) and inflateEnd (0x8013CB84, 1 site) -
 * matches real zlib's inflate_blocks_free call graph exactly. Kept here
 * under its original hand-modeled name/signature rather than moved into
 * src/zlib/infblock.c this pass (a real zlib-source port of infblock.c is
 * prepared but not yet wired up - see that file for the verbatim real
 * body once it lands). True 100% (raw-byte verified) - the rename is a
 * pure identity correction, no behavior change.
 */
s32 inflate_blocks_free(void *channel, void *pool) {
    s32 state = *(s32 *) channel;
    void *item28;

    if (state == 4 || state == 5) {
        (*(PoolReleaseFunc *) ((u8 *) pool + 0x24))(*(s32 *) ((u8 *) pool + 0x28), *(void **) ((u8 *) channel + 0xC));
    }
    if (*(s32 *) channel == 6) {
        MaybeInvokeTaskCallback(*(s32 *) ((u8 *) channel + 4), pool);
    }

    *(s32 *) channel = 0;
    *(s32 *) ((u8 *) channel + 0x1C) = 0;
    *(s32 *) ((u8 *) channel + 0x20) = 0;
    item28 = *(void **) ((u8 *) channel + 0x28);
    *(void **) ((u8 *) channel + 0x34) = item28;
    *(void **) ((u8 *) channel + 0x30) = item28;

    {
        PoolQueryFunc query = *(PoolQueryFunc *) ((u8 *) channel + 0x38);
        if (query != NULL) {
            s32 result = query(0, 0, 0);
            *(s32 *) ((u8 *) channel + 0x3C) = result;
            *(s32 *) ((u8 *) pool + 0x30) = result;
        }
    }

    (*(PoolReleaseFunc *) ((u8 *) pool + 0x24))(*(s32 *) ((u8 *) pool + 0x28), *(void **) ((u8 *) channel + 0x28));
    (*(PoolReleaseFunc *) ((u8 *) pool + 0x24))(*(s32 *) ((u8 *) pool + 0x28), *(void **) ((u8 *) channel + 0x24));
    (*(PoolReleaseFunc *) ((u8 *) pool + 0x24))(*(s32 *) ((u8 *) pool + 0x28), channel);

    return 0;
}
