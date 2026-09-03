#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

extern void fn_800CC4C8(s32 a);
extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
extern void MaybeConfigureSoundSource(u32 enable);
extern void MaybeInitMovieSoundSource(s32 enable);

/**
 * @note Address: 0x8002713C
 * @note Size: 0xA4
 *
 * Entry 414 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Simplified sibling of
 * game/fn_80026F34.c/game/fn_80027038.c (no language-table lookup): if
 * `list[-2] > 0`, forwards it to fn_800CC4C8. Then, if g_gameStateIndex
 * is 7 or 0xA, forwards `list[-1]` (0 directly, or resolved via
 * ResolveRelOffsetEntry(record->ownerPtr, val)) to
 * MaybeConfigureSoundSource / MaybeInitMovieSoundSource respectively.
 */
void fn_8002713C(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;

    if (listI[-2] > 0) {
        fn_800CC4C8(listI[-2]);
    }

    if (g_gameStateIndex == 7) {
        s32 val = listI[-1];

        if (val == 0) {
            MaybeConfigureSoundSource(0);
        } else {
            MaybeConfigureSoundSource(ResolveRelOffsetEntry((s32) record->ownerPtr, val));
        }
    } else if (g_gameStateIndex == 0xA) {
        s32 val = listI[-1];

        if (val == 0) {
            MaybeInitMovieSoundSource(0);
        } else {
            MaybeInitMovieSoundSource(ResolveRelOffsetEntry((s32) record->ownerPtr, val));
        }
    }
}
