#include <dolphin/types.h>
#include "game/fn_800CB860.h"

/* fn_800CAFAC: real signature confirmed via disasm (self, a 3-float point
 * record, and a caller-owned out-record matching the {found, dist, kind}
 * shape read back below). Still-undecompiled (0x800CAFAC, size 0x448) -
 * left as an evidenced extern, outside this pass's own scope. */
typedef struct FoundNodeResult {
    void *found;
    f32 dist;
    u16 kind;
} FoundNodeResult;

extern s32 fn_800CAFAC(void *self, void *point, FoundNodeResult *out);

extern f32 lbl_8029F13C; /* in/out search-distance sentinel, sibling of fn_800C98EC's own lbl_8029F12C */
extern u8 lbl_80269940[0x10]; /* shared "last selected ground/ledge node" cache - same 4-float + u16-kind shape fn_800C98EC writes into its own arg0+0x360 sub-record */

/**
 * @note Address: 0x800CB860
 * @note Size: 0x78
 *
 * Runs fn_800CAFAC's own node search against `point`, pre-loading the
 * out-record's distance field with the `lbl_8029F13C` sentinel first. On
 * success, copies the found node's own leading 4 floats into the shared
 * `lbl_80269940` cache record and its own kind byte into `arg0+0x370`,
 * returning a pointer to that shared cache; returns NULL on failure.
 *
 * NonMatching, 5 real byte diffs (1 instruction): retail hoists the
 * `lbl_8029F13C` sda21 load 3 instructions earlier than this compile
 * does - a plain -O4 scheduling choice, not a logic or field-offset gap
 * (every other instruction in the function is byte-identical). Every
 * field offset and branch confirmed correct via ground-truth disasm
 * cross-check (build/GKREB2/asm/auto_01_800CB3FC_text.s).
 */
void *fn_800CB860(void *arg0, void *point) {
    FoundNodeResult out;

    out.dist = lbl_8029F13C;

    if (fn_800CAFAC(arg0, point, &out) != 0) {
        u8 *found = (u8 *) out.found;

        *(f32 *) (lbl_80269940 + 0x0) = *(f32 *) (found + 0x0);
        *(f32 *) (lbl_80269940 + 0x4) = *(f32 *) (found + 0x4);
        *(f32 *) (lbl_80269940 + 0x8) = *(f32 *) (found + 0x8);
        *(f32 *) (lbl_80269940 + 0xC) = *(f32 *) (found + 0xC);
        *(u16 *) ((u8 *) arg0 + 0x370) = out.kind;
        return lbl_80269940;
    }
    return NULL;
}
