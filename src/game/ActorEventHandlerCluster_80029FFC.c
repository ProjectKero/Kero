#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/GameState.h"
#include "game/SaveSlotState.h"
#include "game/AmbientSoundChannel.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/AttachMessageTextureCacheEntry.h"
#include "game/InitSmoothedRumbleValue.h"
#include "game/sweep_8013F710.h"
#include "game/StateByte8029C142Cluster.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
#include "game/OpCheckSoundEngineKeyCache.h"
#include "game/OpForwardActorInitValue4.h"
#include "game/OpForwardAmbientSoundChannelIfEnabled.h"
#include "game/OpForwardCounterByte0x141.h"
#include "game/OpForwardEndingStateByte.h"
#include "game/OpForwardZeroTwoValues1.h"
#include "game/OpIncrementCounterByte0x141.h"
#include "game/OpResetCounterByte0x141.h"
#include "game/OpSetActorFlagsAndField0x18.h"

/* GetEndingStateByte's real return type (u8) is a genuine,
 * unfixable dual-prototype mismatch, same class as game/
 * ActorEventHandlerCluster_8002D488.c's GetActorSubStateFlagByte -
 * independently re-verified this pass (switching just the return type
 * to u8 here reproduces the documented 91.25% fuzzy match exactly, a
 * real extra zero-extend this call site's own bytes don't have). */
extern s32 GetEndingStateByte(void);

extern f32 lbl_8029CFCC;
extern f32 lbl_8029CFD0;
extern const f32 kActorEventFloatZero; /* 0.0f, see e.g. ActorEventHandlerCluster_8002772C.c */
extern f32 lbl_8029CFD4;
extern u8 lbl_8029C174[1];
extern u8 lbl_8029C141;

/**
 * @note Address: 0x80029FFC
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * `stack` is unused. If `g_screenFadeOverlay` is active, `record->result =
 * (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration)`; else if
 * `g_fadeState` is active, same compare on it; else `record->result = 1`.
 */
void OpGetGrowStateProgressComplete(ActorEventRecord *record, void *stack) {
    s32 result;

    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
            result = 1;
        } else {
            result = 0;
        }
        record->result = result;
        return;
    }
    if (g_fadeState.phase != 0) {
        if (g_fadeState.elapsed >= g_fadeState.duration) {
            result = 1;
        } else {
            result = 0;
        }
        record->result = result;
        return;
    }
    record->result = 1;
}

/**
 * @note Address: 0x8002A078
 * @note Size: 0x98
 * @note Match: 100%
 *
 * Entry 440 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. Clears `g_screenFadeOverlay`'s
 * active flag, calls `AttachMessageTextureCacheEntry(g_fadeState,
 * fn_800B9B10(5))`, `InitSmoothedRumbleValue(g_fadeState, stack[-1],
 * lbl_8029CFCC, lbl_8029CFD0, kActorEventFloatZero, lbl_8029CFD4)`, then
 * `fn_8013F710(g_fadeState, 1)`. If `g_fadeState`'s active flag came back
 * exactly 1, also sets bit 0 of its own `unk3` byte. True 100%.
 */
void OpInitSecondGrowState(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    g_screenFadeOverlay.kind = SCREEN_FADE_OVERLAY_KIND_INACTIVE;
    AttachMessageTextureCacheEntry(&g_fadeState, (void *) fn_800B9B10(5));
    InitSmoothedRumbleValue(&g_fadeState, argStack[-1], lbl_8029CFCC, lbl_8029CFD0, kActorEventFloatZero, lbl_8029CFD4);
    fn_8013F710((s8 *) &g_fadeState, 1);

    if (g_fadeState.phase == 1) {
        g_fadeState.flags |= 1;
    }
}

extern f32 lbl_8029BFFC[2]; /* real {scale,scale} float pair, GQR2 byte-dequantize scale factor */
extern f32 lbl_8029CFA8;
extern void SetScreenFadeOverlayThresholds(ScreenFadeOverlay *overlay, s32 mode, void *rect0, void *rect1, f32 w, f32 h); /* real reduced 6-arg call shape (r3/r4/r5/r6/f1/f2), same as game/LevelStateUpdate.c's own local declaration - see include/game/SetScreenFadeOverlayThresholds.h's own note about other reduced-arg call sites */

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x8002A110
 * @note Size: 0xB4
 * @note Match: 100%
 *
 * Entry 8 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via a raw
 * table-bytes scan of the retail DOL. Unpacks 2 words (`stack[-3]`,
 * `stack[-2]`), each holding 4 packed BYTES (not 16-bit samples - GQR2 is
 * configured for byte dequantize project-wide, same idiom as
 * game/DrawChampionAimRibbon.c's own g_colorQuantizeScale255 quantize-store, just
 * the load/dequantize direction), into 2 float-pair scratch buffers via
 * real Gekko paired-single `psq_l ..., 0, qr2` dequantize loads scaled
 * by `lbl_8029BFFC`, then calls `SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, stack[-4],
 * scratch1, scratch2, stack[-1]_as_float, lbl_8029CFA8)` (the SAME
 * reduced-arg overlay-setup call LevelStateUpdate.c/CharacterSelectState.c
 * use elsewhere) and sets `g_screenFadeOverlay`'s own active-flag bit if its
 * mode byte reads 1. `record` (r3) is genuinely unused - overwritten
 * before its first real use. Real GQR2 math hand-transcribed as inline
 * asm per this project's established ps_* convention (m2c cannot decode
 * `psq_l`/`ps_mul`/`psq_st`).
 *
 * TRUE 100% match (was a 2.2%-fuzzy empty stub). 2 real levers needed
 * beyond a literal instruction transcription: `scratch1`/`scratch2` need
 * `__attribute__((aligned(16)))` to reproduce retail's dynamic 16-byte
 * stack-realignment prologue (`clrlwi`/`subfic`/`stwux`, not a plain
 * `stwu`) - same class as this project's other aligned-local-array
 * cases; and each pointer-register local (`src1`/`src2`/`scalep`/
 * `dst2`) needed its own `{ }`-scoped declaration placed exactly where
 * retail first materializes that address, not hoisted to the top of one
 * flat block - same "split the asm islands to control hoisting" lesson
 * as game/Vec3NormalizeH.c's own fn_80140E6C.
 */
void OpSetScreenFadeOverlayRects(ActorEventRecord *record, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    f32 scratch1[4] __attribute__((aligned(16)));
    f32 scratch2[4] __attribute__((aligned(16)));
    register f32 *dst1 = scratch1;
    s32 word1 = stack[-3];
    register f32 ps0, ps1, ps2, ps3;

    {
        register u8 *src1 = (u8 *) &word1;
        ASM {
            psq_l ps2, 0(src1), 0, 2
            psq_l ps1, 2(src1), 0, 2
        }
    }

    {
        register f32 *scalep = lbl_8029BFFC;
        register f32 *dst2 = scratch2;

        ASM {
            psq_l ps0, 0(scalep), 0, 0
            ps_mul ps2, ps2, ps0
            ps_mul ps1, ps1, ps0
            psq_st ps2, 0(dst1), 0, 0
            psq_st ps1, 8(dst1), 0, 0
        }

        {
            s32 word2 = stack[-2];
            register u8 *src2 = (u8 *) &word2;
            ASM {
                psq_l ps3, 0(src2), 0, 2
                psq_l ps1, 2(src2), 0, 2
                ps_mul ps3, ps3, ps0
                ps_mul ps1, ps1, ps0
                psq_st ps3, 0(dst2), 0, 0
                psq_st ps1, 8(dst2), 0, 0
            }
        }
    }

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, stack[-4], scratch1, scratch2, *(f32 *) &stack[-1], lbl_8029CFA8);

    if (g_screenFadeOverlay.kind == SCREEN_FADE_OVERLAY_KIND_VISUAL) {
        g_screenFadeOverlay.flags |= 1;
    }
}

/**
 * @note Address: 0x8002A1C4
 * @note Size: 0x18
 * @note Match: 100%
 *
 * Event-forwarder: ORs the 0x40 bit into dest->flags1 and stores
 * stack[-1] into dest->field0x18. Reached only through
 * g_actorEventOpcodeTable.
 */
void OpSetActorFlagsAndField0x18(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->flags1 |= 0x40;
    dest->field0x18 = stack[-1];
}

/**
 * @note Address: 0x8002A1DC
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Event-forwarder: stores GetEndingStateByte()'s return value into
 * dest->result. Reached only through g_actorEventOpcodeTable.
 */
void OpForwardEndingStateByte(ActorEventRecord *dest, void *stack) {
    dest->result = GetEndingStateByte();
}

/**
 * @note Address: 0x8002A20C
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Entry 496 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. Stores `stack[-1]` (truncated
 * to a byte) into `lbl_8029C174`, sets `g_gameStateFlags`'s
 * pending-transition bit, and requests a transition to
 * `GAME_STATE_ENDING` (18) - the same idiom as
 * HubTransitionAwaitSaveSlotSelectLoad.c's `g_nextGameStateIndex = ...;
 * g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;`. True 100%.
 */
void OpRequestEndingTransition(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    lbl_8029C174[0] = (u8) argStack[-1];
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_ENDING;
}

/**
 * @note Address: 0x8002A22C
 * @note Size: 0x64
 * @note Match: 100%
 *
 * Entry 484 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `key = stack[-1] + 1`. If `key` matches
 * `g_currentSaveSlot`'s own `unk6`/`unk7`/`unk8` byte (a small 3-slot
 * recently-used key cache), `dest->result = 3`; otherwise `dest->result
 * = g_currentSaveSlot[stack[-1]]->unk9` (a byte, indexed by
 * stack[-1] directly off the state base - likely a per-key data table
 * starting right after the 3-slot cache).
 *
 * TRUE 100% (raw_bytes_match 25/25). The old `raw`/`key` register-role
 * swap (raw in retail's r6/key in r4, opposite in ours) was fixed by
 * declaring `key` textually BEFORE `raw` (even though `raw` is computed
 * first and `key` depends on it) - declaration order affects register
 * class assignment here independent of the actual init/use order,
 * same general class as [[kero_and_operand_order_byte_temp]] but for
 * plain register choice rather than a commutative-op operand order.
 */
void OpCheckSoundEngineKeyCache(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *state = (u8 *) g_currentSaveSlot;
    s32 key;
    s32 raw = stack[-1];
    key = raw + 1;

    if (state[6] == key) {
        dest->result = 3;
        return;
    }
    if (state[7] == key) {
        dest->result = 3;
        return;
    }
    if (state[8] == key) {
        dest->result = 3;
        return;
    }
    dest->result = state[raw + 9];
}

/**
 * @note Address: 0x8002A290
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Forwards a hardcoded 0
 * plus 2 argSlots values (real pan/volume inputs, forwarded 2 calls
 * deep to MaybeSetSoundChannelVolume - see game/AmbientSoundChannel.c)
 * to the already-named MaybeSetAmbientSoundChannelVolume, discarding its
 * return value.
 */
void OpForwardZeroTwoValues1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeSetAmbientSoundChannelVolume(0, stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002A2C0
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Event-forwarder shape: if g_currentSaveSlot's own +0xB6 bgmVolume field
 * (include/game/GameSettings.h/SaveSlotState.h) has bit 2 set (bgmVolume
 * is a 0-3 slider, so this fires at levels 2/3), forwards `stack[-1]` (the
 * requested channel+1) to SetAmbientSoundChannel; otherwise forwards
 * 0 (stop). TRUE 100% match, confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_8002A2C0_text.s).
 */
void OpForwardAmbientSoundChannelIfEnabled(ActorEventRecord *owner, void *stack) {
    s32 channelPlusOne;

    if (((SaveSlotData *) g_currentSaveSlot)->bgmVolume & 2) {
        channelPlusOne = ((s32 *) stack)[-1];
    } else {
        channelPlusOne = 0;
    }
    SetAmbientSoundChannel(0, channelPlusOne);
}

/**
 * @note Address: 0x8002A300
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Forwards to fn_80094BF4 (same shape as OpForwardActorInitValue,
 * game/ForwardActorInitValue.c). Reached through the
 * g_actorEventOpcodeTable dispatch table (0x80166C58, 508 entries).
 */
void OpForwardActorInitValue4(ActorEventRecord *unused, void *ctx) {
    fn_80094BF4(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002A324
 * @note Size: 0xC
 * @note Match: 100%
 *
 * A cohesive, retail-contiguous trio operating on the same global byte
 * counter lbl_8029C141, all reached only through g_actorEventOpcodeTable
 * and 0-arg (no `stack` use): a getter forwarding the counter into
 * dest->result, an incrementer, and a reset-to-0. All 3 confirmed TRUE
 * 100%. Graduated out of the sweep pile as one unit - real meaning of the
 * counter unconfirmed.
 */
void OpForwardCounterByte0x141(ActorEventRecord *dest, void *stack) {
    dest->result = lbl_8029C141;
}

/**
 * @note Address: 0x8002A330
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Increments lbl_8029C141 by 1.
 */
void OpIncrementCounterByte0x141(ActorEventRecord *record, void *stack) {
    lbl_8029C141 += 1;
}

/**
 * @note Address: 0x8002A340
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Resets lbl_8029C141 to 0.
 */
void OpResetCounterByte0x141(ActorEventRecord *record, void *stack) {
    lbl_8029C141 = 0;
}
