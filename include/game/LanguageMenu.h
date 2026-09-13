#ifndef _GAME_LANGUAGEMENU
#define _GAME_LANGUAGEMENU

#include <dolphin/types.h>
#include "game/GameSystem.h"

/* Real per-instance state for the 2-way language-toggle widget, shared
 * between UpdateLanguageSelectMenu (game/LanguageSelectMenu.c) and its
 * matching draw routine MaybeDrawLanguageSelectMenu (real address
 * 0x80023504, game/LanguageSelectMenuDraw.c) - both confirmed via m2c to
 * read/write the exact same offsets. */
typedef struct LanguageMenuState {
    u8 state;              /* 0x00 - 0 = not yet started, 1 = interactive loop, 2 = confirmed */
    s8 cursor;              /* 0x01 - 0 or 1 once the widget owns it; game/GameBoot.c
                              * also writes a real -1 "not yet set" sentinel here
                              * before the widget's first update (confirmed signed via
                              * retail's `li r0,-1` write + a matching `extsb` at the
                              * read site). Making this field s8 costs a few points of
                              * fuzzy match in UpdateLanguageSelectMenu/
                              * MaybeDrawLanguageSelectMenu (67.6%/67.1% -> 63.7%/65.7%)
                              * - both already far from matching for unrelated reasons
                              * (see their own top comments) - but s8 is the real type:
                              * a u8 field can't represent this sentinel without a
                              * pointer-cast workaround at every access. */
    s16 unk_02;              /* 0x02 - written once to 0, never read again by UpdateLanguageSelectMenu itself */
    f32 scale0;              /* 0x04 - choice 0's animated highlight scale */
    f32 scale1;              /* 0x08 - choice 1's animated highlight scale */
    u8 unk_0C[0xC];         /* 0x0C - unconfirmed */
    f32 highlightScale;      /* 0x18 - set once to g_menuCursorScaleMax; read by MaybeDrawLanguageSelectMenu for the selected choice's alpha animation */
} LanguageMenuState;

/* Real interactive 2-way language-toggle widget (game/LanguageSelectMenu.c)
 * - reused by both the one-time boot prompt (game/GameBoot.c) and a
 * second, not-yet-confirmed-reachable screen (game/OptionsLanguageSetting.c).
 * Returns 0 while running, 1 once confirmed. */
s32 UpdateLanguageSelectMenu(PadSlot *pad, LanguageMenuState *menuState, f32 elapsedSeconds);

/* Applies a language ID (real range/meaning not fully confirmed - values 1
 * and 2 are known-valid from game/OptionsLanguageSetting.c's own sanity
 * check) to the game's active string tables. */
void MaybeSetLanguageStringTables(s32 language);

#endif
