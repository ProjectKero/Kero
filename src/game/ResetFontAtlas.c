#include <dolphin/types.h>
#include <string.h>
#include "game/Message.h"
#include "game/ResetFontAtlas.h"
#include "game/RenderPipelineState.h"
#include "game/fn_8012DA44.h"
#include "game/InitCounterState.h"

extern u8 lbl_8029A810[0x1420]; /* RenderState - see include/game/RenderPipelineState.h */
extern void *fn_8012D560(void *messageTexCacheBase, void *texSetupCtx); /* still-undecompiled sibling of fn_8012DA44/GetMessageTexCacheSlot's own texture-cache cluster */

/**
 * @note Address: 0x80137C70
 * @note Size: 0x10C
 * @note Match: 71.67% (fuzzy)
 *
 * Registers one font atlas's glyph texture into the message texture cache
 * and recomputes its 3 UV-scale fields (atlasCellWidth/unk2A/
 * atlasCellHeight - see include/game/Message.h's FontAtlasContext for the
 * full field derivation this function itself confirms). Builds a single
 * 0x48-byte local buffer: the first 0x20 bytes are an unconfirmed
 * tex-object-like header (real GX texture-object construction is a prime
 * -O4 inline target; no `bl` to any GXInitTexObj-shaped function appears
 * here, just raw field stores - real field layout not independently
 * confirmed), the trailing 0x28 bytes are a separate sub-context
 * MaybeInitCounterState(buf+0x20) zero-initializes and this function then
 * patches 3 of its own fields (offset+0=3, +2=1, +8=atlas->fontTexHandle)
 * before forwarding the whole buffer to fn_8012D560.
 *
 * Real return type is BOOL (see ResetFontAtlas.h's own comment on the
 * dropped-return-value bug this fixes) - `(s32) atlas->fontTexHandle >= 0`.
 *
 * NonMatching: real control-flow/callees/field offsets 100% confirmed
 * against ground-truth disasm; the local tex-object-header buffer's own
 * fields (and fn_8012DA44/fn_8012D560's own bodies) aren't independently
 * understood beyond their confirmed byte offsets/call shape - not chased
 * further, matching this project's existing precedent for the same
 * texture-cache cluster (see game/ParseResourceBlobAndComputeBounds.c's own comment on
 * fn_8012DA44/fn_8012D658 as still-opaque externs).
 */
BOOL ResetFontAtlas(void *a) {
    FontAtlasContext *atlas = (FontAtlasContext *) a;
    RenderState *renderState = (RenderState *) lbl_8029A810;
    u8 texSetupCtx[0x48];

    memset(texSetupCtx, 0, 0x48);
    *(s32 *) texSetupCtx = -1;
    *(u16 *) (texSetupCtx + 0x1C) |= 0x472;

    atlas->fontTexHandle = fn_8012DA44(renderState->texCacheBase, (u8 *) atlas->entry + 0x20, atlas->entry);

    MaybeInitCounterState(texSetupCtx + 0x20);
    texSetupCtx[0x20] = 3;
    texSetupCtx[0x22] = 1;
    *(u16 *) (texSetupCtx + 0x28) = (u16) (u32) atlas->fontTexHandle;

    atlas->textureId = fn_8012D560(renderState->messageTexCacheBase, texSetupCtx);

    if (atlas->sizingMode & 0x80) {
        atlas->atlasCellWidth = (s16) (((s32) atlas->measureCellWidth << 14) / atlas->textureWidth);
    } else {
        atlas->atlasCellWidth = (s16) (0x4000 / atlas->textureWidth);
    }

    atlas->unk2A = (s16) (((s32) atlas->measureCellHeight << 14) / atlas->textureHeight);
    atlas->atlasCellHeight = (s16) (0x4000 / atlas->textureHeight);

    return (s32) atlas->fontTexHandle >= 0; /* real disasm reads atlas->fontTexHandle again here, NOT the just-set textureId */
}
