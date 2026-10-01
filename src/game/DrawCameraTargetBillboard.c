#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawDebugHighlightRect.h"
#include "game/DrawModelNodes.h"
#include "game/RenderEngine.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SetChannelMtx.h"
#include "game/SharedConstants.h"
#include "game/TransformPoint.h"
#include "game/DrawCameraTargetBillboard.h"

/**
 * @note Address: 0x8000759C
 * @note Size: 0x164
 * @note Match: 100% (TRUE)
 *
 * Draws the camera-target actor (render slot 8) as a small billboard in the
 * corner of the screen once `ctx->0x2F4` has reached 0.1. It places the actor
 * in camera space, highlights its rect in the full viewport, then draws the
 * actor through a 96x96 corner viewport and restores the full one. The
 * champion mode's level draw has the same block inline.
 */
void DrawCameraTargetBillboard(void *ctx_, Scene *scene) {
    u8 *ctx = (u8 *) ctx_;
    Actor *target = g_renderSlotHandleTable[7];

    if (target != NULL && *(f32 *) (ctx + 0x2F4) >= lbl_8029C8C4) {
        ViewportRect savedViewport;
        AlignedMtx44 cameraMtx;
        AlignedMtx44 invCameraMtx;
        Vec offset;
        ViewportRect billboardViewport;

        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
        GetViewportRect(&savedViewport);
        GetChannelMtx(1, cameraMtx.m);
        InverseAffineMtx44(invCameraMtx.m, cameraMtx.m);

        offset.x = lbl_8029C8D8;
        offset.y = lbl_8029C8F0;
        offset.z = lbl_8029C8F4;
        TransformPoint(&offset, &offset, invCameraMtx.m);
        target->pos = offset;

        billboardViewport = savedViewport;
        billboardViewport.x = lbl_8029C8F8;
        billboardViewport.y = lbl_8029C8D8;
        billboardViewport.width = lbl_8029C8FC;
        billboardViewport.height = lbl_8029C8FC;

        DrawDebugHighlightRect(&savedViewport, scene->activeView, lbl_8029C8F8, lbl_8029C8D8,
                               lbl_8029C8F8 + lbl_8029C8FC, lbl_8029C8D8 + lbl_8029C8FC, scene->activeView->farZ);
        SetViewportRect(&billboardViewport, 0);
        DrawShapeNodeUnculled(scene->activeView, target, scene->shapeTable, NULL);
        SetViewportRect(&savedViewport, 0);
    }
}
