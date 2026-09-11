#include <dolphin/types.h>
#include "game/HolePreviewState.h"
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/SetTevPresetA.h"
#include "game/Message.h"
#include "game/ForwardSimpleEvent1.h"

extern s32 g_actorManager;
extern s32 lbl_80262AD8[]; /* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment */
extern void *g_activeVsSetupStringTable; /* real shape unconfirmed - only specific fields are read at each call site, see game/ScorecardStateUpdate.c's own comment */
extern TexturedRect lbl_80250DA8[12]; /* the real "Course Select"/"VS Arena" mode-panel UV atlas this screen draws its scrolling background + 2 selectable panels from - 0xC0 bytes / sizeof(TexturedRect) == 12, see game/sweep_data/sweep_data_8024B138.c's own raw storage definition */

/* GAME_STATE_HOLE_PREVIEW (19)'s "mode panel" content draw - was
 * fn_800C64B8, real address 0x800C64B8, size 0x214. Called every normal-
 * path frame by MaybeUpdateHolePreviewState (game/MaybeUpdateHolePreviewState.c)
 * once frame updates aren't suspended.
 *
 * Draws (in order): the active player's own render-slot portrait texture
 * (same lbl_80262AD8 render-slot-handle array MaybeUpdateHolePreviewState's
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
 * data pointer indexed by state->mode into g_activeVsSetupStringTable's own +0x50
 * field - "Course Select" vs "VS Arena", not independently confirmed
 * which is which).
 *
 * 2026-09-10: byte-tuned against retail for the first time (was landed
 * but never diffed). Byte-exact size (0x214/532 bytes), 11 real word
 * diffs remain, both instances of the SAME class: retail computes a
 * pointer to a struct
 * (either `entry = nested + idx*8` for the render-slot lookup, or
 * `g_activeVsSetupStringTable + state->mode*4` for the label-table lookup) into its
 * own register and then dereferences it with a plain fixed-offset `lwz`,
 * while this compile folds the trailing `+8`/`+0x50` constant into the
 * index computation itself and uses an indexed `lwzx` instead - fewer
 * total instructions but a different one. Tried 4 variants on the first
 * site (explicit `entry` local, `register u8 *entry`, `((u8**)entry)[1]`
 * array-subscript form, fully inlining the whole expression with no
 * intermediate local at all) and 2 on the second (explicit
 * `modeEntry` local before vs. after the `SetFontAtlas(0)` call) - every
 * one produced byte-identical output to every other one, confirming
 * MWCC's own instruction-selection choice here is a fixed compiler
 * behavior, not reachable from any C-level restructuring. Not chased
 * further. */
void DrawHolePreviewModeSelector(HolePreviewState *state) {
    u8 *slotRec = (u8 *) lbl_80262AD8[4];
    u8 *nested = *(u8 **) ((u8 *) g_actorManager + 0x4C);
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
        *(void **) ((u8 *) g_activeVsSetupStringTable + state->mode * 4 + 0x50), 0xFFFFFFFF);
}
