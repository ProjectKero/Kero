#include <dolphin/types.h>
#include "game/game.h"
#include "game/GetMessageTexCacheSlot.h"

/* Same shared 0x1420-byte blob as MaybeSetChannelParams, see
 * game/MessageChannelParams.c's own comment. Deliberately NOT modeled as
 * one real struct: confirmed field offsets are scattered and sparse
 * relative to the blob's own size, and are independently touched by 12+
 * files (this one, game/MessageChannelParams.c, DrawEngineFlush.c,
 * DrawItemListSetup.c, FlushMessageTextureCacheEntry.c,
 * SetMessageChannelField0x1168.c/0x116C.c, LanguageSelectMenuDraw.c,
 * RenderEngine.c, UIMessageUpdate.c, InitCounterState.c,
 * BindTextRenderState.c) - a real shared struct would need a project-wide
 * multi-file retrofit (each already-landed touching file re-verified via
 * raw_bytes_match) to be safe, not a single-file change. Confirmed
 * offsets so far, for that future pass: +0x4D8+chan*0xD (13-byte
 * per-channel record, see MaybeSetChannelParams), +0x6B0 (u32 "changed"
 * flags), +0x1040 (u8 indirect-stage bitmask, also read by
 * DrawEngineFlush.c), +0x1168/+0x116C (s32 fields with their own
 * standalone setters), +0x1CE (u16 cached texture id, this function's own
 * `cachedId`), +0x1D0 (void* "active draw item list" pointer, also
 * checked by DrawEngineFlush.c/LanguageSelectMenuDraw.c), +0x70C/+0x70D
 * (a byte pair shuffled the same way here and in DrawEngineFlush.c/
 * DrawItemListSetup.c). */
extern u8 lbl_8029A810[0x1420];

/* real body at 0x8012D54C - see game/GetMessageTexCacheSlot.c (TRUE
 * 100% match): returns base + index*0x24 + 0x14. */

/* real body at 0x80130930 (game/DrawItemListSetup.c) - already landed
 * there under this same real address/name with a confirmed 2-arg
 * signature (u8 *base, DrawItemList *list). This call site's own real
 * 2nd argument is the just-computed GetMessageTexCacheSlot result
 * (still live in r4, never overwritten before the call) - NOT a real
 * DrawItemList, just a dead-register-shaped reuse of whatever value
 * happened to be sitting there; reproduced verbatim since that's
 * genuinely what retail passes. */
extern void fn_80130930(u8 *base, void *list);

void BindTextTexture(s32 texId) {
    u8* blob = lbl_8029A810;
    u16* cachedId = (u16*) (blob + 0x1CE);

    if (*cachedId == texId) {
        return;
    }

    if (texId < 0) {
        *cachedId = (u16) -1;
        *(u32*) (blob + 0x1D0) = 0;

        MaybeSetSlotOption(0, 1, 4);
        MaybeSetSlotOption(0, 4, 4);
        MaybeSetSlotOption(0, 0x1C, 1);
        MaybeSetSlotOption(0, 0xD, 0);
        MaybeSetSlotOption(0, 0xE, 0);
        MaybeSetSlotOption(0, 0xB, 0);
        MaybeSetSlotOption(0, 0x18, 0);
        MaybeSetSlotOption(0, 0x10, 1);
        MaybeSetSlotOption(0, 0x11, 1);
        MaybeSetSlotOption(1, 1, 1);
        MaybeSetSlotOption(1, 4, 1);

        if (lbl_8029A810[0x70D] != 0) {
            lbl_8029A810[0x70C] = lbl_8029A810[0x70D];
            lbl_8029A810[0x70D] = 0;
        }
        lbl_8029A810[0x1040] = 0;
    } else {
        void *slot;

        *cachedId = (u16) texId;
        slot = GetMessageTexCacheSlot(*(void**) (blob + 0x1168), texId);
        *(void**) (blob + 0x1D0) = slot;
        if (slot != NULL) {
            fn_80130930(blob, slot);
        }
    }
}
