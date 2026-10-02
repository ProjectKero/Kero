#include <dolphin/types.h>
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/SetTevPresetA.h"
#include "game/SharedConstants.h"
#include "game/DrawWindowFrame.h"

extern TexturedRect lbl_8016C0A8[0xA];
extern const f32 lbl_8029DF2C;
extern const f32 lbl_8029DF30;
extern const f32 lbl_8029DF34;
extern const f32 lbl_8029DF38;
extern const f32 lbl_8029DF3C;
extern const f32 lbl_8029DF40;

/**
 * @note Address: 0x8006BD98
 * @note Size: 0x3AC
 * @note Match: 94.25% (fuzzy)
 *
 * Draws a window's frame at `pos` ((pos[0], pos[4]) is its top left): the nine
 * pieces of lbl_8016C0A8 (corners, edges and the fill) and, when the window's
 * fade value (+0x94C, 0 to 1) is not zero, the tinted overlay on top of them.
 * A table entry; the window object's other fields are not known yet.
 *
 * NonMatching: register numbering of the locals (the pieces' edge values), and
 * the int to float bias constant, which retail shares from the pool.
 */
void DrawWindowFrame(void *window, f32 *pos) {
    s32 y;
    s32 x;
    s32 x2;
    s32 y2;
    s32 x3;
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    s32 lower;
    f32 edge;

    x = (s32) pos[0];
    y = (s32) pos[4];
    SetTevPresetB(1);
    DrawQuadAtCorners(&lbl_8016C0A8[0], 1, x + 0xA, y + 0x31, (s32) (((f32) (x + 0xA) + lbl_8029DF2C) - lbl_8029DF30),
                      (s32) (((f32) (y + 0x31) + lbl_8029DF34) - lbl_8029DF38));
    x2 = x + 0x40;
    y2 = y + 0x40;
    DrawQuadAtCorners(&lbl_8016C0A8[1], 1, x2, y, (s32) ((((f32) x2 + lbl_8029DF2C) - lbl_8029DF3C) - lbl_8029DF40), y2);
    edge = ((f32) x + lbl_8029DF2C) - lbl_8029DF40;
    left = (s32) edge;
    right = (s32) (lbl_8029DF40 + edge);
    DrawQuadAtCorners(&lbl_8016C0A8[2], 1, left, y, right, y2);
    lower = (s32) ((((f32) y2 + lbl_8029DF34) - lbl_8029DF3C) - lbl_8029DF40);
    DrawQuadAtCorners(&lbl_8016C0A8[3], 1, left, y2, right, lower);
    edge = ((f32) y + lbl_8029DF34) - lbl_8029DF40;
    top = (s32) edge;
    bottom = (s32) (lbl_8029DF40 + edge);
    DrawQuadAtCorners(&lbl_8016C0A8[4], 1, left, top, right, bottom);
    x3 = x + 0x20;
    DrawQuadAtCorners(&lbl_8016C0A8[5], 1, x3, top, (s32) ((((f32) x3 + lbl_8029DF2C) - lbl_8029DF40) - lbl_8029DF40), bottom);
    DrawQuadAtCorners(&lbl_8016C0A8[6], 1, x, top, x3, bottom);
    DrawQuadAtCorners(&lbl_8016C0A8[7], 1, x, y2, x3, lower);
    DrawQuadAtCorners(&lbl_8016C0A8[8], 1, x, y, x2, y2);
    if ((s32) (lbl_8029DEE8 * *(f32 *) ((u8 *) window + 0x94C)) != 0) {
        SetTevPresetA(1);
        DrawColoredQuadOffset(&lbl_8016C0A8[9], 1, (u8) (s32) (lbl_8029DEE8 * *(f32 *) ((u8 *) window + 0x94C)) | 0xFFFFFF00, x + 0x1D, y + 0xD);
    }
}

/**
 * @note Address: 0x8006C144
 * @note Size: 0x3AC
 * @note Match: 94.25% (fuzzy)
 *
 * A byte-identical copy of DrawWindowFrame; the other table entry.
 */
void DrawWindowFrameCopy(void *window, f32 *pos) {
    s32 y;
    s32 x;
    s32 x2;
    s32 y2;
    s32 x3;
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    s32 lower;
    f32 edge;

    x = (s32) pos[0];
    y = (s32) pos[4];
    SetTevPresetB(1);
    DrawQuadAtCorners(&lbl_8016C0A8[0], 1, x + 0xA, y + 0x31, (s32) (((f32) (x + 0xA) + lbl_8029DF2C) - lbl_8029DF30),
                      (s32) (((f32) (y + 0x31) + lbl_8029DF34) - lbl_8029DF38));
    x2 = x + 0x40;
    y2 = y + 0x40;
    DrawQuadAtCorners(&lbl_8016C0A8[1], 1, x2, y, (s32) ((((f32) x2 + lbl_8029DF2C) - lbl_8029DF3C) - lbl_8029DF40), y2);
    edge = ((f32) x + lbl_8029DF2C) - lbl_8029DF40;
    left = (s32) edge;
    right = (s32) (lbl_8029DF40 + edge);
    DrawQuadAtCorners(&lbl_8016C0A8[2], 1, left, y, right, y2);
    lower = (s32) ((((f32) y2 + lbl_8029DF34) - lbl_8029DF3C) - lbl_8029DF40);
    DrawQuadAtCorners(&lbl_8016C0A8[3], 1, left, y2, right, lower);
    edge = ((f32) y + lbl_8029DF34) - lbl_8029DF40;
    top = (s32) edge;
    bottom = (s32) (lbl_8029DF40 + edge);
    DrawQuadAtCorners(&lbl_8016C0A8[4], 1, left, top, right, bottom);
    x3 = x + 0x20;
    DrawQuadAtCorners(&lbl_8016C0A8[5], 1, x3, top, (s32) ((((f32) x3 + lbl_8029DF2C) - lbl_8029DF40) - lbl_8029DF40), bottom);
    DrawQuadAtCorners(&lbl_8016C0A8[6], 1, x, top, x3, bottom);
    DrawQuadAtCorners(&lbl_8016C0A8[7], 1, x, y2, x3, lower);
    DrawQuadAtCorners(&lbl_8016C0A8[8], 1, x, y, x2, y2);
    if ((s32) (lbl_8029DEE8 * *(f32 *) ((u8 *) window + 0x94C)) != 0) {
        SetTevPresetA(1);
        DrawColoredQuadOffset(&lbl_8016C0A8[9], 1, (u8) (s32) (lbl_8029DEE8 * *(f32 *) ((u8 *) window + 0x94C)) | 0xFFFFFF00, x + 0x1D, y + 0xD);
    }
}
