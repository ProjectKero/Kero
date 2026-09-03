#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

extern s32 MaybeGetLanguage(void);
extern void fn_800CC4C8(s32 a);
extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
extern void MaybeConfigureSoundSource(u32 enable);
extern void MaybeInitMovieSoundSource(s32 enable);
extern s8 lbl_8029BC80[4];

/**
 * @note Address: 0x80027038
 * @note Size: 0x104
 *
 * Entry 505 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same shape as
 * game/fn_80026F34.c, but forwards `list[-6]` to fn_800CC4C8 instead of
 * MaybePlayUISound.
 */
void fn_80027038(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    s32 language = MaybeGetLanguage();

    if (listI[-6] > 0) {
        fn_800CC4C8(listI[-6]);
    }

    if (g_gameStateIndex == 7) {
        if (MaybeGetLanguage() == 1 && listI[-6] != 0) {
            return;
        }
    }

    if (g_gameStateIndex == 7) {
        s32 val = listI[lbl_8029BC80[language] - 1];

        if (val == 0) {
            MaybeConfigureSoundSource(0);
        } else {
            MaybeConfigureSoundSource(ResolveRelOffsetEntry((s32) record->ownerPtr, val));
        }
    } else if (g_gameStateIndex == 0xA) {
        s32 val = listI[lbl_8029BC80[language] - 1];

        if (val == 0) {
            MaybeInitMovieSoundSource(0);
        } else {
            MaybeInitMovieSoundSource(ResolveRelOffsetEntry((s32) record->ownerPtr, val));
        }
    }
}
