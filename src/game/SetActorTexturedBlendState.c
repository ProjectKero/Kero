#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/game.h"
#include "game/SetSlotOption.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"
#include "game/ResolveTaskManagerTexture.h"
#include "game/fn_800ABD74.h"
#include "game/RenderPipelineState.h"


/**
 * @note Address: 0x800ABC10
 * @note Size: 0x164
 * @note Match: 100.00% (fuzzy)
 *
 * A per-object "set up textured/blended drawing" helper, called from 7
 * real, still-unclaimed sites project-wide - the object-rendering sibling
 * of game/SetTexturedBlendState.c's own shared UI-drawing helper (same
 * render-option/TEV-preset shape, different call sites and an extra
 * per-object texture-id fixup this one doesn't have). `ctx+4` is a
 * texture-id-like field: if it's exactly -1 (unbound), calls
 * ResolveTaskManagerTexture(ctx, ctx's own +8 field) first, presumably to resolve/assign
 * a real texture ID before binding. Always then calls BindTextTexture(-1)
 * (unbinds any previously-bound message texture), SetTexObjByIndex(0, ctx+4)
 * (purpose not confirmed - takes the same texture-id field), 2
 * channel-param calls, a TEV/texcoordgen setup identical in shape to
 * SetTexturedBlendState's own tail, then 3 SetRenderOption/
 * SetSlotOption preset installs and a run of further SetRenderOption
 * calls (codes 0x1B/0x13/0x14/0xE/0xF/0x19/0x18 - the 0xE case reads a bit
 * out of ctx's own +0x18 field). `GetRenderOption(0x1C, &tmp)` at the top
 * looks like a "read the current value of RenderOptionCode 0x1C" query
 * (conditionally resets it to 0 if nonzero) - not independently confirmed.
 */
s32 SetActorTexturedBlendState(void *ctx) {
    s32 tmp;

    GetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, &tmp);
    if (tmp != 0) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    }
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);

    if ((u32) (*(s32 *) ((u8 *) ctx + 4) + 0x10000) == 0xFFFF) {
        ResolveTaskManagerTexture(ctx, *(u16 *) ((u8 *) ctx + 8));
    }

    BindTextTexture(-1);
    SetTexObjByIndex(0, *(s32 *) ((u8 *) ctx + 4));
    SetChannelParams(0, 0xF, 0, 0, 0, 1);
    SetChannelParams(2, 0xF, 0, 0, 0, 1);
    DisableTexCoordGen(0, 0, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 5);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (*(u16 *) ((u8 *) ctx + 0x18) >> 0xD) & 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP0, 4);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);

    return tmp;
}

/**
 * @note Address: 0x800ABD74
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * Resets a channel matrix (arg2) to identity, clears channel slot 0 via
 * SetChannelMtx, calls GetChannelMtx(1, arg2), then sets 3 consecutive f32
 * fields (+0x30/+0x34/+0x38) to the same constant (kChannelMtxFieldZero, real
 * value 0.0f) before calling TransposeMtx44InPlace(arg2). A single local `val`,
 * assigned once right after the 3 calls and reused for all 3 stores, matches
 * retail's real codegen - 3 separate per-field reloads would not. Real
 * struct/field names and arg0/arg1 (both unused - only arg2 is ever
 * physically read, in r5) unconfirmed.
 */
M2C_UNK Mtx44Identity(void *);                      /* extern */
M2C_UNK SetChannelMtx(M2C_UNK, void *);             /* extern */
M2C_UNK GetChannelMtx(M2C_UNK, void *);               /* extern */
M2C_UNK TransposeMtx44InPlace(void *);                        /* extern */
extern const f32 kChannelMtxFieldZero;

void fn_800ABD74(void *arg0, void *arg1, void *arg2) {
    f32 val;

    Mtx44Identity(arg2);
    SetChannelMtx(0, arg2);
    GetChannelMtx(1, arg2);
    val = kChannelMtxFieldZero;
    M2C_FIELD(arg2, f32 *, 0x30) = val;
    M2C_FIELD(arg2, f32 *, 0x34) = val;
    M2C_FIELD(arg2, f32 *, 0x38) = val;
    TransposeMtx44InPlace(arg2);
}
