#include <dolphin/types.h>
#include "game/AllocExtraBuffer.h"
#include "game/PoolNodeList.h"
#include "game/fn_8012C428.h"
#include "game/fn_8012C2B0.h"
#include "game/ActorManager.h"

extern ActorManager *g_actorManager;
extern const f32 kRenderSlotDefaultScale;

/**
 * @note Address: 0x800B1D88
 * @note Size: 0xB8
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_800AE6E0_text.s).
 * Initializes `ctx`'s own +0x14/+0x16 fields, registers it via
 * LinkPoolNode(g_actorManager->poolNodeListHead, ctx), then allocates a
 * 0x180-byte object
 * via AllocExtraBuffer(ctx, 0x180, 0) and fills it in: a default scale
 * (+0x18/+0xC4 from kRenderSlotDefaultScale), a sentinel (-1) at +0xC0, the `link`
 * argument stored at +0xD0, 2 fields copied from `link`'s own +0x58/+0x5A
 * into +0xE0/+0xE2, and (only if `link` is non-NULL) a computed value from
 * fn_8012C428(link) at +0xDC. Finishes with fn_8012C2B0(ctx, 0). True
 * 100% - the +0x18/+0xC4 constant needed caching in a local (`scale`) to
 * match retail's single load reused for both fields, unlike the "always
 * re-fetch a nested pointer field" tell elsewhere in this project - this
 * is a plain scalar global, a different case (see kero_dont_cache_pointer
 * _fields memory).
 */
void MaybeInitRenderSlotFromTemplate(void *ctx, void *link) {
    void *obj;
    f32 scale;

    *(s16 *) ((u8 *) ctx + 0x14) = 0;
    *(s8 *) ((u8 *) ctx + 0x16) = 4;
    LinkPoolNode(g_actorManager->poolNodeListHead, ctx);

    obj = AllocExtraBuffer(ctx, 0x180, 0);
    scale = kRenderSlotDefaultScale;
    *(f32 *) ((u8 *) obj + 0x18) = scale;
    *(s32 *) ((u8 *) obj + 0xC0) = -1;
    *(f32 *) ((u8 *) obj + 0xC4) = scale;
    *(void **) ((u8 *) obj + 0xD0) = link;
    *(u16 *) ((u8 *) obj + 0xE0) = *(u16 *) ((u8 *) link + 0x58);
    *(u16 *) ((u8 *) obj + 0xE2) = *(u16 *) ((u8 *) link + 0x5A);
    if (link != NULL) {
        *(s32 *) ((u8 *) obj + 0xDC) = fn_8012C428(link);
    }
    fn_8012C2B0(ctx, 0);
}
