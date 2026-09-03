/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <string.h>
#include "m2c_macros.h"

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): 11 bl callers
 * (0x80045828/0x80082954/0x8008495c/0x8009b664/0x8009b95c/0x8009bcd4/
 * 0x8009bf98/0x8009c1d8/0x8009c42c/0x8009d4f0/0x8009f438), all still
 * undecompiled, no independently-landed context to borrow. Likely a
 * SIBLING of game/DrawableQuadSetters.c's own cluster (see that file's
 * comment for the full writeup, now graduated - a callback-driven
 * drawable quad object whose draw callback binds a texture via
 * game/MessageTextureCache.c's real BindTextTexture and draws it with
 * DrawQuad): this function zeroes a pixel-sized buffer at +0x24 (memset,
 * size = +0x10 * +0x11 * 4 - i.e. "cell width" * "cell height" * 4
 * bytes/pixel, the same +0x10/+0x11 fields DrawableQuadSetters.c's own
 * fn_800BAF34 uses to compute an aligned row stride) and touches the
 * SAME +0x20 flags halfword that cluster's fn_8006F690 caller also sets
 * a bit in (clears bit 0x200 here vs sets bit 0x400 there - different
 * bits, same field, consistent with 2 different init/reset paths for the
 * same struct type rather than 2 different structs). +0x24 is confirmed
 * to be a POINTER (memset's own target, not inline storage) to a
 * separately-allocated CPU-side pixel buffer sized in whole 4-byte
 * (RGBA8-shaped) pixels - consistent with a small dynamically-rendered
 * texture (e.g. a glyph/text cache tile) rather than a generic geometry
 * buffer, reinforcing DrawableQuadSetters.c's "message/text-cache
 * texture" reading over an earlier, weaker "render-target" guess.
 * Checked against game/GetMessageTexCacheSlot.h's own message-tex-cache
 * slot layout (base+index*0x24+0x14, a tight 0x24-byte stride) - NOT the
 * same struct, since this function's own field 0x82 access requires a
 * struct considerably larger than 0x24 bytes; a distinct, larger
 * "drawable tile" struct that happens to serve a similar purpose.
 * Not confirmed as literally the same struct/caller chain as
 * DrawableQuadSetters.c's cluster though - fn_800BA768's own 11 callers
 * are a disjoint set from fn_8006F690, and none are decompiled yet. */
void fn_800BA768(void *arg0) {
    memset((void *) M2C_FIELD(arg0, s32 *, 0x24), 0, M2C_FIELD(arg0, u8 *, 0x10) * M2C_FIELD(arg0, u8 *, 0x11) * 4);

    M2C_FIELD(arg0, u8 *, 0x12) = (u8) M2C_FIELD(arg0, u8 *, 0x14);

    M2C_FIELD(arg0, s16 *, 0x82) = (s16) (M2C_FIELD(arg0, u8 *, 0x14) * M2C_FIELD(arg0, s16 *, 0x18));

    M2C_FIELD(arg0, s8 *, 0x13) = 0;

    M2C_FIELD(arg0, u16 *, 0x20) = (u16) (M2C_FIELD(arg0, u16 *, 0x20) & 0xFFFFFDFF);

    M2C_FIELD(arg0, s32 *, 0x34) = 0;

    M2C_FIELD(arg0, s32 *, 0x30) = 0;

    M2C_FIELD(arg0, s16 *, 0x2E) = 0;

    M2C_FIELD(arg0, s16 *, 0x2C) = 0;

}

