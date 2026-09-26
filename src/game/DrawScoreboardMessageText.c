#include <dolphin/types.h>
#include "game/SelectScreenState.h"
#include <dolphin/mtx.h>
#include "m2c_macros.h"
#include "game/Message.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawTextGlyphs.h"
#include "game/GetLanguage.h"
#include "game/Mtx44Identity.h"
#include "game/SetChannelMtx.h"
#include "game/fn_8012D7E0.h"
#include "game/fn_800C0294.h"
#include "game/fn_800C06AC.h"
#include "game/DrawScoreboardMessageText.h"

#include "Runtime.PPCEABI.H/shl2i.h"

extern void *g_currentSaveSlot;
extern s32 lbl_80169D30[]; /* real array shape unconfirmed */
extern void *lbl_80169E40[]; /* per-language pointer table, real shape unconfirmed */
extern s32 lbl_8016A328[]; /* per-language string table, real shape unconfirmed */
extern void *lbl_8016A384[]; /* per-language pointer table, real shape unconfirmed */
extern f32 lbl_8029EE88;
extern f32 lbl_8029EE8C;
extern f32 lbl_8029EE90;
extern f32 lbl_8029EE94;
extern f32 lbl_8029EE98;
extern f32 lbl_8029EE9C;
/* Real .data blob (font-atlas glyph/quad layout table) - shape not
 * independently confirmed, kept as raw offset casts from its own base
 * address like the rest of this function. */
extern u8 lbl_80250130[];

/**
 * @note Address: 0x800BF0FC
 * @note Size: 0x850
 * @note Match: 73.54% (fuzzy)
 *
 * Real message/scoreboard text-and-quad draw helper, dispatching on
 * `arg0->0xE` (a "screen kind" selector, 0-11) to pick which per-kind
 * caption text/glyph-position table entry (from `lbl_80250130`'s own
 * data blob) and localized string (`lbl_8016A328`/`lbl_80169E40`/
 * `lbl_8016A384`/`lbl_80169D30`, indexed by `GetLanguage`) to draw,
 * then walks `arg0->0xC` player-name entries drawing each one's own
 * glyph text (`DrawTextGlyphs`) and, for kinds 3-9, an extra highlight
 * quad row gated by `g_currentSaveSlot`'s own +0xC0/+0xC4 bitmask
 * (`arg0`'s own per-entry +0x4A field selects which bit). Confirmed via
 * m2c (build/GKREB2/asm/auto_01_800BF0A8_text.s +
 * game/sweep_data/sweep_data_8024B138.c's own jump-table data) - no
 * paired-single content, zero M2C_ERROR spots. `DrawTextGlyphs`'s 3rd
 * `size` argument (always the literal 0x12 here) is a confirmed-dead
 * parameter per that function's own doc comment, dropped here to match
 * its real 5-arg signature. NonMatching first pass - `arg0` is the
 * PadTriggerPopupRecord from the header (entry array modeled); `lbl_80250130`'
 * own data blob kept as raw offset casts, not independently confirmed.
 */
s32 DrawScoreboardMessageText(PadTriggerPopupRecord *arg0, s32 arg1) {
    Mtx44 mtx;
    s32 var_r24, var_r25, var_r26_2, var_r27_2, var_r28, var_r30;
    s32 var_r24_2, var_r24_3, var_r3;
    WidgetEntry *var_r25_2, *var_r26, *var_r27;
    u8 temp_r0_2;

    Mtx44Identity(mtx);
    mtx[3][0] = (f32) arg0->posX;
    mtx[3][1] = (f32) arg0->posY;
    SetChannelMtx(0, mtx);
    BindTextTexture(arg1);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    fn_800C0294(lbl_80250130 + ((arg0->screenKind * 8) & 0x7F8), 2, 3, arg0->screenKind);

    var_r27 = arg0->entries;
    var_r24 = 0;
    var_r28 = 0x33;
    while (var_r24 < (s32) arg0->entryCount) {
        u8 entryKind = var_r27->kind;
        if ((s32) entryKind > 0) {
            DrawQuadOffsetXY((TexturedRect *) (lbl_80250130 + 0x60 + ((entryKind - 1) * 0x10)), 1, 0x2E, var_r28);
        }
        var_r27 += 1;
        var_r28 += 0x18;
        var_r24 += 1;
    }

    SetFontAtlas(0);
    switch (arg0->screenKind) {
    case 2:
        MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        var_r24_2 = 0x48;
        var_r25 = 0x35;
        break;
    case 3:
        fn_800C06AC(0x7C, 0xB, 0x93, 4, 0x128, 0xB, 0x10B, 4);
        MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        DrawTextGlyphs(0x1E6173FF, (char *) lbl_8016A328[GetLanguage(0)], lbl_8029EE88, lbl_8029EE8C, lbl_8029EE90);
        var_r24_2 = 0x4D;
        var_r25 = 0x38;
        break;
    case 4:
        fn_800C06AC(3, 0xB, 0x1A, 4, 0x10D, 0xB, 0xF0, 4);
        MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        DrawTextGlyphs(0x1E6173FF, (char *) M2C_FIELD(lbl_80169E40[GetLanguage(0)], s32 *, 0xC), 0x12, lbl_8029EE8C, lbl_8029EE90);
        var_r24_2 = 0x4D;
        var_r25 = 0x38;
        break;
    case 5:
        fn_800C06AC(0xF, 0xB, 0x26, 4, 0x120, 0xB, 0x103, 4);
        MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        DrawTextGlyphs(0x1E6173FF, (char *) M2C_FIELD(lbl_80169E40[GetLanguage(0)], s32 *, 0x10), lbl_8029EE94, lbl_8029EE8C, lbl_8029EE90);
        var_r24_2 = 0x80;
        var_r25 = 0x38;
        break;
    case 6:
    case 7:
    case 8:
        fn_800C06AC(0x62, 0xB, 0x79, 4, 0x10E, 0xB, 0xF1, 4);
        MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        DrawTextGlyphs(0x1E6173FF, (char *) M2C_FIELD(&lbl_80169D30[arg0->screenKind], s32 *, -0x18), lbl_8029EE98, lbl_8029EE8C, lbl_8029EE90);
        var_r24_2 = 0x64;
        var_r25 = 0x38;
        break;
    case 9:
        fn_800C06AC(0x59, 0xB, 0x70, 4, 0x117, 0xB, 0xFA, 4);
        MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        DrawTextGlyphs(0x1E6173FF, (char *) lbl_80169D30[3], lbl_8029EE9C, lbl_8029EE8C, lbl_8029EE90);
        var_r24_2 = 0x64;
        var_r25 = 0x38;
        break;
    case 10:
    case 11:
        fn_800C06AC(0x19, 0xB, 0x30, 4, 0x118, 0xB, 0xFA, 4);
        DrawQuadOffsetXY((TexturedRect *) (lbl_80250130 + 0x60 + 0x10), 1, 0x116, 0x2E);
        MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        DrawTextGlyphs(0x1E6173FF, (char *) lbl_8016A384[GetLanguage(0)], (f32) (*(s16 *) (lbl_80250130 + 0xAC + (GetLanguage(0) * 2)) + 0x80), lbl_8029EE8C, lbl_8029EE90);
        var_r24_2 = 0x1F;
        var_r25 = 0x30;
        break;
    default:
        var_r24_2 = 0x61;
        var_r25 = 0x35;
        MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        break;
    }

    var_r26 = arg0->entries;
    var_r30 = -1;
    var_r24_3 = 0;
    while (var_r24_3 < (s32) arg0->entryCount) {
        if (var_r26->flags & 1) {
            var_r3 = arg0->colorA;
        } else {
            var_r3 = arg0->colorB;
        }
        DrawTextGlyphs((u32) var_r3, var_r26->text, (f32) var_r24_2, (f32) var_r25, lbl_8029EE90);
        if (var_r26->flags & 8) {
            var_r30 = var_r24_3;
        }
        var_r26 += 1;
        var_r25 += 0x18;
        var_r24_3 += 1;
    }

    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    temp_r0_2 = arg0->screenKind;
    if ((temp_r0_2 >= 3U) && (temp_r0_2 < 0xAU)) {
        void *entry = g_selectScreenState.courseSelect->texCacheEntry184;
        if ((s32) M2C_FIELD(g_selectScreenState.courseSelect, s32 *, 0x188) == -1) {
            fn_8012D7E0(entry, 1, 0x430);
        }
        BindTextTexture(M2C_FIELD(entry, s32 *, 8));
        MaybeFlushChannelState();
        if (arg0->screenKind == 5) {
            DrawQuadOffsetXY((TexturedRect *) (lbl_80250130 + 0xB8), 1, 0x29, var_r30 * 0x18);
        } else {
            DrawQuadOffsetY((TexturedRect *) (lbl_80250130 + 0xB8), 1, var_r30 * 0x18);
        }
        if (arg0->screenKind >= 6U) {
            u8 *base = lbl_80250130 + 0xB8;
            var_r27_2 = 0;
            var_r25_2 = arg0->entries;
            var_r26_2 = 0;
            while (var_r27_2 < (s32) arg0->entryCount) {
                u64 mask = __shl2i(0, 1, var_r25_2->bitIndex);
                if ((((M2C_FIELD(g_currentSaveSlot, s32 *, 0xC4) & (s32) mask) ^ 0) | ((M2C_FIELD(g_currentSaveSlot, s32 *, 0xC0) & (s32) mask) ^ 0)) != 0) {
                    DrawQuadOffsetY((TexturedRect *) (base + 0x30), 1, var_r26_2);
                } else {
                    DrawQuadOffsetY((TexturedRect *) (base + 0x40), 1, var_r26_2);
                }
                var_r25_2 += 1;
                var_r26_2 += 0x18;
                var_r27_2 += 1;
            }
        }
    }

    Mtx44Identity(mtx);
    SetChannelMtx(0, mtx);
    return 1;
}
