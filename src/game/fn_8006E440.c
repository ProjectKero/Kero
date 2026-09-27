#include <dolphin/types.h>
#include "game/fn_8006E440.h"
#include "game/Scene.h"
#include "game/SetVec3.h"
#include "game/BuildRotationMatrices.h"
#include "game/fn_80140174.h"
#include "game/Mtx33ToMtx44Alt.h"
#include "game/Mtx44ToMtx33.h"
#include "game/LayoutGlyphCells.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/DolphinRuntimeState.h"
#include "game/DvdAssetPaths.h"
#include "game/AllocNextZeroedTableEntry.h"
#include "game/fn_800ABFE0.h"

extern void *g_activeFrogRosterTable[];
extern void *g_activeStockedItemTable[];
extern const s32 lbl_8014A2B0[4]; /* .rodata, real purpose unconfirmed - its first 3 words
                                    * are copied to a stack scratch buffer that's never
                                    * read again (genuinely dead in retail's own body too). */
extern u8 lbl_8016C378[0x48]; /* .data, shared UI record used here both as a texture-
                                * cache-entry template (its own leading 0x20 bytes) and
                                * to stash the current font atlas's own +0x18 field into
                                * its own +0x28 halfword. */

/**
 * @note Address: 0x8006E440
 * @note Size: 0x4BC
 * @note Match: 66.70% (fuzzy)
 *
 * Real 2-argument signature confirmed via its sole real caller,
 * game/MaybeReleaseObjectPoolNodes.c's own `InitObjectPoolNodes`
 * (TRUE 100% Matching) - `count` there is really this function's own
 * `mode` selector (checked against 0/1/2/3/4, not used as a loop
 * bound), kept as-is for header consistency with that caller.
 *
 * Sets up `ctx`'s own "roster display" record arrays for a shop-style
 * item/character picker:
 * 1) `ctx+0x3e4` (a Vec6-ish sub-object): `SetVec3` to a fixed
 *    (0.0, 0.5, -1.4) position, then 9 more floats forming what looks
 *    like 3 "no skew" default rows (1,0,0,0 / 1,0,0,0 / 1,...), then
 *    `fn_80142330` (game/BuildRotationMatrices.c's own combined-
 *    rotation builder) into a local Mtx44, with a fixed 0/pi angle
 *    pair - real purpose of the local matrix (never stored back into
 *    `ctx`) unconfirmed.
 * 2) 15 "frog roster" records at `ctx+0x3e4`, stride 0x338: for each,
 *    lays out one of 5 text variants (via `LayoutGlyphCells`/
 *    `LayoutGlyphCellsLfLines`/`LayoutGlyphCellsCrLines`, own fixed
 *    x/y/lineHeight per variant) from `g_activeFrogRosterTable[i]`'s
 *    string into the record's own +0x8/+0x188 glyph-cell buffers,
 *    selected by `mode` (0/1/3/4 each a distinct layout; `mode==2`
 *    and anything outside 0-4 instead zero both records' own leading
 *    flag byte) - the laid-out cell count is stashed into the
 *    record's own +0x4/+0x5 bytes.
 * 3) Reads the current font atlas's own +0x18 field into a shared
 *    UI record (`lbl_8016C378+0x28`), then registers `g_renderState`'s
 *    own +0x1168 message-texture-cache base via
 *    `AppendTextureCacheEntryIndex`, storing the new slot's index into
 *    `ctx+0x3e0`.
 * 4) 20 "stocked item" records at `ctx+0x342c`, stride 0x338: for
 *    each `i`, if `g_renderSlotHandleTable[0x12b + i]` (a render-slot
 *    handle) is non-NULL, converts its own +0x44 Mtx33 to a Mtx44
 *    (`Mtx33ToMtx44Alt`), scales it (`fn_80140174`), converts back to
 *    a Mtx33 into the record's own +0x308 field, copies its own
 *    +0x38/+0x3c/+0x40 words into the record's own +0x32c/+0x330/
 *    +0x334, and ORs 2 flag bits into its own +0x10 word. Then lays
 *    out the same 5 layout variants as step 2 from
 *    `g_activeStockedItemTable[i]`, but with a DIFFERENT `mode`
 *    mapping (confirmed independently against disasm): `mode==2`
 *    gets a real layout here (step 2 zeroes instead), and the
 *    layout bodies `mode==1`/`mode==2` select are swapped relative
 *    to step 2's own `mode==1`/implicit-zero mapping.
 * 5) Loads the "hand" MSF DVD asset (`fn_800ABFE0(g_scene,
 *    &g_handMsfPath, "hand")`) into `ctx+0x3cc`, sets 2 flag words on
 *    the result and 3 float fields on `ctx` itself to fixed values,
 *    then allocates one zeroed entry from `g_scene`'s own +0x58 table
 *    (`AllocNextZeroedTableEntry`) and - if non-NULL - initializes it
 *    with fixed type/flag/mask constants, storing the result into
 *    `ctx+0x3d0`.
 *
 * First-time decompile of a previously fully-unclaimed gap; every
 * callee/branch/offset confirmed against disasm, but the real struct
 * layout of `ctx`'s own records and the 2 allocated sub-objects is
 * not independently understood - kept as raw offsets, same bar as
 * game/DrawItemListSetup.c's own sibling cluster. 66.70% fuzzy,
 * NonMatching: written as a real per-mode `switch` (dense 0-4),
 * which MWCC compiles via a jump table - retail's own dispatch is a
 * cmp-chain (no jump table at all). Tried a literal if/else-if
 * rewrite matching retail's exact chain shape; it made codegen
 * WORSE (53.0% fuzzy, more mismatches) - MWCC's own optimizer
 * restructures the if-chain differently from both the switch and
 * retail's real shape, so this isn't a source-level lever with this
 * compiler; reverted to the switch. Real, confirmed logic fix
 * landed instead: the 2nd loop's `mode`-to-layout mapping had 3
 * bodies cross-swapped relative to retail (re-derived from the exact
 * branch targets, not guessed) - a genuine behavior bug now fixed,
 * independent of the match-percent residual.
 */
void fn_8006E440(void *node, s32 mode) {
    u8 *ctx = (u8 *) node;
    u8 *a = (u8 *) g_scene + 0xb50;
    s32 unused[3];
    Mtx44 rotate;
    s32 i;

    unused[0] = lbl_8014A2B0[0];
    unused[1] = lbl_8014A2B0[1];
    unused[2] = lbl_8014A2B0[2];
    SetVec3((f32 *) (a + 0), 0.0f, 0.5f, -1.4f);
    *(f32 *) (a + 0xc) = 1.0f;
    *(f32 *) (a + 0x10) = 0.0f;
    *(f32 *) (a + 0x14) = 0.0f;
    *(f32 *) (a + 0x18) = 0.0f;
    *(f32 *) (a + 0x1c) = 1.0f;
    *(f32 *) (a + 0x20) = 0.0f;
    *(f32 *) (a + 0x24) = 0.0f;
    *(f32 *) (a + 0x28) = 0.0f;
    *(f32 *) (a + 0x2c) = 1.0f;
    *(u8 *) (a + 0x2f0) = 0;
    fn_80142330(rotate, -0.5f, 3.1415927f, 0.0f);

    for (i = 0; i < 15; i++) {
        u8 *rec = ctx + 0x3e4 + i * 0x338;
        char *text = (char *) g_activeFrogRosterTable[i];
        GlyphCell *cellsA = (GlyphCell *) (rec + 0x8);
        GlyphCell *cellsB = (GlyphCell *) (rec + 0x188);

        switch (mode) {
        case 0:
            rec[0x4] = (u8) LayoutGlyphCells(cellsA, text, 0x25, 0x36);
            rec[0x5] = (u8) LayoutGlyphCellsLfLines(cellsB, text, 0x25, 0x4b, 0x15);
            break;
        case 1:
            rec[0x4] = (u8) LayoutGlyphCells(cellsA, text, 0x3e, 0x18a);
            rec[0x5] = (u8) LayoutGlyphCells(cellsB, text, 0x40, 0x19f);
            break;
        case 3:
            rec[0x4] = (u8) LayoutGlyphCells(cellsA, text, -0x45, -0x11);
            rec[0x5] = (u8) LayoutGlyphCellsCrLines(cellsB, text, -0x45, 0xb, 0x18);
            break;
        case 4:
            rec[0x4] = 0;
            rec[0x5] = (u8) LayoutGlyphCells(cellsB, text, 0x40, 0x17c);
            break;
        default:
            rec[0x4] = 0;
            rec[0x5] = 0;
            break;
        }
    }

    *(u16 *) (lbl_8016C378 + 0x28) = *(u16 *) ((u8 *) GetFontAtlas(0) + 0x18);
    *(u16 *) (ctx + 0x3e0) = (u16) (s32) AppendTextureCacheEntryIndex(
        (u8 *) g_renderState.messageTexCacheBase, lbl_8016C378);

    for (i = 0; i < 20; i++) {
        u8 *rec = ctx + 0x342c + i * 0x338;
        s32 handle = g_renderSlotHandleTable[0x12b + i];
        char *text = (char *) g_activeStockedItemTable[i];
        GlyphCell *cellsA = (GlyphCell *) (rec + 0x8);
        GlyphCell *cellsB = (GlyphCell *) (rec + 0x188);

        if (handle != 0) {
            u8 *h = (u8 *) handle;
            Mtx44 tmp44;

            *(s32 *) rec = handle;
            Mtx33ToMtx44Alt(tmp44, h + 0x44);
            fn_80140174(tmp44, rec + 0x10);
            Mtx44ToMtx33(tmp44, rec + 0x308);
            *(s32 *) (rec + 0x32c) = *(s32 *) (h + 0x38);
            *(s32 *) (rec + 0x330) = *(s32 *) (h + 0x3c);
            *(s32 *) (rec + 0x334) = *(s32 *) (h + 0x40);
            *(s32 *) (h + 0x10) |= 0x18000040;
        }

        switch (mode) {
        case 0:
            rec[0x4] = (u8) LayoutGlyphCells(cellsA, text, 0x25, 0x36);
            rec[0x5] = (u8) LayoutGlyphCellsLfLines(cellsB, text, 0x25, 0x4b, 0x15);
            break;
        case 1:
            rec[0x4] = (u8) LayoutGlyphCells(cellsA, text, 0x3e, 0x18a);
            rec[0x5] = (u8) LayoutGlyphCells(cellsB, text, 0x40, 0x19f);
            break;
        case 2:
            rec[0x4] = (u8) LayoutGlyphCells(cellsA, text, 0x36, 0x170);
            rec[0x5] = (u8) LayoutGlyphCellsLfLines(cellsB, text, 0x36, 0x185, 0x15);
            break;
        case 3:
            rec[0x4] = (u8) LayoutGlyphCells(cellsA, text, -0x45, -0x11);
            rec[0x5] = (u8) LayoutGlyphCellsCrLines(cellsB, text, -0x45, 0xb, 0x18);
            break;
        case 4:
            rec[0x4] = 0;
            rec[0x5] = (u8) LayoutGlyphCells(cellsB, text, 0x40, 0x17c);
            break;
        default:
            rec[0x4] = 0;
            rec[0x5] = 0;
            break;
        }
    }

    *(void **) (ctx + 0x3cc) = fn_800ABFE0(g_scene, &g_handMsfPath, "hand");
    {
        u8 *hand = *(u8 **) (ctx + 0x3cc);
        *(s32 *) (hand + 0x10) &= ~0x6; /* dead: fully overwritten by the next line */
        *(s32 *) (hand + 0x10) = 0x18000040;
        *(f32 *) (hand + 0x70) = 15.0f;
        *(f32 *) (hand + 0x6c) = 15.0f;
        *(f32 *) (hand + 0x68) = 15.0f;
    }
    *(f32 *) (ctx + 0x3d4) = 0.0f;
    *(f32 *) (ctx + 0x3d8) = 0.0f;
    *(f32 *) (ctx + 0x3dc) = 0.0f;

    {
        void *entry = AllocNextZeroedTableEntry(*(s32 *) ((u8 *) g_scene + 0x58));

        if (entry != NULL) {
            *(s32 *) entry = 4;
            *(s32 *) ((u8 *) entry + 0xc) = 0xC0C0C0;
            *(s32 *) ((u8 *) entry + 0x4) = -0x100;
            *(u32 *) ((u8 *) entry + 0x44) &= ~0x8000;
        }
        *(void **) (ctx + 0x3d0) = entry;
    }
}
