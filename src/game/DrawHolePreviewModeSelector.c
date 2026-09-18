#include <dolphin/types.h>
#include "game/HolePreviewState.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/SetTevPresetA.h"
#include "game/Message.h"
#include "game/ForwardSimpleEvent1.h"
#include "game/LanguageStringTables.h"
#include "game/ActorManager.h"

extern s32 g_renderSlotHandleTable[]; /* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment */
extern VsSetupStringTable *g_activeVsSetupStringTable; /* real shape CONFIRMED 2026-09-11 via direct string-content reads, see include/game/LanguageStringTables.h's own top comment */
extern TexturedRect lbl_80250DA8[12]; /* the real "Course Select"/"VS Arena" mode-panel UV atlas this screen draws its scrolling background + 2 selectable panels from - 0xC0 bytes / sizeof(TexturedRect) == 12, see game/sweep_data/sweep_data_8024B138.c's own raw storage definition */

/**
 * @note Address: 0x800C64B8
 * @note Size: 0x214
 * @note Match: 98.83%
 *
 * GAME_STATE_HOLE_PREVIEW (19)'s "mode panel" content draw - was
 * fn_800C64B8. Called every normal-path frame by
 * MaybeUpdateHolePreviewState (game/MaybeUpdateHolePreviewState.c) once
 * frame updates aren't suspended.
 *
 * Draws (in order): the active player's own render-slot portrait texture
 * (same g_renderSlotHandleTable render-slot-handle array MaybeUpdateHolePreviewState's
 * own aerial-map block uses, but slot index 4 here rather than that
 * block's slot 7). g_actorManager itself is a plain s32 holding a
 * pointer VALUE, not a pointer-typed global - its own +0x4C field holds
 * a SECOND, nested pointer (the real render-slot-entry array base),
 * confirmed via ground-truth disasm cross-check against this same
 * addressing idiom (double indirection, `*(g_actorManagerValue+0x4C)`,
 * NOT plain `g_actorManagerValue+0x4C` pointer arithmetic - see this
 * cluster's sibling MaybeUpdateHolePreviewState.c fix, landed alongside
 * this function, which had the same idiom missing exactly this
 * dereference). Real slotRec/entry struct field names beyond +0x14/+8
 * still unconfirmed. Then a
 * 9-row x 6-column scrolling tiled background (the SAME single source
 * quad, lbl_80250DA8[0], redrawn 54 times via DrawQuadOffsetXY at an
 * animated per-tile offset derived from state->frameCounter - a
 * conveyor-belt/diagonal-scroll wallpaper effect, tile pitch 128x64,
 * wrapping via the `& 0x7F`/`& 0x3F` masks); 3 fixed static quads/frame
 * pieces (lbl_80250DA8[1]/[2], an offset quad [3], a 4-corner quad [4],
 * another offset quad [5]); and finally, gated on state->mode (the 2-
 * choice Course-Select/VS-Arena cursor - see HolePreviewState.h), EXACTLY
 * ONE of a highlighted-selection 4-corner quad (mode's own choice,
 * lbl_80250DA8[9] mode 0 / lbl_80250DA8[0xA] mode 1) and the OTHER mode's
 * plain unhighlighted offset quad (lbl_80250DA8[6] mode 0 / lbl_80250DA8[7]
 * mode 1) - i.e. whichever mode is currently selected gets the "at
 * corners" highlighted treatment, the other gets the plain small quad.
 * Finishes with the mode-specific text label (MaybeForwardSimpleEvent1,
 * `g_activeVsSetupStringTable->modeDescription[state->mode]` - mode 0/1
 * give the real "Try to become the Frolf Champion!"/"Select a character
 * and compete." blurbs, see include/game/LanguageStringTables.h).
 *
 * 2026-09-10: byte-tuned against retail for the first time (was landed
 * but never diffed). Byte-exact size (0x214/532 bytes), 11 real word
 * diffs, 2 instances of the SAME indexed-vs-immediate-offset load class:
 * retail computes a pointer to a struct into its own register and
 * dereferences it with a plain fixed-offset `lwz`, while this compile
 * folded the trailing constant into the index computation and emitted an
 * indexed `lwzx` instead. At the time, tried 4 variants on the first site
 * (`entry`, the render-slot lookup) and 2 on the second (the label-table
 * lookup) with no effect on either - concluded (wrongly, for the 2nd
 * site) that this was a fixed MWCC instruction-selection behavior
 * unreachable from C.
 *
 * UPDATED 2026-09-11: the 2nd site's real cause was NOT a compiler
 * quirk - `g_activeVsSetupStringTable` was typed as an untyped `void*`
 * with hand-rolled `+state->mode*4+0x50` offset math instead of a real
 * struct pointer. Retyping it `VsSetupStringTable *` (see
 * include/game/LanguageStringTables.h,
 * [[kero_exploded_struct_to_array_pattern]]) and indexing it as
 * `g_activeVsSetupStringTable->modeDescription[state->mode]` closed that
 * site completely - 11 -> 7 real word diffs. The remaining 7 are ALL the
 * first site (the render-slot `entry` lookup) plus one register-numbering
 * tie-break in the scrolling loop (r27/r29 swapped) - not chased
 * further; a permuter run is the reasonable next step for those, not
 * further hand restructuring. */
void DrawHolePreviewModeSelector(HolePreviewState *state) {
    u8 *slotRec = (u8 *) g_renderSlotHandleTable[4];
    u8 *nested = (u8 *) g_actorManager->shapeTable;
    u8 *entry = nested + (*(u16 *) (slotRec + 0x14) * 8);
    u8 *sub = *(u8 **) (entry + 8);
    s32 row, col;
    s32 dy;

    Thunk_800A52D8();
    BindTextTexture(*(u16 *) (sub + 0x2E));
    MaybeSetTevPresetB(1);

    dy = 0;
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 6; col++) {
            u8 scroll = state->frameCounter;
            s32 dx = (scroll & 0x7F) + ((col - 1) << 7);
            DrawQuadOffsetXY(&lbl_80250DA8[0], 1, dx, dy - (scroll & 0x3F));
        }
        dy += 0x40;
    }

    DrawQuad(&lbl_80250DA8[1], 1);
    DrawQuad(&lbl_80250DA8[2], 1);
    DrawQuadOffsetXY(&lbl_80250DA8[3], 1, 0x60, 0x150);
    DrawQuadAtCorners(&lbl_80250DA8[4], 1, 0x80, 0x150, 0x200, 0x1A0);
    DrawQuadOffsetXY(&lbl_80250DA8[5], 1, 0x200, 0x150);

    if (state->mode == 0) {
        DrawQuadAtCorners(&lbl_80250DA8[9], 1, 0xA6, 0xBA, 0x1DA, 0xF4);
    } else {
        DrawQuadOffsetXY(&lbl_80250DA8[6], 1, 0xC0, 0xBF);
    }

    if (state->mode == 1) {
        DrawQuadAtCorners(&lbl_80250DA8[10], 1, 0xA6, 0xF0, 0x1DA, 0x12A);
    } else {
        DrawQuadOffsetXY(&lbl_80250DA8[7], 1, 0xC0, 0xF5);
    }

    SetFontAtlas(0);
    MaybeForwardSimpleEvent1(0x78, 0x15F, 0x12, 0x1A, 1,
        (void *) g_activeVsSetupStringTable->modeDescription[state->mode], 0xFFFFFFFF);
}
