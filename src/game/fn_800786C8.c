#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/BuildRotationMatrices.h"
#include "game/CollisionNode.h"
#include "game/DrawShapePrimitive.h"
#include "game/RenderPipelineState.h"
#include "game/RotateVectors.h"
#include "game/SetChannelMtx.h"
#include "game/UnitAxes.h"
#include "game/sweep_data/fn_800786C8.h"

extern const f32 lbl_8029E2D8;
extern const f32 lbl_8029E2DC;
extern const f32 lbl_8029E2E0;

/**
 * @note Address: 0x800786C8
 * @note Size: 0x16C
 * @note Match: 97.66% (fuzzy)
 *
 * Draw callback of a node whose extra data holds two spin angles (+0x1C,
 * +0x20) and a draw counter (+0x25, cleared here). Sets the node's scale
 * and then draws its shape twice per pass, over two passes: first turned by
 * the first angle, then turned by the second and shrunk in X and Y. The first
 * pass culls back faces and writes depth; the second culls the other side and
 * leaves depth alone. Real struct names are unconfirmed - kept as raw
 * offsets.
 *
 * NonMatching: scheduling only - retail loads the cull-mode option id (0x16)
 * before choosing the mode value.
 */
void fn_800786C8(CollisionNode *node, void *item) {
    s32 pass;
    u8 *extra = (u8 *) ((Actor *) node)->extraData;
    AlignedMtx44 mtx;
    f32 shrink;
    u32 cull;

    extra[0x25] = 0;
    node->scale.x = lbl_8029E2D8;
    shrink = lbl_8029E2E0;
    node->scale.y = lbl_8029E2DC;
    node->scale.z = lbl_8029E2D8;
    for (pass = 0; pass < 2; pass++) {
        cull = 2;
        if (pass == 0) {
            cull = 1;
        }
        SetRenderOption(RENDER_OPTION_CULL_MODE, cull);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, pass != 0);
        RotYToMtx44(mtx.m, *(f32 *) (extra + 0x1C));
        RotateVectors(mtx.m, &node->basisRow0, g_unitAxes, 3);
        BuildNodeLocalToWorldMtx(mtx.m, node);
        SetChannelMtx(0, mtx.m);
        DrawShapePrimitive(node, item);
        extra[0x25]++;
        RotYToMtx44(mtx.m, *(f32 *) (extra + 0x20));
        node->scale.x = node->scale.x * shrink;
        node->scale.y = node->scale.y * shrink;
        RotateVectors(mtx.m, &node->basisRow0, g_unitAxes, 3);
        BuildNodeLocalToWorldMtx(mtx.m, node);
        SetChannelMtx(0, mtx.m);
        DrawShapePrimitive(node, item);
        extra[0x25]++;
    }
}
