#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/fn_80062300.h"
#include "game/SetChannelMtx.h"
#include "game/TevStageSetters.h"
#include "game/RenderPipelineState.h"

extern Mtx44 lbl_80263D50; /* real Mtx44 - see game/DolphinRuntimeState.c
                             * (declared u8[0x40] there); game/
                             * UpdateRotatingTexMatrix.c's own function rebuilds it
                             * every frame. */

/**
 * @note Address: 0x80062300
 * @note Size: 0x50
 * @note Match: 100.00% (fuzzy)
 *
 * Calls SetChannelMtx(6, lbl_80263D50) (whatever that shared matrix
 * currently holds), marks bit 0 of the shared render-state global's
 * own `unk6EB` per-slot pending-copy bitmask (include/game/
 * RenderPipelineState.h's own documented field), and calls
 * SetTexCoordGenValue(0, 0x1e). Always returns 1. Was previously
 * unclaimed; no real caller found via static analysis. New dedicated
 * file - NOT address-contiguous with game/UpdateRotatingTexMatrix.c despite being
 * nearby: a real, still-unclaimed function (fn_80062350, size 0x110)
 * occupies the gap between them.
 */
s32 fn_80062300(void) {
    SetChannelMtx(6, lbl_80263D50);

    g_renderState.unk6EB |= 1;

    SetTexCoordGenValue(0, 0x1e);

    return 1;
}

#include "game/fn_80062350.h"
#include "game/fn_80134D70.h"
#include "game/Scene.h"
#include "game/Actor.h"
#include "game/InvokeMarkerCallbackA.h"

extern void *g_levelData;
extern const f32 lbl_8029DC4C; /* real .sdata2 float constant - the extraFloat
                                 * arg to PlaySfxAtPositionB, real value
                                 * unconfirmed. */
extern const f32 kExtraDataField0x2CZero; /* 0.0f - see game/fn_80050F90.c's
                                             * own family for the same
                                             * "+0x2C" extra-data field. */

/* The byte at +0x1f: bit 0 is one flag, the upper seven bits another set. */
typedef struct Fn62350Flags {
    u8 upper : 7;
    u8 first : 1;
} Fn62350Flags;

/**
 * @note Address: 0x80062350
 * @note Size: 0x110
 * @note Match: 100% (fuzzy)
 *
 * If `a`'s own extraData substruct's own +0x1E byte is already set, does
 * nothing (it runs once). Otherwise: if its own +0x1F bit 0 is set, advances the shared
 * `g_levelData+0x77B` counter by `(counter+1) * stride - 1` (stride
 * being the substruct's own +0x1C halfword), clamped to at most 3, and
 * a leftover value of 0 is later forwarded to fn_80134D70. If bit 0 is
 * NOT set, and the counter is nonzero, rewrites the substruct's own
 * +0x1C stride in place as `stride * (counter+1)`; either way, the
 * (possibly updated) +0x1C halfword becomes the leftover value later
 * forwarded to fn_80134D70. Then: clears bit 0x4 of `a`'s own flags,
 * and if bit 0x800000 is set, dispatches via
 * fn_80134D70(g_scene->eventRecords, a->unk18, a, leftoverValue)
 * (same call shape as game/FinishHitReaction.c's own dispatch, but with
 * a computed 4th arg instead of a literal). Sets bit 0x40 on the
 * substruct's own +0x1F byte, plays sound 0x168 at `a`'s own +0x38
 * position (via PlaySfxAtPositionB), marks the substruct's own +0x1E
 * byte as 1, and resets its own +0x2C float to 0. Was previously
 * unclaimed, address-contiguous right after this file's own
 * fn_80062300; no real caller found via static analysis. Real
 * struct/field names past the confirmed Actor/Scene fields
 * unconfirmed - kept as raw offsets.
 */
s32 fn_80062350(void *a) {
    u8 *sub = (u8 *) ((Actor *) a)->extraData;
    Actor *actor = (Actor *) a;

    if (sub[0x1e] == 0) {
        s32 leftover;

        if (sub[0x1f] & 1) {
            s16 stride = *(s16 *) (sub + 0x1c);
            u8 counter = *(u8 *) ((u8 *) g_levelData + 0x77b);

            counter = (u8) ((counter + 1) * stride - 1);
            *(u8 *) ((u8 *) g_levelData + 0x77b) = counter;

            if (*(u8 *) ((u8 *) g_levelData + 0x77b) >= 4) {
                *(u8 *) ((u8 *) g_levelData + 0x77b) = 3;
            }

            leftover = 0;
        } else {
            u8 counter = *(u8 *) ((u8 *) g_levelData + 0x77b);

            if (counter != 0) {
                s16 stride = *(s16 *) (sub + 0x1c);
                *(s16 *) (sub + 0x1c) = (s16) (stride * (counter + 1));
            }

            leftover = *(s16 *) (sub + 0x1c);
        }

        actor->flags &= ~4;

        if (actor->flags & 0x800000) {
            fn_80134D70((s32) g_scene->eventRecords, actor->unk18, actor, leftover);
        }

        ((Fn62350Flags *) (sub + 0x1f))->upper |= 0x20;

        PlaySfxAtPositionB(0x168, &actor->pos.x, lbl_8029DC4C);

        sub[0x1e] = 1;
        *(f32 *) (sub + 0x2c) = kExtraDataField0x2CZero;
    }

    return 0;
}
