#include <dolphin/types.h>

/**
 * @note Address: 0x8013D198
 * @note Size: 0x34
 *
 * Confirmed via ground-truth disasm. Invokes the function pointer at
 * ctx1+0x24 with (ctx1+0x28, a, ctx1) - the same callback field
 * inflate_blocks_reset (game/CancelAndResetTask.c, real zlib
 * `inflate_blocks_reset` - see that file's own doc comment) calls
 * directly (not through this function) with only the first 2 of these 3
 * arguments in its phase 4/5 branch, leaving the 3rd register as
 * whatever it already held. ctx1+0x24/ctx1+0x28 line up exactly with
 * real zlib's z_stream.zfree/z_stream.opaque, and the CODES/phase-6
 * caller below matches real zlib's `inflate_codes_free(s->sub.decode.
 * codes, z)` call site exactly (see infblock.c's real
 * `if (s->mode==CODES) inflate_codes_free(s->sub.decode.codes, z);`) -
 * strongly suggestive that this IS real zlib's own `inflate_codes_free`
 * (whose actual body is just the 2-arg `ZFREE(z,c)` macro), with the
 * "3rd arg" being an incidental still-live register rather than a
 * genuine 3rd parameter the real 2-arg callee ever reads. NOT renamed
 * this pass since 3 of its 4 real `bl` callers (0x8013DBDC, 0x8013E8A4,
 * 0x8013EB64) are still unidentified and could turn out to be real,
 * unrelated non-zlib callers of a genuinely-shared 3-arg helper -
 * confirm those before renaming. 4 direct `bl` callers found in total
 * (the 4th being inflate_blocks_reset's own phase-6 branch at
 * 0x8013EC38). Real struct/field names otherwise unconfirmed.
 */
void MaybeInvokeTaskCallback(s32 a, void *ctx1) {
    s32 (*callback)(s32, s32, void *) = *(s32 (**)(s32, s32, void *)) ((u8 *) ctx1 + 0x24);

    callback(*(s32 *) ((u8 *) ctx1 + 0x28), a, ctx1);
}
