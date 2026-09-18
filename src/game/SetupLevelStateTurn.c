#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/ActorManager.h"
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/CalcProjectileRange.h"
#include "game/SinCosPoly.h"
#include "game/GetMessageTexCacheSlot.h"
#include "game/fn_80006AA4.h"
#include "game/fn_800224DC.h"
#include "game/fn_80041A14.h"
#include "game/ScaleRecord.h"
#include "game/fn_800A2114.h"
#include "game/fn_800ABF8C.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/SwitchAnimChannel.h"
#include "game/SetAnimChannelNodeFlag.h"
#include "game/fn_8012F588.h"
#include "game/fn_80134D70.h"
#include "game/fn_80141044.h"
#include "game/FreeIndexedElementArray.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ActorManagerViewportWidgetHelpers.h"
#include "game/fn_80008FAC.h"
#include "game/fn_80041610.h"
#include "game/fn_800BDAA8.h"
#include "game/RunTypeDispatchTableLoop.h"
#include "game/ResolvedCourseHandle.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* Real symbol found via ComputeDistanceHelpers.c/Vec3NormalizeH.c. */
extern void MaybeSetTargetIdAndFlag(void *ctx, s32 flag);
/* Real 2-arg call shape confirmed via all 3 of this function's own call
 * sites (a field value + a constant 1 flag) - no other project-wide
 * caller exists yet to cross-check. */
extern void fn_800111F4(s32 a, s32 b);
/* Not yet decompiled (still an auto blob) - real 3-arg call shape
 * (ctx, index, arg2) confirmed via this function's own 4 call sites. */
extern void fn_8000B680(void *ctx, s32 index, void *arg2);
/* Real 4th-GPR-arg call shape - the 2nd arg register genuinely holds a
 * dead/reused value at this call site (g_resolvedCourseHandle's own
 * hazardSoundSlot field, left over from the preceding `fn_80134D70` block
 * above), not a
 * freshly-computed real parameter; passed as 0 here (known non-byte-
 * exact residual). See game/MaybeUpdateWobbleSpring.c for this same
 * callee's other established 4-arg call shape. */
extern void fn_80134C74(s32 a, s32 b, s32 c, s32 d);

extern s32 g_gameStateFlags;
extern s16 g_nextGameStateIndex;
extern const f32 kRsqrtNRCoeffs;
extern u8 lbl_80164830[]; /* real array shape/size unconfirmed */
extern f32 lbl_8016900C[]; /* real array shape/size unconfirmed */
extern void *g_renderSlotHandleTable; /* real struct shape unconfirmed, +0x18/+0x14 read */
extern void *lbl_8029A810;
extern f32 lbl_8029C8C8;
extern f32 lbl_8029C8CC;
extern f32 lbl_8029C8D0;
extern f32 lbl_8029C8D8; /* 0.0f */
extern f32 lbl_8029C8DC;
extern f32 lbl_8029C900;
extern f32 lbl_8029C920;
extern f32 lbl_8029C924;
extern f32 lbl_8029C928;
extern f32 lbl_8029C950;
extern f32 lbl_8029C96C;
extern f32 lbl_8029C99C;

/**
 * @note Address: 0x8000BAFC
 * @note Size: 0xA0C
 * @note Match: 74.26%
 *
 * Real level-state-machine helper - only runs its large body while
 * `arg0->2 == 0` (a "state just changed" gate); the trailing check
 * (`arg1 == NULL || arg0->1 != 1 || arg1->8 & 0x100`) always returns 1.
 * On entry: frees `arg0->0x7B0` if allocated, and if `arg0->0xD ==
 * arg0->0xC` (all "slots"/players finished?) transitions to game state 9
 * and returns early. Otherwise: if `arg0->4` has any of the
 * 0x10400000 bits set (a "round/hole just finished" condition), advances
 * to the next active slot (searching forward from `arg0->0xE + 1`,
 * wrapping via `arg0->0xC`, skipping slots whose own +0x16 byte is 0),
 * updates several per-slot timing/caption fields, and (if the new active
 * slot's own animation state was 6) starts a caption-hide-then-show
 * sequence via `fn_80006AA4`. Then re-flags every OTHER slot's own
 * render-state bits (`0xDFFFFFBF` clear on the active slot's 4 child
 * pointers, `0x20000040` set on every other slot's own 4 child pointers)
 * and, for the newly active slot, sets up a targeting reticle/marker
 * texture (`fn_8000B680`, `MaybeSetTargetIdAndFlag`, `fn_800224DC`,
 * `SetAnimChannelNodeFlag`/`SwitchAnimChannel`) and its own aim-preview trail render state
 * (`fn_80140E6C`/`fn_800ABF8C`/`fn_800BDA6C`/`SetupVec3AddPairedSingle`/
 * `fn_800BDAA8` - same aim-preview subsystem as game/DrawChampionAimRibbon.c).
 * Finally computes a ballistic "power" value (`arg0->0x300`): base range
 * via `CalcProjectileRange`, refined against the real target distance
 * (`ComputeXZDistance`) using `SinCosPoly` and a 3-iteration
 * high-precision paired-single rsqrt refine (same `kRsqrtNRCoeffs`
 * idiom as game/fn_8004ADBC.c) when the unadjusted range overshoots,
 * clamped against a stored max (`arg0->0x304`) unless a "free aim" flag
 * (`arg0->4 & 1`) is set, in which case an alternate power-search loop
 * (`fn_80041610`, capped by `arg0->0x37C`) nudges the aim angle down by
 * `lbl_8029C928` per iteration instead.
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_8000B680_text.s) plus
 * ground-truth disasm of the 3 paired-single blocks m2c can't decode
 * (`fn_800ABF8C`'s dead 2-vector paired-single scale/store, the
 * `ComputeXZDistance` delta-vector subtraction, and the final rsqrt
 * refine). Several already-established headers project-wide had a
 * mismatched arity for this function's own real call sites
 * (`fn_800ABF8C`/`fn_80041A14`/`fn_80134D70`/`fn_800111F4`/
 * `SetAnimChannelNodeFlag`) - this file follows the REAL confirmed-shorter/longer
 * signature at each of those, not m2c's own per-call-site guess.
 * `fn_8000B680` (the function physically preceding this one in the same
 * dtk auto blob) is a separate, still-undecompiled function - not
 * touched by this pass. `arg1` is only used for the final always-1
 * return path; real struct shapes for `arg0`/the per-slot player record
 * kept as raw M2C_FIELD offset casts, not independently confirmed.
 * NonMatching first pass - not chased to byte parity given this
 * function's size. UPDATED 2026-09-10: fixed a real `lbl_80262718`
 * extern-type bug (stray `void *` instead of the real `u8[0x3C0]` array -
 * see game/CourseSelectStateInit.c's own extern comment; verified via
 * rawdiff the `&lbl_80262718`/`lbl_80262718` access site now emits
 * retail's real `lis`/`addi` full-address pair instead of `sda21`
 * addressing) - same bug found and fixed across 5 files this pass, see
 * game/MaybeUpdateCourseSelectHintSubmenu.c for the full writeup. 73.97%
 * -> 74.22% fuzzy; not chased further.
 */
s32 SetupLevelStateTurn(void *arg0, void *arg1) {
    u16 sp1C;
    f32 sp10[4];
    f32 sp8, spC;
    s32 var_r4, var_r5, var_r6, var_r22, var_r28;
    u8 var_r5_2;
    void *var_r3, *var_r27;

    ActorManager *actorManager = g_actorManager;

    if ((u8) M2C_FIELD(arg0, u8 *, 2) == 0) {
        void *tmp = M2C_FIELD(arg0, void **, 0x7B0);
        if (tmp != NULL) {
            GameHeapFree(tmp);
            M2C_FIELD(arg0, void **, 0x7B0) = NULL;
        }
        if ((u8) M2C_FIELD(arg0, u8 *, 0xD) == (u8) M2C_FIELD(arg0, u8 *, 0xC)) {
            g_nextGameStateIndex = 9;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            return -1;
        }
        M2C_FIELD(arg0, s32 *, 8) = 0;
        if (M2C_FIELD(arg0, s32 *, 4) & 0x10400000) {
            void *slotRec;

            fn_800A2114(M2C_FIELD(arg0, ScaleRecord **, 0x85F4), 0, 0);
            M2C_FIELD(arg0, s8 *, 0x778) = 6;
            M2C_FIELD(arg0, f32 *, 0x8604) = (f32) lbl_8029C8D8;
            if (M2C_FIELD(arg0, s32 *, 4) & 0x20) {
                void *dst = M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0), void **, 0x24);
                M2C_FIELD(dst, s32 *, 0x38) = (s32) M2C_FIELD(arg0, s32 *, 0x780);
                M2C_FIELD(dst, s32 *, 0x3C) = (s32) M2C_FIELD(arg0, s32 *, 0x784);
                M2C_FIELD(dst, s32 *, 0x40) = (s32) M2C_FIELD(arg0, s32 *, 0x788);
                M2C_FIELD(dst, s32 *, 0x44) = (s32) M2C_FIELD(arg0, s32 *, 0x78C);
                M2C_FIELD(dst, s32 *, 0x48) = (s32) M2C_FIELD(arg0, s32 *, 0x790);
                M2C_FIELD(dst, s32 *, 0x4C) = (s32) M2C_FIELD(arg0, s32 *, 0x794);
                M2C_FIELD(dst, s32 *, 0x50) = (s32) M2C_FIELD(arg0, s32 *, 0x798);
                M2C_FIELD(dst, s32 *, 0x54) = (s32) M2C_FIELD(arg0, s32 *, 0x79C);
                M2C_FIELD(dst, s32 *, 0x58) = (s32) M2C_FIELD(arg0, s32 *, 0x7A0);
                M2C_FIELD(dst, s32 *, 0x5C) = (s32) M2C_FIELD(arg0, s32 *, 0x7A4);
                M2C_FIELD(dst, s32 *, 0x60) = (s32) M2C_FIELD(arg0, s32 *, 0x7A8);
                M2C_FIELD(dst, s32 *, 0x64) = (s32) M2C_FIELD(arg0, s32 *, 0x7AC);
            }
            fn_80008FAC(arg0, M2C_FIELD(arg0, u8 *, 0xE));
            if (!(M2C_FIELD(arg0, s32 *, 4) & 0x400000)) {
                M2C_FIELD(arg0, u8 *, 0xF) = (u8) (M2C_FIELD(arg0, u8 *, 0xF) + 1);
                if ((u8) M2C_FIELD(arg0, u8 *, 0xC) > 1U) {
                    var_r6 = 0;
                    var_r5 = M2C_FIELD(arg0, u8 *, 0xE) + 1;
                    M2C_FIELD(arg0, u8 *, 0x77A) = 0U;
                    for (;;) {
                        u8 count = M2C_FIELD(arg0, u8 *, 0xC);
                        if (var_r6 >= (s32) count) {
                            var_r5 = 0;
                            break;
                        }
                        if (var_r5 >= (s32) count) {
                            var_r5 -= count;
                            M2C_FIELD(arg0, u8 *, 0x77A) = 1U;
                        }
                        if ((u8) M2C_FIELD((u8 *) arg0 + (var_r5 * 0xA0), u8 *, 0x16) != 0) {
                            break;
                        }
                        var_r6 += 1;
                        var_r5 += 1;
                    }
                } else {
                    M2C_FIELD(arg0, u8 *, 0x77A) = 1U;
                    var_r5 = 0;
                }
                M2C_FIELD(arg0, u8 *, 0xE) = (u8) var_r5;
            }
            M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0xED9FC11F);
            if ((u8) M2C_FIELD(arg0, u8 *, 0x77A) != 0) {
                if ((u8) M2C_FIELD(arg0, u8 *, 0xD) == 0) {
                    M2C_FIELD(arg0, u16 *, 0x2CC) = 0x3E8U;
                } else {
                    u16 t = M2C_FIELD(arg0, u16 *, 0x2CC);
                    if (t > 0x3E8U) {
                        M2C_FIELD(arg0, u16 *, 0x2CC) = 0x384U;
                    } else {
                        M2C_FIELD(arg0, u16 *, 0x2CC) = (u16) (t - 0x64);
                    }
                    M2C_FIELD(arg0, u8 *, 0x803) = (u8) (M2C_FIELD(arg0, u8 *, 0x803) + 1);
                }
            }
            M2C_FIELD(arg0, s8 *, 0x77B) = 0;
            slotRec = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
            {
                u8 anim = M2C_FIELD(slotRec, u8 *, 0x80);
                if ((s8) anim > 0) {
                    M2C_FIELD(slotRec, u8 *, 0x80) = 0U;
                    M2C_FIELD(slotRec, s8 *, 0x76) = (s8) anim;
                    M2C_FIELD(slotRec, s8 *, 0x77) = 6;
                    fn_80006AA4(0);
                }
            }
            if ((u8) M2C_FIELD(slotRec, u8 *, 0x7E) != 0) {
                M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) | 0x200000);
                M2C_FIELD(slotRec, u8 *, 0x7E) = 0U;
            }
            if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                fn_80134D70((s32) actorManager->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, NULL, M2C_FIELD(arg0, u8 *, 0xF));
            }
            if (((s8) M2C_FIELD(slotRec, u8 *, 0x7D) == -1) && ((s32) M2C_FIELD(slotRec, s32 *, 0x88) != -1)) {
                fn_80134C74((s32) actorManager->eventRecords, 0, M2C_FIELD(arg0, u8 *, 0xE), M2C_FIELD(slotRec, u8 *, 3));
            }
            if ((u16) M2C_FIELD(M2C_FIELD(slotRec, void **, 0x10), void **, 0x74) != 0 &&
                (u16) M2C_FIELD(M2C_FIELD(M2C_FIELD(slotRec, void **, 0x10), void **, 0x74), u16 *, 0x78) == 0xC) {
                M2C_FIELD(slotRec, s8 *, 0x67) = 3;
            }
        } else {
            fn_80008FAC(arg0, M2C_FIELD(arg0, u8 *, 0xE));
        }

        var_r3 = (u8 *) arg0 + 0x14;
        var_r4 = 0;
        M2C_FIELD(arg0, f32 *, 0x710) = (f32) ((lbl_8029C950 * fn_80141044()) + lbl_8029C99C);
        while (var_r4 < (s32) M2C_FIELD(arg0, u8 *, 0xC)) {
            s32 mask = (var_r4 == (s32) M2C_FIELD(arg0, u8 *, 0xE)) ? 0xDFFFFFBF : (0x20000000 | 0x40);
            s32 apply = (var_r4 == (s32) M2C_FIELD(arg0, u8 *, 0xE)) ? 0 : 1;
            void *c1 = M2C_FIELD(var_r3, void **, 4);
            void *c2 = M2C_FIELD(var_r3, void **, 8);
            void *c3 = M2C_FIELD(var_r3, void **, 0xC);
            void *c4 = M2C_FIELD(var_r3, void **, 0x10);

            if (apply) {
                M2C_FIELD(c1, s32 *, 0x10) = (s32) (M2C_FIELD(c1, s32 *, 0x10) | mask);
                if (c2 != NULL) M2C_FIELD(c2, s32 *, 0x10) = (s32) (M2C_FIELD(c2, s32 *, 0x10) | mask);
                if (c3 != NULL) M2C_FIELD(c3, s32 *, 0x10) = (s32) (M2C_FIELD(c3, s32 *, 0x10) | mask);
                M2C_FIELD(c4, s32 *, 0x10) = (s32) (M2C_FIELD(c4, s32 *, 0x10) | mask);
            } else {
                M2C_FIELD(c1, s32 *, 0x10) = (s32) (M2C_FIELD(c1, s32 *, 0x10) & mask);
                if (c2 != NULL) M2C_FIELD(c2, s32 *, 0x10) = (s32) (M2C_FIELD(c2, s32 *, 0x10) & mask);
                if (c3 != NULL) M2C_FIELD(c3, s32 *, 0x10) = (s32) (M2C_FIELD(c3, s32 *, 0x10) & mask);
                M2C_FIELD(c4, s32 *, 0x10) = (s32) (M2C_FIELD(c4, s32 *, 0x10) & mask);
            }
            {
                void *c5 = M2C_FIELD(var_r3, void **, 0x14);
                if (apply) {
                    M2C_FIELD(c5, s32 *, 0x10) = (s32) (M2C_FIELD(c5, s32 *, 0x10) | mask);
                } else {
                    M2C_FIELD(c5, s32 *, 0x10) = (s32) (M2C_FIELD(c5, s32 *, 0x10) & mask);
                }
            }
            var_r4 += 1;
            var_r3 = (u8 *) var_r3 + 0xA0;
        }

        {
            void *rec = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
            void *anim;

            M2C_FIELD(rec, u8 *, 0) = (u8) M2C_FIELD(rec, u8 *, 1);
            anim = M2C_FIELD(rec, void **, 0x10);
            if ((u16) M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u16 *, 0x78) == 0xB) {
                M2C_FIELD(rec, u8 *, 0x67) = (u8) M2C_FIELD(rec, u8 *, 0);
                M2C_FIELD(rec, u8 *, 0x70) = (u8) M2C_FIELD(rec, u8 *, 0x67);
            } else {
                M2C_FIELD(rec, u8 *, 0x70) = 3U;
            }
            M2C_FIELD(M2C_FIELD(anim, void **, 0x74), void **, 0x118) = (u8 *) rec + 0x40;

            var_r5_2 = M2C_FIELD(arg0, u8 *, 0x803);
            if (M2C_FIELD(g_renderSlotHandleTable, void **, 0x18) != NULL) {
                void *entry = M2C_FIELD(g_renderSlotHandleTable, void **, 0x18);
                void *base = M2C_FIELD((u8 *) actorManager->shapeTable + (M2C_FIELD(entry, u16 *, 0x14) * 8), void **, 8);
                s32 slot5 = var_r5_2;

                var_r27 = (u8 *) base + 0x20;
                if (slot5 > 7) {
                    slot5 = 7;
                }
                var_r28 = 0;
                {
                    u8 *src = lbl_80164830 + (slot5 * 4);
                    while (var_r28 < (s32) M2C_FIELD(base, u16 *, 0xE)) {
                        void *slotTex = GetMessageTexCacheSlot(M2C_FIELD(lbl_8029A810, void **, 0x1168), M2C_FIELD(var_r27, u16 *, 0xE));
                        var_r28 += 1;
                        M2C_FIELD(slotTex, u8 *, 0) = src[0];
                        M2C_FIELD(slotTex, u8 *, 1) = src[1];
                        M2C_FIELD(slotTex, u8 *, 2) = src[2];
                        var_r27 = (u8 *) var_r27 + M2C_FIELD(var_r27, s32 *, 0x20);
                    }
                }
            }

            {
                s32 flags = M2C_FIELD(arg0, s32 *, 4);
                M2C_FIELD(arg0, s32 *, 4) = (s32) (flags & 0xBFFFFFFC);
                fn_800111F4(M2C_FIELD(rec, s32 *, 4), 1);
                if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                    fn_800111F4(M2C_FIELD(rec, s32 *, 8), 1);
                }
                if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                    fn_800111F4(M2C_FIELD(rec, s32 *, 0xC), 1);
                }
            }

            {
                void *rec2 = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
                s32 childA = M2C_FIELD(rec2, s32 *, 0x10);
                void *childB = M2C_FIELD(rec2, void **, 0x14);
                void *actorLink;

                if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
                    fn_8000B680(rec2, childA, childB);
                    M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
                    MaybeSetTargetIdAndFlag(childB, 0);
                    fn_800224DC(childA, 1);
                    if ((u8) M2C_FIELD(rec2, u8 *, 3) == 0xA) {
                        SetAnimChannelNodeFlag(M2C_FIELD(rec2, void **, 4), 5, 1);
                        SetAnimChannelNodeFlag(M2C_FIELD(rec2, void **, 8), 5, 0);
                    }
                } else {
                    fn_8000B680(rec2, childA, NULL);
                    M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                    fn_800224DC(childA, 1);
                    SwitchAnimChannel((void *) (s32) childA, 0);
                    if ((u8) M2C_FIELD(rec2, u8 *, 3) == 0xA) {
                        SetAnimChannelNodeFlag(M2C_FIELD(rec2, void **, 4), 5, 0);
                        SetAnimChannelNodeFlag(M2C_FIELD(rec2, void **, 8), 5, 1);
                    }
                }

                actorLink = M2C_FIELD(anim, void **, 0x74);
                M2C_FIELD(arg0, s32 *, 0x318) = M2C_FIELD(actorLink, s32 *, 0x38);
                M2C_FIELD(arg0, f32 *, 0x31C) = (f32) M2C_FIELD(actorLink, f32 *, 0x3C);
                M2C_FIELD(arg0, s32 *, 0x320) = (s32) M2C_FIELD(actorLink, s32 *, 0x40);
                M2C_FIELD(arg0, f32 *, 0x324) = M2C_FIELD(actorLink, f32 *, 0x5C);
                M2C_FIELD(arg0, f32 *, 0x328) = (f32) lbl_8029C8D8;
                M2C_FIELD(arg0, f32 *, 0x32C) = (f32) M2C_FIELD(actorLink, f32 *, 0x64);
                fn_80140E6C((u8 *) arg0 + 0x324, M2C_FIELD(actorLink, s32 *, 0x38), M2C_FIELD(actorLink, f32 *, 0x5C));

                /* Real Gekko paired-single scale of 2 Vec2-shaped fields
                 * (0x2E8/0x2EC, 0x2F0/0x2F4) by a scalar derived from
                 * `lbl_8029C8C8 * arg0->0x2F4`, storing to 0x330/0x338 -
                 * hand-transcribed from disasm (m2c cannot decode
                 * ps_muls0). Confirmed via fn_800ABF8C's own real 2-arg
                 * signature (game/fn_800ABF8C.h) that neither scaled
                 * value is actually passed as a call argument - this
                 * store is a genuine side effect the caller relies on
                 * elsewhere, not dead code. */
                {
                    register f32 ps_scale, ps_a, ps_b;
                    register f32 *pC8C8 = &lbl_8029C8C8;
                    register f32 *pF2F4 = (f32 *) ((u8 *) arg0 + 0x2F4);
                    register f32 *pPair1 = (f32 *) ((u8 *) arg0 + 0x2E8);
                    register f32 *pPair2 = (f32 *) ((u8 *) arg0 + 0x2F0);
                    register f32 *pOut1 = (f32 *) ((u8 *) arg0 + 0x330);
                    register f32 *pOut2 = (f32 *) ((u8 *) arg0 + 0x338);
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        lfs      ps_scale, 0(pC8C8)
                        lfs      ps_a, 0(pF2F4)
                        fmuls    ps_scale, ps_scale, ps_a
                        psq_l    ps_a, 0(pPair1), 0, 0
                        psq_l    ps_b, 0(pPair2), 1, 0
                        ps_muls0 ps_a, ps_a, ps_scale
                        ps_muls0 ps_b, ps_b, ps_scale
                        psq_st   ps_a, 0(pOut1), 0, 0
                        psq_st   ps_b, 0(pOut2), 1, 0
                    }
#endif // clang-format on
                }
                {
                    void *newActor = fn_800ABF8C(actorManager, 0);
                    M2C_FIELD(newActor, s8 *, 0x2F0) = 1;
                    fn_800BDA6C(newActor);
                    SetupVec3AddPairedSingle(newActor, M2C_FIELD(rec2, void **, 0x10), lbl_8029C8D8, lbl_8029C8DC, lbl_8029C8D8);
                    fn_800BDAA8(newActor, (u8 *) arg0 + 0x324, 1);

                    {
                        void *animLink = M2C_FIELD(anim, void **, 0x74);
                        register f32 dist;

                        M2C_FIELD(arg0, f32 *, 0x310) = (f32) M2C_FIELD(animLink, f32 *, 0x18);
                        M2C_FIELD(arg0, f32 *, 0x30C) = (f32) lbl_8029C96C;
                        M2C_FIELD(arg0, f32 *, 0x300) = fn_80041A14(lbl_8029C8CC * M2C_FIELD(rec2, f32 *, 0x24), M2C_FIELD(arg0, f32 *, 0x30C), M2C_FIELD(arg0, f32 *, 0x310));
                        M2C_FIELD(arg0, f32 *, 0x300) = (f32) (M2C_FIELD(arg0, f32 *, 0x300) * lbl_8016900C[M2C_FIELD(rec2, u8 *, 0x67)]);
                        {
                            s32 mode = M2C_FIELD(arg0, s32 *, 0x29C);
                            if ((mode == 0xC) || (mode == 4) || (M2C_FIELD(arg0, s32 *, 4) & 0x200000)) {
                                M2C_FIELD(arg0, f32 *, 0x300) = (f32) (M2C_FIELD(arg0, f32 *, 0x300) * lbl_8029C8D0);
                            }
                        }
                        M2C_FIELD(arg0, f32 *, 0x304) = (f32) M2C_FIELD(arg0, f32 *, 0x300);
                        M2C_FIELD(arg0, f32 *, 0x388) = (f32) lbl_8029C8D8;
                        M2C_FIELD(arg0, f32 *, 0x38C) = (f32) lbl_8029C8D8;
                        M2C_FIELD(arg0, f32 *, 0x314) = (f32) M2C_FIELD(rec2, f32 *, 0x4C);

                        /* Real delta-vector subtraction feeding
                         * ComputeXZDistance (game/ComputeDistanceHelpers.c) -
                         * hand-transcribed paired-single subtract (m2c
                         * cannot decode ps_sub). */
                        sp10[0] = M2C_FIELD(arg0, f32 *, 0x318) - M2C_FIELD(arg0, f32 *, 0x2DC);
                        sp10[1] = M2C_FIELD(arg0, f32 *, 0x31C) - M2C_FIELD(arg0, f32 *, 0x2E0);
                        sp10[2] = M2C_FIELD(arg0, f32 *, 0x320) - M2C_FIELD(arg0, f32 *, 0x2E4);
                        sp10[3] = M2C_FIELD(arg0, f32 *, 0x324) - M2C_FIELD(arg0, f32 *, 0x2E8);
                        dist = ComputeXZDistance(sp10);

                        if (dist < lbl_8029C900) {
                            M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) | 1);
                        } else {
                            M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0xFFFFFFFE);
                        }

                        for (;;) {
                            var_r22 = 1;
                            if (CalcProjectileRange(M2C_FIELD(arg0, f32 *, 0x300), M2C_FIELD(arg0, f32 *, 0x30C), M2C_FIELD(arg0, f32 *, 0x310)) > dist) {
                                f32 dz, cosVal, sinVal, gate;

                                SinCosPoly(&sp8, &spC, -M2C_FIELD(arg0, f32 *, 0x30C));
                                dz = M2C_FIELD(arg0, f32 *, 0x2E0) - M2C_FIELD(arg0, f32 *, 0x31C);
                                cosVal = spC;
                                sinVal = sp8;
                                gate = lbl_8029C900 * ((cosVal * (dist * sinVal)) - (cosVal * (dz * cosVal)));

                                if (gate > lbl_8029C8D8) {
                                    register f32 ps_dz, ps_coef, ps_inv, ps_tmp;
                                    register const f32 *pNRCoef = &kRsqrtNRCoeffs;
                                    register f32 num = (lbl_8029C920 * M2C_FIELD(arg0, f32 *, 0x310));
                                    register f32 divVal = num / gate;
                                    register f32 dz2;

#ifdef __MWERKS__ // clang-format off
                                    ASM {
                                        psq_l    ps_coef, 0(pNRCoef), 0, 0
                                        ps_rsqrte ps_inv, divVal
                                        fmuls    ps_tmp, ps_inv, ps_inv
                                        ps_muls1 ps_inv, ps_inv, ps_coef
                                        fnmsubs  ps_tmp, ps_tmp, divVal, ps_coef
                                        fmuls    ps_inv, ps_tmp, ps_inv
                                        fmuls    ps_tmp, ps_inv, ps_inv
                                        ps_muls1 ps_inv, ps_inv, ps_coef
                                        fnmsubs  ps_tmp, ps_tmp, divVal, ps_coef
                                        fmuls    ps_inv, ps_tmp, ps_inv
                                        fmuls    ps_tmp, ps_inv, ps_inv
                                        ps_muls1 ps_inv, ps_inv, ps_coef
                                        fnmsubs  ps_tmp, ps_tmp, divVal, ps_coef
                                        fmuls    ps_tmp, ps_tmp, ps_inv
                                        fmuls    ps_tmp, ps_tmp, divVal
                                        fmuls    ps_dz, dist, ps_tmp
                                        fmr      dz2, ps_dz
                                    }
#endif // clang-format on
                                    M2C_FIELD(arg0, f32 *, 0x300) = dz2;

                                    if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
                                        if (M2C_FIELD(arg0, f32 *, 0x300) > M2C_FIELD(arg0, f32 *, 0x304)) {
                                            M2C_FIELD(arg0, f32 *, 0x300) = M2C_FIELD(arg0, f32 *, 0x304);
                                        } else {
                                            if (M2C_FIELD(arg0, f32 *, 0x30C) < lbl_8029C924) {
                                                if ((u32) M2C_FIELD(arg0, u32 *, 0x378) == 0U) {
                                                    M2C_FIELD(arg0, void **, 0x378) = fn_8012F588(0xC, 0x100, 0x40);
                                                }
                                                if ((fn_80041610((u8 *) arg0 + 0x300, (u8 *) arg0 + 0x354, &sp1C) > 0) && ((s32) sp1C < (s16) M2C_FIELD(arg0, s16 *, 0x37C))) {
                                                    var_r22 = 0;
                                                    M2C_FIELD(arg0, f32 *, 0x30C) = (f32) (M2C_FIELD(arg0, f32 *, 0x30C) - lbl_8029C928);
                                                }
                                            }
                                            if (var_r22 == 0) {
                                                continue;
                                            }
                                            break;
                                        }
                                    }
                                }
                            }
                            if (var_r22 == 0) {
                                continue;
                            }
                            break;
                        }

                        if ((u32) M2C_FIELD(arg0, u32 *, 0x378) != 0U) {
                            /* real 1-arg call - was called as MaybeFreeIndexedElementArray()
                             * with zero args, silently working only because the
                             * field just tested above was still register-resident
                             * (see kero_header_consolidation extern-cleanup sweep). */
                            MaybeFreeIndexedElementArray((void *) M2C_FIELD(arg0, u32 *, 0x378));
                            M2C_FIELD(arg0, u32 *, 0x378) = 0U;
                        }
                        M2C_FIELD(arg0, f32 *, 0x36C) = (f32) M2C_FIELD(arg0, f32 *, 0x2DC);
                        M2C_FIELD(arg0, f32 *, 0x370) = (f32) (M2C_FIELD(arg0, f32 *, 0x2E0) - lbl_8029C8DC);
                        M2C_FIELD(arg0, f32 *, 0x374) = (f32) M2C_FIELD(arg0, f32 *, 0x2E4);
                        M2C_FIELD(arg0, s32 *, 0x294) = 0;
                        M2C_FIELD(arg0, s8 *, 0x85F2) = 0;
                        RunTypeDispatchTableLoop(newActor, 0x3C, (u8 *) arg0 + 0x10000, M2C_FIELD(arg0, f32 *, 0x2E0));
                        M2C_FIELD(arg0, u8 *, 2) = (u8) (M2C_FIELD(arg0, u8 *, 2) + 1);
                    }
                }
            }
        }
    }

    if ((arg1 == NULL) || ((u8) M2C_FIELD(arg0, u8 *, 1) != 1) || (M2C_FIELD(arg1, s32 *, 8) & 0x100)) {
        return 1;
    }
    return 1;
}
