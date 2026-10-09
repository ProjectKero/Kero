#include <dolphin/types.h>
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/GetGlyphTableEntry.h"

/**
 * @note Address: 0x80137734
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Returns `charCode`'s entry in `atlas`'s glyph table, or NULL if the
 * character is outside the printable-ASCII (0x20-0x7E) and extended
 * Latin-1 (0xA0-0xFE) ranges or no glyph table is loaded. Callers:
 * game/TypewriterText.c's UpdateTypewriterText and game/WidgetRecords.c's
 * AdvanceMessageTypewriter. LayoutText, LayoutTextLine and
 * ComputeTextLineWidth repeat the same lookup inline rather than calling
 * this.
 */
GlyphTableEntry *GetGlyphTableEntry(FontAtlasContext *atlas, s32 charCode) {
    s32 base;
    if ((charCode >= 0x20 && charCode < 0x7F) || (charCode >= 0xA0 && charCode < 0xFF)) {
        if (atlas->glyphTable != NULL) {
            base = (charCode < 0x80) ? 0x20 : 0x40;
            return atlas->glyphTable + (charCode - base);
        }
    }
    return NULL;
}
