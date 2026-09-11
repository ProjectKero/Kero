#include <dolphin/types.h>
#include "m2c_macros.h"

/* extern-sweep note: args confirmed real via ground-truth disasm (see
 * game/sweep/sweep_8010A6E8.c's own comment on both). Declared f32 return
 * here matches m2c's local var_f1 inference, but ground truth shows the
 * real callees return s32/BOOL in r3, not f32 - harmless today because
 * retail never reads the return register at any of this file's 3 call
 * sites, so the mismatch costs zero bytes; a real fix needs the still-
 * unclaimed fn_8011DE88/fn_8011DEBC/fn_80118284/fn_8011832C cluster
 * decompiled first. */
extern f32 Thunk_8010A6E8(u8 arg0, void *arg1);
extern f32 Thunk_8010A708(u8 arg0, void *arg1, s32 arg2);
extern s32 fn_80108F34(u16 arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4);
extern void fn_80108FFC(s32 arg0, u8 arg1, s32 arg2);
extern void fn_801090E0(s32 arg0, u16 arg1, u16 arg2);
extern void fn_80109248(s32 arg0);
extern s32 fn_8010A1D8(s32 arg0);
extern f32 fn_80118BF8(void);
extern void fn_801190AC(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5);
extern u32 fn_8011A274(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
extern void fn_8011A3C0(void);

extern u32 lbl_8028D4F0[];
extern u8 lbl_8028D8F0[];
extern u8 lbl_8029C6C0;
extern s8 lbl_8029C6C1;
extern u8 lbl_8029C6C2;
extern void *lbl_8029C6CC;
extern void *lbl_8029C6D8;
extern u8 lbl_8029C6DC;
extern f32 lbl_8029FC50;
extern f32 lbl_8029FC70;
extern f32 lbl_8029FC74;
extern f32 lbl_8029FC84;
extern f32 lbl_8029FC88;
extern f32 lbl_8029FC98;

/**
 * @note Address: 0x8011A770
 * @note Size: 0x82C
 *
 * First-time decompile via m2c + ground-truth disasm cross-check.
 * Runs at most once every 4 calls (lbl_8029C6DC is a simple down-counter
 * gate reset to 3 each real run). Two independent passes:
 *
 * 1. Walks the lbl_8029C6D8 list (own fields: +0x0/+0x4 next/prev,
 *    +0x8 an optional "loop point" node with its own +0x1C sentinel byte,
 *    +0xC an event-list head, +0x10 a bitfield of pending actions,
 *    +0x3C a currently-held voice handle, +0x40/+0x44/+0x46/+0x4C various
 *    per-node parameters), unlinking+releasing any node whose +0x10 bit
 *    0x40000 is set (fn_80109248 releases its voice), otherwise:
 *     - if bit 0x20001 is set, samples the node's current playback
 *       position (fn_801190AC) into 5 local floats (time, volume, pan,
 *       ...).
 *     - if NOT bit 0x80000 (already fully stopped): bit 0x20000 (loop
 *       point reached) branches into a small state machine handling
 *       loop-restart/stop/crossfade-continue depending on further bits
 *       (1/0x40/0x4/2); otherwise polls the currently-held voice via
 *       fn_8010A1D8 and marks it stopped (bit 0x20000 or 0x40000
 *       depending on bit 2) if the voice already finished. If still
 *       playing (+0x3C != -1), maintains a small (lbl_8028D4F0, up to
 *       some max count tracked by lbl_8029C6C2) "active sample" summary
 *       table keyed by +0x40, appending a lbl_8028D8F0-pooled per-node
 *       timestamp entry sorted by playback time, then (if the node just
 *       reached its own loop point per bit 2) releases the voice, else
 *       forwards its current volume/pan(+0xC pan curve)/pitch to the
 *       voice via fn_80108FFC/fn_801090E0 and walks an optional
 *       secondary parameter-automation list (+0xC) dispatching each
 *       entry's own opcode via fn_80108FFC or fn_801090E0 depending on
 *       whether it's below 0x40 or is 0x80/0x84.
 *     - independently of the above, if bit 0x100000 is set (a fade
 *       timer), advances +0x4C by lbl_8029FC98 each call and clears the
 *       bit once +0x4C reaches or passes lbl_8029FC74 (a `cror eq,gt,eq`
 *       instruction m2c couldn't decode directly - the real comparison
 *       is `>=`, not `==`).
 *     - if the node has no held voice at all, and either it has no loop
 *       point or the loop point's own +0x1C is unset, sets bits
 *       0x20000/clears 0x80000 (arms it to try playing) once its
 *       sample time no longer equals lbl_8029FC50 (a sentinel "not yet
 *       started" time value).
 *
 * 2. Walks lbl_8029C6CC (a separate list, own fields +0x0 next, +0x14 a
 *    scale factor, +0x1C/+0x1D two 8-bit target values, +0x20/+0x24 two
 *    sub-objects each with their own +0x1C byte, +0x28 a
 *    "resolved"/"crossfading" bit0/bit31 pair, +0x34 a 4-byte scratch
 *    blend-state block, +0x35/+0x36/+0x37 derived byte fields):
 *    interpolates between the 2 sub-objects' own +0x1C values via
 *    Thunk_8010A6E8 while unresolved, and once the target changes,
 *    finalizes via Thunk_8010A708 or restarts the same interpolation for
 *    the new target - real blend-crossfade bookkeeping, both callees
 *    still unclaimed (game/sweep/sweep_8010A6E8.c's own placeholder
 *    bodies) so their own exact signatures aren't independently
 *    confirmed past this file's own call-site register evidence.
 *
 * NonMatching, 54.1% fuzzy match. Fixed a real m2c decode gap (an
 * undecoded `cror eq,gt,eq` condition-register instruction, the real
 * comparison is `>=` not `==`) and 2 raw float/int bit-reinterpret sites
 * (real pointer type-punning, not numeric casts - `M2C_BITWISE` in this
 * project's own m2c_macros.h is just a plain cast and would be wrong
 * here). Every field offset/call signature verified against ground-truth
 * disasm at a structural level; not chased further given the size and 2
 * still-undecompiled callees (fn_8011A274/fn_801190AC) whose own exact
 * field/argument semantics limit how precisely this function's own
 * struct fields can be named.
 */
void fn_8011A770(void) {
    void *node;

    if (lbl_8029C6DC != 0) {
        lbl_8029C6DC -= 1;
        return;
    }
    lbl_8029C6DC = 3;
    lbl_8029C6C2 = 0;
    lbl_8029C6C1 = 0;
    lbl_8029C6C0 = 0;

    node = lbl_8029C6D8;
    while (node != NULL) {
        void *next = M2C_FIELD(node, void **, 0x0);
        u32 flags = M2C_FIELD(node, u32 *, 0x10);

        if (flags & 0x40000) {
            void *prev = M2C_FIELD(node, void **, 0x0);
            void *nn = M2C_FIELD(node, void **, 0x4);
            if (prev != NULL) {
                M2C_FIELD(prev, void **, 0x4) = nn;
            }
            if (nn != NULL) {
                *(void **) nn = prev;
            } else {
                lbl_8029C6D8 = prev;
            }
            M2C_FIELD(node, u32 *, 0x10) = (u16) M2C_FIELD(node, u32 *, 0x10);
            if (M2C_FIELD(node, s32 *, 0x3C) != -1) {
                fn_80109248(M2C_FIELD(node, s32 *, 0x3C));
            }
        } else {
            f32 sampleTime = 0, vol = 0, pan = 0, panL = 0, panR = 0;

            if (flags & 0x20001) {
                fn_801190AC(node, &sampleTime, &vol, &pan, &panL, &panR);
            }
            flags = M2C_FIELD(node, u32 *, 0x10);

            if (!(flags & 0x80000)) {
                if (flags & 0x20000) {
                    BOOL handled = 0;

                    if ((lbl_8029FC50 == sampleTime) && (flags & 4)) {
                        M2C_FIELD(node, u32 *, 0x10) |= 0x80000;
                        M2C_FIELD(node, u32 *, 0x10) &= ~0x20000;
                        handled = 1;
                    } else if ((lbl_8029FC50 == sampleTime) && (flags & 0x40)) {
                        void *prev = M2C_FIELD(node, void **, 0x0);
                        void *nn = M2C_FIELD(node, void **, 0x4);
                        if (prev != NULL) {
                            M2C_FIELD(prev, void **, 0x4) = nn;
                        }
                        if (nn != NULL) {
                            *(void **) nn = prev;
                        } else {
                            lbl_8029C6D8 = prev;
                        }
                        M2C_FIELD(node, u32 *, 0x10) = (u16) M2C_FIELD(node, u32 *, 0x10);
                        if (M2C_FIELD(node, s32 *, 0x3C) != -1) {
                            fn_80109248(M2C_FIELD(node, s32 *, 0x3C));
                        }
                    } else if (flags & 1) {
                        if (fn_8011A274(node, pan, panL, panR, vol) == 0) {
                            handled = 1;
                        }
                    } else {
                        void *loopPt = M2C_FIELD(node, void **, 0x8);
                        BOOL doAlloc = (loopPt == NULL) || (M2C_FIELD(loopPt, u8 *, 0x1C) != 0xFF);
                        if (doAlloc) {
                            u8 loopVal = (loopPt != NULL) ? M2C_FIELD(loopPt, u8 *, 0x1C) : M2C_FIELD(node, u8 *, 0x46);
                            s32 voice = fn_80108F34(M2C_FIELD(node, u16 *, 0x44), 0x7F, 0x40, loopVal, (flags >> 4) & 1);
                            M2C_FIELD(node, s32 *, 0x3C) = voice;
                            if (voice == -1) {
                                u32 f2 = M2C_FIELD(node, u32 *, 0x10);
                                if (!(f2 & 2)) {
                                    M2C_FIELD(node, u32 *, 0x10) |= 0x40000;
                                    M2C_FIELD(node, u32 *, 0x10) &= ~0x20000;
                                    handled = 1;
                                }
                            } else {
                                handled = 1;
                            }
                        } else {
                            u32 f2 = M2C_FIELD(node, u32 *, 0x10);
                            if (!(f2 & 2)) {
                                M2C_FIELD(node, u32 *, 0x10) |= 0x40000;
                                M2C_FIELD(node, u32 *, 0x10) &= ~0x20000;
                                handled = 1;
                            }
                        }
                    }

                    if (!handled) {
                        goto block42;
                    }
                } else {
                    s32 voice = fn_8010A1D8(M2C_FIELD(node, s32 *, 0x3C));
                    M2C_FIELD(node, s32 *, 0x3C) = voice;
                    if (voice == -1) {
                        u32 f2 = M2C_FIELD(node, u32 *, 0x10);
                        if (f2 & 2) {
                            M2C_FIELD(node, u32 *, 0x10) = f2 | 0x20000;
                        } else {
                            M2C_FIELD(node, u32 *, 0x10) = f2 | 0x40000;
                        }
                    }
block42:
                    if (M2C_FIELD(node, s32 *, 0x3C) != -1) {
                        if (M2C_FIELD(node, u32 *, 0x10) & 1) {
                            u32 *entry = lbl_8028D4F0;
                            s32 i = 0;
                            u8 count = lbl_8029C6C2;
                            u32 key = M2C_FIELD(node, u32 *, 0x40);

                            if ((s32) lbl_8029C6C2 > 0) {
                                while (entry[0] != key) {
                                    entry += 4;
                                    i++;
                                    count--;
                                    if (count == 0) {
                                        break;
                                    }
                                }
                            }
                            if (i == (s32) lbl_8029C6C2) {
                                u8 *e = (u8 *) lbl_8028D4F0 + i * 0x10;
                                M2C_FIELD(e, s32 *, 0x4) = 0;
                                M2C_FIELD(e, s32 *, 0x8) = 0;
                                M2C_FIELD(e, s32 *, 0xC) = 0;
                                M2C_FIELD(e, u32 *, 0x0) = key;
                                lbl_8029C6C2 += 1;
                            }
                            {
                                u8 *e = (u8 *) lbl_8028D4F0 + i * 0x10;
                                void *scan;
                                void *prevScan = NULL;

                                M2C_FIELD(e, u16 *, 0xC) += 1;
                                scan = M2C_FIELD(e, void **, 0x8);
                                while ((scan != NULL) && !(M2C_FIELD(scan, f32 *, 0x4) > sampleTime)) {
                                    prevScan = scan;
                                    scan = M2C_FIELD(scan, void **, 0x0);
                                }
                                {
                                    u8 *newEntry = lbl_8028D8F0 + lbl_8029C6C0 * 0xC;
                                    if (prevScan == NULL) {
                                        M2C_FIELD(e, void **, 0x8) = newEntry;
                                    } else {
                                        *(void **) prevScan = newEntry;
                                    }
                                    lbl_8029C6C0 += 1;
                                    M2C_FIELD(newEntry, void **, 0x0) = scan;
                                    M2C_FIELD(newEntry, void **, 0x8) = node;
                                    M2C_FIELD(newEntry, f32 *, 0x4) = sampleTime;
                                }
                            }
                        }

                        if ((lbl_8029FC50 == sampleTime) && (M2C_FIELD(node, u32 *, 0x10) & 4)) {
                            u32 f2;
                            fn_80109248(M2C_FIELD(node, s32 *, 0x3C));
                            M2C_FIELD(node, s32 *, 0x3C) = -1;
                            f2 = M2C_FIELD(node, u32 *, 0x10);
                            if (f2 & 2) {
                                M2C_FIELD(node, u32 *, 0x10) = f2 | 0x80000;
                            } else {
                                M2C_FIELD(node, u32 *, 0x10) = f2 | 0x40000;
                            }
                        } else {
                            s32 voice2 = M2C_FIELD(node, s32 *, 0x3C);
                            s32 v;
                            u16 pitch;
                            s32 i2;
                            u8 count2;
                            u8 *automation;

                            if (M2C_FIELD(node, u32 *, 0x10) & 0x100000) {
                                f32 t = lbl_8029FC70 * (M2C_FIELD(node, f32 *, 0x4C) * sampleTime);
                                v = (s32) t;
                                if ((u8) v > 0x7F) {
                                    v = 0x7F;
                                }
                                fn_80108FFC(voice2, 7, v);
                            } else {
                                f32 t = lbl_8029FC70 * sampleTime;
                                v = (s32) t;
                                if ((u8) v > 0x7F) {
                                    v = 0x7F;
                                }
                                fn_80108FFC(voice2, 7, v);
                            }

                            v = (s32) (lbl_8029FC84 * (lbl_8029FC74 + pan));
                            if ((u8) v > 0x7F) {
                                v = 0x7F;
                            }
                            fn_80108FFC(voice2, 0xA, v);

                            v = (s32) (lbl_8029FC84 * (lbl_8029FC74 - panL));
                            if ((u8) v > 0x7F) {
                                v = 0x7F;
                            }
                            fn_80108FFC(voice2, 0x83, v);

                            pitch = (u16) (lbl_8029FC88 * panR);
                            if (pitch > 0x3FFF) {
                                pitch = 0x3FFF;
                            }
                            fn_801090E0(voice2, 0x84, pitch);

                            automation = M2C_FIELD(node, u8 **, 0xC);
                            if (automation != NULL) {
                                u8 *entry = M2C_FIELD(automation, u8 **, 0x4);
                                count2 = 0;
                                while (count2 < M2C_FIELD(automation, u8 *, 0x0)) {
                                    u8 opcode = M2C_FIELD(entry, u8 *, 0x0);
                                    if ((opcode < 0x40) || (opcode == 0x80) || (opcode == 0x84)) {
                                        fn_801090E0(voice2, M2C_FIELD(entry, u16 *, 0x2), 0);
                                    } else {
                                        fn_80108FFC(voice2, M2C_FIELD(entry, u8 *, 0x2), 0);
                                    }
                                    entry += 4;
                                    count2++;
                                }
                            }
                        }
                    }
                }
            } else {
                void *loopPt = M2C_FIELD(node, void **, 0x8);
                BOOL cond = (loopPt == NULL) || (M2C_FIELD(loopPt, u8 *, 0x1C) != 0xFF);
                if (cond && (lbl_8029FC50 != sampleTime)) {
                    M2C_FIELD(node, u32 *, 0x10) &= ~0x80000;
                    M2C_FIELD(node, u32 *, 0x10) |= 0x20000;
                }
            }

            if (M2C_FIELD(node, u32 *, 0x10) & 0x100000) {
                M2C_FIELD(node, f32 *, 0x4C) = M2C_FIELD(node, f32 *, 0x4C) + lbl_8029FC98;
                if (M2C_FIELD(node, f32 *, 0x4C) >= lbl_8029FC74) {
                    M2C_FIELD(node, u32 *, 0x10) &= ~0x100000;
                }
            }
        }

        node = next;
    }

    fn_8011A3C0();
    {
        void *blend = lbl_8029C6CC;
        f32 var_f1 = fn_80118BF8();
        while (blend != NULL) {
            void *nextBlend = M2C_FIELD(blend, void **, 0x0);
            u32 state = M2C_FIELD(blend, u32 *, 0x28);
            void *objA = M2C_FIELD(blend, void **, 0x20);
            void *objB = M2C_FIELD(blend, void **, 0x24);

            if (!(state & 0x80000000)) {
                if ((M2C_FIELD(objA, u8 *, 0x1C) != 0xFF) && (M2C_FIELD(objB, u8 *, 0x1C) != 0xFF)) {
                    f32 rate = M2C_FIELD(blend, f32 *, 0x14);
                    M2C_FIELD(blend, s8 *, 0x35) = (s8) (M2C_FIELD(blend, u8 *, 0x1C) * rate);
                    M2C_FIELD(blend, u8 *, 0x36) = 0;
                    M2C_FIELD(blend, s8 *, 0x34) = (s8) (lbl_8029FC70 * rate);
                    if (state & 1) {
                        M2C_FIELD(blend, u8 *, 0x37) = M2C_FIELD(objB, u8 *, 0x1C);
                        var_f1 = Thunk_8010A6E8(M2C_FIELD(objA, u8 *, 0x1C), (u8 *) blend + 0x34);
                    } else {
                        M2C_FIELD(blend, u8 *, 0x37) = M2C_FIELD(objA, u8 *, 0x1C);
                        var_f1 = Thunk_8010A6E8(M2C_FIELD(objB, u8 *, 0x1C), (u8 *) blend + 0x34);
                    }
                    M2C_FIELD(blend, u32 *, 0x28) |= 0x80000000;
                }
            } else {
                u8 a = M2C_FIELD(objA, u8 *, 0x1C);
                if ((a == 0xFF) || (M2C_FIELD(objB, u8 *, 0x1C) == 0xFF)) {
                    u8 b = M2C_FIELD(objB, u8 *, 0x1C);
                    if (((a != 0xFF) && (a == M2C_FIELD(blend, u8 *, 0x1D))) ||
                        ((b != 0xFF) && (b == M2C_FIELD(blend, u8 *, 0x1D)))) {
                        var_f1 = Thunk_8010A708(M2C_FIELD(blend, u8 *, 0x1D), (u8 *) blend + 0x34, *(s32 *) &var_f1);
                    }
                    M2C_FIELD(blend, u32 *, 0x28) &= 0x7FFFFFFF;
                } else {
                    f32 rate = M2C_FIELD(blend, f32 *, 0x14);
                    f32 scaled = a * rate;
                    s32 scaledInt = (s32) scaled;
                    var_f1 = *(f32 *) &scaledInt;
                    M2C_FIELD(blend, s8 *, 0x35) = (s8) scaled;
                    M2C_FIELD(blend, u8 *, 0x36) = 0;
                    M2C_FIELD(blend, s8 *, 0x34) = (s8) (lbl_8029FC70 * rate);
                }
            }

            blend = nextBlend;
        }
    }
}
