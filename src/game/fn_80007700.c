#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/GameState.h>
#include "game/Mtx44Identity.h"
#include "game/SetChannelMtx.h"
#include "game/TevStageSetters.h"
#include "game/AlignedMtx44.h"
#include "game/RenderPipelineState.h"


/* shared message/UI GX-render-state-cache blob - see MessageChannelParams.c
 * (SetChannelParams) and kero_message_channel_params memory. */

/**
 * @note Address: 0x80007700
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
 *
 * Builds an identity matrix, overwrites its [2][0] element with a float read
 * from g_levelData+0x860C, and installs it as channel 6's matrix via
 * SetChannelMtx. Sets bit 0x1 of g_renderState's own +0x6EB byte (part of the
 * shared message/UI GX-state blob, field not otherwise documented). Sets
 * texcoord-gen slot 0 to value 0x1E via SetTexCoordGenValue. Always returns
 * 1. Real field names beyond the confirmed offsets are unconfirmed.
 */
s32 fn_80007700(void) {
    AlignedMtx44 mtx;

    Mtx44Identity(mtx.m);
    mtx.m[2][0] = *(f32 *) ((u8 *) g_levelData + 0x860C);
    SetChannelMtx(6, mtx.m);

    ((u8 *) &g_renderState)[0x6EB] = ((u8 *) &g_renderState)[0x6EB] | 1;
    SetTexCoordGenValue(0, 0x1E);

    return 1;
}
