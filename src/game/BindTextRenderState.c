#include <dolphin/types.h>
#include "game/Message.h"
#include "game/MessageChannelParams.h"

extern void MaybeSetTevStageParam(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

/* Shared render/message-channel state blob, see game/UIMessageUpdate.c's own
 * comment on g_renderState (the same object under a different alias) and
 * game/RenderEngine.c/game/MessageChannelParams.c for other sub-regions.
 * This function reads a still-unnamed field at +0x1168, just past this
 * project's currently-modeled RenderState struct. */
extern u8 lbl_8029A810[0x1420];

/* Pointer-valued global (loaded directly via sda21, not address-of) -
 * likely the "current font/message context" the language-select and
 * message-box text paths share; field +0x1C is a cached texture ID, read
 * here and also by BindTextTexture's other real callers. Real type/size
 * unconfirmed beyond this one field. */
extern u8 *lbl_8029C890;

extern void *fn_8012D54C(s32 a, s32 b);

/**
 * @note Address: 0x8009A8D8
 * @note Size: 0xD0
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8009A59C_text.s).
 * The text-specific render-state prep called right before DrawText in
 * MaybeDrawLanguageSelectMenu: looks up a cache slot via fn_8012D54C (given
 * the render-state's +0x1168 field and the active text context's texture
 * ID) and invalidates it (-1), then configures 3 Tev stages and re-binds
 * the active text texture. The Tev values here match game/Message.c's own
 * text-setup block exactly - MaybeDrawLanguageSelectMenu's own inline Tev
 * setup (for its background quads) legitimately differs, since it's a
 * separate draw pass, not the same setup with a bug (see that file's own
 * comment on fn_80099D54/this function). Not independently byte-diffed
 * against retail yet.
 */
void MaybeBindTextRenderState(void) {
    u8 *ctx = lbl_8029C890;
    s32 *slot = (s32 *) fn_8012D54C(*(s32 *) (lbl_8029A810 + 0x1168), *(s32 *) (ctx + 0x1C));

    *slot = -1;

    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeSetTevStageParam(0, 0xB, 1, 0, 1, 0);

    BindTextTexture(*(s32 *) (ctx + 0x1C));

    MaybeSetChannelParams(0, 9, 0, 1);
    MaybeSetChannelParams(2, 9, 0, 1);
}
