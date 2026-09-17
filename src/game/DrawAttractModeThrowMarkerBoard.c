#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/DrawAttractModeThrowMarkerBoard.h"
#include "game/RenderPipelineState.h"
#include "game/DrawQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/SetTevPresetA.h"
#include "game/DrawEngineFlush.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/fn_8012D7E0.h"
#include "game/ForwardSimpleEvent1.h"
#include "game/LanguageStringTables.h"
#include "game/MaybeSetSlotOption.h"

extern TexturedRect lbl_8016BE78; /* real TexturedRect, but also the base of a larger unclaimed data blob this function indexes past with raw offsets - see this file's own comment */
extern StockedItemEntry *g_activeStockedItemTable;
extern FrogRosterEntry *g_activeFrogRosterTable;
extern VsSetupStringTable *g_activeVsSetupStringTable; /* real shape CONFIRMED 2026-09-11 via direct string-content reads, see include/game/LanguageStringTables.h's own top comment */
extern f32 lbl_8029DECC, lbl_8029DEE8;
extern f32 lbl_8029DF10, lbl_8029DF14, lbl_8029DF18, lbl_8029DF1C, lbl_8029DF20, lbl_8029DF24, lbl_8029DF28;

/* Real 7-arg signature, matching game/ShopStateUpdate.c's own local
 * extern comment - not yet given a shared header. */

typedef void (*ThrowMarkerDrawFn)(void *ctx, void *slot, f32 a, f32 b, f32 c);

/* The 8-entry "recent throw marker" table at atlas+0x420 is NOT a flat
 * 4-byte-stride function-pointer array - confirmed via ground-truth
 * disasm: an 8-byte stride per entry, with the callable function
 * pointer living at +4 within each entry (`unk0`'s real meaning
 * unconfirmed - could be a per-marker flag/kind byte the caller doesn't
 * read here). */
typedef struct {
    u32 unk0;
    ThrowMarkerDrawFn fn;
} ThrowMarkerEntry;

/**
 * @note Address: 0x8006B074
 * @note Size: 0xBDC
 * @note Match: 91.54%
 *
 * Attract Mode's own per-frame "throw marker board" draw helper - called
 * from game/LevelStateUpdateAttractMode.c's own MaybeUpdateLevelStateAttractMode
 * only while the active player's sub-state is 7 (`ctx[0] == 7`), i.e.
 * while the throw-result caption/animation this file's sibling
 * fn_80069BE0 drives is on screen. Draws:
 *  1. A translucent backdrop quad tinted by `ctx->unk92C`.
 *  2. Up to 8 "recent throw" marker icons (an 8-entry function-pointer
 *     table read from `&lbl_8016BE78+0x420`, called per marker with
 *     `(ctx, ctx+i*0x20+0x828, targetX, targetY, lbl_8029DF10)`) - twice,
 *     with 2 different bound textures (`fn_800B9B10(4)` then
 *     `fn_800B9B10(3)`), presumably a 2-layer icon (background+overlay).
 *  3. Per-throw-slot outcome icons for the active player's own 5-entry
 *     throw-outcome array (`g_levelData + activePlayer*0xA0 + 0x14 +
 *     slot`, the SAME `+0x71` outcome-code array fn_80069BE0 reads/writes
 *     - see that file's own comment) - one small icon per nonzero code,
 *     picked from a `TexturedRect[14]` atlas at `&lbl_8016BE78+0x2E0`
 *     indexed by `code-1`.
 *  4. A second, similar per-slot icon pass for a DIFFERENT 3-entry array
 *     at `+0x73` (this player's own "opponent"/2nd tracked array,
 *     `temp_r24_2` selects an entirely different render-slot-index-scaled
 *     texture via `g_levelData + (temp_r24_2+0xC)*0xC + 0x488` - a small
 *     per-index texture-handle table, real shape unconfirmed).
 *  5. `MaybeForwardSimpleEvent1` calls that draw hole-number/par-style
 *     small overlay glyphs via `SetFontAtlas(0)`, keyed off `ctx->unkA`:
 *     case 1 looks up an item ID (0-16) into `g_activeStockedItemTable`, the
 *     language-selected copy of the "STOCKED" item {name,desc} table
 *     (see game/sweep_data/sweep_data_8024B138.c's `g_stockedItemTableEnglish`
 *     family's own comment - same table ShopStateUpdate.c reads for the
 *     Shop screen); case 2 looks up a frog ID (0-14) into `g_activeFrogRosterTable`,
 *     the language-selected copy of the 15-frog "select a frog" roster
 *     (see that same file's `g_frogRosterTableItalian` family's own comment). Both
 *     draw the looked-up name then description as 2 stacked overlay
 *     captions - CONFIRMED 2026-09 (previously flagged as unconfirmed).
 *  6. A final "shake"-style quad using the same `lbl_8029DF14..DF28`
 *     corner-offset constants as game/LevelStateUpdateAttractMode.c's own
 *     caption-quad draw.
 *
 * Real struct shapes of `ctx` (the `g_levelData+0x808` working record)
 * and the various small per-index tables above are NOT independently
 * confirmed - kept as raw offset casts, same convention as
 * game/LevelStateUpdateAttractMode.c's own top comment. Confirmed via
 * m2c (build/GKREB2/asm/auto_01_80069BE0_text.s, this function sits
 * right after fn_80069BE0 in the same auto blob).
 *
 * INVESTIGATED 2026-09-06 (full ground-truth disasm pass): a large
 * number of real structural gaps found and fixed here (77.1% -> ~90.1%
 * fuzzy match), the biggest ones:
 *   1) This file never included game/MessageChannelParams.h, so
 *      `MaybeSetChannelParams` (a real varargs function) got an
 *      implicit K&R-style declaration - the compiler never emitted the
 *      `crclr cr1eq` varargs-ABI marker before any of its ~10 call
 *      sites, a real, project-standing "no K&R functions" violation
 *      (see kero_no_kr_functions).
 *   2) `boardW`/`boardH` are read as `u16`, not `s16` - the first cut's
 *      signed cast produced the wrong magic-double bias-constant variant
 *      (an XOR-sign-bit `s32`-style conversion) instead of retail's real
 *      unsigned `lbl_8029DF00`-based one.
 *   3) `&lbl_8016BE78` (the sprite-atlas base) is hoisted ONCE into its
 *      own persistent register at function entry and reused at every
 *      reference (+0x2E0/+0x400/+0x410/+0x420/bare), not recomputed
 *      fresh each time - a large-function base-address-hoist case (see
 *      kero_register_tiebreak_playbook).
 *   4) `fn_800B9B10(4)`/`fn_800B9B10(3)`/`fn_800B9B10(6)` are each
 *      called ONCE and their result cached across every use (including,
 *      for `fn_800B9B10(6)`, reuse INSIDE a loop rather than one call
 *      per iteration) - the first cut called each 2-3x independently.
 *   5) The "recent throw marker" table at atlas+0x420 is a real
 *      8-byte-stride array-of-struct (`ThrowMarkerEntry`) with the
 *      callable function pointer at +4, not a flat 4-byte-stride
 *      function-pointer array.
 *   6) The active player's throw-outcome record (`player`) is
 *      re-derived FRESH for the second (+0x73) outcome loop instead of
 *      reusing the first loop's own `player` local - and `g_levelData`
 *      itself IS cached once (a real scalar-global exception to the
 *      usual "never cache" rule) right as the first loop ends, reused
 *      much later inside the second loop's body.
 *   7) Both `SetFontAtlas(0)` calls in the `ctx->unkA` switch are called
 *      FIRST, before deriving any of that case's other locals - the
 *      first cut called them after.
 * Residual, NOT closed: many of this function's small per-slot table
 * reads (the +0x71/+0x73/+0x85/+0x8C/+0x90 outcome/roster accessors)
 * compile to an indexed `lbzx` here where retail uses a direct-immediate-
 * offset `lbz` off a separately materialized pointer; materializing the
 * pointer as its own local (the fix that worked on ResetThrowResultLayoutPhase1's own
 * analogous case) did NOT reproduce this shape here in either
 * declaration order tried - a real, unresolved register-tiebreak class
 * specific to this function, not chased further given its size. A
 * ~1-instruction-pair f0/f1 swap in the loop-1 x/y float conversion is
 * similarly unresolved (both declaration orders tried, both produced a
 * mirrored - not fixed - result). NonMatching, ~8 bytes still short of
 * retail's real size.
 */
void DrawAttractModeThrowMarkerBoard(void *ctx) {
    /* Retail hoists this base address ONCE into its own persistent
     * register at function entry and reuses it at every one of this
     * function's ~6 references (+0x2E0, +0x400, +0x410, +0x420, plus
     * the bare DrawColoredQuad call) instead of recomputing `&lbl_8016BE78
     * + offset` fresh each time (confirmed via ground-truth disasm: an
     * `addi` builds the full address right at entry, before even
     * reading the actor's board-size fields). */
    u8 *atlas = (u8 *) &lbl_8016BE78;
    u8 *c = (u8 *) ctx;
    u8 *actor = (u8 *) g_actorManager->primaryWidget;
    f32 boardW = (f32) *(u16 *) (actor + 0x158);
    f32 boardH = (f32) *(u16 *) (actor + 0x15A);
    ThrowMarkerEntry *table;
    u8 *player;
    u8 *item;
    s32 i;

    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 0);
    MaybeSetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 0);
    MaybeSetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    MaybeSetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    MaybeSetChannelParams(0, 0xF, 0, 0, 0, 1);
    MaybeSetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    MaybeFlushChannelState();
    MaybeSetTexturedBlendState();
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    MaybeSetTevPresetA(1);
    DrawColoredQuad((TexturedRect *) atlas, 1, ((u32) (s32) (lbl_8029DEE8 * (lbl_8029DECC * *(f32 *) (c + 0x92C))) & 0xFF) | 0x6400);
    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 4);
    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 2);
    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, 0);
    MaybeSetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_APREV, 0);
    MaybeSetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    MaybeSetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);

    /* Retail calls fn_800B9B10(4) ONCE and caches the result across all
     * 3 uses here (confirmed via ground-truth disasm: cached in r28,
     * reused for the fn_8012D7E0 arg and the BindTextTexture arg) - not
     * 3 independent calls. */
    {
        s32 slot4 = fn_800B9B10(4);
        if (*(s32 *) ((u8 *) slot4 + 4) == -1) {
            fn_8012D7E0((void *) slot4, 1, 0x430);
        }
        Thunk_800A52B0();
        BindTextTexture(*(s32 *) ((u8 *) slot4 + 8));
    }
    MaybeSetChannelParams(0, 0xF, 0, 0, 0, 1);
    MaybeSetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    MaybeFlushChannelState();
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 4, 0);

    table = (ThrowMarkerEntry *) (atlas + 0x420);
    for (i = 0; i < 8; i++) {
        ThrowMarkerDrawFn f = table[i].fn;
        if (f != NULL) {
            f((void *) c, c + i * 0x20 + 0x828, boardW, boardH, lbl_8029DF10);
        }
    }

    {
        s32 slot3 = fn_800B9B10(3);
        if (*(s32 *) ((u8 *) slot3 + 4) == -1) {
            fn_8012D7E0((void *) slot3, 1, 0x430);
        }
        Thunk_800A52B0();
        BindTextTexture(*(s32 *) ((u8 *) slot3 + 8));
    }
    MaybeSetChannelParams(0, 0xF, 0, 0, 0, 1);
    MaybeSetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    MaybeFlushChannelState();

    for (i = 0; i < 8; i++) {
        ThrowMarkerDrawFn f = table[i].fn;
        if (f != NULL) {
            f((void *) c, c + i * 0x20 + 0x828, boardW, boardH, lbl_8029DF10);
        }
    }

    /* Retail calls fn_800B9B10(6) ONCE (cached across the setup check
     * AND every loop-body BindTextTexture below), not once per loop
     * iteration - same single-cache pattern as the fn_800B9B10(4)/(3)
     * fix above, confirmed via ground-truth disasm. */
    {
        s32 slot6 = fn_800B9B10(6);
        if (*(s32 *) ((u8 *) slot6 + 4) == -1) {
            fn_8012D7E0((void *) slot6, 1, 0x430);
        }

        /* Active player's own primary throw-outcome array (+0x71..+0x75). */
        player = (u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0) + 0x14;
        for (i = 0; i < 5; i++) {
            u8 code = player[i + 0x71];
            if (code != 0) {
                s32 x, y;

                Thunk_800A52B0();
                BindTextTexture(*(s32 *) ((u8 *) slot6 + 8));
                x = (s32) *(f32 *) (c + 0x898) + i * 0x43;
                y = (s32) *(f32 *) (c + 0x888);
                MaybeSetTevPresetB(1);
                DrawQuadAtCorners((TexturedRect *) (atlas + 0x2E0) + (code - 1), 1,
                    x + 0x17, y + 0x10, x + 0x47, y + 0x40);
            }
        }
    }

    /* Retail caches this global pointer HERE (right as the first loop
     * ends), in its own persistent register surviving every call in the
     * setup block below, reused later for the loop's `+0x4A8` access -
     * a real "cache the plain scalar global" case (see
     * kero_register_tiebreak_playbook's "don't-cache-fields" lever's
     * own documented exception for globals), confirmed via disasm. */
    {
        u8 *lvl2 = (u8 *) g_levelData;

        MaybeSetChannelParams(0, 0xF, 0, 0, 0, 1);
        MaybeSetChannelParams(2, 0xF, 0, 0, 0, 1);
        SetTevOrder(0, 0xFF, 0xFF, 4);
        SetTexCoordGenCount(0);
        DisableTexCoordGen(0, 1, 4, 0x3C);
        SetTevOrder(0, 0, 0, 4);
        SetTexCoordGenCount(1);
        SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
        MaybeFlushChannelState();

        /* A second, differently-indexed throw-outcome-style array
         * (+0x73..). Retail re-derives `g_levelData + ctx[0xE]*0xA0 +
         * 0x14` FRESH here instead of reusing the `player` local from
         * the first loop above (confirmed via ground-truth disasm: a
         * fresh sequence of lwz/lbz/mulli/add, not a cached register
         * carried across the intervening MaybeSetChannelParams/
         * SetTevOrder/etc. calls). */
        {
            u8 *player2 = (u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0) + 0x14;
            for (i = 5; i < 8; i++) {
                u8 code2 = player2[i + 0x73];
                if (code2 != 0) {
                    s32 dx = (i - 4) * 0x43;
                    u8 *texSlot = (u8 *) g_levelData + ((code2 + 0xC) * 0xC) + 0x488;
                    s32 x = (s32) *(f32 *) (c + 0x8A8) + dx;
                    s32 y = (s32) *(f32 *) (c + 0x8B8);

                    Thunk_800A52B0();
                    BindTextTexture(*(s32 *) (lvl2 + 0x4A8));
                    Thunk_800A52B0();
                    BindTextTexture(*(s32 *) (texSlot + 8));
                    MaybeSetTevPresetB(1);
                    DrawQuadAtCorners((TexturedRect *) (atlas + 0x400), 1, x - 0x31, y + 9, x + 7, y + 0x41);
                }
            }
        }
    }

    switch (*(u8 *) (c + 0xA)) {
    case 1: {
        u8 slot;
        u8 *p2;
        s32 a;
        s32 b;
        s32 kind;
        s32 itemId;

        /* Retail calls SetFontAtlas(0) FIRST, before deriving p2/a/b -
         * confirmed via ground-truth disasm. */
        SetFontAtlas(0);
        slot = *(u8 *) (c + 0xC);
        p2 = (u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0);
        a = ((PlayerRecord *) p2)->thrownCount - 1;
        b = *(u8 *) (p2 + slot + 0x85) - 1;
        if (b < 0) {
            kind = 4;
        } else if (b < 3) {
            kind = 0;
        } else if (a < 0) {
            kind = 1;
        } else if (a == (s32) slot) {
            kind = 2;
        } else {
            kind = 3;
        }
        MaybeForwardSimpleEvent1((s32) *(f32 *) (c + 0x8E8) + 0x42, (s32) *(f32 *) (c + 0x8F8) + 0x14,
            0x12, 0x14, 0, (void *) g_activeVsSetupStringTable->itemActionPrompt[kind], 0xFFFF);
        /* item ID (0-16) into the language-selected STOCKED item table. */
        itemId = *(u8 *) (p2 + slot + 0x85) - 1;
        if ((itemId >= 0) && (itemId <= 0x10)) {
            StockedItemEntry *e = &g_activeStockedItemTable[itemId];
            MaybeForwardSimpleEvent1((s32) *(f32 *) (c + 0x8E8) + 0x1B, (s32) *(f32 *) (c + 0x8F8) + 0x36,
                0x12, 0x15, 0, (void *) e->name, 0xF8588FFF);
            MaybeForwardSimpleEvent1((s32) *(f32 *) (c + 0x8E8) + 0x1B, (s32) *(f32 *) (c + 0x8F8) + 0x4B,
                0x12, 0x15, 1, (void *) e->desc, 0xBEA0FF);
        }
        break;
    }
    case 2: {
        u8 slot;
        u8 par1;
        s32 dir;
        s32 frogId;

        /* Same SetFontAtlas(0)-called-first fix as case 1 above. */
        SetFontAtlas(0);
        slot = *(u8 *) (c + 0xD);
        par1 = ((PlayerRecord *) ((u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0)))->highlightedThrowSlot;
        /* Whether this frog slot is the one currently highlighted/in-use -
         * drives frogActionPrompt[dir+1] below: -1 -> [0] "In use", 0 ->
         * [1] "Swap frogs". 3 equivalent forms tried, compared via
         * elfutil.py diff_symbol raw mismatch count (this whole function
         * is still far from byte-exact, 172/776 words): this bit-twiddle
         * form (172), a `(slot==par1)?-1:0` ternary (173), and
         * `-(slot==par1)` (173). Picked the best-measured of the 3, NOT a
         * confirmed match - retail's real instructions at this spot are
         * close but not identical (retail computes the OR and the NOT as
         * 2 separate instructions, `or` then a self-`nor`; this compiles
         * to one fused `nor a,b`), and the raw count alone doesn't rule
         * out a 4th form doing better. A permuter run is the honest next
         * step to actually close this, not further hand-guessing. */
        dir = (s32) ~((slot - par1) | (par1 - slot)) >> 0x1F;
        MaybeForwardSimpleEvent1((s32) *(f32 *) (c + 0x8E8) + 0x42, (s32) *(f32 *) (c + 0x8F8) + 0x14,
            0x12, 0x14, 0, (void *) g_activeVsSetupStringTable->frogActionPrompt[dir + 1], 0xFFFF);
        /* frog ID (0-14) into the language-selected 15-frog roster table. */
        frogId = *(u8 *) ((u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0) + slot + 0x8C) - 1;
        if ((frogId >= 0) && (frogId <= 0xE)) {
            FrogRosterEntry *e = &g_activeFrogRosterTable[frogId];
            MaybeForwardSimpleEvent1((s32) *(f32 *) (c + 0x8E8) + 0x1B, (s32) *(f32 *) (c + 0x8F8) + 0x36,
                0x12, 0x15, 0, (void *) e->name, 0xF8588FFF);
            MaybeForwardSimpleEvent1((s32) *(f32 *) (c + 0x8E8) + 0x1B, (s32) *(f32 *) (c + 0x8F8) + 0x4B,
                0x12, 0x15, 2, (void *) e->bio, 0xBEA0FF);
        }
        break;
    }
    }

    item = (u8 *) fn_800B9B10(3);
    Thunk_800A52B0();
    BindTextTexture(*(s32 *) (item + 8));
    MaybeSetChannelParams(0, 0xF, 0, 0, 0, 1);
    MaybeSetChannelParams(2, 0xF, 0, 0, 0, 1);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    MaybeFlushChannelState();
    MaybeSetTevPresetB(1);

    {
        f32 fc;
        f32 fx = *(f32 *) (c + 0x7E8) - lbl_8029DF14;
        f32 fy;
        fc = *(f32 *) (c + 0x7F8);
        fy = *(f32 *) (c + 0x7D8) - lbl_8029DF18;

        DrawQuadAtCorners((TexturedRect *) (atlas + 0x410), 1,
            (s32) -((lbl_8029DF1C * fc) - fy), (s32) -((lbl_8029DF20 * fc) - fx),
            (s32) ((lbl_8029DF24 * fc) + fy), (s32) ((lbl_8029DF28 * fc) + fx));
    }
}
