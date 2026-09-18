#include <dolphin/types.h>
#include "game/AllocExtraBuffer.h"
#include "game/PoolNodeList.h"
#include "game/fn_8012C428.h"
#include "game/SwitchAnimChannel.h"
#include "game/ActorManager.h"
#include "game/RenderSlotExtraData.h"

extern const f32 kRenderSlotDefaultScale;

/**
 * @note Address: 0x800B1D88
 * @note Size: 0xB8
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_800AE6E0_text.s).
 * Initializes `ctx`'s own +0x14/+0x16 fields, registers it via
 * LinkPoolNode(g_actorManager->poolNodeListHead, ctx), then allocates a
 * RenderSlotExtraData (game/RenderSlotExtraData.h) via
 * AllocExtraBuffer(ctx, 0x180, 0) and fills in its 5 confirmed fields:
 * a default scale (kRenderSlotDefaultScale, cached in a local so
 * retail's single load is reused for both scale/scaleMirror), a
 * sentinel (-1), the `link` argument, 2 fields copied from `link`'s
 * own +0x58/+0x5A, and (only if `link` is non-NULL) a computed value
 * from fn_8012C428(link). Finishes with SwitchAnimChannel(ctx, 0).
 */
void InitRenderSlotFromTemplate(void *ctx, void *link) {
    RenderSlotExtraData *extraData;
    f32 scale;

    *(s16 *) ((u8 *) ctx + 0x14) = 0;
    *(s8 *) ((u8 *) ctx + 0x16) = 4;
    LinkPoolNode(g_actorManager->poolNodeListHead, ctx);

    extraData = (RenderSlotExtraData *) AllocExtraBuffer(ctx, 0x180, 0);
    scale = kRenderSlotDefaultScale;
    extraData->scale = scale;
    extraData->sentinel = -1;
    extraData->scaleMirror = scale;
    extraData->link = link;
    extraData->unkE0 = *(u16 *) ((u8 *) link + 0x58);
    extraData->unkE2 = *(u16 *) ((u8 *) link + 0x5A);
    if (link != NULL) {
        extraData->unkDC = fn_8012C428(link);
    }
    SwitchAnimChannel(ctx, 0);
}
