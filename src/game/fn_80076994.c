#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include "game/SwitchAnimChannel.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_800224DC.h"
#include "game/fn_80076994.h"
#include "game/fn_80134D70.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 lbl_8029E258;
extern s32 PlaySfxAtPositionB(s32 id, void *pos, f32 volume);

typedef struct { u32 a, b; } WordPair;

/**
 * @note Address: 0x80076994
 * @note Size: 0x1B4
 *
 * Subtype 0x2F hit handler. No-op (returns 0) if g_levelData's own
 * +0x4 flags word has bits 0x820 set, or `target`'s own linked node
 * (extraData->0x1c) is already "done" (linkedExtra->0x25 != 0), or
 * `mover`'s own extraData has flag bit 0x80 set.
 *
 * Links `mover` into the linked node's own extraData (+0x1c) and
 * caches `mover`'s position into +0x34/+0x38/+0x3c, then calls
 * fn_800224DC(mover, 8) and SwitchAnimChannel(mover, 0x10).
 *
 * Computes 2 normalized direction vectors from the cached mover
 * position: one to the linked node's own +0x44 "other" actor's
 * position, one to `mover`'s own extraData +0xEC/0xF0/0xF4 field
 * (both via fn_80140E6C in-place normalize, both delta computations
 * real Gekko paired-single subtracts - m2c can't decode any of this,
 * hand-transcribed directly from disasm). Blends the two into a 3rd
 * vector at linkedExtra+0x28 via a paired-single cross-product-style
 * shuffle (same established idiom as game/fn_80053664.c), then
 * re-normalizes that result too.
 *
 * Plays a fixed sound effect (id 0xD4, volume lbl_8029E258) at
 * `target`'s own position, and if the "other" actor's own flags word
 * has bit 0x800000 set, dispatches an event via fn_80134D70. Finally
 * marks the linked node's own extraData as "done" (+0x24 bit 1,
 * +0x25 = 1) and returns 1.
 *
 * Only confirmed caller: game/fn_8003E43C.c (subtype 0x2F dispatch).
 *
 * @note Match: 100% (TRUE)
 */
s32 fn_80076994(void *target, void *mover, void *moverPos) {
    u8 *targetExtra = *(u8 **) ((u8 *) target + 0x74);
    void *linkedNode = *(void **) (targetExtra + 0x1c);
    u8 *linkedExtra = *(u8 **) ((u8 *) linkedNode + 0x74);

    if (*(u32 *) ((u8 *) g_levelData + 0x4) & 0x820) {
        return 0;
    }

    if (linkedExtra[0x25] == 0) {
        u8 *moverExtra = *(u8 **) ((u8 *) mover + 0x74);

        if (!(*(u32 *) moverExtra & 0x80)) {
            Actor *other;
            f32 delta1[3];
            f32 delta2[3];

            *(void **) (linkedExtra + 0x1c) = mover;
            *(WordPair *) (linkedExtra + 0x34) = *(WordPair *) ((u8 *) mover + 0x38);
            *(u32 *) (linkedExtra + 0x3c) = *(u32 *) ((u8 *) mover + 0x40);

            fn_800224DC((Actor *) mover, 8);
            SwitchAnimChannel((Actor *) *(void **) (linkedExtra + 0x1c), 0x10);

            other = *(Actor **) (linkedExtra + 0x44);
            {
                register u8 *pLinked = linkedExtra;
                register Actor *pOther = other;
                register f32 *pD1 = delta1;
                ASM {
                    psq_l  f3, 0x34(pLinked), 0, 0
                    psq_l  f1, 0x38(pOther), 0, 0
                    psq_l  f2, 0x3c(pLinked), 1, 0
                    psq_l  f0, 0x40(pOther), 1, 0
                    ps_sub f3, f3, f1
                    ps_sub f2, f2, f0
                    psq_st f3, 0(pD1), 0, 0
                    psq_st f2, 8(pD1), 1, 0
                }
            }
            fn_80140E6C(delta1);

            {
                register u8 *pLinked = linkedExtra;
                register u8 *pMoverExtra = moverExtra;
                register f32 *pD2 = delta2;
                ASM {
                    psq_l  f3, 0x34(pLinked), 0, 0
                    psq_l  f1, 0xec(pMoverExtra), 0, 0
                    psq_l  f2, 0x3c(pLinked), 1, 0
                    psq_l  f0, 0xf4(pMoverExtra), 1, 0
                    ps_sub f3, f3, f1
                    ps_sub f2, f2, f0
                    psq_st f3, 0(pD2), 0, 0
                    psq_st f2, 8(pD2), 1, 0
                }
            }
            fn_80140E6C(delta2);

            {
                register f32 *pDst = (f32 *) (linkedExtra + 0x28);
                register f32 *pD1 = delta1;
                register f32 *pD2 = delta2;
                ASM {
                    psq_l      f1, 0(pD2), 0, 0
                    psq_l      f2, 0(pD1), 0, 0
                    lfs        f30, 8(pD1)
                    lfs        f31, 8(pD2)
                    ps_merge10 f0, f1, f1
                    ps_mul     f30, f1, f30
                    ps_muls0   f1, f1, f2
                    ps_msub    f30, f2, f31, f30
                    ps_msub    f2, f2, f0, f1
                    ps_merge11 f1, f30, f30
                    ps_merge01 f2, f30, f2
                    psq_st     f1, 0(pDst), 1, 0
                    ps_neg     f2, f2
                    psq_st     f2, 4(pDst), 0, 0
                }
            }

            fn_80140E6C(linkedExtra + 0x28);

            PlaySfxAtPositionB(0xD4, (u8 *) target + 0x38, lbl_8029E258);

            {
                Actor *other2 = *(Actor **) (linkedExtra + 0x44);
                if (other2->flags & 0x800000) {
                    fn_80134D70((s32) g_scene->eventRecords, other2->unk18, (void *) other2, 0);
                }
            }

            linkedExtra[0x24] |= 1;
            linkedExtra[0x25] = 1;
            return 1;
        }
    }
    return 0;
}
