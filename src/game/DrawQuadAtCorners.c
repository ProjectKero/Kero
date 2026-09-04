#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/DrawQuadAtCorners.h"

/**
 * @note Address: 0x800A4FA8
 * @note Size: 0xDC
 *
 * Found while chasing game/fn_80065680.c's own undecompiled callees (was a
 * completely unclaimed function inside the auto blob between
 * game/AllocScaleRecord.c and game/SetTevPresetA.c). Sibling of game/
 * DrawOffsetQuad.c's own DrawQuadOffsetXY family (same TexturedRect vertex
 * shape, POS3s16 + TEXCOORD2s16, same TL/TR/BR/BL winding) but with a real
 * difference confirmed via direct disasm: instead of shifting the rect's
 * OWN x0/y0/x1/y1 by a delta, this REPLACES them outright with the 4
 * explicit corner arguments, while still drawing with `uvRect`'s own
 * u0/v0/u1/v1 - i.e. "draw an explicit screen-space box using an atlas
 * entry's texture coordinates only". Confirmed real 6-argument signature
 * from its own body; its one class of real callers (game/fn_80065680.c)
 * always passes 4 literal corner constants forming a rectangle plus a
 * fixed `depth`=1, consistent with this reading. Same stack-copy-then-
 * mutate idiom as its DrawOffsetQuad.c siblings.
 *
 * NonMatching, first-cut (not yet raw_bytes_match-diffed) - real vertex
 * order/field usage confirmed via disasm.
 */
void DrawQuadAtCorners(TexturedRect *uvRect, s16 depth, s32 x0, s32 y0, s32 x1, s32 y1) {
    TexturedRect r = *uvRect;

    r.x0 = (s16) x0;
    r.y0 = (s16) y0;
    r.x1 = (s16) x1;
    r.y1 = (s16) y1;

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(r.x0, r.y0, depth);
    GXTexCoord2s16(r.u0, r.v0);

    GXPosition3s16(r.x1, r.y0, depth);
    GXTexCoord2s16(r.u1, r.v0);

    GXPosition3s16(r.x1, r.y1, depth);
    GXTexCoord2s16(r.u1, r.v1);

    GXPosition3s16(r.x0, r.y1, depth);
    GXTexCoord2s16(r.u0, r.v1);
}
