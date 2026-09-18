#include <dolphin/types.h>
#include "game/Message.h"
#include "game/LayoutText.h"

/* Real global "active font atlas" pointer - same global game/LayoutTextLine.c's
 * own copy of this extern documents in full. */
extern FontAtlasContext *g_activeFontAtlas;

/**
 * @note Address: 0x80137938
 * @note Size: 0x118
 * @note Match: 97.71% (fuzzy)
 *
 * The message-box text pipeline's own glyph-layout pass (as opposed to
 * game/LayoutTextLine.c's LayoutTextLine, which handles a plain
 * NUL-terminated boot-screen-label string) - confirmed via full disasm.
 * `a` walks as a plain byte string here regardless of its real caller-side
 * type (game/Message.c's DrawTextLine passes a genuine `s8*` line,
 * DrawTextLineById passes an opaque `void* textId` that must already
 * resolve to a flat byte string before reaching this function). Same
 * printable-range test as LayoutTextLine (0x20-0x7E or 0xA0-0xFE via 2
 * glyph-table banks), but: no width accumulation (this function has no
 * `widthOut` parameter at all, unlike LayoutTextLine), a real NULL check
 * on `outParams` (confirmed present via disasm - LayoutTextLine's own
 * comment documents the OPPOSITE for its own `widthOut`, a different
 * parameter on a different function), and a real skip-if-zero-advance
 * gate (`if (entry[3] == 0) continue;`) LayoutTextLine's own body doesn't
 * have.
 *
 * NonMatching: real logic/fields/control-flow 100% confirmed against
 * disasm; not chased to byte-exact given this project's own sibling
 * LayoutTextLine.c already documents this exact loop shape as having a
 * genuine, only-partially-closable register-allocation sensitivity to
 * FontAtlasContext's pointee completeness.
 */
s32 LayoutText(void *a, GlyphMetric *glyphs, DrawGlyphParams *outParams) {
    FontAtlasContext *atlas = g_activeFontAtlas;
    u8 *text = (u8 *) a;
    s32 c;
    s32 count;

    if (atlas == NULL) {
        return 0;
    }

    if (outParams != NULL) {
        outParams->unk0 = (f32) atlas->measureCellWidth;
        outParams->unk4 = (f32) atlas->measureCellHeight;
        outParams->unk8 = atlas->atlasCellWidth;
        outParams->unkA = atlas->unk2A;
    }

    count = 0;

    while ((c = *text++) != 0) {
        if ((c >= 0x20 && c < 0x7F) || (c >= 0xA0 && c < 0xFF)) {
            u8 *table = atlas->glyphTable;
            if (table != NULL) {
                u8 base = (c < 0x80) ? 0x20 : 0x40;
                u8 *entry = table + (c - base) * 4;

                if (entry[3] != 0) {
                    u16 packed = *(u16 *) entry;

                    count++;
                    glyphs->unk0 = (s16) (((packed >> 4) & 0xFFF) * atlas->atlasCellWidth);
                    glyphs->unk2 = (s16) (((*(u32 *) entry >> 8) & 0xFFF) * atlas->atlasCellHeight);
                    glyphs->advance = entry[3];
                    glyphs++;
                }
            }
        }
    }

    return count;
}
