#include <dolphin/types.h>
#include "game/Message.h"

/* Real font-atlas metadata pointer - a per-glyph lookup table (offset 0xC)
 * plus atlas cell width/height (0x28/0x2C) and 2 sub-rect origin fields
 * (0/2). Same global `Message.c`'s LayoutText/DrawTextLine use. */
extern void *lbl_8029C890;

/* Real glyph-layout pass for a plain NUL-terminated string (as opposed to
 * LayoutText/game/Message.c, which handles a richer message-ID/control-code
 * text source) - confirmed via full disasm. Walks printable ASCII
 * (0x20-0x7E) and an extended range (0xA0-0xFE, covering accented Latin-1
 * characters for European localizations) via 2 glyph-table banks (base
 * offset 0x20 or 0x40 depending on range), fills `glyphs` with each
 * character's {u, v, advance} and `params` with the atlas cell size, and
 * returns the printable character count with the total rendered width
 * written to `*widthOut`. Used by DrawText (game/DrawText.c) for the
 * game's boot-screen UI labels (main menu items, language names, etc) - a
 * simpler sibling of the message-box text pipeline. */
s32 LayoutTextLine(u8 *text, GlyphMetric *glyphs, DrawGlyphParams *params, s32 *widthOut) {
    u8 c;
    s32 count = 0;
    s32 width = 0;

    if (lbl_8029C890 == NULL) {
        return 0;
    }

    if (params != NULL) {
        params->unk0 = (f32) *(u16 *) ((u8 *) lbl_8029C890 + 0);
        params->unk4 = (f32) *(u16 *) ((u8 *) lbl_8029C890 + 2);
        params->unk8 = *(s16 *) ((u8 *) lbl_8029C890 + 0x28);
        params->unkA = *(s16 *) ((u8 *) lbl_8029C890 + 0x2A);
    }

    while ((c = *text++) != 0) {
        if ((c >= 0x20 && c < 0x7F) || (c >= 0xA0 && c < 0xFF)) {
            u8 *table = *(u8 **) ((u8 *) lbl_8029C890 + 0xC);
            if (table != NULL) {
                u8 base = (c < 0x80) ? 0x20 : 0x40;
                u8 *entry = table + (c - base) * 4;
                s16 cellW = *(s16 *) ((u8 *) lbl_8029C890 + 0x28);
                s16 cellH = *(s16 *) ((u8 *) lbl_8029C890 + 0x2C);
                u16 packed = *(u16 *) entry;

                glyphs->unk0 = (s16) (((packed >> 4) & 0xFFF) * cellW);
                glyphs->unk2 = (s16) (((*(u32 *) entry >> 8) & 0xFFF) * cellH);
                glyphs->advance = entry[3];
                glyphs++;
                count++;
                width += entry[3];
            }
        }
    }

    if (widthOut != NULL) {
        *widthOut = width;
    }
    return count;
}
