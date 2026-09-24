#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/mtx.h>
#include <dolphin/mtx.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/BuildRotationMatrices.h"
#include "game/RotatePoint.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/fn_8012CEC0.h"
#include "game/MTRandom.h"
#include "game/CopyActorManagerSlotWidget.h"
#include "game/fn_800ABF8C.h"
#include "game/AlignedMtx44.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* fn_80140E6C's real, canonical body (game/Vec3NormalizeH.c) is declared
 * void - it computes a magnitude into f1 without an explicit C `return`,
 * so its real "result" is a leftover FPU register value read only by
 * callers that treat the call expression as f32 (same leftover-register
 * idiom as this project's other dead-register/leftover-value cases).
 * Kept local (f32-returning) rather than the shared void header, which
 * this call site's own use as `> lbl_8029CF9C` genuinely depends on. */
extern f32 fn_80140E6C(void *dir);

 /* was fn_8014052C, now landed - see game/RotatePoint.c */
extern const f32 kActorEventFloatZero;
extern f32 lbl_8029CF9C;
extern f32 lbl_8029CFA0;
extern f32 lbl_8029CFA4;
extern f32 lbl_8029CFA8;
extern Vec lbl_80166450[3]; /* real identity axis/basis table, see game/ActorEventHandlerCluster_80028B24.c's own extern comment */

/**
 * @note Address: 0x80025B9C
 * @note Size: 0x19C
 * @note Match: 71.61% (fuzzy)
 *
 * Entry 501 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic reversed
 * via ground-truth disasm: `obj1`/`obj2` are stack[-2]/stack[-1] pointers
 * (likely 2 actor/state structs with float fields at +0x38/+0x3C/+0x40/
 * +0x5C/+0x60/+0x64). If either is NULL, releases actor slot 0 via
 * fn_800ABF8C and clears g_levelData's +0x4 flags bit 0x400. Otherwise
 * builds a horizontal direction vector from obj1's own +0x5C/+0x64
 * fields (with the Y component forced to a constant), and if
 * fn_80140E6C's leftover-register magnitude result exceeds a threshold,
 * allocates actor slot 2, sets the level flag, builds a random Y-axis
 * rotation matrix (angle picked from 2 constants via MTRandomSmall's low
 * bit) and rotates the direction vector by it via RotatePoint, then
 * combines the rotated direction with obj1's own +0x38/+0x3C/+0x40
 * fields (real Gekko paired-single math, ps_madds0) into the new actor's
 * own +0x0/+0x4/+0x8 fields, adds obj1/obj2's own +0x3C difference to
 * +0x4, and finally forwards the new actor via SetupVec3AddPairedSingle/fn_8012CEC0
 * (same forwarding shape as game/ForwardActorPoolValue-style siblings,
 * e.g. OpForwardActorPair below). Field/struct names not independently
 * confirmed. NonMatching: correct control flow/calls (both branches'
 * globals/callees verified byte-exact through the null-check and most
 * of the alloc path), but a residual register-allocation gap remains
 * around the dir[]-vector build and the ps_madds0 block - not chased
 * further given 37 other functions in this batch.
 */
void OpSpawnActorFromDirectionVector(ActorEventRecord *record, void *stack) {
    s32 *listI = (s32 *) stack;
    u8 *obj1 = (u8 *) listI[-2];
    ActorManager *pool = g_actorManager;
    u8 *obj2 = (u8 *) listI[-1];

    if (obj1 == NULL || obj2 == NULL) {
        fn_800ABF8C(pool, 0);
        *(s32 *) ((u8 *) g_levelData + 4) &= ~0x400;
        return;
    }

    {
        f32 dir[3];

        dir[0] = *(f32 *) (obj1 + 0x5C);
        dir[1] = *(f32 *) (obj1 + 0x60);
        dir[2] = *(f32 *) (obj1 + 0x64);
        dir[1] = kActorEventFloatZero;

        if (fn_80140E6C(dir) > lbl_8029CF9C) {
            void *newActor;
            f32 randAngle;
            AlignedMtx44 mtx;
            f32 diff;
            register f32 ps_const = lbl_8029CFA8;
            register void *pDir = dir;
            register void *pObj1_38 = obj1 + 0x38;
            register void *pObj1_40 = obj1 + 0x40;
            register void *pDst;

            CopyActorManagerSlotWidget(pool, 2, 0);
            newActor = fn_800ABF8C(pool, 2);
            *(s32 *) ((u8 *) g_levelData + 4) |= 0x400;

            randAngle = (MTRandomSmall() & 1) ? lbl_8029CFA0 : lbl_8029CFA4;

            fn_801420F8(mtx.m, randAngle);
            RotatePoint(dir, dir, mtx.m);

            pDst = newActor;
#ifdef __MWERKS__ // clang-format off
            ASM {
                psq_l     f4, 0(pDir), 0, 0
                psq_l     f0, 0(pObj1_38), 0, 0
                psq_l     f3, 8(pDir), 1, 0
                psq_l     f1, 0(pObj1_40), 1, 0
                ps_madds0 f4, f4, ps_const, f0
                ps_madds0 f3, f3, ps_const, f1
                psq_st    f4, 0(pDst), 0, 0
                psq_st    f3, 8(pDst), 1, 0
            }
#endif // clang-format on

            diff = *(f32 *) (obj1 + 0x3C) - *(f32 *) (obj2 + 0x3C);
            *(f32 *) ((u8 *) newActor + 0x4) += diff;

            SetupVec3AddPairedSingle(newActor, obj2, kActorEventFloatZero, kActorEventFloatZero, kActorEventFloatZero);

            *(u8 *) ((u8 *) newActor + 0x2F0) = 0;
            fn_8012CEC0(newActor, newActor, (u8 *) newActor + 0x304, &lbl_80166450[1]);
        }
    }
}
