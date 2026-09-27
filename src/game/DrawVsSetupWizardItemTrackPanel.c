#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"

/* Real opaque wizard record shared with game/MaybeDrawVsSetupWizard.c/
 * game/MaybeUpdateVsSetupWizard.c - see that file's own comment ("defers
 * entirely to the sibling DrawVsSetupWizardItemTrackPanel") and extern declaration. */
extern TexturedRect lbl_8016D150[0x51];

extern const f32 lbl_8029E3F4;
extern const f32 lbl_8029E3F8;
extern const f32 lbl_8029E3FC;
extern const f32 lbl_8029E400;
extern const f32 lbl_8029E44C;
extern const f32 lbl_8029E460;
extern const f32 lbl_8029E464;
extern const f32 lbl_8029E468;
extern const f32 lbl_8029E46C;
extern const f32 lbl_8029E470;
extern const f32 lbl_8029E474;
extern const f32 lbl_8029E478;
extern const f32 lbl_8029E47C;
extern const f32 lbl_8029E480;
extern const f32 lbl_8029E484;
extern const f32 lbl_8029E488;
extern const f32 lbl_8029E48C;

/**
 * @note Address: 0x8007E94C
 * @note Size: 0xBF8
 * @note Match: 82.99% (fuzzy)
 *
 * Real sibling of game/MaybeDrawVsSetupWizard.c's own MaybeDrawVsSetupWizard
 * (called there as `DrawVsSetupWizardItemTrackPanel(w)`, same wizard record `w` - see that
 * file's own extern comment). Reads `w+0x9A4` as a transition-progress
 * float; if `w+0xB1B` is nonzero, draws 9 fixed atlas rects
 * (`lbl_8016D150[6..0xE]`) at corners built from that progress float plus
 * `lbl_8029E3F4`/`lbl_8029E3F8`/`lbl_8029E3FC`/`lbl_8029E400`. Always draws
 * one more offset quad (`lbl_8016D150[0x20]`).
 *
 * Then switches on `w+0x34` (0, 1, 2 or anything else - `w+0x34`/`w+0x35`
 * are the same "item count"/"selected index" pair MaybeDrawVsSetupWizard.h
 * documents): each of the 3 cases is real per-case duplicated logic
 * (confirmed via disasm - not a refactor target), differing only in which
 * `lbl_8029E4xx` tuning-constant set it reads. Per case, walks item indices
 * `0..w->0x34` inclusive, drawing an offset quad per item
 * (`lbl_8016D150[0x21+i]`) positioned along a track by the progress float,
 * and - for every item except the one matching `w->0x35` - 2 corner quads
 * (`lbl_8016D150[0x25]` and `lbl_8016D150[0x1B + w->0x3C[i]]`) using a
 * per-item float array at `w+0xAC4` (stride 0x10) to compute a horizontal
 * spread around a shared vertical center (`lbl_8029E474`). After the loop,
 * repeats the same pair of corner quads once more for the selected item
 * `w->0x35` itself, then draws 2 final offset quads
 * (`lbl_8016D150[0x26]`/`[0x27]`) whose position folds in `w->0x35`.
 *
 * Confirmed via full ground-truth disasm - real DrawQuadAtCorners (6-arg)/
 * DrawQuadOffsetXY (4-arg) signatures needed fixing from m2c's own raw
 * output, which mis-rendered several leftover-register values as extra
 * call arguments (same known m2c artifact class documented in
 * game/MaybeDrawVsSetupWizard.c's own comment), and every `&lbl_8016D150 +
 * N` byte offset converted to its real array index (N / sizeof(TexturedRect)).
 * NonMatching: real field/struct names beyond the confirmed offsets are
 * unconfirmed.
 */
void DrawVsSetupWizardItemTrackPanel(u8 *w) {
    f32 progress = *(f32 *) (w + 0x9A4);
    s32 i;

    if (*(u8 *) (w + 0xB1B) != 0) {
        s32 x0 = (s32) (lbl_8029E3F4 + progress);
        s32 x1 = (s32) (lbl_8029E3F8 + progress);
        s32 x2;

        DrawQuadAtCorners(&lbl_8016D150[6], 1, x0, 0x164, x1, 0x1A4);
        DrawQuadAtCorners(&lbl_8016D150[7], 1, x0, 0x144, x1, 0x164);
        x2 = (s32) (lbl_8029E3FC + progress);
        DrawQuadAtCorners(&lbl_8016D150[8], 1, x1, 0x144, x2, 0x164);
        DrawQuadAtCorners(&lbl_8016D150[9], 1, x1, 0x164, x2, 0x1A4);
        DrawQuadAtCorners(&lbl_8016D150[0xA], 1, x1, 0x1A4, x2, 0x1C4);
        DrawQuadAtCorners(&lbl_8016D150[0xB], 1, x0, 0x1A4, x1, 0x1C4);
        x1 = (s32) (lbl_8029E400 + progress);
        DrawQuadAtCorners(&lbl_8016D150[0xC], 1, x1, 0x1A4, x0, 0x1C4);
        DrawQuadAtCorners(&lbl_8016D150[0xD], 1, x1, 0x164, x0, 0x1A4);
        DrawQuadAtCorners(&lbl_8016D150[0xE], 1, x1, 0x144, x0, 0x164);
    }

    DrawQuadOffsetXY(&lbl_8016D150[0x20], 1, (s32) (lbl_8029E460 + progress), 0x46);

    switch (*(u8 *) (w + 0x34)) {
    case 1:
        for (i = 0; i <= (s32) *(u8 *) (w + 0x34); i++) {
            f32 itemProgress = progress + (f32) (i * 0x60);

            DrawQuadOffsetXY(&lbl_8016D150[0x21 + i], 1, (s32) (lbl_8029E464 + itemProgress), 0xA1);
            if (i != (s32) *(u8 *) (w + 0x35)) {
                f32 spread = *(f32 *) (w + 0xAC4 + i * 0x10);
                f32 center = lbl_8029E46C + itemProgress;
                f32 dx = lbl_8029E470 * spread;
                f32 dy = lbl_8029E468 * spread;

                DrawQuadAtCorners(&lbl_8016D150[0x25], 1, (s32) (center - dx), (s32) (lbl_8029E474 - dy), (s32) (center + dx), (s32) (lbl_8029E474 + dy));
                spread = *(f32 *) (w + 0xAC4 + i * 0x10);
                dx = lbl_8029E470 * spread;
                dy = lbl_8029E468 * spread;
                DrawQuadAtCorners(&lbl_8016D150[0x1B + *(u8 *) (w + 0x3C + i)], 1, (s32) (center - dx), (s32) (lbl_8029E474 - dy), (s32) (center + dx), (s32) (lbl_8029E474 + dy));
            }
        }
        {
            u8 sel = *(u8 *) (w + 0x35);
            f32 spread = *(f32 *) (w + 0xAC4 + sel * 0x10);
            f32 dx = lbl_8029E470 * spread;
            f32 dy = lbl_8029E468 * spread;
            f32 selProgress = progress + (f32) (sel * 0x60);
            f32 center = lbl_8029E46C + selProgress;

            DrawQuadAtCorners(&lbl_8016D150[0x25], 1, (s32) (center - dx), (s32) (lbl_8029E474 - dy), (s32) (center + dx), (s32) (lbl_8029E474 + dy));
            spread = *(f32 *) (w + 0xAC4 + sel * 0x10);
            dx = lbl_8029E470 * spread;
            dy = lbl_8029E468 * spread;
            DrawQuadAtCorners(&lbl_8016D150[0x1B + *(u8 *) (w + 0x3C + sel)], 1, (s32) (center - dx), (s32) (lbl_8029E474 - dy), (s32) (center + dx), (s32) (lbl_8029E474 + dy));
            DrawQuadOffsetXY(&lbl_8016D150[0x26], 1, (s32) (lbl_8029E478 + progress + (f32) (sel * 0x60)), 0xC8);
            DrawQuadOffsetXY(&lbl_8016D150[0x27], 1, (s32) (lbl_8029E478 + progress + (f32) (sel * 0x60)), 0x12D);
        }
        return;
    case 2:
        for (i = 0; i <= (s32) *(u8 *) (w + 0x34); i++) {
            f32 itemProgress = progress + (f32) (i * 0x60);

            DrawQuadOffsetXY(&lbl_8016D150[0x21 + i], 1, (s32) (lbl_8029E47C + itemProgress), 0xA1);
            if (i != (s32) *(u8 *) (w + 0x35)) {
                f32 spread = *(f32 *) (w + 0xAC4 + i * 0x10);
                f32 center = lbl_8029E480 + itemProgress;
                f32 dx = lbl_8029E470 * spread;
                f32 dy = lbl_8029E468 * spread;

                DrawQuadAtCorners(&lbl_8016D150[0x25], 1, (s32) (center - dx), (s32) (lbl_8029E474 - dy), (s32) (center + dx), (s32) (lbl_8029E474 + dy));
                spread = *(f32 *) (w + 0xAC4 + i * 0x10);
                dx = lbl_8029E470 * spread;
                dy = lbl_8029E468 * spread;
                DrawQuadAtCorners(&lbl_8016D150[0x1B + *(u8 *) (w + 0x3C + i)], 1, (s32) (center - dx), (s32) (lbl_8029E474 - dy), (s32) (center + dx), (s32) (lbl_8029E474 + dy));
            }
        }
        {
            u8 sel = *(u8 *) (w + 0x35);
            f32 spread = *(f32 *) (w + 0xAC4 + sel * 0x10);
            f32 dx = lbl_8029E470 * spread;
            f32 dy = lbl_8029E468 * spread;
            f32 selProgress = progress + (f32) (sel * 0x60);
            f32 center = lbl_8029E480 + selProgress;

            DrawQuadAtCorners(&lbl_8016D150[0x25], 1, (s32) (center - dx), (s32) (lbl_8029E474 - dy), (s32) (center + dx), (s32) (lbl_8029E474 + dy));
            spread = *(f32 *) (w + 0xAC4 + sel * 0x10);
            dx = lbl_8029E470 * spread;
            dy = lbl_8029E468 * spread;
            DrawQuadAtCorners(&lbl_8016D150[0x1B + *(u8 *) (w + 0x3C + sel)], 1, (s32) (center - dx), (s32) (lbl_8029E474 - dy), (s32) (center + dx), (s32) (lbl_8029E474 + dy));
            DrawQuadOffsetXY(&lbl_8016D150[0x26], 1, (s32) (lbl_8029E484 + progress + (f32) (sel * 0x60)), 0xC8);
            DrawQuadOffsetXY(&lbl_8016D150[0x27], 1, (s32) (lbl_8029E484 + progress + (f32) (sel * 0x60)), 0x12D);
        }
        return;
    default:
        for (i = 0; i <= (s32) *(u8 *) (w + 0x34); i++) {
            f32 itemProgress = progress + (f32) (i * 0x60);

            DrawQuadOffsetXY(&lbl_8016D150[0x21 + i], 1, (s32) (lbl_8029E488 + itemProgress), 0xA1);
            if (i != (s32) *(u8 *) (w + 0x35)) {
                f32 spread = *(f32 *) (w + 0xAC4 + i * 0x10);
                f32 center = lbl_8029E48C + itemProgress;
                f32 dx = lbl_8029E470 * spread;
                f32 dy = lbl_8029E468 * spread;

                DrawQuadAtCorners(&lbl_8016D150[0x25], 1, (s32) (center - dx), (s32) (lbl_8029E474 - dy), (s32) (center + dx), (s32) (lbl_8029E474 + dy));
                spread = *(f32 *) (w + 0xAC4 + i * 0x10);
                dx = lbl_8029E470 * spread;
                dy = lbl_8029E468 * spread;
                DrawQuadAtCorners(&lbl_8016D150[0x1B + *(u8 *) (w + 0x3C + i)], 1, (s32) (center - dx), (s32) (lbl_8029E474 - dy), (s32) (center + dx), (s32) (lbl_8029E474 + dy));
            }
        }
        {
            u8 sel = *(u8 *) (w + 0x35);
            f32 spread = *(f32 *) (w + 0xAC4 + sel * 0x10);
            f32 dx = lbl_8029E470 * spread;
            f32 dy = lbl_8029E468 * spread;
            f32 selProgress = progress + (f32) (sel * 0x60);
            f32 center = lbl_8029E48C + selProgress;

            DrawQuadAtCorners(&lbl_8016D150[0x25], 1, (s32) (center - dx), (s32) (lbl_8029E474 - dy), (s32) (center + dx), (s32) (lbl_8029E474 + dy));
            spread = *(f32 *) (w + 0xAC4 + sel * 0x10);
            dx = lbl_8029E470 * spread;
            dy = lbl_8029E468 * spread;
            DrawQuadAtCorners(&lbl_8016D150[0x1B + *(u8 *) (w + 0x3C + sel)], 1, (s32) (center - dx), (s32) (lbl_8029E474 - dy), (s32) (center + dx), (s32) (lbl_8029E474 + dy));
            DrawQuadOffsetXY(&lbl_8016D150[0x26], 1, (s32) (lbl_8029E44C + progress + (f32) (sel * 0x60)), 0xC8);
            DrawQuadOffsetXY(&lbl_8016D150[0x27], 1, (s32) (lbl_8029E44C + progress + (f32) (sel * 0x60)), 0x12D);
        }
        return;
    }
}
