#include <dolphin/types.h>
#include "m2c_macros.h"

/* Sound-object voice-state array base pointer: fn_80107990 indexes it as
 * `(u8 *) lbl_8029C5D8 + arg0 * 0x404`, a 0x404-byte-stride record per
 * voice. Struct layout almost entirely unconfirmed - accessed via raw
 * byte offsets below (M2C_FIELD), matching real disasm load/store widths
 * exactly; only offsets 0x114/0x118 (a 2-word flag pair tested throughout
 * via `(flags2 & maskB) | (flags1 & maskA)` idioms) and the paired
 * modulation-accumulator fields are structurally understood. */
extern void *lbl_8029C5D8;
extern s64 lbl_8029C5E8; /* real 64-bit OSTime-shaped "current time" global - dtk shows this
                          * as 2 separate 4-byte .sbss symbols (lbl_8029C5E8/lbl_8029C5EC)
                          * but they're read/written together as one 8-byte value (confirmed
                          * via disasm: a plain subfc/subfe 64-bit subtract with no sign-
                          * extension, only possible if this is really one s64, not 2
                          * hi/lo halves reconstructed via shift-or) */

extern u32 fn_8011D548(s32 arg0);
extern s16 TableSin(s32 arg0);
extern u32 fn_80113E44(void *arg0, void *outArg1, void *outArg2);
extern u16 fn_8011C7BC(void *arg0);
extern u16 fn_8011C84C(void *arg0);
extern u16 fn_8011BCEC(s32 arg0, u8 arg1, u8 arg2);
extern s32 fn_80113624(u8 arg0, s32 arg1);
extern s32 MaybeScaleU16ToInt(u16 value);
extern u16 fn_8011C804(void *arg0, s32 arg1);
extern void fn_8011DA08(s32 arg0, u16 arg1);
extern void fn_801087D0(void *a, s32 kind, s32 c);

/* Retail compiles every one of this function's "flags" checks as a flat,
 * branchless AND/XOR/OR sequence testing BOTH +0x118 and +0x114 words at
 * once (confirmed via disasm - not a plain single-word `andi.`/`rlwinm.`
 * test even when one side's mask is 0), matching the shape
 * `((f1 & m1) ^ e1) | ((f2 & m2) ^ e2)) <op> 0` - almost certainly one
 * real shared inline flag-test helper in retail's own source, reproduced
 * here textually so MWCC emits the identical instruction sequence. */
#define FLAG_TEST(f1, m1, e1, f2, m2, e2) \
    ((((f1) & (m1)) ^ (e1)) | (((f2) & (m2)) ^ (e2)))

/**
 * @note Address: 0x80107990
 * @note Size: 0x744
 *
 * First-time decompile via m2c + ground-truth disasm cross-check. Per-frame
 * update for one sound-object "voice" record (a 0x404-byte-stride array
 * based at global `lbl_8029C5D8`, indexed by `arg0`). Runs only if the
 * voice is active (`fn_8011D548(arg0)` or the record's own +0x34 flag is
 * nonzero):
 *  - advances a real 64-bit OSTime-shaped elapsed-time accumulator
 *    (lbl_8029C5E8:lbl_8029C5EC hi:lo, matching the record's own +0x24:+0x28
 *    "last update time" pair) and truncates the delta to 32 bits (`elapsed`)
 *    for every rate computation below - this is the same subfc/subfe 64-bit
 *    subtraction idiom used for other OSTime deltas in this project.
 *  - advances 2 independent modulation-phase accumulators (+0x1BC/+0x1C0
 *    pairs, 0xC bytes apart) through TableSin, latching a "changed" flag
 *    into a 2-byte side table at +0x1D4 when a LFO's quantized output
 *    changes, which ORs 0x1FFF into the record's own +0x214 dirty-flags
 *    word.
 *  - conditionally advances a 2nd single TableSin-driven LFO (+0x148/+0x144
 *    into +0x14C) gated by flags word +0x118 bit 0x2000.
 *  - decays 2 independent pitch/pan "glide" ramps (+0x1B0/+0x1A0 and
 *    +0x1B4/+0x1A4, both driven by +0x1A8/+0x1AC rate-shift fields) toward
 *    their target increments.
 *  - loops twice over a small (+0x170/+0x178/+0x180/+0x188, 4 bytes apart)
 *    envelope/level-follower pair, clamping the result to [0, 0x7F0000].
 *  - if flags bit +0x114:0x200 is set, calls fn_80113E44(record+0x1DC, ...)
 *    to test some external condition and clears that bit plus +0x118:0x1
 *    (a documented "handled once" clear) if it returns nonzero.
 *  - computes a running pitch accumulator `pitch` from a base semitone/cent
 *    pair (+0x12C/+0x12E), an optional vibrato contribution scaled from
 *    +0x1D6/+0x1D7 by fn_8011C84C's return, an optional tremolo-driven term
 *    when +0x118:0x4000 is set, and a portamento re-target check via
 *    fn_8011BCEC(0x41, unk121, unk122) that reloads the glide target
 *    (+0x134/+0x138/+0x13C) when the returned key differs from the cached
 *    +0x132.
 *  - folds in fn_80113624's coarse/fine pitch-bend lookup (scaled through
 *    MaybeScaleU16ToInt for its fractional part) and fn_8011C804's final
 *    per-voice scale, then writes the resulting 16-bit value to +0x206 and
 *    forwards it to fn_8011DA08(arg0, value) and fn_801087D0(record, 0,
 *    0xF00) (a "commit pitch" notification, real 3-arg signature already
 *    confirmed via game/fn_801087D0.h).
 *  - finally, independent of the active gate above, clears a one-shot
 *    "just allocated" flag at +0xA8 and forces +0x214's dirty bits back to
 *    0x1FFF the first time this voice is serviced after allocation.
 *
 * fn_8011BCEC's call always passes 3 registers (r3=0x41, r4=the just-loaded
 * +0x121 byte still live from the preceding gate check, r5=+0x122) -
 * confirmed via ground-truth disasm (no intervening write to r4), not an
 * m2c-guessed 2-argument call. TableSin's own 2 real callers here (m2c
 * initially over-guessed 3 args from incidental register liveness) use
 * its confirmed real 1-argument signature (game/TableSin.c). Needed
 * `-use_lmw_stmw off` (retail's real prologue calls `_savegpr_27`/
 * `_restgpr_27`, not this project's cflags_base default inline stmw/lmw) -
 * same override already documented on dsp/BuildDspCommandBuffer.c/
 * dsp/SortDspTasksByField1C.c for this same audio-engine subsystem.
 *
 * NonMatching, 71.55% fuzzy match (objdiff-cli). Every field offset/call
 * argument/global reference verified against ground-truth disasm; 2 real
 * structural fixes landed (the OSTime-shaped 64-bit accumulator, and
 * writing the +0x170/+0x180 envelope-follower loop as a real decrementing
 * `do {} while` so MWCC picks retail's real mtctr/bdnz hardware-loop form
 * instead of auto-unrolling an ascending `for`). Residual gap: every one of
 * this function's flag checks compiles to retail's real disasm as a full
 * `((f1&m1)^e1)|((f2&m2)^e2)` 6-instruction sequence even when one side's
 * mask is a literal 0 - our compile of the textually-identical C
 * (FLAG_TEST macro above) gets constant-folded by MWCC down to a single
 * `rlwinm.` on the nonzero side, at every one of the ~8 call sites - not
 * chased further given the size of this function; likely retail's real
 * source expresses this via a shared inline helper whose argument
 * substitution folds differently under MWCC than the same expression
 * written out textually, not a logic bug (the underlying condition is
 * confirmed correct either way, since the folded-away side always has a
 * literal-0 mask).
 */
void fn_80107990(s32 arg0) {
    void *obj = (u8 *) lbl_8029C5D8 + arg0 * 0x404;

    if (fn_8011D548(arg0) != 0 || M2C_FIELD(obj, u32 *, 0x34) != 0) {
        s64 curTime = lbl_8029C5E8;
        s32 elapsed;
        s32 i;
        u8 *p;
        s32 pitch;
        s32 pitchLo;
        u16 finalPitch;

        elapsed = (s32) (curTime - M2C_FIELD(obj, s64 *, 0x24));
        M2C_FIELD(obj, s64 *, 0x24) = curTime;

        for (i = 0; i < 2; i++) {
            p = (u8 *) obj + i * 0xC;
            if (M2C_FIELD(p, u32 *, 0x1C0) != 0) {
                u32 rate = M2C_FIELD(p, u32 *, 0x1C0);
                u32 accum;
                s16 val;

                M2C_FIELD(p, u32 *, 0x1BC) += elapsed;
                accum = M2C_FIELD(p, u32 *, 0x1BC);
                M2C_FIELD(p, s16 *, 0x1C4) =
                    TableSin((s32) (((accum % rate) * 0x10) / (rate >> 8)));
                val = M2C_FIELD(p, s16 *, 0x1C4);
                if (val != M2C_FIELD(p, s16 *, 0x1C6)) {
                    M2C_FIELD(p, s16 *, 0x1C6) = val;
                    if (M2C_FIELD(obj, u8 *, 0x1D4 + i) != 0) {
                        M2C_FIELD(obj, u8 *, 0x1D4 + i) = 0;
                        M2C_FIELD(obj, s32 *, 0x214) |= 0x1FFF;
                    }
                }
            }
        }

        if (FLAG_TEST(M2C_FIELD(obj, s32 *, 0x118), 0x2000, 0, M2C_FIELD(obj, s32 *, 0x114), 0, 0) != 0) {
            u32 rate2 = M2C_FIELD(obj, u32 *, 0x144);

            M2C_FIELD(obj, s32 *, 0x148) += elapsed;
            M2C_FIELD(obj, s32 *, 0x14C) = (s16) TableSin(
                (s32) (((M2C_FIELD(obj, u32 *, 0x148) % rate2) * 0x10) / (rate2 >> 8)));
        }

        if ((M2C_FIELD(obj, u8 *, 0x1B8) | M2C_FIELD(obj, u8 *, 0x1B9)) != 0) {
            s32 stepHi = (elapsed * 0x10) & 0x0FFFFFF0;
            s32 stepLo = elapsed & 0x0FFFFFFF;

            if (M2C_FIELD(obj, u8 *, 0x1B8) != 0) {
                M2C_FIELD(obj, s32 *, 0x1B0) -= stepHi;
                if (M2C_FIELD(obj, s32 *, 0x1B0) <= 0) {
                    M2C_FIELD(obj, s32 *, 0x1B0) = M2C_FIELD(obj, u8 *, 0x1B8) << 0x10;
                    M2C_FIELD(obj, s32 *, 0x1A0) = 0;
                } else {
                    M2C_FIELD(obj, s32 *, 0x1A0) +=
                        (M2C_FIELD(obj, s32 *, 0x1A8) >> 0xC) * stepLo;
                }
            }
            if (M2C_FIELD(obj, u8 *, 0x1B9) != 0) {
                M2C_FIELD(obj, s32 *, 0x1B4) -= stepHi;
                if (M2C_FIELD(obj, s32 *, 0x1B4) <= 0) {
                    M2C_FIELD(obj, s32 *, 0x1B4) = M2C_FIELD(obj, u8 *, 0x1B9) << 0x10;
                    M2C_FIELD(obj, s32 *, 0x1A4) = 0;
                } else {
                    M2C_FIELD(obj, s32 *, 0x1A4) +=
                        (M2C_FIELD(obj, s32 *, 0x1AC) >> 0xC) * stepLo;
                }
            }
        }

        p = obj;
        i = 2;
        do {
            if (M2C_FIELD(p, s32 *, 0x170) != M2C_FIELD(p, s32 *, 0x180)) {
                M2C_FIELD(p, s32 *, 0x188) -= elapsed;
                if (M2C_FIELD(p, s32 *, 0x188) <= 0) {
                    M2C_FIELD(p, s32 *, 0x170) = M2C_FIELD(p, s32 *, 0x180);
                    M2C_FIELD(p, s32 *, 0x188) = 0;
                } else {
                    s32 newVal = M2C_FIELD(p, s32 *, 0x180) -
                        (((u32) M2C_FIELD(p, s32 *, 0x188) >> 8) * M2C_FIELD(p, s32 *, 0x178));
                    if (newVal < 0) {
                        newVal = 0;
                    } else if (newVal > 0x7F0000) {
                        newVal = 0x7F0000;
                    }
                    M2C_FIELD(p, s32 *, 0x170) = newVal;
                }
                M2C_FIELD(obj, s32 *, 0x114) |= 0x2000;
            }
            p = (u8 *) p + 4;
            i--;
        } while (i != 0);

        if (FLAG_TEST(M2C_FIELD(obj, s32 *, 0x118), 0, 0, M2C_FIELD(obj, s32 *, 0x114), 0x200, 0) != 0) {
            u16 sp8;
            u16 spA;
            if (fn_80113E44((u8 *) obj + 0x1DC, &spA, &sp8) != 0) {
                M2C_FIELD(obj, s32 *, 0x118) &= ~1;
                M2C_FIELD(obj, s32 *, 0x114) &= ~0x200;
            }
        }

        pitch = (M2C_FIELD(obj, u16 *, 0x12C) << 0x10) +
            (((s32)(s8) M2C_FIELD(obj, s8 *, 0x12E) << 0x10) / 100);

        {
            u16 key;
            if (FLAG_TEST(M2C_FIELD(obj, s32 *, 0x118), 0x10030, 0, M2C_FIELD(obj, s32 *, 0x114), 0, 0) != 0) {
                if (M2C_FIELD(obj, u8 *, 0x121) != 0xFF) {
                    key = fn_8011C7BC(obj);
                    M2C_FIELD(obj, u16 *, 0x1D8) = key;
                } else {
                    goto skipPortamento;
                }
            } else {
                key = M2C_FIELD(obj, u16 *, 0x1D8);
            }
            if ((s32) key != 0x2000) {
                s32 rel = (s32) key - 0x2000;
                if (rel < 0) {
                    pitch += M2C_FIELD(obj, u8 *, 0x1D6) * rel * 8;
                } else {
                    pitch += M2C_FIELD(obj, u8 *, 0x1D7) * rel * 8;
                }
            }
        }
skipPortamento:

        if (FLAG_TEST(M2C_FIELD(obj, s32 *, 0x118), 0x2000, 0, M2C_FIELD(obj, s32 *, 0x114), 0, 0) != 0) {
            u16 depth = fn_8011C84C(obj);
            s16 detune = M2C_FIELD(obj, s16 *, 0x150);
            s32 vib = (M2C_FIELD(obj, u8 *, 0x140) << 8) + ((M2C_FIELD(obj, u8 *, 0x141) << 8) / 100);
            s32 lfo;

            if (detune != 0) {
                vib += (detune * ((s32) depth >> 7)) >> 7;
            }
            if (FLAG_TEST(M2C_FIELD(obj, s32 *, 0x118), 0x4000, 0, M2C_FIELD(obj, s32 *, 0x114), 0, 0) != 0) {
                lfo = (M2C_FIELD(obj, s32 *, 0x14C) * ((s32) depth >> 7)) >> 7;
            } else {
                lfo = M2C_FIELD(obj, s32 *, 0x14C);
            }
            pitch += (vib * lfo) >> 4;
        }

        if (M2C_FIELD(obj, u8 *, 0x121) != 0xFF) {
            u16 key2 = fn_8011BCEC(0x41, M2C_FIELD(obj, u8 *, 0x121), M2C_FIELD(obj, u8 *, 0x122));
            if ((key2 != M2C_FIELD(obj, u16 *, 0x132)) ||
                (FLAG_TEST(M2C_FIELD(obj, s32 *, 0x118), 0x21000, 0x20000, M2C_FIELD(obj, s32 *, 0x114), 0, 0) == 0)) {
                if (key2 <= 0x1F80) {
                    M2C_FIELD(obj, s32 *, 0x118) &= ~0x400;
                } else {
                    if ((FLAG_TEST(M2C_FIELD(obj, s32 *, 0x118), 0x400, 0, M2C_FIELD(obj, s32 *, 0x114), 0, 0) == 0) &&
                        (FLAG_TEST(M2C_FIELD(obj, s32 *, 0x118), 0x20000, 0, M2C_FIELD(obj, s32 *, 0x114), 0, 0) == 0)) {
                        if (M2C_FIELD(obj, u8 *, 0x131) == 1) {
                            if ((M2C_FIELD(obj, s32 *, 0x118) & 0x1000) == 0) {
                                M2C_FIELD(obj, s32 *, 0x13C) = 0;
                            } else {
                                M2C_FIELD(obj, s32 *, 0x13C) = M2C_FIELD(obj, s32 *, 0x134);
                            }
                        } else {
                            M2C_FIELD(obj, s32 *, 0x13C) = M2C_FIELD(obj, s32 *, 0x134);
                        }
                        M2C_FIELD(obj, s32 *, 0x138) = M2C_FIELD(obj, u8 *, 0x130) << 0x10;
                    }
                    M2C_FIELD(obj, s32 *, 0x118) |= 0x400;
                }
                M2C_FIELD(obj, s32 *, 0x118) |= 0x1000;
                M2C_FIELD(obj, u16 *, 0x132) = key2;
            }
        }

        pitchLo = pitch;
        if (FLAG_TEST(M2C_FIELD(obj, s32 *, 0x118), 0x400, 0, M2C_FIELD(obj, s32 *, 0x114), 0, 0) != 0) {
            u32 span = (u32) (M2C_FIELD(obj, s32 *, 0x134) - M2C_FIELD(obj, s32 *, 0x13C)) >> 8;
            if (span > 0) {
                s32 cur = M2C_FIELD(obj, s32 *, 0x138);
                s32 next = cur + ((elapsed * ((pitch - cur) >> 8)) / (s32) span);
                M2C_FIELD(obj, s32 *, 0x138) = next;
                if (((cur < pitch) && (next < pitch)) || ((cur > pitch) && (next > pitch))) {
                    pitchLo = M2C_FIELD(obj, s32 *, 0x138);
                    M2C_FIELD(obj, s32 *, 0x13C) += elapsed;
                } else {
                    M2C_FIELD(obj, s32 *, 0x13C) = M2C_FIELD(obj, s32 *, 0x134);
                }
            }
        }

        if (FLAG_TEST(M2C_FIELD(obj, s32 *, 0x118), 0, 0, M2C_FIELD(obj, s32 *, 0x114), 0x200, 0) != 0) {
            pitchLo += (M2C_FIELD(obj, s16 *, 0x204) * (M2C_FIELD(obj, s32 *, 0x1E4) >> 0x10)) >> 7;
        }

        {
            s32 bend = fn_80113624((u8) (pitchLo >> 0x10), M2C_FIELD(obj, s32 *, 0x124)) << 0x10;
            if ((u16) pitchLo != 0) {
                s32 bendLo = bend >> 0x10;
                bend += (u16) pitchLo * (MaybeScaleU16ToInt((u16) bendLo) - bendLo);
            }
            {
                s32 sum = M2C_FIELD(obj, s32 *, 0x1A4) + (M2C_FIELD(obj, s32 *, 0x1A0) + bend);
                finalPitch = (u16) (((u32) (sum >> 0x10) * fn_8011C804(obj, M2C_FIELD(obj, s32 *, 0x1A0))) >> 0xD);
            }
            M2C_FIELD(obj, u16 *, 0x206) = finalPitch;
            fn_8011DA08(arg0, finalPitch);
            fn_801087D0(obj, 0, 0xF00);
        }
    }

    if (M2C_FIELD(obj, u8 *, 0xA8) != 0) {
        M2C_FIELD(obj, u8 *, 0xA8) = 0;
        M2C_FIELD(obj, s32 *, 0x214) = 0x1FFF;
    }
}
