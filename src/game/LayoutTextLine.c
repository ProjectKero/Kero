#include <dolphin/types.h>
#include "game/Message.h"

/* Real global "active font atlas" pointer - see include/game/Message.h's
 * FontAtlasContext for the full field-by-field derivation. Same global
 * game/Message.c's LayoutText/DrawTextLine use. */
extern FontAtlasContext *g_activeFontAtlas;

/**
 * @note Address: 0x80137788
 * @note Size: 0x124
 * @note Match: 91.22% (fuzzy)
 *
 * Real glyph-layout pass for a plain NUL-terminated string (as opposed to
 * LayoutText/game/Message.c, which handles a richer message-ID/control-code
 * text source) - confirmed via full disasm. Walks printable ASCII
 * (0x20-0x7E) and an extended range (0xA0-0xFE, covering accented Latin-1
 * characters for European localizations) via 2 glyph-table banks (base
 * offset 0x20 or 0x40 depending on range), fills `glyphs` with each
 * character's {u, v, advance} and `params` with the atlas cell size, and
 * returns the printable character count with the total rendered width
 * written to `*widthOut`. Used by DrawText (game/DrawText.c) for the
 * game's boot-screen UI labels (main menu items, language names, etc) - a
 * simpler sibling of the message-box text pipeline.
 *
 * UPDATED: g_activeFontAtlas retyped from void* to the real
 * FontAtlasContext* (include/game/Message.h) as part of consolidating 3
 * files' worth of raw offset casts into one shared, complete struct type
 * (was previously ALSO modeled as a colliding same-named-but-unrelated
 * `MessageBuffer` struct local to game/Message.c, which only knew 1 of
 * the 7 confirmed fields). This dropped the raw_bytes_match from a
 * near-exact 2/73-word residual down to 49/74 (296 vs retail's 292
 * bytes) - the params-fill block above still matches byte-for-byte, but
 * the loop body's register allocation cascades differently once `atlas`
 * is a real, complete struct type instead of repeated raw void* casts to
 * the same global (confirmed: reverting ONLY the global's declared type
 * back to void*, with the exact same repeated-raw-cast expression shape
 * used before, reproduces the original close-to-exact bytes - a genuine,
 * surprising MWCC codegen sensitivity to the pointee type's completeness
 * on this specific loop shape, not a cast-style issue at each access
 * site). Kept the real, correct struct type regardless (worth the small
 * regression for 3 files' worth of real structural correctness) - see
 * include/game/Message.h's FontAtlasContext comment and this project's
 * kero_raw_cast_to_struct_audit memory for the full rationale.
 *
 * UPDATED (decomp-permuter, confirmed against target.o disasm before
 * landing): retail's real code has no NULL check on `widthOut` at all -
 * it stores unconditionally right after the loop - so the `if (widthOut
 * != NULL)` guard here was never real; removed it. Also widening `c`
 * from u8 to s32 (still holds the same 0-255 byte value from `*text++`,
 * so the printable-range comparisons are unaffected) changes the loop
 * body's register allocation to more closely match retail. fuzzy_match
 * improved 83.34% -> 91.22%; raw_bytes_match still shows 48 real
 * differences and the object is 288 bytes vs retail's 292 (was 296
 * before this fix) - the loop-body register-allocation residual
 * described above is not fully closed, just smaller. */
s32 LayoutTextLine(char *text, GlyphMetric *glyphs, DrawGlyphParams *params, s32 *widthOut) {
    FontAtlasContext *atlas = g_activeFontAtlas;
    s32 c;
    s32 count;
    s32 width;

    if (atlas == NULL) {
        return 0;
    }

    if (params != NULL) {
        params->unk0 = (f32) atlas->measureCellWidth;
        params->unk4 = (f32) atlas->measureCellHeight;
        params->unk8 = atlas->atlasCellWidth;
        params->unkA = atlas->unk2A;
    }

    count = 0;
    width = 0;

    while ((c = (u8) *text++) != 0) {
        if ((c >= 0x20 && c < 0x7F) || (c >= 0xA0 && c < 0xFF)) {
            u8 *table = atlas->glyphTable;
            if (table != NULL) {
                u8 base = (c < 0x80) ? 0x20 : 0x40;
                u8 *entry = table + (c - base) * 4;
                s16 cellW = atlas->atlasCellWidth;
                s16 cellH = atlas->atlasCellHeight;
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

    *widthOut = width;
    return count;
}
