#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/DrawPlayerMarkerBillboard.h"
#include "game/GameState.h"
#include "game/Actor.h"
#include "game/TransposeMtx44InPlace.h"
#include "game/SetChannelMtx.h"
#include "game/game.h"
#include "game/SetSlotOption.h"
#include "game/RenderPipelineState.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"
#include "game/Message.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/AlignedMtx44.h"
#include "game/AllocParticleTask.h"
#include "game/AllocTask.h"
#include "game/ParticleEffectPresets.h"
#include "game/ParticleTask.h"

/* Same 0x18 record shape as FloatUvRect: 4 f32 screen-space corners +
 * 8 trailing bytes that DrawFloatUvRectQuad reads as s16 UV halfwords
 * (the defining TU, game/sweep_data/sweep_data_8016A5F8.c, still keeps
 * them opaque bytes - its initializer values are implausible as f32s,
 * consistent with s16 UVs). */

/* One particle effect preset: its tick, the configure hook run on the new
 * task, and the task's userData. */
typedef struct ParticleTaskKind {
    void (*configure)(void *task);
    s32 (*tick)(void *task, f32 dt);
    s32 userData;
} ParticleTaskKind;

/* FloatUvRect[5]: real ARRAY SHAPE recovered via
 * a fresh full-.text accessor search at the CALLER, DrawPlayerMarkerBillboard (two sites,
 * 0x80088198+0x11C and +0x134): `mulli r4,r0,0x18` (24-byte stride,
 * confirmed - not guessed) computes `base + index*0x18` before calling the
 * landed DrawFloatUvRectQuad(record, depth); 0x78/0x18 = 5 records
 * exactly. The first 16 bytes of each record read as 4 consistent f32
 * screen-space corners (records 1-4 share IDENTICAL values, only record 0
 * differs); the trailing 8 bytes are the 4 s16 texture-UV corners
 * DrawFloatUvRectQuad feeds GXTexCoord2s16 (they read as implausible
 * denormal floats as f32 - consistent with s16 halfwords, values 0x1800-0x4000.
 * Same 0x18 shape as the caller's own extern (game/DrawPlayerMarkerBillboard.c). */
FloatUvRect g_playerMarkerUvRects[5] = {
    { -0.5f, 1.0f, 0.5f, 0.0f, { 0x2200, 0x0000, 0x3200, 0x4000 } },
    { -0.03125f, 0.71875f, 0.34375f, 0.34375f, { 0x3200, 0x0000, 0x3800, 0x1800 } },
    { -0.03125f, 0.71875f, 0.34375f, 0.34375f, { 0x3800, 0x0000, 0x3E00, 0x1800 } },
    { -0.03125f, 0.71875f, 0.34375f, 0.34375f, { 0x3200, 0x1800, 0x3800, 0x3000 } },
    { -0.03125f, 0.71875f, 0.34375f, 0.34375f, { 0x3800, 0x1800, 0x3E00, 0x3000 } },
};

/* The particle effect presets, by AllocParticleTask kind. */
ParticleTaskKind g_particleTaskKinds[10] = {
    { ConfigureRandomHeadingEffectB, TickRandomHeadingPresetB, 0 },
    { ConfigureRandomHeadingEffect, TickRandomHeadingPreset, 0 },
    { ConfigureInwardHalfScatterEffect, TickInwardHalfScatterPreset, 0 },
    { ConfigureOutwardScatterEffect, TickOutwardScatterPreset, 0 },
    { ConfigureInwardScatterEffect, TickInwardScatterPreset, 0 },
    { ConfigurePlayerChaseEffect, TickPlayerChasePreset, 0 },
    { ConfigureScatterEffect128Copy, TickScatterPresetCopy, 0 },
    { ConfigureScatterEffect128, TickScatterPreset, 0 },
    { ConfigureScatterEffect32Copy, TickScatterPresetCopy, 0 },
    { ConfigureScatterEffect32, TickScatterPreset, 0 },
};

/**
 * @note Address: 0x80088198
 * @note Size: 0x168
 * @note Match: 100.00% (fuzzy)
 *
 * Called from LevelStateUpdate.c's own per-other-player visibility loop
 * as `DrawPlayerMarkerBillboard(ctx, player->field0x24, j)` - once per OTHER
 * active/visible player whose actor object has its own +0x10 bit 0x40
 * set.
 *
 * Builds a channel matrix (`GetChannelMtx(1, mtx)`/`TransposeMtx44InPlace(mtx)`):
 * row 3 (mtx[3][0..2]) is set to `0.0f` before `TransposeMtx44InPlace`,
 * then OVERWRITTEN with `actorObj`'s own +0x38/+0x3C/+0x40 float triple
 * (a Vec3, almost certainly that player's position) afterward - i.e.
 * the matrix's translation row ends up holding the target player's
 * real position. Binds a text-cache texture from `ctx+0x4CC`, sets up
 * a fixed additive-blend 1-stage TEV state, then calls the landed
 * `DrawFloatUvRectQuad` twice against `g_playerMarkerUvRects`'s own
 * 5-entry, 0x18-stride record array - once at index 0 unconditionally,
 * once at index `playerIndex+1` (this function's own 3rd arg) - both
 * times passing the same `0.0f` value as the 2nd (f32)
 * argument. Reading this as "draw an other-player indicator/marker
 * quad positioned at that player, using a per-player-slot styling
 * record" is the leading guess, not confirmed, so the fn_ name is
 * kept.
 */
void DrawPlayerMarkerBillboard(LevelData *level, Actor *actor, s32 playerIndex) {
    AlignedMtx44 mtx;

    GetChannelMtx(1, mtx.m);
    mtx.m[3][0] = 0.0f;
    mtx.m[3][1] = 0.0f;
    mtx.m[3][2] = 0.0f;
    TransposeMtx44InPlace(mtx.m);
    mtx.m[3][0] = actor->pos.x;
    mtx.m[3][1] = actor->pos.y;
    mtx.m[3][2] = actor->pos.z;
    SetChannelMtx(0, mtx.m);

    BindTextTexture(level->textures[5].boundIndex);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4U);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5U);
    SetTevOrder(0, 0, 0, 0xFF);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();

    DrawFloatUvRectQuad(&g_playerMarkerUvRects[0], 0.0f);
    DrawFloatUvRectQuad(&g_playerMarkerUvRects[playerIndex + 1], 0.0f);
}

/**
 * @note Address: 0x80088300
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 *
 * Allocates a task of particle preset `kind` (g_particleTaskKinds) with `count`
 * particles starting at `initPos`, attaches it to `bounds`, and runs the
 * preset's configure hook on it. No caller has been found (a table or
 * indirect call not yet identified, or dead code).
 */
void *AllocParticleTask(Actor *unused, s32 kind, s32 count, Vec *initPos, Actor *bounds) {
    void *task = AllocTask(count, initPos, g_particleTaskKinds[kind].tick, g_particleTaskKinds[kind].userData, 0x70);

    *(Actor **) task = bounds;

    if (g_particleTaskKinds[kind].configure != NULL) {
        g_particleTaskKinds[kind].configure(task);
    }

    return task;
}
