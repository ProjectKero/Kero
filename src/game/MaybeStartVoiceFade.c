#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/MaybeStartVoiceFade.h"
#include "game/MaybeReleaseSoundObject.h"
#include "game/MaybeDeactivateSoundObject.h"
#include "game/MaybeSetSoundObjectPosition.h"

/* The 0x20-slot, 0x30-byte-stride voice-fade table this function writes
 * into. Declared as a raw byte array (matching game/PersistentGameState.c's
 * own placeholder declaration for this same .bss object, size 0x600 =
 * 0x20 * 0x30, confirmed via symbols.txt), since only 5 of its per-slot
 * fields are independently understood here - following the same
 * M2C_FIELD-raw-offset convention already used project-wide for this
 * cluster's other opaque structs (dsp/MaybeAllocateSoundObject.c,
 * dsp/MaybeDeactivateSoundObject.c). Per-slot layout confirmed by this
 * function's own real disasm:
 *   +0x00 f32  current  - live/interpolated value, read by some other
 *                         (not yet found) per-frame fade-processing
 *                         routine; left untouched here when starting a
 *                         gradual fade so playback keeps going from
 *                         wherever it currently is.
 *   +0x04 f32  target   - value the fade is heading towards.
 *   +0x08 f32  start    - snapshot of `current` taken at the moment this
 *                         fade was (re)started.
 *   +0x0C f32  konst    - always written as the literal constant 1.0f by
 *                         this function; real consumer not identified.
 *   +0x10 f32  step     - per-frame increment magnitude, `1280.0f / rate`.
 *   +0x28 s32  handle   - caller's handle for a pending post-fade action,
 *                         or -1 for "none".
 *   +0x2C u8   mode     - pending post-fade action code (see below).
 *   +0x2D u8   type     - slot category (0-3), used by the 0xFA/0xFB/0xFC/
 *                         0xFD/0xFE/0xFF sentinel `channel` values below to
 *                         select which slots to touch. */
extern u8 lbl_8027DDC4[0x600];

/* Bitfield: bit N set means slot N of lbl_8027DDC4 has a fade this
 * function just (re)started. Not yet independently named/consumed
 * elsewhere - real reader not found. */
extern u32 lbl_8029C5D0;

/* Real callee (confirmed via game/sweep/sweep_8011D2CC.c, still awaiting
 * its own real name/header - undecompiled at every OTHER call site as of
 * that file's own sweep-era investigation notes): `*arg0 <<= 8`. */
extern void fn_8011D2CC(s32 *arg0);

/* Sets up one voice-fade slot and, for an instant (rate==0) set with a
 * real pending handle, immediately fires the handle's requested cleanup
 * action. Retail duplicates this exact sequence 4 times (once per
 * dispatch case below) rather than sharing a real subroutine (confirmed
 * via disasm - every occurrence is reached by a `b`, never a `bl`), same
 * class of branch duplication as game/MaybeDeactivateSoundObject.c's own
 * MAYBE_SPLICE_FREELIST_594 macro - reproduced here the same way. */
#define VOICE_FADE_APPLY(entryBase, entryHandle, levelFloatExpr)             \
    do {                                                                     \
        u8 *_entry = (entryBase);                                            \
        s32 _handle = (entryHandle);                                         \
        M2C_FIELD(_entry, u8 *, 0x2C) = (u8) mode;                           \
        M2C_FIELD(_entry, s32 *, 0x28) = _handle;                            \
        if (rate16 != 0) {                                                   \
            M2C_FIELD(_entry, f32 *, 0x8) = M2C_FIELD(_entry, f32 *, 0x0);   \
            M2C_FIELD(_entry, f32 *, 0x4) = (levelFloatExpr);                \
            M2C_FIELD(_entry, f32 *, 0xC) = 1.0f;                            \
            M2C_FIELD(_entry, f32 *, 0x10) = 1280.0f / (f32) rate16;         \
        } else {                                                             \
            M2C_FIELD(_entry, f32 *, 0x4) = (levelFloatExpr);                \
            M2C_FIELD(_entry, f32 *, 0x0) = (levelFloatExpr);                \
            if (_handle != -1) {                                            \
                switch (mode) {                                              \
                case 1:                                                      \
                    MaybeReleaseSoundObject(_handle);                        \
                    break;                                                   \
                case 2:                                                      \
                    MaybeDeactivateSoundObject(_handle);                     \
                    break;                                                   \
                case 3:                                                      \
                    MaybeSetSoundObjectPosition(_handle, 0, 0);              \
                    break;                                                   \
                }                                                            \
            }                                                                \
        }                                                                    \
    } while (0)

/**
 * @note Address: 0x801092D0
 * @note Size: 0x530
 *
 * Starts (or instantly applies) a volume/level fade on one or more voice-
 * fade slots of lbl_8027DDC4. `level` (masked to a byte, real range 0-127
 * per game/MaybeAllocateSoundObject.c's own `MaybeStartVoiceFade(0x7F, ...)`
 * call) is converted to a 0.0-1.0 float via `level * (1.0f/127.0f)` -
 * retail's real instruction is `fmuls` by a precomputed reciprocal
 * constant (real DOL byte value 0.007874015718698502, confirmed at its
 * real _SDA2_BASE_-relative address), not a runtime `fdivs`; writing the
 * division in C compiles to the wrong instruction even though the result
 * is numerically identical. `rate` is masked to its low 16 bits and, if
 * nonzero, left-shifted 8 more via the
 * real fn_8011D2CC helper (`rate16 = (rate & 0xFFFF); if (rate16) rate16
 * <<= 8;`) before use - a nonzero rate16 starts a gradual fade (leaves the
 * slot's own `current` value alone, sets `target`/`start`/`konst`/`step`
 * for some other per-frame updater to consume); rate16==0 instead snaps
 * `current` straight to `target` and, if a real (non -1) `handle` was
 * given, immediately performs the `mode`-selected cleanup action on it
 * (1=MaybeReleaseSoundObject, 2=MaybeDeactivateSoundObject, 3=
 * MaybeSetSoundObjectPosition(handle, 0, 0); 0 and 4+ are no-ops) - see
 * dsp/MaybeSetSoundObjectTrackParam.c's own MaybeSetSoundObjectVolume,
 * whose `mode` argument flows straight through from the same source enum.
 *
 * `channel` selects which slot(s):
 *   0xFA/0xFB/0xFD/0xFE - every slot whose own +0x2D type byte exactly
 *     equals 2/3/0/1 respectively (all 4 share one real loop body in
 *     retail - reproduced here via a `goto` into one shared case, not 4
 *     separate loops).
 *   0xFC - every slot with type 2 OR 3 (own separate loop, not shared with
 *     the 0xFA/0xFB case despite the same type values - confirmed
 *     duplicated in retail, no shared `bl`).
 *   0xFF - every slot with type 0 OR 1 (same as 0xFC, own separate loop).
 *   anything else (0x00-0xF9) - `channel` itself is used as a direct
 *     0-0x1F-ish slot index (no bounds check against the real 0x20-slot
 *     table - matches retail exactly, confirmed via disasm), and the
 *     caller's real `handle` (not -1) is stored/used.
 * Every touched slot also sets its own bit (by table index) in the
 * lbl_8029C5D0 bitfield.
 *
 * The scanning cases (0xFA/0xFB/0xFC/0xFD/0xFE/0xFF) always store -1 as
 * the slot's own pending handle (confirmed via disasm - `li r0,-1` /
 * `stw r0,0x28(r29)`, unconditional), so their own handle-triggered
 * cleanup-action code is real but never actually reachable through those
 * 6 dispatch values - only the direct-index (default) case ever supplies
 * a real handle.
 *
 * NonMatching, 89.15% fuzzy (per build/GKREB2/report.json; a raw
 * instruction-by-instruction diff shows 431/492 lines differing since
 * nearly every mismatch is just a register-number substitution, and our
 * compile is 16 bytes/4 instructions longer overall). Every real semantic
 * element is confirmed
 * instruction-for-instruction against retail: the `cmpwi`-cascade binary-
 * search dispatch tree over {0xFA..0xFF} (matches retail's own real
 * compare order exactly, values fd/fb/fc/fa/ff/fe - confirmed this is a
 * real `switch`, not a hand if/else chain, since MWCC's shape here matches
 * game/MaybeSetRenderOption.c's own documented switch-to-branch-chain
 * precedent), the 5-field slot layout/offsets, every float constant
 * (independently confirmed via real DOL byte reads, not guessed - see
 * this file's own struct-layout comment), the mode-switch compare order
 * (2, then 1, then a 4-boundary check, then 3 - also matches retail's own
 * real compare order), and every callee/argument. The entire remaining
 * diff traces to ONE root cause: retail's prologue keeps `level` (r27) as
 * a genuine 5th persistent callee-saved GPR (survives from function entry
 * to whichever one of the 4 dispatch branches actually runs, since retail
 * independently re-derives `(f32)(u8)level` fresh in every branch,
 * including twice within the direct-index case's own 2 sub-branches) on
 * top of the 4 our own compile allocates (channel/mode/handle/loop-index),
 * cascading into a near-total register-number rotation through the whole
 * body - the exact same "5 vs 4 callee-saved GPRs" residual class already
 * documented and accepted project-wide (game/fn_80033380.c,
 * game/fn_800343F8.c, game/fn_80035650.c). Tried and had no effect:
 * hoisting the per-branch `f32 levelFloat` to function scope (this DID
 * fix a separate, real gap - see below - just not this one), hoisting the
 * `u8 *entry`/`u8 type` locals to function scope the same way. Not a
 * decomp-permuter target given the function's size (332 instructions) and
 * that every register swap is a whole-body cascade from one root cause,
 * not an isolated few-instruction tie.
 *
 * Real, now-fixed source bug found along the way: the level-to-float
 * conversion was first written as `level / 127.0f` (a genuine division,
 * numerically correct) but retail's real instruction is `fmuls` by the
 * precomputed reciprocal constant - `level * (1.0f/127.0f)` restores the
 * right instruction (`fmuls`/`fdivs` are not interchangeable for -O4
 * instruction-level matching purposes even though the result is the same
 * float value) and closed roughly 20 raw-diff mismatches by itself.
 */
void MaybeStartVoiceFade(s32 level, s32 rate, s32 channel, s32 mode,
                          s32 handle) {
    s32 rate16 = rate & 0xFFFF;
    u8 chan = (u8) channel;
    s32 j;
    u8 matchType;
    f32 levelFloat;
    u8 *entry;
    u8 type;

    if (rate16 != 0) {
        fn_8011D2CC(&rate16);
    }

    switch (chan) {
    case 0xFA:
        matchType = 2;
        goto matchExactType;
    case 0xFB:
        matchType = 3;
        goto matchExactType;
    case 0xFD:
        matchType = 0;
        goto matchExactType;
    case 0xFE:
        matchType = 1;
    matchExactType: {
        levelFloat = (f32) (u8) level * (1.0f / 127.0f);

        for (j = 0; j < 0x20; j++) {
            entry = &lbl_8027DDC4[j * 0x30];
            if (M2C_FIELD(entry, u8 *, 0x2D) == matchType) {
                VOICE_FADE_APPLY(entry, -1, levelFloat);
                lbl_8029C5D0 |= (1u << j);
            }
        }
        break;
    }
    case 0xFC: {
        levelFloat = (f32) (u8) level * (1.0f / 127.0f);

        for (j = 0; j < 0x20; j++) {
            entry = &lbl_8027DDC4[j * 0x30];
            type = M2C_FIELD(entry, u8 *, 0x2D);
            if (type == 2 || type == 3) {
                VOICE_FADE_APPLY(entry, -1, levelFloat);
                lbl_8029C5D0 |= (1u << j);
            }
        }
        break;
    }
    case 0xFF: {
        levelFloat = (f32) (u8) level * (1.0f / 127.0f);

        for (j = 0; j < 0x20; j++) {
            entry = &lbl_8027DDC4[j * 0x30];
            type = M2C_FIELD(entry, u8 *, 0x2D);
            if (type == 0 || type == 1) {
                VOICE_FADE_APPLY(entry, -1, levelFloat);
                lbl_8029C5D0 |= (1u << j);
            }
        }
        break;
    }
    default: {
        entry = &lbl_8027DDC4[chan * 0x30];
        VOICE_FADE_APPLY(entry, handle, (f32) (u8) level * (1.0f / 127.0f));
        lbl_8029C5D0 |= (1u << chan);
        break;
    }
    }
}
