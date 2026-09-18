#include <dolphin/types.h>
#include <math.h>
#include "m2c_macros.h"
#include "dsp/fn_80105FEC.h"
#include "dsp/fn_80105B50.h"
#include "dsp/fn_80106B88.h"
#include "dsp/fn_80109800.h"
#include "game/GetValidVoiceIndex.h"
#include "game/fn_80109248.h"

/* Sound-object record fields confirmed by cross-reference against
 * dsp/MaybeAllocateSoundObject.c (same struct, same lbl_8029C59C free-list/
 * lbl_8029C5A4 active-list head globals): unk0/unk4 are the active-list
 * next/prev pointers, unk9 is the object's own pool-slot index, unkEB0 is
 * the channel byte passed to fn_80109800, unk14E4 is the optional
 * "external mix table" pointer (arg3->unk10 & 0x80000000 in
 * MaybeAllocateSoundObject), unk14E8 is the single-voice (or, when
 * unk14E4 is set, 16-voice-at-0x38-stride) doppler-mix record whose own
 * +0x1C field MaybeAllocateSoundObject zeroes (0x14E8+0x1C=0x1504, the
 * first field of that same unrolled-16 zero loop), unkE64/unkE68/unkE6C
 * are 3 separate freelist-style singly-linked node-pool heads (all
 * zeroed by MaybeAllocateSoundObject), and unk1508/150C/1510/1514 (per
 * one of 16 0x38-stride slots starting at absolute offset 0x1508) are 2
 * pairs of full 32-bit phase-accumulator/carry counters (confirmed lwz/stw,
 * not lhz/sth, despite m2c's own local-variable type guess of u16). */
extern void *lbl_8029C598; /* "current object being serviced" cursor global */
extern void *lbl_8029C59C; /* free-list head */
extern void *lbl_8029C594; /* a 3rd freelist (node-pool) head, distinct from the object pool */
extern void *lbl_8029C5A4; /* active-object list head */
extern s32 lbl_8029C590;
extern s8 lbl_8029C58C;
extern f32 lbl_8029FB38;
extern f32 lbl_8029FB3C;
extern f32 lbl_8029FB40;
extern f64 lbl_8029FB48;

extern f64 ForwardToFn800FC4AC(f32 arg0);

/**
 * @note Address: 0x80105FEC
 * @note Size: 0x9F4
 * @note Match: 58.74% (fuzzy)
 *
 * First-time decompile via m2c + ground-truth disasm cross-check. Real
 * return type is void, not the s32 the pre-existing extern placeholder
 * header guessed (include/dsp/fn_80105FEC.h, referenced by
 * game/DebugMarker.c's own MaybeRunDebugMarkerCallback as a bare
 * `fn_80105FEC(0x100);` statement that never used the return value) -
 * confirmed via disasm: the early `arg0 == 0` exit branches straight to
 * the epilogue with no `r3` set at all, and there's no other `blr` site
 * that sets `r3` either. Header corrected to `void fn_80105FEC(s32)`.
 *
 * Walks the ENTIRE active sound-object list (lbl_8029C5A4, the same list
 * MaybeAllocateSoundObject links new objects onto) once per call, and for
 * each object:
 *  - caches it as the "current object" (lbl_8029C598), caches its slot
 *    index (lbl_8029C590) and a per-channel byte from fn_80109800.
 *  - branches on whether unk14E4 (an optional external mix-table pointer)
 *    is set: NULL means a single doppler-mix voice at unk14E8; non-NULL
 *    means 16 independent per-channel voices at unk14E8+i*0x38 (retail
 *    genuinely duplicates the whole per-voice body across both branches -
 *    same real branch-duplication pattern as elsewhere in this project,
 *    not refactored into one shared helper here either).
 *  - for each such voice: advances its 8-byte doppler ID/value list
 *    (unk4, walked as `list = list + 8` until an ID of -1) via
 *    fn_80106B88, then computes a fresh doppler pitch ratio through
 *    ForwardToFn800FC4AC (whose own body just tail-calls the still-undecompiled
 *    fn_800FC4AC per game/sweep/sweep_800FE98C.c) and floor() (the real
 *    MSL libm function - confirmed single-argument via disasm, m2c had
 *    over-guessed extra args from incidental register liveness, same
 *    class of bug fixed in dsp/fn_80107990.c's TableSin calls), then
 *    forwards the floored ratio to fn_80105B50.
 *  - drains 2 (single-voice) or 16 (multi-voice) small per-node freelists
 *    (unkE64[i]/unkE68[i]) whose entries pass a "should reclaim" test
 *    (unkC <= a per-index ramp-carry field) back onto the unkE6C pool via
 *    fn_80109248, then (if nothing is still in unkE64/unkE68) drains
 *    unkE6C itself onto the global lbl_8029C594 freelist, gated by
 *    GetValidVoiceIndex(n->unk8) returning -1 and the node's own
 *    unk8 not being -1 (a real dropped-arg fix - both call sites
 *    genuinely pass n->unk8, still live in r3 at each `bl`, not a
 *    0-arg call as previously guessed).
 *  - advances 2 (single-voice) or 16 (multi-voice) 0x38-stride
 *    accumulator/carry pairs (+0x1508/+0x150C and +0x1510/+0x1514) by
 *    +0x14F4.. rate fields, and cycles unkEE2 through [0,5).
 *  - if this pass produced no active doppler output (fn_80105B50 always
 *    returned 0) AND no freelist activity, unlinks the object from the
 *    active list and returns it to the free list (lbl_8029C59C), first
 *    draining its own unkE64/unkE68/unkE6C node lists onto lbl_8029C594.
 *
 * A no-op if arg0 is 0 (matches the confirmed real caller's literal 0x100
 * argument, always nonzero).
 *
 * NonMatching, 58.7% fuzzy match. Every field offset/call signature
 * verified against ground-truth disasm (2 real bugs found and fixed: the
 * single-voice branch's inner-loop gate was checking the wrong field,
 * voice+0 not voice+4, and the real return type is void - see above).
 * Residual: retail's real prologue saves 2 more callee-saved FPRs
 * (f27/f28) and a wider GPR range (r24-r31 vs our r19-r31), meaning
 * retail keeps more live values across the object-list loop than our
 * compile does - a real register-pressure/scheduling difference, not
 * chased further given the function's size and the 2 duplicated ~0x180-
 * byte voice-processing bodies it contains.
 */
void fn_80105FEC(s32 arg0) {
    void *obj;

    if (arg0 == 0) {
        return;
    }

    obj = lbl_8029C5A4;
    while (obj != NULL) {
        void *nextObj = M2C_FIELD(obj, void **, 0x0);
        u32 anyActive = 0;
        u32 anyDoppler;

        lbl_8029C598 = obj;
        lbl_8029C590 = M2C_FIELD(obj, u8 *, 0x9);
        lbl_8029C58C = fn_80109800(M2C_FIELD(obj, u8 *, 0xEB0));

        if (M2C_FIELD(obj, void **, 0x14E4) == NULL) {
            void *voice = (u8 *) obj + 0x14E8;
            s32 i;
            u8 *node;

            if (M2C_FIELD(voice, void **, 0x0) != NULL) {
                for (;;) {
                    node = M2C_FIELD(voice, u8 **, 0x4);
                    if (M2C_FIELD(node, u32 *, 0x0) == (u32) -1) {
                        break;
                    }
                    if ((u32) M2C_FIELD(node, u32 *, 0x0) >
                        (u32) M2C_FIELD(voice, u32 *, M2C_FIELD(voice, u8 *, 0x30) * 8 + 0x24)) {
                        break;
                    }
                    if (M2C_FIELD(obj, void **, 0x118) != NULL &&
                        (M2C_FIELD(M2C_FIELD(obj, void **, 0x118), s32 *, 0x10) & 0x40000000)) {
                        u32 v = M2C_FIELD(node, u32 *, 0x4);
                        M2C_FIELD(voice, u32 *, 0x8) = v;
                        fn_80106B88(v >> 0xA, (u8) lbl_8029C590, 0);
                    } else {
                        fn_80106B88(M2C_FIELD(node, u32 *, 0x4), (u8) lbl_8029C590, 0);
                        M2C_FIELD(voice, u32 *, 0x8) = M2C_FIELD(M2C_FIELD(voice, u8 **, 0x4), u32 *, 0x4) << 0xA;
                    }
                    M2C_FIELD(voice, u8 **, 0x4) = M2C_FIELD(voice, u8 **, 0x4) + 8;
                }
            }

            {
                u32 count = M2C_FIELD(voice, u32 *, 0x8);
                f32 fCount = (f32) count;
                f32 fArg0 = fCount * (f32) arg0;
                f32 ratio = lbl_8029FB38 * fArg0 * (lbl_8029FB3C * (f32) M2C_FIELD(voice, f32 *, 0x32));
                u32 slot = M2C_FIELD(voice, u8 *, 0x30);
                s32 dopplerVal = (s32) (f32) ForwardToFn800FC4AC(lbl_8029FB40 * ratio);
                M2C_FIELD(voice, s32 *, slot * 8 + 0xC) = dopplerVal;
                M2C_FIELD(voice, s32 *, slot * 8 + 0x10) = (s32) floor(ratio);
                anyDoppler = fn_80105B50(0, arg0, M2C_FIELD(voice, s32 *, slot * 8 + 0x10));
            }

            for (i = 0; i < 2; i++) {
                void **head = (void **) ((u8 *) obj + i * 4 + 0xE64);
                void *n = *head;
                while (n != NULL) {
                    if (M2C_FIELD(n, s32 *, 0xC) <=
                        M2C_FIELD((u8 *) obj + M2C_FIELD(n, u8 *, 0x10) * 0x38 + 0x150C, s32 *, i * 8)) {
                        void *nextN;
                        fn_80109248(M2C_FIELD(n, s32 *, 0x8));
                        nextN = M2C_FIELD(n, void **, 0x0);
                        *head = nextN;
                        if (nextN != NULL) {
                            M2C_FIELD(nextN, void **, 0x4) = 0;
                        }
                        {
                            void *poolHead = M2C_FIELD(obj, void **, 0xE6C);
                            M2C_FIELD(n, void **, 0x0) = poolHead;
                            if (poolHead != NULL) {
                                M2C_FIELD(poolHead, void **, 0x4) = n;
                            }
                        }
                        M2C_FIELD(obj, void **, 0xE6C) = n;
                        n = *head;
                    } else {
                        break;
                    }
                }
            }

            if ((M2C_FIELD(obj, void **, 0xE64) != NULL) || (M2C_FIELD(obj, void **, 0xE68) != NULL)) {
                anyActive = 1;
            }

            if (M2C_FIELD(obj, u8 *, 0xEE2) == 0) {
                void *n = M2C_FIELD(obj, void **, 0xE6C);
                while (n != NULL) {
                    void *next = M2C_FIELD(n, void **, 0x0);
                    if ((M2C_FIELD(n, u32 *, 0x8) != (u32) -1) && (GetValidVoiceIndex(M2C_FIELD(n, s32 *, 0x8)) == -1)) {
                        void *nn = M2C_FIELD(n, void **, 0x0);
                        void *pp = M2C_FIELD(n, void **, 0x4);
                        if (nn != NULL) {
                            M2C_FIELD(nn, void **, 0x4) = pp;
                        }
                        if (pp != NULL) {
                            M2C_FIELD(pp, void **, 0x0) = nn;
                        } else {
                            M2C_FIELD(obj, void **, 0xE6C) = nn;
                        }
                        M2C_FIELD(n, void **, 0x0) = lbl_8029C594;
                        if (lbl_8029C594 != NULL) {
                            M2C_FIELD(lbl_8029C594, void **, 0x4) = n;
                        }
                        M2C_FIELD(n, void **, 0x4) = NULL;
                        lbl_8029C594 = n;
                    }
                    n = next;
                }
            }

            M2C_FIELD(obj, u8 *, 0xEE2) = (u8) ((M2C_FIELD(obj, u8 *, 0xEE2) + 1) % 5);
            {
                u32 t1 = M2C_FIELD(obj, u32 *, 0x1508) + M2C_FIELD(obj, u32 *, 0x14F4);
                M2C_FIELD(obj, s32 *, 0x1508) = t1;
                M2C_FIELD(obj, s32 *, 0x150C) = (t1 >> 0x10) + (M2C_FIELD(obj, s32 *, 0x14F8) + M2C_FIELD(obj, s32 *, 0x150C));
                {
                    u32 t2 = M2C_FIELD(obj, u32 *, 0x1510) + M2C_FIELD(obj, u32 *, 0x14FC);
                    M2C_FIELD(obj, s32 *, 0x1510) = t2;
                    M2C_FIELD(obj, s32 *, 0x1514) = (t2 >> 0x10) + (M2C_FIELD(obj, s32 *, 0x1500) + M2C_FIELD(obj, s32 *, 0x1514));
                }
            }
        } else {
            s32 slotIdx;
            s32 base;
            s32 accBase;
            s32 ctr;

            anyDoppler = 0;
            for (slotIdx = 0, base = 0; slotIdx < 0x10; slotIdx++, base += 0x38) {
                u8 *voice = (u8 *) obj + slotIdx * 0x38 + 0x14E8;

                if (M2C_FIELD(voice, void **, 0x0) != NULL) {
                    for (;;) {
                        u8 *node = M2C_FIELD(voice, u8 **, 0x4);
                        if (M2C_FIELD(node, u32 *, 0x0) == (u32) -1) {
                            break;
                        }
                        if ((u32) M2C_FIELD(node, u32 *, 0x0) >
                            (u32) M2C_FIELD(voice, u32 *, M2C_FIELD(voice, u8 *, 0x30) * 8 + 0x24)) {
                            break;
                        }
                        if (M2C_FIELD(obj, void **, 0x118) != NULL &&
                            (M2C_FIELD(M2C_FIELD(obj, void **, 0x118), s32 *, 0x10) & 0x40000000)) {
                            u32 v = M2C_FIELD(node, u32 *, 0x4);
                            M2C_FIELD(voice, u32 *, 0x8) = v;
                            fn_80106B88(v >> 0xA, (u8) lbl_8029C590, (u8) slotIdx);
                        } else {
                            fn_80106B88(M2C_FIELD(node, u32 *, 0x4), (u8) lbl_8029C590, (u8) slotIdx);
                            M2C_FIELD(voice, u32 *, 0x8) = M2C_FIELD(M2C_FIELD(voice, u8 **, 0x4), u32 *, 0x4) << 0xA;
                        }
                        M2C_FIELD(voice, u8 **, 0x4) = M2C_FIELD(voice, u8 **, 0x4) + 8;
                    }
                }

                {
                    u32 count = M2C_FIELD(voice, u32 *, 0x8);
                    f32 fCount = (f32) count;
                    f32 ratio = lbl_8029FB38 * (fCount * (f32) arg0) * (lbl_8029FB3C * (f32) M2C_FIELD(voice, f32 *, 0x32));
                    u32 slot = M2C_FIELD(voice, u8 *, 0x30);
                    s32 dopplerVal = (s32) (f32) ForwardToFn800FC4AC(lbl_8029FB40 * ratio);
                    M2C_FIELD(voice, s32 *, slot * 8 + 0xC) = dopplerVal;
                    M2C_FIELD(voice, s32 *, slot * 8 + 0x10) = (s32) floor(ratio);
                    anyDoppler |= fn_80105B50((u8) slotIdx, arg0, M2C_FIELD(voice, s32 *, slot * 8 + 0x10));
                }
            }

            for (slotIdx = 0; slotIdx < 2; slotIdx++) {
                void **head = (void **) ((u8 *) obj + slotIdx * 4 + 0xE64);
                void *n = *head;
                while (n != NULL) {
                    if (M2C_FIELD(n, s32 *, 0xC) <=
                        M2C_FIELD((u8 *) obj + M2C_FIELD(n, u8 *, 0x10) * 0x38 + 0x150C, s32 *, slotIdx * 8)) {
                        void *nextN;
                        fn_80109248(M2C_FIELD(n, s32 *, 0x8));
                        nextN = M2C_FIELD(n, void **, 0x0);
                        *head = nextN;
                        if (nextN != NULL) {
                            M2C_FIELD(nextN, void **, 0x4) = 0;
                        }
                        {
                            void *poolHead = M2C_FIELD(obj, void **, 0xE6C);
                            M2C_FIELD(n, void **, 0x0) = poolHead;
                            if (poolHead != NULL) {
                                M2C_FIELD(poolHead, void **, 0x4) = n;
                            }
                        }
                        M2C_FIELD(obj, void **, 0xE6C) = n;
                        n = *head;
                    } else {
                        break;
                    }
                }
            }

            if ((M2C_FIELD(obj, void **, 0xE64) != NULL) || (M2C_FIELD(obj, void **, 0xE68) != NULL)) {
                anyActive = 1;
            }

            if (M2C_FIELD(obj, u8 *, 0xEE2) == 0) {
                void *n = M2C_FIELD(obj, void **, 0xE6C);
                while (n != NULL) {
                    void *next = M2C_FIELD(n, void **, 0x0);
                    if ((M2C_FIELD(n, u32 *, 0x8) != (u32) -1) && (GetValidVoiceIndex(M2C_FIELD(n, s32 *, 0x8)) == -1)) {
                        void *nn = M2C_FIELD(n, void **, 0x0);
                        void *pp = M2C_FIELD(n, void **, 0x4);
                        if (nn != NULL) {
                            M2C_FIELD(nn, void **, 0x4) = pp;
                        }
                        if (pp != NULL) {
                            M2C_FIELD(pp, void **, 0x0) = nn;
                        } else {
                            M2C_FIELD(obj, void **, 0xE6C) = nn;
                        }
                        M2C_FIELD(n, void **, 0x0) = lbl_8029C594;
                        if (lbl_8029C594 != NULL) {
                            M2C_FIELD(lbl_8029C594, void **, 0x4) = n;
                        }
                        M2C_FIELD(n, void **, 0x4) = NULL;
                        lbl_8029C594 = n;
                    }
                    n = next;
                }
            }

            M2C_FIELD(obj, u8 *, 0xEE2) = (u8) ((M2C_FIELD(obj, u8 *, 0xEE2) + 1) % 5);

            accBase = 0;
            ctr = 8;
            do {
                u32 t1 = M2C_FIELD(obj, u32 *, accBase + 0x1508) + M2C_FIELD(obj, u32 *, accBase + 0x14F4);
                M2C_FIELD(obj, s32 *, accBase + 0x1508) = t1;
                M2C_FIELD(obj, s32 *, accBase + 0x150C) =
                    (t1 >> 0x10) + (M2C_FIELD(obj, s32 *, accBase + 0x14F8) + M2C_FIELD(obj, s32 *, accBase + 0x150C));
                {
                    u32 t2 = M2C_FIELD(obj, u32 *, accBase + 0x1510) + M2C_FIELD(obj, u32 *, accBase + 0x14FC);
                    M2C_FIELD(obj, s32 *, accBase + 0x1510) = t2;
                    M2C_FIELD(obj, s32 *, accBase + 0x1514) =
                        (t2 >> 0x10) + (M2C_FIELD(obj, s32 *, accBase + 0x1500) + M2C_FIELD(obj, s32 *, accBase + 0x1514));
                }
                accBase += 0x38;
                {
                    u32 t3 = M2C_FIELD(obj, u32 *, accBase + 0x1508) + M2C_FIELD(obj, u32 *, accBase + 0x14F4);
                    M2C_FIELD(obj, s32 *, accBase + 0x1508) = t3;
                    M2C_FIELD(obj, s32 *, accBase + 0x150C) =
                        (t3 >> 0x10) + (M2C_FIELD(obj, s32 *, accBase + 0x14F8) + M2C_FIELD(obj, s32 *, accBase + 0x150C));
                    {
                        u32 t4 = M2C_FIELD(obj, u32 *, accBase + 0x1510) + M2C_FIELD(obj, u32 *, accBase + 0x14FC);
                        M2C_FIELD(obj, s32 *, accBase + 0x1510) = t4;
                        M2C_FIELD(obj, s32 *, accBase + 0x1514) =
                            (t4 >> 0x10) + (M2C_FIELD(obj, s32 *, accBase + 0x1500) + M2C_FIELD(obj, s32 *, accBase + 0x1514));
                    }
                }
                accBase += 0x38;
                ctr--;
            } while (ctr != 0);
        }

        if ((anyDoppler == 0) && (anyActive == 0)) {
            void **prevSlot = M2C_FIELD(obj, void **, 0x4);
            if (prevSlot != NULL) {
                *prevSlot = nextObj;
            } else {
                lbl_8029C5A4 = nextObj;
            }
            if (nextObj != NULL) {
                M2C_FIELD(nextObj, void **, 0x4) = M2C_FIELD(obj, void **, 0x4);
            }

            {
                void *n = M2C_FIELD(obj, void **, 0xE64);
                if (n != NULL) {
                    while (M2C_FIELD(n, void **, 0x0) != NULL) {
                        n = M2C_FIELD(n, void **, 0x0);
                    }
                    if (lbl_8029C594 != NULL) {
                        M2C_FIELD(n, void **, 0x0) = lbl_8029C594;
                        M2C_FIELD(lbl_8029C594, void **, 0x4) = n;
                    }
                    lbl_8029C594 = M2C_FIELD(obj, void **, 0xE64);
                    M2C_FIELD(obj, void **, 0xE64) = NULL;
                }
            }
            {
                void *n = M2C_FIELD(obj, void **, 0xE68);
                if (n != NULL) {
                    while (M2C_FIELD(n, void **, 0x0) != NULL) {
                        n = M2C_FIELD(n, void **, 0x0);
                    }
                    if (lbl_8029C594 != NULL) {
                        M2C_FIELD(n, void **, 0x0) = lbl_8029C594;
                        M2C_FIELD(lbl_8029C594, void **, 0x4) = n;
                    }
                    lbl_8029C594 = M2C_FIELD(obj, void **, 0xE68);
                    M2C_FIELD(obj, void **, 0xE68) = NULL;
                }
            }
            {
                void *n = M2C_FIELD(obj, void **, 0xE6C);
                if (n != NULL) {
                    while (M2C_FIELD(n, void **, 0x0) != NULL) {
                        n = M2C_FIELD(n, void **, 0x0);
                    }
                    if (lbl_8029C594 != NULL) {
                        M2C_FIELD(n, void **, 0x0) = lbl_8029C594;
                        M2C_FIELD(lbl_8029C594, void **, 0x4) = n;
                    }
                    lbl_8029C594 = M2C_FIELD(obj, void **, 0xE6C);
                    M2C_FIELD(obj, void **, 0xE6C) = NULL;
                }
            }

            M2C_FIELD(obj, u8 *, 0x8) = 0;
            M2C_FIELD(obj, void **, 0x4) = NULL;
            M2C_FIELD(obj, void **, 0x0) = lbl_8029C59C;
            if (lbl_8029C59C != NULL) {
                M2C_FIELD(lbl_8029C59C, void **, 0x4) = obj;
            }
            lbl_8029C59C = obj;
        }

        obj = nextObj;
    }
}
