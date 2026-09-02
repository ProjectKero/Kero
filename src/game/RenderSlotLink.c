#include <dolphin/types.h>
#include <game/GameState.h>

/**
 * @note Address: 0x80057150
 * @note Size: 0xC0
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8005435C_text.s).
 * Same ctx+0x74 render-slot pattern as MaybeConfigureRenderSlot/
 * MaybeInitRenderSlotMotion. Links the slot to `link` (arg1, may be NULL):
 * stores it at +0x1C, clears 2 flag bits (0x20000040) on a sub-object at
 * +0x20, sets the slot's own scale (+0x48) and a "linked" byte (+0x2E).
 * If `link` is non-NULL, copies 3 floats (its own +0x38/+0x3C/+0x40) into
 * BOTH of 2 sibling sub-objects (+0x20 and +0x24). Separately, if the
 * current level has a target object (g_levelData+0x294), copies that
 * object's own +0x38/+0x3C/+0x40 into the slot's +0x4C/+0x50/+0x54. True
 * 100% - every pointer field is re-read fresh before each individual use
 * rather than cached in a local (confirmed necessary: caching into named
 * locals regressed the match to 74.7%, retail really does reload +0x20/
 * +0x24/g_levelData/+0x294 before every single store).
 */
void MaybeLinkRenderSlot(void *ctx, void *link, f32 scale) {
    u8 *slot = *(u8 **) ((u8 *) ctx + 0x74);
    u8 *sub;

    *(void **) (slot + 0x1C) = link;
    sub = *(u8 **) (slot + 0x20);
    *(s32 *) (sub + 0x10) &= 0xDFFFFFBF;
    *(f32 *) (slot + 0x48) = scale;
    *(s8 *) (slot + 0x2E) = 1;

    if (link != NULL) {
        *(f32 *) (*(u8 **) (slot + 0x20) + 0x38) = *(f32 *) ((u8 *) link + 0x38);
        *(f32 *) (*(u8 **) (slot + 0x20) + 0x3C) = *(f32 *) ((u8 *) link + 0x3C);
        *(f32 *) (*(u8 **) (slot + 0x20) + 0x40) = *(f32 *) ((u8 *) link + 0x40);
        *(f32 *) (*(u8 **) (slot + 0x24) + 0x38) = *(f32 *) ((u8 *) link + 0x38);
        *(f32 *) (*(u8 **) (slot + 0x24) + 0x3C) = *(f32 *) ((u8 *) link + 0x3C);
        *(f32 *) (*(u8 **) (slot + 0x24) + 0x40) = *(f32 *) ((u8 *) link + 0x40);
    }

    if (g_levelData != NULL) {
        if (*(u8 **) ((u8 *) g_levelData + 0x294) != NULL) {
            *(f32 *) (slot + 0x4C) = *(f32 *) (*(u8 **) ((u8 *) g_levelData + 0x294) + 0x38);
            *(f32 *) (slot + 0x50) = *(f32 *) (*(u8 **) ((u8 *) g_levelData + 0x294) + 0x3C);
            *(f32 *) (slot + 0x54) = *(f32 *) (*(u8 **) ((u8 *) g_levelData + 0x294) + 0x40);
        }
    }
}
