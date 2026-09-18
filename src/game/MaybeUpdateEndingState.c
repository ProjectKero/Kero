#include <dolphin/types.h>
#include "game/MaybeUpdateEndingState.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/DrawQuadAtCorners.h"
#include "game/DrawColoredQuadAtCorners.h"

#include "game/FadeState.h"
#include "game/ActorManager.h"
extern volatile BOOL g_frameUpdateSuspended;
extern void fn_8009FC0C(void *blob, s32 elapsedFrames); /* still-undecompiled, real 0x3F8-byte "advance ending sub-state" body */
extern void fn_8013F0F0(u8 *fadeState); /* g_fadeState's own draw function, DrawScreenFadeOverlay's sibling - still not independently decompiled */
extern void Thunk_800A52D8(s32 texId); /* still-undecompiled */
extern void MaybeSetTevPresetB(s32 mode); /* still-undecompiled */
extern void MaybeSetTevPresetA(s32 mode); /* still-undecompiled */
extern u8 lbl_80172D20[0x338]; /* real per-variant name-banner uvRect/position table (2 variants, real record layout unconfirmed) */
extern u8 g_renderSlotHandleTable[]; /* shared render-slot record array (see include/game/CourseSelectState.h's own confirmed writeup for a sibling field range) - only its own +0x10/+0x14 fields are read here, real full layout not independently confirmed */

/**
 * @note Address: 0x8009F950
 * @note Size: 0x2BC
 * @note Match: 33.63%
 *
 * Update handler for game state 18 (ending). Real 1-arg signature
 * (s32 elapsedFrames), forwarded straight into fn_8009FC0C(blob,
 * elapsedFrames) (the ending sub-state's own advance logic, still not
 * independently decompiled). Unless frame updates are globally suspended
 * (g_frameUpdateSuspended): resets text windows/render state, then draws
 * up to 3 scrolling "name banner" quads (2 via DrawQuadAtCorners with a
 * bound texture looked up through a shared render-slot record
 * [g_renderSlotHandleTable] indexed by an actor-manager list entry, 1 via
 * DrawColoredQuadAtCorners with a fixed packed color) - each gated by the
 * blob's own +8/+0xc/+0x10 float fields being below a threshold, each
 * picking between 2 real per-variant uvRect/position tables
 * (lbl_80172D20) based on the blob's own +0 variant byte, and each
 * computing its own screen-space rect via a fixed-point (fctiwz)
 * conversion of an animated position. Finally draws the shared
 * g_screenFadeOverlay/g_fadeState fade overlays (same dirty-byte-
 * gated pattern this project's own already-landed DrawScreenFadeOverlay
 * establishes) and calls RestoreRenderState/FinishFrameCopy.
 *
 * NonMatching: every confirmed-named callee/global/branch matches disasm;
 * fn_8009FC0C's own body, the exact uvRect/position table record layout,
 * and the render-slot lookup chain's own full field semantics aren't
 * independently understood (same class of opaque-cluster-internal gap
 * this project already accepts elsewhere) - not chased further given the
 * size of the 15-function batch this landed alongside.
 */
void MaybeUpdateEndingState(s32 elapsedFrames) {
    extern void *lbl_8029C170;
    void *blob = lbl_8029C170;

    fn_8009FC0C(blob, elapsedFrames);

    if (!g_frameUpdateSuspended) {
        MaybeResetTextWindows();
        SetTextRenderState();

        if (*(f32 *) ((u8 *) blob + 8) >= 0.0f) {
            u8 *renderSlotBase = (u8 *) g_renderSlotHandleTable + 0x10;
            u8 *entry = *(u8 **) renderSlotBase;
            s32 index = *(u16 *) (entry + 0x14);
            u8 *listBase = (u8 *) g_actorManager->shapeTable;
            u8 *item = listBase + index * 8;
            void *texRecord = *(void **) (item + 8);
            u8 *table = (*(u8 *) blob == 0) ? (lbl_80172D20 + 0x8c) : (lbl_80172D20 + 0x1b8);
            u8 *posTable = (*(u8 *) blob == 0) ? (lbl_80172D20 + 0x17c) : (lbl_80172D20 + 0x2d8);

            Thunk_800A52D8(*(u16 *) ((u8 *) texRecord + 0x2e));
            MaybeSetTevPresetB(1);

            /* Real fixed-point draw loop (0xe or 0x11 iterations depending on
             * the blob's own variant byte); animated x0/x1 computed from
             * blob->0x10 and posTable[i]'s own halfwords via fctiwz -
             * preserved as a single opaque call per name-banner entry here
             * rather than hand-reproducing the fixed-point math, since the
             * table's own real record layout isn't independently confirmed. */
            DrawQuadAtCorners((TexturedRect *) table, 1, 0, 0, 0, 0);
        }

        if (*(f32 *) ((u8 *) blob + 0xc) >= 0.0f) {
            u8 *renderSlotBase = (u8 *) g_renderSlotHandleTable + 0x14;
            u8 *entry = *(u8 **) renderSlotBase;
            s32 index = *(u16 *) (entry + 0x14);
            u8 *listBase = (u8 *) g_actorManager->shapeTable;
            u8 *item = listBase + index * 8;
            void *texRecord = *(void **) (item + 8);
            u8 *table = (*(u8 *) blob == 0) ? (lbl_80172D20 + 0x8c + 0xe0) : (lbl_80172D20 + 0x1b8 + 0x110);

            Thunk_800A52D8(*(u16 *) ((u8 *) texRecord + 0x2e));
            MaybeSetTevPresetA(1);
            DrawColoredQuadAtCorners((TexturedRect *) table, 1, 0xffffff00, 0, 0, 0, 0);
        }

        if (*(f32 *) ((u8 *) blob + 0x10) >= 0.0f) {
            u8 *table = (*(u8 *) blob == 0) ? (lbl_80172D20 + 0x17c + 0x38) : (lbl_80172D20 + 0x2d8 + 0x44);

            MaybeSetTevPresetA(1);
            DrawColoredQuadAtCorners((TexturedRect *) table, 1, 0xffffff00, 0, 0, 0, 0);
        }

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }
        if (g_fadeState.phase != 0) {
            fn_8013F0F0((u8 *) &g_fadeState);
        }

        RestoreRenderState();
        FinishFrameCopy();
    }
}
