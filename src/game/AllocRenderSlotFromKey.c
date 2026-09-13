#include <dolphin/types.h>
#include "game/AllocExtraBuffer.h"
#include "game/PoolNodeList.h"
#include "game/GameHeap.h"
#include "game/AllocActorSlot.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/fn_8012C428.h"
#include "game/fn_8013B410.h"
#include "game/fn_8013B4D0.h"
#include "game/fn_8013B860.h"
#include "game/fn_8013B968.h"
#include "game/fn_8012C2B0.h"
#include "game/ActorManager.h"

extern ActorManager *g_actorManager;
 /* now landed - see game/fn_8013B4D0.c; real 2nd-arg type is `const char *`, kept `s32` here since it's harmless for codegen (register-passed) and this file is already TRUE 100% */
 /* now landed - see game/fn_8013B410.c; same real-type note as fn_8013B4D0 above */
 /* still undecompiled; real 2-arg signature confirmed in game/LevelState.c/HubTransitionEntry.c */
 /* now landed - see game/fn_8013B968.c; same real-key-type note as fn_8013B4D0 above */
 /* now landed - see game/fn_8013B860.c; same real-key-type note as fn_8013B4D0 above */
extern const f32 kRenderSlotDefaultScale;

/* raw bulk-copy chunks - see MaybeAccumulateRecordOutput/`b`'s own copy
 * in game/AccumulateSweepAgainstFaceRecordList.c for the same "struct assignment produces
 * retail's real load/store pairing" idiom used here. */
typedef struct {
    u32 w[8];
} RawWords8;

typedef struct {
    u32 w[3];
} RawWords3;

/**
 * @note Address: 0x800B1E40
 * @note Size: 0x218
 * @note Match: 100%
 *
 * Allocates a render-slot actor identified by `key`. Fast path:
 * fn_8013B4D0(mgr->0x60, key, &vecA, &vecB) looks up a live entry; if
 * found, a second lookup fn_8013B410(mgr->0x60, key, link+0x50)
 * overwrites `link`'s own +0x10..+0x2c (8 words) from its returned
 * record. Slow path (fast path returned NULL): loads a resource blob
 * via LoadDvdAssetEntry(a, &size), treats it as an offset table
 * (blob+0/+4/+8/+0xc) to carve out 2 sub-ranges, feeding the first to
 * fn_8013B968(mgr->0x60, key, blob+blob[1], blob[2]-blob[1], &vecA,
 * &vecB) for `link` itself and the second to fn_8013B860(mgr->0x60,
 * key, blob+blob[2], blob[3]-blob[2], link+0x50) for the same
 * +0x10..+0x2c overwrite, freeing the blob afterward either way.
 * Allocates the actor via AllocActorSlot(mgr->0x48), fills its own
 * +0x20..+0x28/+0x2c..+0x34 from vecA/vecB, sets +0x14=0/+0x16=4, and
 * links it into the manager's pool via LinkPoolNode(mgr->0x10, actor).
 * Finally sets up its extra-data buffer (AllocExtraBuffer(actor,
 * 0x180, 0)): scale from kRenderSlotDefaultScale at +0x18/+0xc4,
 * sentinel -1 at +0xc0, `link` stored at +0xd0, `link`'s own
 * +0x58/+0x5a copied to +0xe0/+0xe2 (read unconditionally, even when
 * `link` is NULL), fn_8012C428(link) at +0xdc if `link` is non-NULL,
 * finishing with fn_8012C2B0(actor, 0).
 */
void *AllocRenderSlotFromKey(void *a, s32 key) {
    ActorManager *mgr = g_actorManager;
    void *link;
    void *actor;
    void *obj;
    RawWords3 vecA;
    RawWords3 vecB;

    link = fn_8013B4D0(mgr->renderSlotLookupTable, (const char *) key, &vecA, &vecB);
    if (link != NULL) {
        void *rec = fn_8013B410(mgr->renderSlotLookupTable, (const char *) key, (u32 *) ((u8 *) link + 0x50));
        *(RawWords8 *) ((u8 *) link + 0x10) = *(RawWords8 *) rec;
    } else {
        s32 size;
        u8 *blob = (u8 *) LoadDvdAssetEntry(a, &size);

        if (blob != NULL) {
            s32 off1 = *(s32 *) (blob + 4);
            s32 off2 = *(s32 *) (blob + 8);

            link = fn_8013B968(mgr->renderSlotLookupTable, (const char *) key, blob + off1, off2 - off1, &vecA, &vecB);
            if (link != NULL) {
                s32 off2b = *(s32 *) (blob + 8);
                s32 off3 = *(s32 *) (blob + 0xc);
                void *rec = fn_8013B860(mgr->renderSlotLookupTable, (const char *) key, blob + off2b, off3 - off2b, (u32 *) ((u8 *) link + 0x50));
                *(RawWords8 *) ((u8 *) link + 0x10) = *(RawWords8 *) rec;
            }

            GameHeapFree(blob);
        }
    }

    actor = AllocActorSlot(mgr->actorPool);
    *(RawWords3 *) ((u8 *) actor + 0x20) = vecA;
    *(RawWords3 *) ((u8 *) actor + 0x2c) = vecB;
    *(s16 *) ((u8 *) actor + 0x14) = 0;
    *(s8 *) ((u8 *) actor + 0x16) = 4;

    LinkPoolNode(g_actorManager->poolNodeListHead, actor);

    obj = AllocExtraBuffer(actor, 0x180, 0);
    {
        f32 scale = kRenderSlotDefaultScale;
        *(f32 *) ((u8 *) obj + 0x18) = scale;
        *(s32 *) ((u8 *) obj + 0xc0) = -1;
        *(f32 *) ((u8 *) obj + 0xc4) = scale;
    }
    *(void **) ((u8 *) obj + 0xd0) = link;
    *(u16 *) ((u8 *) obj + 0xe0) = *(u16 *) ((u8 *) link + 0x58);
    *(u16 *) ((u8 *) obj + 0xe2) = *(u16 *) ((u8 *) link + 0x5a);
    if (link != NULL) {
        *(s32 *) ((u8 *) obj + 0xdc) = fn_8012C428(link);
    }
    fn_8012C2B0(actor, 0);

    return actor;
}
