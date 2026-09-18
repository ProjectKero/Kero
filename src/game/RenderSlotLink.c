#include <dolphin/types.h>
#include <game/GameState.h>
#include "game/RenderSlot.h"

/**
 * @note Address: 0x80057150
 * @note Size: 0xC0
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8005435C_text.s).
 * Same ctx+0x74 render-slot pattern as MaybeConfigureRenderSlot/
 * MaybeInitRenderSlotMotion (see include/game/RenderSlot.h). Links the
 * slot to `link` (arg1, may be NULL): stores it at +0x1C, clears 2 flag
 * bits (0x20000040) on a sub-object at +0x20, sets the slot's own scale
 * (motionSync[0], +0x48) and a "linked" byte (+0x2E). If `link` is
 * non-NULL, copies 3 floats (its own +0x38/+0x3C/+0x40) into BOTH of 2
 * sibling sub-objects (+0x20 and +0x24). Separately, if the current level
 * has a target object (g_levelData+0x294), copies that object's own
 * +0x38/+0x3C/+0x40 into the slot's motionSync[1..3] (+0x4C/+0x50/+0x54).
 * True 100% - every pointer field is re-read fresh before each individual
 * use rather than cached in a local (confirmed necessary: caching into
 * named locals regressed the match to 74.7%, retail really does reload
 * +0x20/+0x24/g_levelData/+0x294 before every single store).
 */
void MaybeLinkRenderSlot(void *ctx, void *link, f32 scale) {
    RenderSlot *slot = *(RenderSlot **) ((u8 *) ctx + 0x74);
    u8 *sub;

    slot->link = link;
    sub = (u8 *) slot->sub1;
    *(s32 *) (sub + 0x10) &= 0xDFFFFFBF;
    slot->motionSync[0] = scale;
    slot->linked = 1;

    if (link != NULL) {
        *(f32 *) ((u8 *) slot->sub1 + 0x38) = *(f32 *) ((u8 *) link + 0x38);
        *(f32 *) ((u8 *) slot->sub1 + 0x3C) = *(f32 *) ((u8 *) link + 0x3C);
        *(f32 *) ((u8 *) slot->sub1 + 0x40) = *(f32 *) ((u8 *) link + 0x40);
        *(f32 *) ((u8 *) slot->sub2 + 0x38) = *(f32 *) ((u8 *) link + 0x38);
        *(f32 *) ((u8 *) slot->sub2 + 0x3C) = *(f32 *) ((u8 *) link + 0x3C);
        *(f32 *) ((u8 *) slot->sub2 + 0x40) = *(f32 *) ((u8 *) link + 0x40);
    }

    if (g_levelData != NULL) {
        if (*(u8 **) ((u8 *) g_levelData + 0x294) != NULL) {
            slot->motionSync[1] = *(f32 *) (*(u8 **) ((u8 *) g_levelData + 0x294) + 0x38);
            slot->motionSync[2] = *(f32 *) (*(u8 **) ((u8 *) g_levelData + 0x294) + 0x3C);
            slot->motionSync[3] = *(f32 *) (*(u8 **) ((u8 *) g_levelData + 0x294) + 0x40);
        }
    }
}
