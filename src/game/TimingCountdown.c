#include <dolphin/types.h>
#include "game/GetTimingPressError.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/DrawTimingCountdown.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/DrawQuad.h"
#include "game/RenderPipeline.h"
#include "game/game.h"
#include "game/main.h"
#include "game/TevSlotOption.h"
#include "game/RenderPipelineState.h"
#include "game/Font.h"
#include "game/GameSystem.h"
#include <dolphin/pad.h>
#include "game/LatchTimingPress.h"
#include "game/SetTimingCountdownStep.h"
#include "game/PlayUISound.h"
#include "game/StartTimingCountdown.h"
#include <string.h>
#include "game/ClearTimingCountdown.h"

TimingCountdown g_timingCountdown;


/* TexturedRect[3]: disasm at 0x8006E070-0x8006E188 loads this table with a
 * clean 0x10-byte stride (0,0x10,0x20) and passes each entry to
 * DrawQuadAtPoints, an undecompiled sibling of DrawQuadAtCorners/
 * DrawColoredQuadAtCorners (0x800A4CAC/0x800A4FA8, same TexturedRect*
 * first-arg convention).
 */
TexturedRect g_timingCountdownRects[0x3] = {
    { 0, 0, 136, 64, 0, 0, 8704, 16384 },
    { 0, 0, 40, 40, 8704, 6144, 11264, 16384 },
    { 0, 0, 32, 32, 11264, 8192, 13312, 16384 },
};

/**
 * @note Address: 0x8006E3AC
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Zeroes all 0x10 real bytes of g_timingCountdown.
 */
void ClearTimingCountdown(void) {
    memset(&g_timingCountdown, 0, sizeof(TimingCountdown));
}

/**
 * @note Address: 0x8006E37C
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Argument (`value`) is dead. Starts g_timingCountdown: enabled, 4
 * remaining, unmarked, all tick counts 0.
 */
void StartTimingCountdown(s32 value) {
    g_timingCountdown.enabled = 1;
    g_timingCountdown.remaining = 4;
    g_timingCountdown.marked = 0;
    g_timingCountdown.ticks = 0;
    g_timingCountdown.markTicks = 0;
    g_timingCountdown.refTicks = 0;
}

/**
 * @note Address: 0x8006E2F4
 * @note Size: 0x88
 * @note Match: 100%
 *
 * First arg (`a`) is dead. Sets g_timingCountdown.remaining to `b`; at 0
 * it also records the tick count as refTicks. Then plays one of 4 UI sound effects selected by `b`
 * (0=0x13b, 1=0x13a, 2=0x139, 3=0x138); any other value plays nothing.
 */
void SetTimingCountdownStep(s32 a, s32 b) {
    g_timingCountdown.remaining = b;
    if ((u8) b == 0) {
        g_timingCountdown.refTicks = g_timingCountdown.ticks;
    }

    switch (b) {
    case 3:
        PlayUISound(0x138);
        break;
    case 2:
        PlayUISound(0x139);
        break;
    case 1:
        PlayUISound(0x13A);
        break;
    case 0:
        PlayUISound(0x13B);
        break;
    }
}

/**
 * @note Address: 0x8006E2E4
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Clears g_timingCountdown.enabled. The signature has an s32 argument (see
 * StopTimingCountdown) even though this body never reads it.
 */ 
void StopTimingCountdown(s32 value) {
    g_timingCountdown.enabled = 0;
}

/**
 * @note Address: 0x8006E288
 * @note Size: 0x5C
 * @note Match: 100%
 *
 * Returns 0 while g_gameStateIndex == GAME_STATE_ATTRACT_MODE, else 0x7fff if
 * g_timingCountdown's own +0x2 byte is 0, else the clamped (to +/-0x7fff) absolute
 * difference between g_timingCountdown's own +0xc and +0x8 s32 fields. Same
 * g_timingCountdown global as StopTimingCountdown below. The signature has an
 * s32 argument (see game/GetTimingPressError.h) even though this body never reads it.
 */
s32 GetTimingPressError(s32 arg) {
    TimingCountdown *ptr = &g_timingCountdown;
    s32 a;
    s32 result;
    s32 diff;

    if (g_gameStateIndex == GAME_STATE_ATTRACT_MODE) {
        return 0;
    }
    if (ptr->marked == 0) {
        return 0x7fff;
    }
    a = ptr->markTicks;
    result = 0x7fff;
    diff = ptr->refTicks - a;
    if (diff < 0) {
        diff = -diff;
    }
    if (diff <= 0x7fff) {
        result = diff;
    }
    return result;
}

/**
 * @note Address: 0x8006E1CC
 * @note Size: 0xBC
 * @note Match: 100%
 *
 * Called as `LatchTimingPress(0, 1, level)` right after
 * `AccumulateStickWiggle(0, 1, level)` by the three per-frame
 * level updates; `a` is unused.
 *
 * Does nothing without a level or while `g_timingCountdown` is disabled.
 * Adds `b` to its tick count, then, once (`marked` latches): for a
 * computer player (no pad) records cpuAccuracy percent of 90 ticks as the
 * mark; for a human player records the current tick count the first frame
 * the pad holds A.
 */
void LatchTimingPress(s32 a, s32 b, LevelData *level) {
    u32 accum;
    TimingCountdown *p;
    s32 idx;
    PadSlot *pad;

    if (level == NULL) {
        return;
    }
    p = &g_timingCountdown;
    if (p->enabled == 0) {
        return;
    }
    accum = (p->ticks = p->ticks + b);

    idx = level->playerStates[level->activePlayer].padSlotIndex;
    if (idx < 0) {
        if (p->marked == 0) {
            p->marked = 1;
            p->markTicks = ((level->playerStates[level->activePlayer].cpuAccuracy * 0x5A) / 100);
        }
    } else {
        pad = g_levelData->pads[idx];
        if (pad != NULL && p->marked == 0 && (pad->held & PAD_BUTTON_A)) {
            p->markTicks = accum;
            p->marked = 1;
        }
    }
}

/**
 * @note Address: 0x8006DEA4
 * @note Size: 0x328
 * @note Match: 100%
 *
 * Called once per frame from LevelStateUpdate.c/LevelStateUpdateStrokePlay.c/
 * LevelStateUpdateAttractMode.c's own shared draw-path tail, right after
 * DrawStickWigglePrompt and before the pending-message-formatting block
 * (DrawFormattedLevelMessage/DrawIndexedLevelBox). Entirely gated on `g_timingCountdown.enabled` (reset to 0
 * by StopTimingCountdown, game/GetTimingPressError.c) - draws nothing while
 * that flag is clear.
 *
 * Binds a texObjCache texture keyed on `g_levelData + 0x4F4`'s own +0x4
 * index,
 * lazily materializing it via LoadTextureCacheEntry the first time that handle is -1.
 * Sets up a fixed additive-blend/no-depth-test/no-alpha-test TEV state
 * (2 texture channels, `SetChannelParams` slots 0/2), then draws 1-5
 * quads from the 3-entry `g_timingCountdownRects` TexturedRect table (index 0 always,
 * index 2 repeated up to 3 more times, then index 1 once more) via
 * `DrawQuadAtPoints` - the quad count is
 * `5 - g_timingCountdown.remaining`, i.e. more of `g_timingCountdown`'s own state means
 * FEWER quads drawn. Real semantic of `g_timingCountdown`/what this HUD element
 * represents (a streak/combo meter is the leading guess, given the sibling
 * `GetTimingPressError`'s own "clamped distance between 2 s32 fields" reading of
 * the same struct) is NOT confirmed, so the `fn_` name is kept rather than
 * guessing - see game/GetTimingPressError.c's own top comment for what else is
 * known about this struct.
 *
 * `g_timingCountdown`'s base address is cached once into `state` and used
 * for both the [0] and [1] reads, matching retail's own register
 * allocation across the many `bl`s between them - do not re-derive it
 * separately at each site.
 */
void DrawTimingCountdown(void) {
    TextureCacheEntry *tex = &g_levelData->textures[9];
    TimingCountdown *state = &g_timingCountdown;
    s32 quadCount;

    if (state->enabled != 0) {
        if (tex->handle == -1) {
            LoadTextureCacheEntry(tex, 0, 0);
        }
        EnableBlendingB();
        BindTexture(NO_TEXTURE);
        SetTexObj(0, GetTexCacheEntryPtr(g_renderState.texObjCache, tex->handle));
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0U);
        SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0U);
        SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 4);
        SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
        SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, 0);
        SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
        SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
        SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
        SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
        SetChannelParams(0, 0xF, 0, 0, 0, 1);
        SetChannelParams(2, 0xF, 0, 0, 0, 1);
        DisableTexCoordGen(0, 1, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4U);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5U);
        SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0U);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0U);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0U);
        quadCount = 5 - state->remaining;
        SetTexturedQuadState(1);

        DrawQuadAtPoints(&g_timingCountdownRects[0], 1, 0x248, 0xC8, 0x248, 0x150, 0x208, 0xC8, 0x208, 0x150);
        if (quadCount > 1) {
            DrawQuadAtPoints(&g_timingCountdownRects[2], 1, 0x239, 0xD1, 0x239, 0xF1, 0x219, 0xD1, 0x219, 0xF1);
        }
        if (quadCount > 2) {
            DrawQuadAtPoints(&g_timingCountdownRects[2], 1, 0x239, 0xE7, 0x239, 0x107, 0x219, 0xE7, 0x219, 0x107);
        }
        if (quadCount > 3) {
            DrawQuadAtPoints(&g_timingCountdownRects[2], 1, 0x239, 0xFD, 0x239, 0x11D, 0x219, 0xFD, 0x219, 0x11D);
        }
        if (quadCount > 4) {
            DrawQuadAtPoints(&g_timingCountdownRects[1], 1, 0x23D, 0x11B, 0x23D, 0x143, 0x215, 0x11B, 0x215, 0x143);
        }
    }
}
