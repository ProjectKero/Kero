#include <dolphin/types.h>
#include "game/AllocExtraBuffer.h"
#include "game/PoolNodeList.h"
#include "game/fn_8012C428.h"
#include "game/SwitchAnimChannel.h"
#include "game/ActorManager.h"
#include "game/RenderSlotExtraData.h"
#include "game/GameHeap.h"
#include "game/AllocActorSlot.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/LookupRenderSlotKeyRecordSlow.h"
#include "game/LookupRenderSlotKeyRecordFast.h"
#include "game/InsertRenderSlotKeyRecordSlow.h"
#include "game/InsertRenderSlotKeyRecordFast.h"
#include "game/Actor.h"

extern const f32 kRenderSlotDefaultScale;

/**
 * @note Address: 0x800B1D88
 * @note Size: 0xB8
 * @note Match: 100% (fuzzy)
 *
 * Initializes `ctx`'s own +0x14/+0x16 fields, registers it via
 * LinkPoolNode(g_actorManager->poolNodeListHead, ctx), then allocates a
 * RenderSlotExtraData (game/RenderSlotExtraData.h) via AllocExtraBuffer(ctx,
 * 0x180, 0) and fills in its 5 confirmed fields: a default scale
 * (kRenderSlotDefaultScale, cached in a local so retail's single load is
 * reused for both scale/scaleMirror), a sentinel (-1), the `link` argument, 2
 * fields copied from `link`'s own +0x58/+0x5A, and (only if `link` is
 * non-NULL) a computed value from fn_8012C428(link). Finishes with
 * SwitchAnimChannel(ctx, 0).
 */
void InitRenderSlotFromTemplate(void *ctx, void *link) {
    RenderSlotExtraData *extraData;
    f32 scale;

    *(s16 *) ((u8 *) ctx + 0x14) = 0;
    *(s8 *) ((u8 *) ctx + 0x16) = 4;
    LinkPoolNode(g_actorManager->poolNodeListHead, ctx);

    extraData = (RenderSlotExtraData *) AllocExtraBuffer(ctx, 0x180, 0);
    scale = kRenderSlotDefaultScale;
    extraData->scale = scale;
    extraData->sentinel = -1;
    extraData->scaleMirror = scale;
    extraData->link = link;
    extraData->unkE0 = *(u16 *) ((u8 *) link + 0x58);
    extraData->unkE2 = *(u16 *) ((u8 *) link + 0x5A);
    if (link != NULL) {
        extraData->unkDC = fn_8012C428(link);
    }
    SwitchAnimChannel(ctx, 0);
}

 /* now landed - see game/LookupRenderSlotKeyRecordFast.c; real 2nd-arg type is `const char *`, kept `s32` here since it's harmless for codegen (register-passed) and this file is already TRUE 100% */
 /* now landed - see game/LookupRenderSlotKeyRecordSlow.c; same real-type note as LookupRenderSlotKeyRecordFast above */
 /* still undecompiled; real 2-arg signature confirmed in game/LevelState.c/HubTransitionEntry.c */
 /* now landed - see game/InsertRenderSlotKeyRecordFast.c; same real-key-type note as LookupRenderSlotKeyRecordFast above */
 /* now landed - see game/InsertRenderSlotKeyRecordSlow.c; same real-key-type note as LookupRenderSlotKeyRecordFast above */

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
 * @note Match: 100% (fuzzy)
 *
 * Allocates a render-slot actor identified by `key`. Fast path:
 * LookupRenderSlotKeyRecordFast(mgr->0x60, key, &vecA, &vecB) looks up a live entry; if
 * found, a second lookup LookupRenderSlotKeyRecordSlow(mgr->0x60, key, link+0x50)
 * overwrites `link`'s own +0x10..+0x2c (8 words) from its returned
 * record. Slow path (fast path returned NULL): loads a resource blob
 * via LoadDvdAssetEntry(a, &size), treats it as an offset table
 * (blob+0/+4/+8/+0xc) to carve out 2 sub-ranges, feeding the first to
 * InsertRenderSlotKeyRecordFast(mgr->0x60, key, blob+blob[1], blob[2]-blob[1], &vecA,
 * &vecB) for `link` itself and the second to InsertRenderSlotKeyRecordSlow(mgr->0x60,
 * key, blob+blob[2], blob[3]-blob[2], link+0x50) for the same
 * +0x10..+0x2c overwrite, freeing the blob afterward either way.
 * Allocates the actor via AllocActorSlot(mgr->0x48), fills its own
 * vecAX/Y/Z/vecBX/Y/Z from vecA/vecB, sets param2=0/type=4, and links
 * it into the manager's pool via LinkPoolNode(mgr->0x10, actor).
 * Finally sets up its extra-data buffer (AllocExtraBuffer(actor,
 * 0x180, 0) - the real RenderSlotExtraData struct, game/
 * RenderSlotExtraData.h): scale from kRenderSlotDefaultScale
 * (mirrored into both its own fields), sentinel -1, `link` stored
 * directly, `link`'s own +0x58/+0x5a copied into 2 fields (read
 * unconditionally, even when `link` is NULL), fn_8012C428(link) if
 * `link` is non-NULL, finishing with SwitchAnimChannel(actor, 0).
 */
Actor *AllocRenderSlotFromKey(void *a, s32 key) {
    ActorManager *mgr = g_actorManager;
    void *link;
    Actor *actor;
    RenderSlotExtraData *extraData;
    RawWords3 vecA;
    RawWords3 vecB;

    link = LookupRenderSlotKeyRecordFast(mgr->renderSlotLookupTable, (const char *) key, &vecA, &vecB);
    if (link != NULL) {
        void *rec = LookupRenderSlotKeyRecordSlow(mgr->renderSlotLookupTable, (const char *) key, (u32 *) ((u8 *) link + 0x50));
        *(RawWords8 *) ((u8 *) link + 0x10) = *(RawWords8 *) rec;
    } else {
        s32 size;
        u8 *blob = (u8 *) LoadDvdAssetEntry(a, &size);

        if (blob != NULL) {
            s32 off1 = *(s32 *) (blob + 4);
            s32 off2 = *(s32 *) (blob + 8);

            link = InsertRenderSlotKeyRecordFast(mgr->renderSlotLookupTable, (const char *) key, blob + off1, off2 - off1, &vecA, &vecB);
            if (link != NULL) {
                s32 off2b = *(s32 *) (blob + 8);
                s32 off3 = *(s32 *) (blob + 0xc);
                void *rec = InsertRenderSlotKeyRecordSlow(mgr->renderSlotLookupTable, (const char *) key, blob + off2b, off3 - off2b, (u32 *) ((u8 *) link + 0x50));
                *(RawWords8 *) ((u8 *) link + 0x10) = *(RawWords8 *) rec;
            }

            GameHeapFree(blob);
        }
    }

    actor = AllocActorSlot(mgr->actorPool);
    *(RawWords3 *) &actor->vecAX = vecA;
    *(RawWords3 *) &actor->vecBX = vecB;
    actor->param2 = 0;
    actor->type = 4;

    LinkPoolNode(g_actorManager->poolNodeListHead, actor);

    extraData = (RenderSlotExtraData *) AllocExtraBuffer(actor, 0x180, 0);
    {
        f32 scale = kRenderSlotDefaultScale;
        extraData->scale = scale;
        extraData->sentinel = -1;
        extraData->scaleMirror = scale;
    }
    extraData->link = link;
    extraData->unkE0 = *(u16 *) ((u8 *) link + 0x58);
    extraData->unkE2 = *(u16 *) ((u8 *) link + 0x5a);
    if (link != NULL) {
        extraData->unkDC = fn_8012C428(link);
    }
    SwitchAnimChannel(actor, 0);

    return actor;
}
