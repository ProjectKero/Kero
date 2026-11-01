#include <dolphin/types.h>
#include <stddef.h>
#include "game/GameState.h"
#include "game/RenderPipeline.h"
#include "game/DrawQuad.h"
#include "game/TexObjCache.h"
#include "game/TevSlotOption.h"
#include "game/TextureCacheEntry.h"
#include "game/RenderPipelineState.h"
#include "game/StickWiggle.h"
#include "game/DrawStickWigglePrompt.h"
#include "game/AlphaBlend.h"
#include "game/GameSystem.h"
#include "game/AccumulateStickWiggle.h"
#include <string.h>


/* The three frames of the wiggle prompt's animation. */
TexturedRect g_stickWigglePromptRects[3] = {
    { 0, 0, 64, 64, 0, 0, 8192, 8192 },
    { 0, 0, 64, 64, 8192, 0, 16384, 8192 },
    { 0, 0, 64, 64, 0, 8192, 8192, 16384 },
};

StickWiggle g_stickWiggle;

s8 g_stickWigglePadSlot = -1;

/**
 * @note Address: 0x80066F10
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Clears the meter (its first 0x14 bytes; the padding is left alone).
 */
void ClearStickWiggle(void) {
    memset(&g_stickWiggle, 0, 0x14);
}

/**
 * @note Address: 0x80066EA8
 * @note Size: 0x68
 * @note Match: 100%
 *
 * Starts the meter with goal `goal`. A CPU player (no pad slot) starts
 * partway there instead, at its accuracy percentage of the goal.
 */
void StartStickWiggle(s32 unused, s32 goal) {
    StickWiggle *wiggle = &g_stickWiggle;
    LevelData *level;

    wiggle->active = 1;
    wiggle->wiggleAmount = 0;
    wiggle->wiggleGoal = goal;
    wiggle->wiggleTicks = 0;
    wiggle->wiggleStage = 0;

    level = g_levelData;
    if (level->playerStates[level->activePlayer].padSlotIndex != -1) {
        return;
    }
    wiggle->wiggleAmount = (goal * level->playerStates[level->activePlayer].cpuAccuracy) / 100;
}

/**
 * @note Address: 0x80066E98
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Returns how far the wiggle has got.
 */
s32 GetStickWiggleAmount(s32 padSlot) {
    return g_stickWiggle.wiggleAmount;
}

/**
 * @note Address: 0x80066E64
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Returns whether the meter is active and its amount has reached the goal.
 */
s32 IsStickWiggleGoalReached(s32 padSlot) {
    s32 a;
    s32 b;

    if (g_stickWiggle.active == 0) {
        return 0;
    }
    a = g_stickWiggle.wiggleAmount;
    b = g_stickWiggle.wiggleGoal;
    return a >= b;
}

/**
 * @note Address: 0x80066E54
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Stops the meter.
 */
void StopStickWiggle(s32 padSlot) {
    g_stickWiggle.active = 0;
}

/**
 * @note Address: 0x80066E44
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Returns the stage the struggling actor last set.
 */
s32 GetStickWiggleStage(s32 padSlot) {
    return g_stickWiggle.wiggleStage;
}

/**
 * @note Address: 0x80066E34
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Sets the stage, for script to read back.
 */
void SetStickWiggleStage(s32 padSlot, s32 stage) {
    g_stickWiggle.wiggleStage = stage;
}

/**
 * @note Address: 0x80066E18
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Fills the meter to its goal while it is active.
 */
void CompleteStickWiggle(s32 padSlot) {
    if (g_stickWiggle.active != 0) {
        g_stickWiggle.wiggleAmount = g_stickWiggle.wiggleGoal;
    }
}

/**
 * @note Address: 0x80066D40
 * @note Size: 0xD8
 * @note Match: 100%
 *
 * Called once per frame from UpdateLevelState as `AccumulateStickWiggle(0,
 * 1, g_levelData)`; `unused` is unread. Counts `ticks` frames, then adds the
 * frame's C-stick movement (the absolute X and Y deltas) on the active
 * player's pad to the wiggle amount while the meter is active. A CPU player
 * has no pad: it gains a fixed 0x49 a frame, but only in game state 0x10.
 */
void AccumulateStickWiggle(s32 unused, s32 ticks, LevelData *level) {
    StickWiggle *wiggle = &g_stickWiggle;
    s32 activeSlot;
    PadSlot *pad;

    if (level == NULL) {
        return;
    }

    wiggle->wiggleTicks += ticks;

    activeSlot = level->playerStates[level->activePlayer].padSlotIndex;
    if (activeSlot < 0) {
        if (g_gameStateIndex != 0x10) {
            return;
        }
        wiggle->wiggleAmount += 0x49;
        return;
    }

    pad = g_levelData->pads[activeSlot];
    if (pad == NULL) {
        return;
    }

    if (wiggle->active != 0) {
        s32 dx = pad->prevSubstickX - wiggle->lastCStickX;
        s32 dy = pad->prevSubstickY - wiggle->lastCStickY;
        if (dx < 0) {
            dx = -dx;
        }
        if (dy < 0) {
            dy = -dy;
        }
        wiggle->wiggleAmount += dx + dy;
    }

    wiggle->lastCStickX = pad->prevSubstickX;
    wiggle->lastCStickY = pad->prevSubstickY;
}

/**
 * @note Address: 0x80066AFC
 * @note Size: 0x244
 * @note Match: 100%
 *
 * Draws the C-stick wiggle prompt while the meter is active: the level's
 * texture 10, loaded on first use, as one of three frames picked by bits 3-4
 * of the meter's tick count (frames 1, 0, 1, 2).
 */
void DrawStickWigglePrompt(void) {
    TextureCacheEntry *entry;
    s32 preset;
    StickWiggle *wiggle;

    entry = &g_levelData->textures[10];

    if (g_levelData == NULL) {
        return;
    }
    wiggle = &g_stickWiggle;

    if (wiggle->active == 0) {
        return;
    }

    if (entry->handle == -1) {
        LoadTextureCacheEntry(entry, 0, 0);
    }

    EnableBlendingB();
    BindTexture(NO_TEXTURE);
    SetTexObj(0, GetTexCacheEntryPtr(g_renderState.texObjCache, entry->handle));

    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, FALSE);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, FALSE);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_AMB_SRC | CHANNEL_FIELD_AMB_COLOR | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_REG, 0, GX_SRC_VTX);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    SetTexCoordGenCount(1);
    EnableAlphaBlend();
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, FALSE);

    switch ((wiggle->wiggleTicks >> 3) & 3) {
    case 0:
        preset = 1;
        break;
    case 1:
        preset = 0;
        break;
    case 2:
        preset = 1;
        break;
    case 3:
        preset = 2;
        break;
    }

    SetTexturedQuadState(1);
    DrawQuadOffsetXY(&g_stickWigglePromptRects[preset], 1, 0x208, 0xC8);
}
