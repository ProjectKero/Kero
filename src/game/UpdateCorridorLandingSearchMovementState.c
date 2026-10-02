#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/AdvanceTrackCursor.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/EnsureProbeOffset.h"
#include "game/IndexedElementArray.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/TestPointVsActor.h"
#include "game/TestVerticalProbeVsActor.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/AbandonGroundMovement.h"
#include "game/FireActorMovementEvent.h"
#include "game/fn_8003E3D4.h"
#include "game/DispatchActorHit.h"
#include "game/FindNodeHitBySweep.h"
#include "game/UpdateCorridorLandingSearchMovementState.h"


/**
 * @note Address: 0x8001884C
 * @note Size: 0x6A4
 * @note Match: 94.44% (fuzzy)
 *
 * The movement state that walks the corridor towards its last node while
 * looking for a surface to land on. Each frame it steps the track cursor
 * (the shared helper), moves the actor onto the node and sweeps the probe box
 * (FindNodeHitBySweep); a hit on a steppable node ends the state with event 0x17.
 * Without a hit it looks ahead along the next eight track nodes for a node
 * whose box contains the point (TestPointVsActor). Finding one, it
 * checks the vertical probe on the node the cursor will reach next: when
 * that lands, the node becomes the contact and the actor's basis is turned
 * onto the world up axis (event 0xE); otherwise any node that is neither
 * kind 0xC nor kind 4 ends the state with event 0x17. With no node found at
 * all, a cursor that has run off the end falls back to AbandonGroundMovement.
 */
void UpdateCorridorLandingSearchMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    u32 flags = *(u32 *) (obj + 0);
    s32 atEnd;
    u8 *node;
    Vec pos;
    void *hitNode;

    if (flags & 0x800) {
        *(u32 *) (obj + 0) = flags & ~0x4800;
    }

    node = AdvanceTrackCursor((Actor *) arg0, obj, farg0, &atEnd);
    pos = *(Vec *) node;
    *(Vec *) (self + 0x38) = pos;

    EnsureProbeOffset((Actor *) arg0, obj);

    {
        Vec sp3C;
        Vec sp30;
        Actor *swept;

        AddVec(&sp30, (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
        AddVec(&sp3C, (Vec *) (obj + 0xEC), (Vec *) (obj + 0x104));

        if (FindNodeHitBySweep((Actor *) arg0, &swept, &sp3C, &sp30, *(f32 *) (obj + 0x80)) != 0) {
            switch (*(u8 *) ((u8 *) swept + 0x16)) {
            case 12: {
                s32 r = DispatchActorHit((Actor *) swept, self, &pos);
                u8 sub = *(u8 *) ((u8 *) swept + 0x17);

                if ((sub == 2 || sub == 0x13) && r == 2) {
                    hitNode = NULL;
                } else {
                    hitNode = swept;
                }
                break;
            }
            case 4:
                fn_8003E3D4(swept, self, &pos);
                hitNode = swept;
                break;
            default:
                hitNode = swept;
                break;
            }
        } else {
            hitNode = NULL;
        }
    }

    if (hitNode != NULL) {
        u8 state = *(u8 *) (obj + 0x7A);
        s32 skip = 0;

        if (state == 8 || state == 7) {
            skip = 1;
        }

        if (!skip && ((*(u32 *) ((u8 *) hitNode + 0x10) & 0x200004) == 4)) {
            *(void **) (obj + 4) = hitNode;
            FireActorMovementEvent(arg0, 0x17);
        }
        return;
    }

    {
        u8 *track = *(u8 **) (obj + 0x110);
        s32 idx = *(u16 *) (track + 0x7E);
        s32 last = idx + 8;
        u8 *found;

        if (last >= (s32) *(u16 *) (track + 0x80)) {
            last = *(u16 *) (track + 0x80) - 1;
        }

        found = NULL;
        for (; idx <= last && found == NULL; idx++) {
            void *candidate = GetIndexedElement(*(void **) (track + 0x78), idx);
            u8 *list;
            Vec point;

            EnsureProbeOffset((Actor *) arg0, obj);
            AddVec(&point, (Vec *) (obj + 0x104), (Vec *) candidate);
            for (list = *(u8 **) (track + 0x90); list != NULL; list = *(u8 **) (list + 0x1C)) {
                if ((*(u32 *) (list + 0x10) & 4) && TestPointVsActor(arg0, list, &point, *(f32 *) (obj + 0x80)) != 0) {
                    found = list;
                    break;
                }
            }
        }

        if (found != NULL) {
            if (*(u32 *) (found + 0x10) & 0x100) {
                u32 next = *(u16 *) (track + 0x7E) + 8;
                void *candidate;
                Vec point;
                Vec out;

                if ((s32) next >= (s32) *(u16 *) (track + 0x80)) {
                    next = *(u16 *) (track + 0x80) - 1;
                }
                candidate = GetIndexedElement(*(void **) (track + 0x78), next);
                EnsureProbeOffset((Actor *) arg0, obj);
                AddVec(&point, (Vec *) (obj + 0x104), (Vec *) candidate);

                if (TestVerticalProbeVsActor(found, arg0, &point.x, &out.x, lbl_8029CAE4) != 0) {
                    f32 dot;

                    *(void **) (obj + 4) = found;
                    *(void **) (obj + 8) = NULL;
                    dot = DotVec(&g_unitAxes[1], (Vec *) (self + 0x5C));
                    if (dot > lbl_8029CB1C) {
                        *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
                        *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
                        *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
                    } else if (dot < lbl_8029CB20) {
                        *(Vec *) (self + 0x5C) = *(Vec *) (self + 0x50);
                    }
                    *(Vec *) (self + 0x50) = g_unitAxes[1];
                    CrossVec((Vec *) (self + 0x50), (Vec *) (self + 0x5C), (Vec *) (self + 0x44));
                    NormalizeVec3(self + 0x44);
                    CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x5C));
                    NormalizeVec3(self + 0x5C);
                    FireActorMovementEvent(arg0, 0xE);
                }
            }

            {
                u8 kind = *(u8 *) (found + 0x16);

                if (kind != 0xC && kind != 4) {
                    *(void **) (obj + 4) = found;
                    FireActorMovementEvent(arg0, 0x17);
                }
            }
            return;
        }
    }

    if (atEnd) {
        AbandonGroundMovement(arg0, arg1);
    }
}
