#include <dolphin/types.h>
#include "game/Message.h"
#include "game/GetGlyphTableEntry.h"

/**
 * @note Address: 0x80137734
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Real standalone counterpart to the SAME bounds-check-and-index logic
 * game/LayoutTextLine.c's own loop body inlines directly (see that file's
 * own comment and include/game/Message.h's FontAtlasContext.glyphTable
 * field, which this confirms) - a project-confirmed "real retail
 * duplicates the logic instead of sharing a callee" case (see
 * kero_branch_duplication_pattern memory), not a refactor target.
 * Bounds-checks `charCode` against the printable-ASCII (0x20-0x7E) and
 * extended-Latin1 (0xA0-0xFE) ranges, returns NULL if out of range or if
 * the atlas has no glyph table loaded yet, otherwise returns a pointer to
 * that character's own 4-byte-stride packed glyph-table entry. Real
 * caller: game/AdvanceMessageTypewriter.c (LayoutTextLine doesn't call
 * this - it has its own inline copy).
 */
u8 *GetGlyphTableEntry(FontAtlasContext *atlas, s32 charCode) {
    s32 base;
    if ((charCode >= 0x20 && charCode < 0x7F) || (charCode >= 0xA0 && charCode < 0xFF)) {
        if (atlas->glyphTable != NULL) {
            base = (charCode < 0x80) ? 0x20 : 0x40;
            return atlas->glyphTable + (charCode - base) * 4;
        }
    }
    return NULL;
}
