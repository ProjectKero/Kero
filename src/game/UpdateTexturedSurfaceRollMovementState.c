#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/SharedConstants.h"
#include "game/GetTextureCacheSlot.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandom.h"
#include "game/NormalizeVec3Into.h"
#include "game/RenderPipelineState.h"
#include "game/RenderSlotAnim.h"
#include "game/FireActorMovementEvent.h"
#include "game/RefineActorGroundY.h"
#include "game/DispatchActorHit.h"
#include "game/CollectSweepHits.h"
#include "game/SimulateProjectileLanding.h"
#include "game/UpdateTexturedSurfaceRollMovementState.h"


/* Points the movement texture's cache entry at the frame the record's
 * current texture offset (obj->0xE0) puts the owner's base frame on. */
static inline void ApplyMovementTextureFrame(u8 *obj, u8 *owner) {
    u8 *tex = (u8 *) GetTextureCacheSlot(g_renderState.texBindingCache, *(u16 *) (*(u8 **) (*(u8 **) (*(u8 **) (obj + 0xD0) + 4) + 8) + 0x2E));

    if (tex != NULL && *(u8 *) (tex + 0x1E) != 0) {
        *(u16 *) (*(u8 **) (tex + 0x20) + 8) = (u16) (*(u8 *) (owner + 0x27) + *(u16 *) (obj + 0xE0));
    }
}

/**
 * @note Address: 0x80018EF0
 * @note Size: 0x2E4
 * @note Match: 94.48% (fuzzy)
 *
 * The ball's state while it rolls along a surface that carries a texture
 * animation. On entry (flag 0x800) it settles onto the node it touches,
 * picks the course-mode sound state kept in the active player slot
 * (slot + 0x84, mirrored to slot + 0x7B once the sound plays) and points the
 * surface texture at the matching frame. Each frame it follows the ground
 * (RefineActorGroundY); when that finds nothing it launches the trail marker from the
 * actor's own record (event 0xD), and after the state timer (obj->0x10)
 * passes lbl_8029CAE4 it hands off to event 4.
 */
void UpdateTexturedSurfaceRollMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    u32 flags = *(u32 *) (obj + 0);

    if (flags & 0x800) {
        u8 *slot;
        s32 courseMode;

        *(u32 *) (obj + 0) = flags & ~0x800;

        {
            void *hit = *(void **) (obj + 8);

            if (hit != NULL && *(u8 *) ((u8 *) hit + 0x16) == 0xC) {
                DispatchActorHit(hit, self, self + 0x38);
            }
        }

        slot = (u8 *) g_levelData + *(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0 + 0x14;
        if (g_levelData->flags & 0x08000000) {
            courseMode = -1;
        } else {
            courseMode = g_levelData->pendingEvent;
        }
        if (courseMode == 0xC) {
            *(u8 *) (slot + 0x70) = 7;
        }

        if (*(u16 *) (obj + 0x78) == 0xC) {
            u8 *owner;

            *(u8 *) (slot + 0x67) = 3;
            *(u8 *) (slot + 0x70) = 3;
            owner = *(u8 **) (obj + 0x118);
            if (owner != NULL) {
                ApplyMovementTextureFrame(obj, owner);
            }
        } else if (*(u8 *) (slot + 0x70) != *(u8 *) (slot + 0x67)) {
            u8 *owner;

            *(u8 *) (slot + 0x67) = *(u8 *) (slot + 0x70);
            PlaySfxAtPositionB(0x131 + ((u32) *(u8 *) (slot + 0x70) > 3U), self + 0x38, lbl_8029CB0C);
            owner = *(u8 **) (obj + 0x118);
            if (owner != NULL) {
                ApplyMovementTextureFrame(obj, owner);
            }
        }
    }

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    if (RefineActorGroundY(arg0, arg1, (f32 *) (self + 0x38), *(f32 *) (obj + 0x9C)) == 0) {
        u8 *record = *(u8 **) (self + 0x74);
        MotionSweep *marker = *(MotionSweep **) (record + 0x110);

        marker->angle = lbl_8029CAD4;
        marker->sideAccel = lbl_8029CAD4;
        NormalizeVec3Into(&marker->anchor, self + 0x5C);
        marker->origin = *(Vec *) (self + 0x38);
        marker->speed = lbl_8029CAD4;
        *(Vec *) (record + 0xF8) = marker->anchor;
        *(u8 *) (record + 0x44) = 0;
        *(u8 *) (record + 0x45) = (u8) (*(u8 *) (*(u8 **) (record + 0x118) + 0x25) + ((MTRandomSmall() & 1) - 1));
        *(Vec *) (record + 0xEC) = *(Vec *) (self + 0x38);

        if (SimulateProjectileLanding(marker, &marker->landing, 1) != 0) {
            CollectSweepHits(marker);
            marker->unk7E = 0;
            FireActorMovementEvent(arg0, 0xD);
        }
    }

    *(f32 *) (obj + 0x10) = *(f32 *) (obj + 0x10) + farg0;
    if (*(f32 *) (obj + 0x10) >= lbl_8029CAE4) {
        FireActorMovementEvent(arg0, 4);
    }
}
