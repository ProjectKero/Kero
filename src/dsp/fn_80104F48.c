#include <dolphin/types.h>
#include "m2c_macros.h"

/* Sound-object MIDI-style event handler. arg0 is an event record: +0x14
 * is the event type (switched on below), +0xC/+0x10/+0x15/+0x8 are other
 * per-event fields whose exact meaning is unconfirmed beyond their use
 * here. lbl_8029C598 is the current sound object (same global
 * dsp/fn_80105FEC.c uses). The repeated "read a byte, if bit 0x80 is
 * set it's a 2-byte little/big continuation value, else a plain 7-bit
 * value" block (4 near-identical copies below) is a real MIDI-style
 * variable-length duration decoder - kept duplicated per real branch,
 * matching retail's own disasm (no shared helper), per this project's
 * established branch-duplication convention. */
extern void *lbl_8029C598;
extern void *lbl_8029C594;
extern s32 lbl_8029C590;
extern u8 lbl_8029C58C;
extern void *lbl_8027D870;
extern u8 lbl_8027E604[0x100];

extern s32 fn_80104D30(u8 arg0);
extern void MaybeDispatchSoundObjectEvent(void *arg0, s32 *arg1, s32 arg2);
extern void fn_8011B4D0(s32 arg0, u8 arg1, u8 arg2, u8 arg3);
extern void fn_8011BAD8(s32 arg0, u8 arg1, u8 arg2, u16 arg3);
extern void fn_8011BBFC(u8 arg0, u8 arg1, s32 arg2);
extern void fn_80109248(s32 arg0);
/* 13-argument call - 6 in registers (m2c-confirmed) plus 7 more spilled to
 * the caller's outgoing-argument stack area (r1+8..r1+0x20); the exact
 * argument split past register 6 is not independently re-verified beyond
 * m2c's own register-liveness-based reconstruction - see this file's own
 * doc comment. */
extern s32 fn_80107534(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4, u8 arg5,
                        s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12);

/**
 * @note Address: 0x80104F48
 * @note Size: 0xA94
 *
 * First-time decompile via m2c + ground-truth disasm cross-check. A
 * MIDI-style sound-object event dispatcher, switched on arg0->unk14:
 *  - case 4: note-on init - looks up 2 duration values (a VLQ-style
 *    variable-length decode, see file's own top comment) from a
 *    per-object instrument table (lbl_8029C598->unk118), builds a new
 *    voice-envelope record at lbl_8029C598 + arg0->unk15*0x2C + 0x364,
 *    resolves a note-name lookup table entry (unk10/unk94 depending on
 *    whether the note index is 9), and forwards a CC7 (volume) update via
 *    fn_8011B4D0 if the note record's own unk5 field isn't the 0xFF
 *    "unset" sentinel (the 4th fn_8011B4D0 argument is that SAME unk5
 *    value, reused directly from the just-evaluated `if` condition - not
 *    an m2c-guessed 3-argument call).
 *  - case 0 (the largest case): if the high bit of arg0->unkC->unk2 is
 *    set, it's a "control change"-style sub-event further switched on
 *    unk3 & 0x7F: 0 = re-resolve the note-name table entry (same lookup
 *    as case 4); 1 = forward via fn_8011B4D0(0x82, ...); 0x68/0x69/0x6A/
 *    0x79/0x7B = a handful of named engine commands (flush pending
 *    MaybeDispatchSoundObjectEvent, set/offset a per-note pan/volume
 *    table entry, silence a note via fn_8011BBFC, or drain both
 *    unkE64/unkE68 free-lists onto unkE6C - same drain idiom as
 *    dsp/fn_80105FEC.c); anything else forwards via fn_8011B4D0 with the
 *    raw sub-event id (temp_r3_3) as its own event-type argument. If the
 *    high bit is instead clear, it's a real "note on" - clamps a
 *    transposed pitch/velocity pair through arg0->unk10->unkC's own
 *    per-note offsets, allocates a new voice-priority node from the
 *    lbl_8029C594 freelist, inserts it into the target note-table slot's
 *    own priority-sorted list (unkE64[slot], sorted descending by a
 *    computed priority `unkC`), then requests an actual voice via the
 *    13-argument fn_80107534 (a real voice/sample lookup+allocation call -
 *    see this file's own doc comment on the exact stack-argument split,
 *    not independently re-verified past m2c's own reconstruction) and
 *    releases the just-inserted node back to lbl_8029C594 if it returned
 *    the -1 "no voice available" sentinel.
 *  - case 1/case 2: advance a VLQ-decoded pitch/volume ramp accumulator
 *    (unk20/unk22 or unk14/unk16) and forward the new value via
 *    fn_8011BAD8.
 *  - case 3: sets bit 0 of *arg2 (an out-parameter) and returns 0
 *    immediately (no fn_80104D30 fallthrough).
 *  - every other case (and the fallthrough after cases 0/1/2/4) calls
 *    fn_80104D30(arg0->unk15) as a shared tail.
 *
 * Calls MaybeDispatchSoundObjectEvent (case 0x68 above) - a real mutual-
 * reference between the 2 functions, both landed this same session.
 *
 * NonMatching, 62.7% fuzzy match. Every field offset/global reference
 * verified against ground-truth disasm; 2 real m2c argument bugs fixed
 * (the case-4 fn_8011B4D0 call's real 4th argument is the same `unk5`
 * byte just tested by the enclosing `if`, not a 3-argument call; the
 * real function signature is 3 args, not m2c's guessed 5 - the 4th/5th
 * "arguments" are dead-on-every-path register-liveness artifacts, never
 * actually read before being overwritten). The 13-argument fn_80107534
 * call's exact stack-argument split past register 6 is NOT independently
 * re-verified beyond m2c's own reconstruction (see this file's own
 * comment on that extern) - a plausible source of remaining diff.
 */
s32 fn_80104F48(void *arg0, u16 arg1, s32 *arg2) {
    u16 var_r4 = arg1;
    u16 var_r7;
    u8 eventType = M2C_FIELD(arg0, u8 *, 0x14);

    switch (eventType) {
    case 4: {
        void *note = M2C_FIELD(arg0, void **, 0xC);
        void *instTable = M2C_FIELD(lbl_8029C598, void **, 0x118);
        void *entry = (u8 *) instTable + M2C_FIELD(instTable, s32 *, M2C_FIELD(note, u8 *, 0x8) * 4);
        void *rec = (u8 *) lbl_8029C598 + M2C_FIELD(arg0, u8 *, 0x15) * 0x2C + 0x364;
        u32 durA, durB;
        void *p;

        M2C_FIELD(rec, void **, 0x8) = (u8 *) entry + 0xC;
        M2C_FIELD(rec, s32 *, 0x0) = 0;
        M2C_FIELD(rec, s32 *, 0x4) = M2C_FIELD(note, s32 *, 0x0);
        M2C_FIELD(rec, void **, 0xC) = note;

        durA = M2C_FIELD(entry, u32 *, 0x4);
        if (durA != 0) {
            u8 *ptr = (u8 *) instTable + durA;
            u8 b0 = ptr[0];
            u8 b1 = ptr[1];
            u16 dur;
            u8 *next;

            if (b0 == 0x80 && b1 == 0) {
                next = NULL;
                dur = 0;
            } else {
                u16 raw;
                u8 *p2;
                if (b0 & 0x80) {
                    p2 = ptr + 2;
                    raw = (b1 & ~0x7F00) | ((b0 << 8) & 0x7F00);
                } else {
                    raw = b0;
                    p2 = ptr + 1;
                }
                if (p2[0] & 0x80) {
                    u16 hi = (p2[1] & ~0x7F00) | ((p2[0] << 8) & 0x7F00);
                    next = p2 + 2;
                    M2C_FIELD(rec, s16 *, 0x16) = (s16) (hi | ((hi * 2) & 0x8000));
                } else {
                    next = p2 + 1;
                    M2C_FIELD(rec, s16 *, 0x16) = (s16) (s8) (u8) (p2[0] | ((p2[0] * 2) & 0x80));
                }
                dur = raw;
            }
            M2C_FIELD(rec, void **, 0x10) = next;
            M2C_FIELD(rec, s32 *, 0x18) = (next != NULL) ? (s32) dur : 0x7FFFFFFF;
        } else {
            M2C_FIELD(rec, s32 *, 0x18) = 0x7FFFFFFF;
        }
        M2C_FIELD(rec, s32 *, 0x14) = 0x2000;

        durB = M2C_FIELD(entry, u32 *, 0x8);
        if (durB != 0) {
            u8 *ptr = (u8 *) instTable + durB;
            u8 b0 = ptr[0];
            u8 b1 = ptr[1];
            u16 dur = 0;
            u8 *next;

            if (b0 == 0x80 && b1 == 0) {
                next = NULL;
            } else {
                u16 raw;
                u8 *p2;
                if (b0 & 0x80) {
                    p2 = ptr + 2;
                    raw = (b1 & ~0x7F00) | ((b0 << 8) & 0x7F00);
                } else {
                    raw = b0;
                    p2 = ptr + 1;
                }
                dur = raw;
                if (p2[0] & 0x80) {
                    u16 hi = (p2[1] & ~0x7F00) | ((p2[0] << 8) & 0x7F00);
                    next = p2 + 2;
                    M2C_FIELD(rec, s16 *, 0x22) = (s16) (hi | ((hi * 2) & 0x8000));
                } else {
                    next = p2 + 1;
                    M2C_FIELD(rec, s16 *, 0x22) = (s16) (s8) (u8) (p2[0] | ((p2[0] * 2) & 0x80));
                }
            }
            M2C_FIELD(rec, void **, 0x1C) = next;
            M2C_FIELD(rec, s32 *, 0x24) = (next != NULL) ? (s32) dur : 0x7FFFFFFF;
        } else {
            M2C_FIELD(rec, s32 *, 0x24) = 0x7FFFFFFF;
        }
        M2C_FIELD(rec, s32 *, 0x20) = 0;

        p = M2C_FIELD(lbl_8029C598, void **, 0x118);
        M2C_FIELD(rec, u8 *, 0x28) = M2C_FIELD(p, u8 *, M2C_FIELD(p, s32 *, 0x8) + M2C_FIELD(arg0, u8 *, 0x15));

        {
            u8 noteIdx = M2C_FIELD(note, u8 *, 0x4);
            if (noteIdx != 0xFF) {
                u8 slot = M2C_FIELD(rec, u8 *, 0x28);
                M2C_FIELD(&lbl_8027D870, u16 *, (lbl_8029C590 << 5) + ((slot * 2) & 0x1FE)) = 0xFFFF;
                if (slot != 9) {
                    u8 idx = M2C_FIELD((u8 *) lbl_8029C598 + noteIdx, u8 *, 0x14);
                    if (idx != 0xFF) {
                        u8 *nameEntry = (u8 *) M2C_FIELD(lbl_8029C598, u8 **, 0x10) + idx * 6;
                        u8 *slotRec = (u8 *) lbl_8029C598 + slot * 4;
                        M2C_FIELD(slotRec, u16 *, 0xE70) = *(u16 *) nameEntry;
                        M2C_FIELD(slotRec, u8 *, 0xE72) = nameEntry[2];
                        M2C_FIELD(slotRec, u8 *, 0xE73) = nameEntry[3];
                    }
                } else {
                    u8 idx = M2C_FIELD((u8 *) lbl_8029C598 + noteIdx, u8 *, 0x98);
                    if (idx != 0xFF) {
                        u8 *nameEntry = (u8 *) M2C_FIELD(lbl_8029C598, u8 **, 0x94) + idx * 6;
                        u8 *slotRec = (u8 *) lbl_8029C598 + slot * 4;
                        M2C_FIELD(slotRec, u16 *, 0xE70) = *(u16 *) nameEntry;
                        M2C_FIELD(slotRec, u8 *, 0xE72) = nameEntry[2];
                        M2C_FIELD(slotRec, u8 *, 0xE73) = nameEntry[3];
                    }
                }
            }
            if (M2C_FIELD(note, u8 *, 0x5) != 0xFF) {
                fn_8011B4D0(7, M2C_FIELD(rec, u8 *, 0x28), (u8) lbl_8029C590, M2C_FIELD(note, u8 *, 0x5));
            }
        }
        return fn_80104D30(M2C_FIELD(arg0, u8 *, 0x15));
    }

    case 0: {
        void *note = M2C_FIELD(arg0, void **, 0xC);
        void *ctx = M2C_FIELD(arg0, void **, 0x10);
        u8 statusByte = M2C_FIELD(note, u8 *, 0x2);
        u8 dataByte = M2C_FIELD(note, u8 *, 0x3);
        u8 slot = M2C_FIELD(ctx, u8 *, 0x28);

        if (statusByte & 0x80) {
            u8 sub = dataByte & 0x7F;
            switch (dataByte) {
            case 0: {
                u8 idx0 = statusByte & 0x7F;
                M2C_FIELD(&lbl_8027D870, u16 *, (lbl_8029C590 << 5) + ((slot * 2) & 0x1FE)) = 0xFFFF;
                if (slot != 9) {
                    u8 idx = M2C_FIELD((u8 *) lbl_8029C598 + idx0, u8 *, 0x14);
                    if (idx != 0xFF) {
                        u8 *nameEntry = (u8 *) M2C_FIELD(lbl_8029C598, u8 **, 0x10) + idx * 6;
                        u8 *slotRec = (u8 *) lbl_8029C598 + slot * 4;
                        M2C_FIELD(slotRec, u16 *, 0xE70) = *(u16 *) nameEntry;
                        M2C_FIELD(slotRec, u8 *, 0xE72) = nameEntry[2];
                        M2C_FIELD(slotRec, u8 *, 0xE73) = nameEntry[3];
                    }
                } else {
                    u8 idx = M2C_FIELD((u8 *) lbl_8029C598 + idx0, u8 *, 0x98);
                    if (idx != 0xFF) {
                        u8 *nameEntry = (u8 *) M2C_FIELD(lbl_8029C598, u8 **, 0x94) + idx * 6;
                        u8 *slotRec = (u8 *) lbl_8029C598 + slot * 4;
                        M2C_FIELD(slotRec, u16 *, 0xE70) = *(u16 *) nameEntry;
                        M2C_FIELD(slotRec, u8 *, 0xE72) = nameEntry[2];
                        M2C_FIELD(slotRec, u8 *, 0xE73) = nameEntry[3];
                    }
                }
                break;
            }
            case 1:
                fn_8011B4D0(0x82, slot, (u8) lbl_8029C590, statusByte & 0x7F);
                break;
            default:
                if ((dataByte & 0x80) == 0x80) {
                    switch (sub) {
                    case 0x68:
                        if (M2C_FIELD(lbl_8029C598, u8 *, 0xEE0) != 0) {
                            /* +0xEDC genuinely stores a pointer (dsp/
                             * MaybeDispatchSoundObjectEvent.c writes it via
                             * M2C_FIELD(dst, s32 **, 0xEDC) = arg1) - read
                             * it back the same way, matching the real
                             * function's own s32* out-param. Same 4-byte
                             * word load either way, zero codegen effect. */
                            MaybeDispatchSoundObjectEvent((u8 *) lbl_8029C598 + 0xEB4, M2C_FIELD(lbl_8029C598, s32 **, 0xEDC), 1);
                            M2C_FIELD(lbl_8029C598, u8 *, 0xEE0) = 0;
                        }
                        break;
                    case 0x69:
                        M2C_FIELD(&lbl_8027D870, u16 *, (lbl_8029C590 << 5) + ((slot * 2) & 0x1FE)) = statusByte & 0x7F;
                        break;
                    case 0x6A:
                        M2C_FIELD(&lbl_8027D870, u16 *, (lbl_8029C590 << 5) + ((slot * 2) & 0x1FE)) = (statusByte & 0x7F) + 0x80;
                        break;
                    case 0x79:
                        fn_8011BBFC(slot, (u8) lbl_8029C590, 0);
                        break;
                    case 0x7B: {
                        s32 i, base;
                        for (i = 0, base = 0; i < 2; i++, base += 4) {
                            void *n = M2C_FIELD((u8 *) lbl_8029C598 + base, void **, 0xE64);
                            while (n != NULL) {
                                void *next = M2C_FIELD(n, void **, 0x0);
                                void *nn;
                                fn_80109248(M2C_FIELD(n, s32 *, 0x8));
                                nn = M2C_FIELD(n, void **, 0x0);
                                M2C_FIELD((u8 *) lbl_8029C598 + base, void **, 0xE64) = nn;
                                if (nn != NULL) {
                                    M2C_FIELD(nn, void **, 0x4) = 0;
                                }
                                {
                                    void *pool = M2C_FIELD(lbl_8029C598, void **, 0xE6C);
                                    M2C_FIELD(n, void **, 0x0) = pool;
                                    if (pool != NULL) {
                                        M2C_FIELD(pool, void **, 0x4) = n;
                                    }
                                }
                                M2C_FIELD(lbl_8029C598, void **, 0xE6C) = n;
                                n = next;
                            }
                        }
                        break;
                    }
                    default:
                        fn_8011B4D0(sub, slot, (u8) lbl_8029C590, statusByte & 0x7F);
                        break;
                    }
                }
                break;
            }
        } else {
            u8 tableIdx = M2C_FIELD(arg0, u8 *, 0x15);
            void *chan = (u8 *) lbl_8029C598 + ((tableIdx >> 3) & 0x1C);
            if (M2C_FIELD(chan, s32 *, 0x11C) & (1 << (tableIdx & 0x1F))) {
                u32 nameOff = (slot * 4) & 0x3FC;
                if (M2C_FIELD((u8 *) lbl_8029C598 + nameOff, u16 *, 0xE70) != (u16) -1) {
                    void *offs = M2C_FIELD(ctx, void **, 0xC);
                    s32 v0 = statusByte + (s8) M2C_FIELD(offs, s8 *, 0xA);
                    s32 v1 = dataByte + (s8) M2C_FIELD(offs, s8 *, 0xB);
                    u8 clampedPitch = (v0 > 0x7F) ? 0x7F : (u8) (v0 & ~(v0 >> 31));
                    u8 clampedVel = (v1 > 0x7F) ? 0x7F : (u8) (v1 & ~(v1 >> 31));
                    void *node = lbl_8029C594;

                    if (node != NULL) {
                        void *next = M2C_FIELD(node, void **, 0x0);
                        void *prev = NULL;
                        void *scan;
                        lbl_8029C594 = next;
                        if (next != NULL) {
                            M2C_FIELD(next, void **, 0x4) = NULL;
                        }
                        M2C_FIELD(node, s32 *, 0xC) = M2C_FIELD(arg0, u8 *, 0x8) + M2C_FIELD(note, s32 *, 0x4);
                        M2C_FIELD(node, s8 *, 0x10) = (s8) var_r4;
                        M2C_FIELD(node, u8 *, 0x11) = M2C_FIELD((u8 *) lbl_8029C598 + (u8) var_r4 * 0x38, u8 *, 0x1518);
                        scan = M2C_FIELD((u8 *) lbl_8029C598 + M2C_FIELD(node, u8 *, 0x11) * 4, void **, 0xE64);
                        for (;;) {
                            if (scan == NULL) {
                                M2C_FIELD(node, void **, 0x4) = prev;
                                if (prev != NULL) {
                                    M2C_FIELD(prev, void **, 0x0) = node;
                                } else {
                                    M2C_FIELD((u8 *) lbl_8029C598 + M2C_FIELD(node, u8 *, 0x11) * 4, void **, 0xE64) = node;
                                }
                                M2C_FIELD(node, void **, 0x0) = NULL;
                                break;
                            } else if (M2C_FIELD(scan, s32 *, 0xC) > M2C_FIELD(node, s32 *, 0xC)) {
                                M2C_FIELD(node, void **, 0x0) = scan;
                                M2C_FIELD(node, void **, 0x4) = prev;
                                if (prev != NULL) {
                                    M2C_FIELD(prev, void **, 0x0) = node;
                                } else {
                                    M2C_FIELD((u8 *) lbl_8029C598 + M2C_FIELD(node, u8 *, 0x11) * 4, void **, 0xE64) = node;
                                }
                                M2C_FIELD(scan, void **, 0x4) = node;
                                break;
                            } else {
                                prev = scan;
                                scan = M2C_FIELD(scan, void **, 0x0);
                            }
                        }
                    }
                    if (node != NULL) {
                        u8 tblIdx2 = M2C_FIELD(arg0, u8 *, 0x15);
                        u8 phase = M2C_FIELD(lbl_8029C598, u8 *, 0xEE1);
                        void *nameRec = (u8 *) lbl_8029C598 + nameOff;
                        s32 result;

                        result = fn_80107534(
                            M2C_FIELD(nameRec, u8 *, 0xE72), M2C_FIELD(nameRec, u8 *, 0xE73),
                            clampedPitch, clampedVel, 0x40, (u8) lbl_8029C590,
                            (s32) var_r4,
                            0,
                            (s32) tblIdx2,
                            M2C_FIELD((u8 *) lbl_8029C598 + tblIdx2, u8 *, 0x324),
                            (s32) (s16) ((s32) (-(s32) (s8) lbl_8029C58C | (s8) lbl_8029C58C) >> 0x1F),
                            (s32) phase,
                            (s32) lbl_8027E604[(phase * 2) & 0x1FE]);
                        M2C_FIELD(node, s32 *, 0x8) = result;
                        if ((u32) result == (u32) -1) {
                            void *nn = M2C_FIELD(node, void **, 0x0);
                            void *pp = M2C_FIELD(node, void **, 0x4);
                            if (nn != NULL) {
                                M2C_FIELD(nn, void **, 0x4) = pp;
                            }
                            if (pp != NULL) {
                                M2C_FIELD(pp, void **, 0x0) = nn;
                            } else {
                                M2C_FIELD((u8 *) lbl_8029C598 + M2C_FIELD(node, u8 *, 0x11) * 4, void **, 0xE64) = nn;
                            }
                            M2C_FIELD(node, void **, 0x0) = lbl_8029C594;
                            if (lbl_8029C594 != NULL) {
                                M2C_FIELD(lbl_8029C594, void **, 0x4) = node;
                            }
                            M2C_FIELD(node, void **, 0x4) = NULL;
                            lbl_8029C594 = node;
                        }
                    }
                }
            }
        }
        return fn_80104D30(M2C_FIELD(arg0, u8 *, 0x15));
    }

    case 2: {
        void *rec = M2C_FIELD(arg0, void **, 0x10);
        u8 *ptr;
        u16 dur;

        M2C_FIELD(rec, u16 *, 0x14) += M2C_FIELD(rec, u16 *, 0x16);
        ptr = M2C_FIELD(rec, u8 **, 0x10);
        if (ptr != NULL) {
            u8 b0 = ptr[0];
            u8 b1 = ptr[1];
            u8 *next;
            if (b0 == 0x80 && b1 == 0) {
                next = NULL;
                var_r7 = 0;
            } else {
                u8 *p2;
                if (b0 & 0x80) {
                    p2 = ptr + 2;
                    var_r7 = (b1 & ~0x7F00) | ((b0 << 8) & 0x7F00);
                } else {
                    var_r7 = b0;
                    p2 = ptr + 1;
                }
                if (p2[0] & 0x80) {
                    u16 hi = (p2[1] & ~0x7F00) | ((p2[0] << 8) & 0x7F00);
                    next = p2 + 2;
                    M2C_FIELD(rec, s16 *, 0x16) = (s16) (hi | ((hi * 2) & 0x8000));
                } else {
                    next = p2 + 1;
                    M2C_FIELD(rec, s16 *, 0x16) = (s16) (s8) (u8) (p2[0] | ((p2[0] * 2) & 0x80));
                }
            }
            M2C_FIELD(rec, void **, 0x10) = next;
            if (next != NULL) {
                M2C_FIELD(rec, s32 *, 0x18) += var_r7;
            } else {
                M2C_FIELD(rec, s32 *, 0x18) = 0x7FFFFFFF;
            }
        } else {
            M2C_FIELD(rec, s32 *, 0x18) = 0x7FFFFFFF;
        }
        dur = M2C_FIELD(rec, u16 *, 0x14);
        fn_8011BAD8(0x80, M2C_FIELD(rec, u8 *, 0x28), (u8) lbl_8029C590, dur);
        return fn_80104D30(M2C_FIELD(arg0, u8 *, 0x15));
    }

    case 1: {
        void *rec = M2C_FIELD(arg0, void **, 0x10);
        u8 *ptr;
        u16 dur;

        M2C_FIELD(rec, u16 *, 0x20) += M2C_FIELD(rec, u16 *, 0x22);
        ptr = M2C_FIELD(rec, u8 **, 0x1C);
        if (ptr != NULL) {
            u8 b0 = ptr[0];
            u8 b1 = ptr[1];
            u8 *next;
            if (b0 == 0x80 && b1 == 0) {
                next = NULL;
                var_r7 = 0;
            } else {
                u8 *p2;
                if (b0 & 0x80) {
                    p2 = ptr + 2;
                    var_r7 = (b1 & ~0x7F00) | ((b0 << 8) & 0x7F00);
                } else {
                    var_r7 = b0;
                    p2 = ptr + 1;
                }
                if (p2[0] & 0x80) {
                    u16 hi = (p2[1] & ~0x7F00) | ((p2[0] << 8) & 0x7F00);
                    next = p2 + 2;
                    M2C_FIELD(rec, s16 *, 0x22) = (s16) (hi | ((hi * 2) & 0x8000));
                } else {
                    next = p2 + 1;
                    M2C_FIELD(rec, s16 *, 0x22) = (s16) (s8) (u8) (p2[0] | ((p2[0] * 2) & 0x80));
                }
            }
            M2C_FIELD(rec, void **, 0x1C) = next;
            if (next != NULL) {
                M2C_FIELD(rec, s32 *, 0x24) += var_r7;
            } else {
                M2C_FIELD(rec, s32 *, 0x24) = 0x7FFFFFFF;
            }
        } else {
            M2C_FIELD(rec, s32 *, 0x24) = 0x7FFFFFFF;
        }
        dur = M2C_FIELD(rec, u16 *, 0x20);
        fn_8011BAD8(1, M2C_FIELD(rec, u8 *, 0x28), (u8) lbl_8029C590, dur);
        return fn_80104D30(M2C_FIELD(arg0, u8 *, 0x15));
    }

    case 3:
        *arg2 |= 1;
        return 0;

    default:
        return fn_80104D30(M2C_FIELD(arg0, u8 *, 0x15));
    }
}
