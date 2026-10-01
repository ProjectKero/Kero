#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/CollisionNode.h"
#include "game/CurveKey.h"
#include "game/Mtx44Identity.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SetActorTexturedBlendState.h"
#include "game/SetChannelMtx.h"
#include "game/SharedConstants.h"
#include "game/fn_8004FC60.h"
#include "game/fn_800AB738.h"
#include "game/sweep_data/fn_8004FA60.h"

extern u8 lbl_8016A5F8[0x130]; /* five packed curves of 3, 4, 2, 4 and 2 keys, 0x14 bytes per key */
extern const f32 kPointTwo;
extern const f32 lbl_8029D860;
extern const f32 lbl_8029D864;
extern const f32 lbl_8029D88C;
extern const f32 lbl_8029D8B4;
extern const f32 lbl_8029D8B8;
extern const f32 lbl_8029D8BC;
extern const f32 lbl_8029D8C0;
extern const f32 lbl_8029D8C4;

/**
 * @note Address: 0x8004FA60
 * @note Size: 0x200
 * @note Match: 88.32% (fuzzy)
 *
 * The draw handler of a particle item that fades out over its last
 * moments: while the item's timer (+0x44) is positive, it takes the elapsed
 * share of the fade, puts an identity matrix at the item's position,
 * switches to the textured blend state and draws two glow layers
 * (fn_8004FC60) whose sizes and tints follow the packed curves in
 * lbl_8016A5F8. Items with a count in +0x38 go on to fn_800AB738. When it
 * changed the render state it puts fog, depth writes, blending and lighting
 * back. Real item struct names are unconfirmed - kept as raw offsets.
 *
 * NonMatching: register numbering and scheduling of the curve results (retail
 * keeps them in f30/f31 in a different order and reloads the shared
 * constants).
 */
void fn_8004FA60(SceneView *view, CollisionNode *node, void *item) {
    u8 *itemBytes = (u8 *) item;
    AlignedMtx44 mtx;
    u8 *curves = lbl_8016A5F8;
    f32 fade;
    f32 curve;
    f32 sizeA;
    f32 sizeB;
    f32 widthLo;
    s32 drawn = 0;
    s32 blend = 0;

    if (*(f32 *) (itemBytes + 0x44) > lbl_8029D858) {
        fade = lbl_8029D88C * (lbl_8029D8B4 - *(f32 *) (itemBytes + 0x44));
        Mtx44Identity(mtx.m);
        mtx.m[3][0] = *(f32 *) (itemBytes + 0x88);
        mtx.m[3][1] = *(f32 *) (itemBytes + 0x8C);
        mtx.m[3][2] = *(f32 *) (itemBytes + 0x90);
        SetChannelMtx(0, mtx.m);
        blend = SetActorTexturedBlendState(item);
        drawn = 1;
        curve = EvaluatePackedCurve((PackedCurveKey *) curves, 3, fade);
        fn_8004FC60(0x21, -0x100, lbl_8029D864, lbl_8029D864, lbl_8029D860 * curve,
                    EvaluatePackedCurve((PackedCurveKey *) (curves + 0x3C), 4, fade));
        sizeB = EvaluatePackedCurve((PackedCurveKey *) (curves + 0x8C), 2, fade);
        widthLo = EvaluatePackedCurve((PackedCurveKey *) (curves + 0x104), 2, fade);
        if (fade < lbl_8029D860) {
            sizeA = lbl_8029D8B8;
        } else {
            curve = EvaluatePackedCurve((PackedCurveKey *) (curves + 0xB4), 4, fade);
            sizeB = lbl_8029D8C0 * curve + lbl_8029D8BC;
            sizeA = lbl_8029D8C4 * curve + lbl_8029D8B8;
        }
        fn_8004FC60(0x20, -0x100, lbl_8029D860 * sizeA, kPointTwo, lbl_8029D860 * sizeB, widthLo);
    }
    if (*(s32 *) (itemBytes + 0x38) > 0) {
        fn_800AB738(view, node, item);
        return;
    }
    if (drawn) {
        if (blend) {
            SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1);
        }
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
    }
}
