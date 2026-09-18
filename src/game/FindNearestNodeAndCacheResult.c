#include <dolphin/types.h>
#include "game/FindNearestNodeAndCacheResult.h"
#include "game/FindNearestOctreeNode.h"

extern f32 lbl_8029F13C; /* in/out search-distance sentinel, sibling of fn_800C98EC's own lbl_8029F12C */
extern u8 lbl_80269940[0x10]; /* shared "last selected ground/ledge node" cache - same 4-float + u16-kind shape fn_800C98EC writes into its own arg0+0x360 sub-record */

/**
 * @note Address: 0x800CB860
 * @note Size: 0x78
 * @note Match: 93.33% (fuzzy)
 *
 * Runs FindNearestOctreeNode's own node search against `point`, pre-loading the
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
void *FindNearestNodeAndCacheResult(void *arg0, void *point) {
    FoundNodeResult out;

    out.dist = lbl_8029F13C;

    if (FindNearestOctreeNode(arg0, point, &out) != 0) {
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
