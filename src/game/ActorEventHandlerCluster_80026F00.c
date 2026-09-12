#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/ConfigureSoundSource.h"
#include "game/ForwardActorResultFromGameStateSaveScreen.h"
#include "game/PlayUISound.h"
#include "game/fn_8006FB68.h"
#include "game/fn_80070E44.h"
#include "game/sweep_800CC44C.h"
#include "game/ResolveRelOffsetEntry.h"

/* MaybeGetLanguage's real signature (s32 unused) - game/GetLanguage.h -
 * takes one parameter it's confirmed (True 100%) to ignore entirely,
 * always returning g_gameSettings.language. This call site's own
 * compiled bytes call it with zero C-visible arguments; kept local. */
extern s32 MaybeGetLanguage(void);
extern s8 lbl_8029BC80[4];
extern u8 *lbl_8029C0A8;

/**
 * @note Address: 0x80026F00
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. This
 * variant's getter (fn_8006FB68) is still unconfirmed. True 100%.
 * Graduated out of the sweep pile.
 */
void MaybeForwardValueToDestField0x10_17(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_8006FB68(list[-1]);
}

/**
 * @note Address: 0x80026F34
 * @note Size: 0x104
 *
 * Entry 506 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: caches MaybeGetLanguage()'s result; if
 * `list[-6] > 0`, plays a UI sound. If g_gameStateIndex==GAME_STATE_RESULTS and a fresh
 * MaybeGetLanguage() call returns 1 and `list[-6] != 0`, returns early.
 * Otherwise, if g_gameStateIndex==GAME_STATE_RESULTS, looks up `list[lbl_8029BC80[lang]
 * - 1]` and forwards it (0 directly, or resolved via
 * ResolveRelOffsetEntry(record->ownerPtr, val) - same helper
 * game/ActorEventHandlerCluster_8002B998.c uses, but without the `+4`) to
 * MaybeConfigureSoundSource. If instead g_gameStateIndex==GAME_STATE_SAVE_SCREEN, same
 * lookup/resolve shape but forwards to MaybeInitSaveScreenSoundSource.
 * g_gameStateIndex is re-read fresh at each check (never cached).
 */
void OpPlayUISoundAndRouteLanguageIndexedSoundSource(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    s32 language = MaybeGetLanguage();

    if (listI[-6] > 0) {
        MaybePlayUISound(listI[-6]);
    }

    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        if (MaybeGetLanguage() == 1 && listI[-6] != 0) {
            return;
        }
    }

    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        s32 val = listI[lbl_8029BC80[language] - 1];

        if (val == 0) {
            MaybeConfigureSoundSource(0);
        } else {
            MaybeConfigureSoundSource(ResolveRelOffsetEntry((s32) record->ownerPtr, val));
        }
    } else if (g_gameStateIndex == GAME_STATE_SAVE_SCREEN) {
        s32 val = listI[lbl_8029BC80[language] - 1];

        if (val == 0) {
            MaybeInitSaveScreenSoundSource(0);
        } else {
            MaybeInitSaveScreenSoundSource(ResolveRelOffsetEntry((s32) record->ownerPtr, val));
        }
    }
}

/**
 * @note Address: 0x80027038
 * @note Size: 0x104
 *
 * Entry 505 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same shape as
 * OpPlayUISoundAndRouteLanguageIndexedSoundSource above, but forwards
 * `list[-6]` to fn_800CC4C8 instead of MaybePlayUISound.
 */
void OpForwardValueAndRouteLanguageIndexedSoundSource(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;
    s32 language = MaybeGetLanguage();

    if (listI[-6] > 0) {
        fn_800CC4C8(listI[-6]);
    }

    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        if (MaybeGetLanguage() == 1 && listI[-6] != 0) {
            return;
        }
    }

    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        s32 val = listI[lbl_8029BC80[language] - 1];

        if (val == 0) {
            MaybeConfigureSoundSource(0);
        } else {
            MaybeConfigureSoundSource(ResolveRelOffsetEntry((s32) record->ownerPtr, val));
        }
    } else if (g_gameStateIndex == GAME_STATE_SAVE_SCREEN) {
        s32 val = listI[lbl_8029BC80[language] - 1];

        if (val == 0) {
            MaybeInitSaveScreenSoundSource(0);
        } else {
            MaybeInitSaveScreenSoundSource(ResolveRelOffsetEntry((s32) record->ownerPtr, val));
        }
    }
}

/**
 * @note Address: 0x8002713C
 * @note Size: 0xA4
 *
 * Entry 414 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Simplified sibling of
 * OpPlayUISoundAndRouteLanguageIndexedSoundSource/
 * OpForwardValueAndRouteLanguageIndexedSoundSource above (no
 * language-table lookup): if `list[-2] > 0`, forwards it to fn_800CC4C8.
 * Then, if g_gameStateIndex is GAME_STATE_RESULTS or GAME_STATE_SAVE_SCREEN,
 * forwards `list[-1]` (0 directly, or resolved via
 * ResolveRelOffsetEntry(record->ownerPtr, val)) to
 * MaybeConfigureSoundSource / MaybeInitSaveScreenSoundSource respectively.
 */
void OpForwardValueAndRouteResolvedSoundSource(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;

    if (listI[-2] > 0) {
        fn_800CC4C8(listI[-2]);
    }

    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        s32 val = listI[-1];

        if (val == 0) {
            MaybeConfigureSoundSource(0);
        } else {
            MaybeConfigureSoundSource(ResolveRelOffsetEntry((s32) record->ownerPtr, val));
        }
    } else if (g_gameStateIndex == GAME_STATE_SAVE_SCREEN) {
        s32 val = listI[-1];

        if (val == 0) {
            MaybeInitSaveScreenSoundSource(0);
        } else {
            MaybeInitSaveScreenSoundSource(ResolveRelOffsetEntry((s32) record->ownerPtr, val));
        }
    }
}

/**
 * @note Address: 0x800271E0
 * @note Size: 0x78
 *
 * Entry 304 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: dest->result defaults to -1. If `list[-1]` is
 * negative, resets g_levelTransitionParams' own +0xA8..+0xAB bytes to
 * -1 and its own +0x2 byte (a small ring-buffer count/cursor) to 0, and
 * returns. Otherwise, if that count is already >= 4 it's clamped to 3
 * for this call's own use (the persistent counter is left untouched in
 * that case); otherwise the persistent counter is written back as
 * count+1, but THIS call still uses the pre-increment count. Either
 * way, the resulting count selects a slot at +0xA8+count that gets
 * `list[-1]` written into it, and dest->result is set to that count.
 * NonMatching: correct control flow/values throughout (the second half
 * is byte-exact), but the first (negative) branch has a residual
 * register-reuse gap - retail reuses the same register that holds -1
 * for both dest->result and the 4 byte stores, our codegen loads a
 * fresh 0xFF byte constant instead. 2026-09-04: tried an explicit
 * shared `negOne` local reused via `(u8) negOne` at all 5 sites - zero
 * effect, MWCC still re-materializes 0xff independently; ran the
 * permuter (isolated base.c, ~890 iterations, base score 140) which
 * found a marginal improvement (125) but nowhere near 0 - not
 * chased further. 2026-09-10: retried the same `negOne` local WITHOUT
 * the `(u8)` cast (plain `s32 negOne = -1;` assigned directly into the
 * u8 array, relying on implicit narrowing) - byte-identical output to
 * the cast version, confirming this is a genuine MWCC register-alloc
 * limitation across the branch, not a source-shape artifact.
 */
void OpRecordLevelTransitionValueSlot(ActorEventRecord *record, void *list) {
    s32 *listI = (s32 *) list;

    record->result = -1;

    if (listI[-1] < 0) {
        g_levelTransitionParams[0xAB] = -1;
        g_levelTransitionParams[0xAA] = -1;
        g_levelTransitionParams[0xA9] = -1;
        g_levelTransitionParams[0xA8] = -1;
        g_levelTransitionParams[0x2] = 0;
        return;
    }

    {
        s32 count = g_levelTransitionParams[0x2];

        if (count < 4) {
            g_levelTransitionParams[0x2] = (u8) (count + 1);
        } else {
            count = 3;
        }

        g_levelTransitionParams[count + 0xA8] = (u8) listI[-1];
        record->result = count;
    }
}

/**
 * @note Address: 0x80027258
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. This
 * variant's getter (fn_80070E44) is still unconfirmed. True 100%.
 * Graduated out of the sweep pile.
 */
void MaybeForwardValueToDestField0x10_10(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80070E44(list[-1]);
}

/**
 * @note Address: 0x8002728C
 * @note Size: 0x10
 *
 * Reads the message-channel history byte at *lbl_8029C0A8 into
 * dest->result. Reached only through g_actorInitValueHandlers. True
 * 100%. Graduated out of the sweep pile as one unit with its sibling
 * below, which shifts the same history byte.
 */
void MaybeForwardMessageChannelByte(ActorEventRecord *dest) {
    dest->result = *lbl_8029C0A8;
}

/**
 * @note Address: 0x8002729C
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Shifts the message-channel history at lbl_8029C0A8: current byte
 * moves to [1] (the "previous" slot), [0] is reset to 1, and the
 * third byte (a signed flag) is cleared. Sibling of
 * MaybeForwardMessageChannelByte above and
 * game/ActorEventHandlerCluster_80027300.c's
 * MaybeForwardMessageChannelIsNine, all sharing the same global.
 */
void MaybeShiftMessageChannelHistory(void) {
    lbl_8029C0A8[1] = lbl_8029C0A8[0];
    lbl_8029C0A8[0] = 1;
    *(s8 *) (lbl_8029C0A8 + 2) = 0;
}

/**
 * @note Address: 0x800272C4
 * @note Size: 0x20
 *
 * Entry 477 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: sets bit 0x4 of g_levelTransitionParams' own
 * +0x96 u16 flags field (same field ForwardLevelTransitionFlagBits.c
 * ORs into), then writes `list[-1]` into its own +0x28 byte.
 */
void OpSetLevelTransitionByte(ActorEventRecord *record, void *list) {

    *(u16 *) (g_levelTransitionParams + 0x96) |= 0x4;
    g_levelTransitionParams[0x28] = (u8) ARG(s32, 1);
}
