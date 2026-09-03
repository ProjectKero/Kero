#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/GetMessageTexCacheSlot.h"
#include "game/UIMessageUpdate.h"

extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x8002900C
 * @note Size: 0x50
 *
 * Looks up a message-texture-cache slot via GetMessageTexCacheSlot
 * (the same lbl_8029A810+0x1168 base game/BindTextRenderState.c and
 * game/FlushMessageTextureCacheEntry.c use) keyed by `list[-1]`,
 * stores the resulting slot pointer into `list[-2]`'s (the actor)
 * extra-data buffer (+0x74)'s own first word, and sets bit 0x200 in
 * that buffer's +6 flags field - same extra-data-buffer convention as
 * game/ForwardExtraDataClearFlags0x6.c. TRUE 100% match, confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_8002900C_text.s).
 */
void OpSetActorMessageTexCacheSlot(void *owner, void *list) {
    void *actor = ARG(void *, 2);
    s32 index = ARG(s32, 1);
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    *(void **) extraData = GetMessageTexCacheSlot(((RenderState *) lbl_8029A810)->messageTexCacheBase, index);
    *(u16 *) ((u8 *) extraData + 6) |= 0x200;
}
