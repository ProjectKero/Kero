#include <dolphin/types.h>
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"
#include "game/fn_8013340C.h"
#include "game/fn_8013689C.h"


/**
 * @note Address: 0x80039578
 * @note Size: 0x20C
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly
 * once given the real SetChannelParams/MaybeSetSlotOption/
 * SetRenderOption signatures already confirmed in
 * MaybeSetActorTexturedBlendState, game/SetActorTexturedBlendState.c -
 * this function shares that one's exact opening
 * (fn_8013340C/SetRenderOption(0x89,0)) and closing
 * (SetRenderOption 0x1B/0x13/0x14/0xE/0xF/0x19/0x18) shape, but
 * branches on ctx+0xA between 2 bodies instead of always taking the
 * "textured" one: if ctx+0xA is 0, binds the real text texture id at
 * ctx+8 and installs a single channel-param call; otherwise unbinds
 * (BindTextTexture(-1)), does the same texture-id fixup + TEV/
 * texcoordgen/8-slot-option setup as the actor version but with 2
 * channel-param calls (channels 0 and 2) instead of 1. Only 2 direct
 * `bl` callers found (0x80038564, 0x80039224), neither yet identified.
 */
s32 MaybeSetMessageBlendState(void *ctx) {
    s32 tmp;

    fn_8013340C(0x1C, &tmp);
    if (tmp != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);

    if (*(u16 *) ((u8 *) ctx + 0xA) == 0) {
        BindTextTexture(*(u16 *) ((u8 *) ctx + 8));
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
    } else {
        BindTextTexture(-1);

        if ((u32) (*(s32 *) ((u8 *) ctx + 4) + 0x10000) == 0xFFFF) {
            fn_8013689C(ctx, *(u16 *) ((u8 *) ctx + 8));
        }

        fn_80130614(0, *(s32 *) ((u8 *) ctx + 4));
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 0, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 7);
        MaybeSetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
        MaybeSetSlotOption(0, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, 0);
        MaybeSetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 5);
        MaybeSetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
        MaybeSetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_APREV, 0);
        MaybeSetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
        MaybeSetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    }

    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (*(u16 *) ((u8 *) ctx + 0x18) >> 0xD) & 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);

    return tmp;
}
