#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stddef.h>

#include "game/DrawPlayerMarkerBillboard.h"
#include "game/GameState.h"
#include "game/Actor.h"
#include "game/Mtx44.h"
#include "game/RenderPipeline.h"
#include "game/TevSlotOption.h"
#include "game/RenderPipelineState.h"
#include "game/Quads.h"
#include "game/AlignedMtx44.h"
#include "game/ParticleTasks.h"
#include "game/ParticleEffectPresets.h"
#include "game/ParticleEmitter.h"
#include "dolphin/gx/GXEnum.h"
#include "game/VertexFormats.h"
#include "game/ParticleHeader.h"

/* One particle effect preset: its tick, the configure hook run on the new
 * task, and the task's per-particle hook. */
typedef struct ParticleTaskKind {
    void (*configure)(void *task);
    ParticleTaskTickFn tick;
    ParticleHookFn hook;
} ParticleTaskKind;

/* The quads DrawPlayerMarkerBillboard draws through DrawFloatUvRectQuad:
 * record 0 always, then record `playerIndex + 1`. Each is four f32
 * screen-space corners (records 1-4 share theirs) and four s16 texture-UV
 * corners. */
FloatUvRect g_playerMarkerUvRects[5] = {
    { -0.5f, 1.0f, 0.5f, 0.0f, { 0x2200, 0x0000, 0x3200, 0x4000 } },
    { -0.03125f, 0.71875f, 0.34375f, 0.34375f, { 0x3200, 0x0000, 0x3800, 0x1800 } },
    { -0.03125f, 0.71875f, 0.34375f, 0.34375f, { 0x3800, 0x0000, 0x3E00, 0x1800 } },
    { -0.03125f, 0.71875f, 0.34375f, 0.34375f, { 0x3200, 0x1800, 0x3800, 0x3000 } },
    { -0.03125f, 0.71875f, 0.34375f, 0.34375f, { 0x3800, 0x1800, 0x3E00, 0x3000 } },
};

/* The particle effect presets, by AllocParticleTaskFromPreset kind. */
ParticleTaskKind g_particleTaskKinds[10] = {
    { ConfigureSmushySmokeEffect, TickSmushySmokePreset, NULL },
    { ConfigureSmushyFlashEffect, TickSmushyFlashPreset, NULL },
    { ConfigureInwardHalfScatterEffect, TickInwardHalfScatterPreset, NULL },
    { ConfigureOutwardScatterEffect, TickOutwardScatterPreset, NULL },
    { ConfigureInwardScatterEffect, TickInwardScatterPreset, NULL },
    { ConfigurePlayerChaseEffect, TickPlayerChasePreset, NULL },
    { ConfigureDirtClodDustEffect, TickDirtClodDustPreset, NULL },
    { ConfigureUnusedDirtClodDustEffect, TickUnusedDirtClodDustPreset, NULL },
    { ConfigureTexturedDirtClodDustEffect, TickDirtClodDustPreset, NULL },
    { ConfigureUnusedTexturedDirtClodDustEffect, TickUnusedDirtClodDustPreset, NULL },
};

/**
 * @note Address: 0x80088300
 * @note Size: 0x88
 *
 * Allocates a task of particle preset `kind` (g_particleTaskKinds) with `count`
 * particles starting at `initPos`, attaches it to `bounds`, and runs the
 * preset's configure hook on it.
 */
ParticleEmitter *AllocParticleTaskFromPreset(Actor *unused, s32 kind, s32 count, Vec *initPos, Actor *bounds) {
    ParticleEmitter *task = AllocParticleTask(count, initPos, g_particleTaskKinds[kind].tick, g_particleTaskKinds[kind].hook, 0x70);

    task->header.bounds = bounds;

    if (g_particleTaskKinds[kind].configure != NULL) {
        g_particleTaskKinds[kind].configure(task);
    }

    return task;
}

/**
 * @note Address: 0x80088198
 * @note Size: 0x168
 *
 * Called from UpdateLevelState's per-other-player visibility loop once
 * per other active/visible player whose actor has +0x10 bit 0x40 set.
 *
 * Builds a channel matrix (`GetChannelMtx(1, mtx)`/`TransposeMtx44InPlace(mtx)`):
 * row 3 (mtx[3][0..2]) is set to `0.0f` before `TransposeMtx44InPlace`,
 * then overwritten with the actor's +0x38/+0x3C/+0x40 float triple
 * (almost certainly that player's position), so the matrix's translation
 * row holds the target player's position. Binds a text-cache texture
 * from `ctx+0x4CC`, sets up a fixed additive-blend 1-stage TEV state,
 * then draws two quads (`DrawFloatUvRectQuad`) from the 5-entry
 * `g_playerMarkerUvRects` - index 0, then index `playerIndex+1` - both at
 * depth `0.0f`. Probably an other-player marker positioned at that
 * player, styled per player slot.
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
    SetChannelMtx(RS_MTX_MODEL, mtx.m);

    BindTexture(level->textures[5].boundIndex);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4U);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5U);
    SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    SetPosTexVtxFormat();
    FlushChannelState();

    DrawFloatUvRectQuad(&g_playerMarkerUvRects[0], 0.0f);
    DrawFloatUvRectQuad(&g_playerMarkerUvRects[playerIndex + 1], 0.0f);
}
