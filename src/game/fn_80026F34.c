#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

extern s32 MaybeGetLanguage(void);
extern void MaybePlayUISound(s32 soundId);
extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
extern void MaybeConfigureSoundSource(u32 enable);
extern void MaybeInitMovieSoundSource(s32 enable);
extern s8 lbl_8029BC80[4];

/**
 * @note Address: 0x80026F34
 * @note Size: 0x104
 *
 * Entry 506 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: caches MaybeGetLanguage()'s result; if
 * `list[-6] > 0`, plays a UI sound. If g_gameStateIndex==7 and a fresh
 * MaybeGetLanguage() call returns 1 and `list[-6] != 0`, returns early.
 * Otherwise, if g_gameStateIndex==7, looks up `list[lbl_8029BC80[lang]
 * - 1]` and forwards it (0 directly, or resolved via
 * ResolveRelOffsetEntry(record->ownerPtr, val) - same helper
 * game/ForwardResolvedOffsetCall1.c uses, but without the `+4`) to
 * MaybeConfigureSoundSource. If instead g_gameStateIndex==0xA, same
 * lookup/resolve shape but forwards to MaybeInitMovieSoundSource.
 * g_gameStateIndex is re-read fresh at each check (never cached).
 */
void fn_80026F34(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    s32 language = MaybeGetLanguage();

    if (listI[-6] > 0) {
        MaybePlayUISound(listI[-6]);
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
