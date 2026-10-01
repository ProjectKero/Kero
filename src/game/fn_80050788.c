#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/AllocActor.h"
#include "game/AllocTask.h"
#include "game/CollisionNode.h"
#include "game/DepthSortedDrawList.h"
#include "game/SparkleNodePools.h"
#include "game/fn_8004F704.h"
#include "game/fn_8004F73C.h"
#include "game/fn_8004F950.h"
#include "game/fn_8004F99C.h"
#include "game/fn_8004FE78.h"
#include "game/StepSparkPoolParticles.h"
#include "game/fn_80050788.h"

extern const f32 kPointEight;
extern const f32 kPointTwo;
extern const f32 lbl_8029D860;
extern const f32 lbl_8029D864;
extern const f32 lbl_8029D868;
extern const f32 lbl_8029D86C;
extern const f32 lbl_8029D870;
extern const f32 lbl_8029D874;
extern const f32 lbl_8029D878;
extern const f32 lbl_8029D87C;
extern const f32 lbl_8029D880;
extern const f32 lbl_8029D88C;
extern const f32 lbl_8029D894;
extern const f32 lbl_8029D898;
extern const f32 lbl_8029D89C;
extern const f32 lbl_8029D8A0;
extern const f32 lbl_8029D8A4;
extern const f32 lbl_8029D8A8;
extern const f32 lbl_8029D8AC;
extern const f32 lbl_8029D8B0;
extern const f32 lbl_8029D8B8;
extern const f32 lbl_8029D8D0;
extern const f32 lbl_8029D8D4;
extern const f32 lbl_8029D8D8;
extern const f32 lbl_8029D8DC;
extern const f32 lbl_8029D8E0;
extern const f32 lbl_8029D8F0;

/**
 * @note Address: 0x80050788
 * @note Size: 0x378
 * @note Match: 99.48% (fuzzy)
 *
 * Builds the sparkle node: a type-5 actor whose four particle items (its
 * `particleItems`) are pools allocated as tasks. The first is a light pool
 * of 0x20 particles (kind 7) ticked by StepSparkPoolParticles, each particle starting
 * out unused (its age set to lbl_8029D8F4). The other three are glow pools
 * with 0x80, 0x80 and 0x40 slots (the first is kind 0xC; the last two are
 * drawn by fn_8004F950 and fn_8004F704), ticked by fn_8004FE78, fn_8004F99C
 * and fn_8004F73C; each gets its own set of start values. The node is
 * flagged (bit 0x40000 set, bits 0x20000040 cleared) and returned.
 *
 * NonMatching: not only numbering - retail counts the light pool's particles
 * in the register that already holds the zero stored to its flags, where this
 * compile loads a second zero (one instruction more).
 */
CollisionNode *fn_80050788(void) {
    CollisionNode *node = (CollisionNode *) AllocActor(5, 0, -1);
    SparkleLightPool *light;
    SparkleGlowPool *glow;
    f32 (*particle)[0x50 / 4];
    s32 i;

    if (node != NULL) {
        light = AllocTask(0x20, NULL, StepSparkPoolParticles, 0, 0x50);
        if (light != NULL) {
            light->owner = (Actor *) node;
            light->flags = 0;
            light->unkA = 1;
            light->kind = 7;
            light->unk34 = 0;
            light->unk38 = lbl_8029D87C;
            light->unk3C = lbl_8029D860;
            light->unk40 = kPointTwo;
            light->unk44 = lbl_8029D870;
            light->unk48 = lbl_8029D87C;
            light->unk50 = lbl_8029D8B8;
            light->unk54 = lbl_8029D8B8;
            light->unk58 = kPointEight;
            light->unk5C = lbl_8029D8F0;
            light->unk60 = kPointEight;
            light->unk64 = kPointEight;
            light->unk68 = kPointEight;
            light->unk6C = lbl_8029D870;
            particle = light->particleAge;
            for (i = 0; i < light->count; i++, particle++) {
                (*particle)[0] = lbl_8029D8F4;
            }
        }
        node->particleItems[0] = (ParticleItem *) light;

        glow = AllocTask(0x80, NULL, fn_8004FE78, 0, 0x70);
        if (glow != NULL) {
            glow->owner = (Actor *) node;
            glow->unk34 = 0x20;
            glow->unk54 = lbl_8029D864;
            glow->unk58 = lbl_8029D870;
            glow->unk4C = lbl_8029D864;
            glow->unk50 = lbl_8029D8D0;
            glow->unk3C = lbl_8029D88C;
            glow->unk40 = lbl_8029D870;
            glow->unk64 = lbl_8029D858;
            glow->unk5C = lbl_8029D858;
            glow->unk68 = lbl_8029D8D4;
            glow->unk70 = lbl_8029D8D8;
            glow->unkE0 = lbl_8029D8DC;
            glow->unkE4 = lbl_8029D8E0;
            glow->unkE8 = lbl_8029D87C;
            glow->unkEC = lbl_8029D87C;
            glow->unk100 = lbl_8029D87C;
            glow->unk104 = lbl_8029D87C;
            glow->unk108 = lbl_8029D87C;
            glow->unk10C = lbl_8029D860;
            glow->unk78 = lbl_8029D8B0;
            glow->unkA = 0x1E;
            glow->flags |= 0x44;
            glow->kind = 0xC;
        }
        node->particleItems[1] = (ParticleItem *) glow;

        glow = AllocTask(0x80, NULL, fn_8004F99C, (s32) fn_8004F950, 0x70);
        if (glow != NULL) {
            glow->owner = (Actor *) node;
            glow->unk34 = 0x20;
            glow->unk54 = lbl_8029D860;
            glow->unk58 = lbl_8029D864;
            glow->unk4C = lbl_8029D860;
            glow->unk50 = lbl_8029D894;
            glow->unk3C = lbl_8029D858;
            glow->unk40 = lbl_8029D858;
            glow->unk5C = lbl_8029D858;
            glow->unk64 = lbl_8029D858;
            glow->unk68 = lbl_8029D860;
            glow->unk70 = lbl_8029D88C;
            glow->unkE0 = lbl_8029D898;
            glow->unkE4 = lbl_8029D89C;
            glow->unkE8 = lbl_8029D8A0;
            glow->unkEC = lbl_8029D870;
            glow->unk100 = lbl_8029D8A4;
            glow->unk104 = lbl_8029D8A8;
            glow->unk108 = lbl_8029D8AC;
            glow->unk10C = lbl_8029D858;
            glow->unk78 = lbl_8029D8B0;
            glow->unkA = 0xD;
            glow->flags |= 0x44;
        }
        node->particleItems[2] = (ParticleItem *) glow;

        glow = AllocTask(0x40, NULL, fn_8004F73C, (s32) fn_8004F704, 0x70);
        if (glow != NULL) {
            glow->owner = (Actor *) node;
            glow->unk34 = 8;
            glow->unk54 = lbl_8029D860;
            glow->unk58 = lbl_8029D864;
            glow->unk4C = lbl_8029D860;
            glow->unk50 = lbl_8029D858;
            glow->unk3C = lbl_8029D858;
            glow->unk40 = lbl_8029D858;
            glow->unk5C = lbl_8029D858;
            glow->unk64 = lbl_8029D868;
            glow->unk68 = lbl_8029D86C;
            glow->unk6C = lbl_8029D870;
            glow->unk70 = lbl_8029D860;
            glow->unkE0 = lbl_8029D874;
            glow->unkE4 = lbl_8029D878;
            glow->unkE8 = lbl_8029D858;
            glow->unkEC = lbl_8029D87C;
            glow->unk100 = lbl_8029D874;
            glow->unk104 = lbl_8029D874;
            glow->unk108 = lbl_8029D874;
            glow->unk10C = lbl_8029D87C;
            glow->unk78 = lbl_8029D880;
            glow->unkA = 0x1F;
            glow->flags |= 0x44;
        }
        node->particleItems[3] = (ParticleItem *) glow;

        node->flags &= 0xDFFFFFBF;
        node->flags |= 0x40000;
    }
    return node;
}
