#include <dolphin/types.h>
#include "game/AllocExtraBuffer.h"
#include "game/PoolNodeList.h"
#include "game/GameHeap.h"

extern void *g_actorManager;
extern void *AllocActorSlot(void *pool);
extern void *fn_8013B4D0(void *mgrSub, s32 key, void *outVecA, void *outVecB); /* now landed - see game/fn_8013B4D0.c; real 2nd-arg type is `const char *`, kept `s32` here since it's harmless for codegen (register-passed) and this file is already TRUE 100% */
extern void *fn_8013B410(void *mgrSub, s32 key, void *outRec); /* now landed - see game/fn_8013B410.c; same real-type note as fn_8013B4D0 above */
extern void *fn_800A1044(void *a, s32 *sizeOut); /* still undecompiled; real 2-arg signature confirmed in game/LevelState.c/HubTransitionEntry.c */
extern void *fn_8013B968(void *mgrSub, s32 key, void *data, s32 dataSize, void *outVecA, void *outVecB); /* now landed - see game/fn_8013B968.c; same real-key-type note as fn_8013B4D0 above */
extern void *fn_8013B860(void *mgrSub, s32 key, void *data, s32 dataSize, void *outRec); /* now landed - see game/fn_8013B860.c; same real-key-type note as fn_8013B4D0 above */
extern void fn_8012C2B0(void *ctx, s32 a);
extern s32 fn_8012C428(void *a);
extern f32 lbl_8029ED4C;

/* raw bulk-copy chunks - see MaybeAccumulateRecordOutput/`b`'s own copy
 * in game/fn_800B2F74.c for the same "struct assignment produces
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
 *
 * Sibling of game/InitRenderSlotFromTemplate.c (same previously-unclaimed
 * cluster) - shares that function's exact AllocExtraBuffer(actor,0x180,0)
 * fill-in tail (scale from lbl_8029ED4C at +0x18/+0xc4, sentinel -1 at
 * +0xc0, `link` stored at +0xd0, `link`'s own +0x58/+0x5a copied to
 * +0xe0/+0xe2, fn_8012C428(link) at +0xdc, finishing fn_8012C2B0(actor,0))
 * but instead of being handed a ready-made template pointer, first
 * derives `link` (and two Vec3s later copied into the new actor's own
 * +0x20/+0x2c) from `key` via g_actorManager's own `+0x60` sub-manager:
 * fast path fn_8013B4D0(mgr->0x60, key, &vecA, &vecB) if it finds a live
 * entry, in which case a second lookup fn_8013B410(mgr->0x60, key,
 * link+0x50) additionally overwrites `link`'s own +0x10..+0x2c (8 words)
 * from its returned record. Slow path (fast path returned NULL): loads a
 * resource blob via fn_800A1044(a, &size) (same confirmed-2-arg helper as
 * game/LevelState.c), then treats it as an offset table
 * (blob+0/+4/+8/+0xc) to carve out 2 sub-ranges, feeding the first to
 * fn_8013B968(mgr->0x60, key, blob+blob[1], blob[2]-blob[1], &vecA,
 * &vecB) for `link` itself and the second to fn_8013B860(mgr->0x60, key,
 * blob+blob[2], blob[3]-blob[2], link+0x50) for the same +0x10..+0x2c
 * overwrite as the fast path, freeing the blob afterward either way.
 * Allocates the actor via AllocActorSlot(mgr->0x48), fills its own
 * +0x20..+0x28/+0x2c..+0x34 from vecA/vecB, sets +0x14=0/+0x16=4 (same
 * "type 4" tag as InitRenderSlotFromTemplate), and LinkPoolNode(mgr->
 * 0x10, actor) - identical registration call. Real struct/field names
 * beyond the confirmed offsets, and fn_8013B4D0/fn_8013B410/fn_8013B968/
 * fn_8013B860's exact roles, are unconfirmed (none yet decompiled - out
 * of this cluster's own address range). `link` is read unconditionally
 * at +0x58/+0x5a before the NULL check that guards only the
 * fn_8012C428 call, matching InitRenderSlotFromTemplate's own established
 * (non-crashing in practice) convention. TRUE 100% match - needed the
 * 8-word/3-word bulk copies written as raw struct assignments (not
 * per-field stores) to get retail's real 2-register load/store pairing,
 * and the final LinkPoolNode owner arg to re-fetch g_actorManager fresh
 * via sda21 rather than reuse the already-cached `mgr` local (its
 * register apparently goes dead/gets reused across the vecA/vecB copies
 * in retail's own allocation, same as lbl_8029ED4C needing caching into
 * a single `scale` local for its 2 uses, matching
 * InitRenderSlotFromTemplate's own established pattern).
 */
void *AllocRenderSlotFromKey(void *a, s32 key) {
    void *mgr = g_actorManager;
    void *link;
    void *actor;
    void *obj;
    RawWords3 vecA;
    RawWords3 vecB;

    link = fn_8013B4D0(*(void **) ((u8 *) mgr + 0x60), key, &vecA, &vecB);
    if (link != NULL) {
        void *rec = fn_8013B410(*(void **) ((u8 *) mgr + 0x60), key, (u8 *) link + 0x50);
        *(RawWords8 *) ((u8 *) link + 0x10) = *(RawWords8 *) rec;
    } else {
        s32 size;
        u8 *blob = (u8 *) fn_800A1044(a, &size);

        if (blob != NULL) {
            s32 off1 = *(s32 *) (blob + 4);
            s32 off2 = *(s32 *) (blob + 8);

            link = fn_8013B968(*(void **) ((u8 *) mgr + 0x60), key, blob + off1, off2 - off1, &vecA, &vecB);
            if (link != NULL) {
                s32 off2b = *(s32 *) (blob + 8);
                s32 off3 = *(s32 *) (blob + 0xc);
                void *rec = fn_8013B860(*(void **) ((u8 *) mgr + 0x60), key, blob + off2b, off3 - off2b, (u8 *) link + 0x50);
                *(RawWords8 *) ((u8 *) link + 0x10) = *(RawWords8 *) rec;
            }

            GameHeapFree(blob);
        }
    }

    actor = AllocActorSlot(*(void **) ((u8 *) mgr + 0x48));
    *(RawWords3 *) ((u8 *) actor + 0x20) = vecA;
    *(RawWords3 *) ((u8 *) actor + 0x2c) = vecB;
    *(s16 *) ((u8 *) actor + 0x14) = 0;
    *(s8 *) ((u8 *) actor + 0x16) = 4;

    LinkPoolNode(*(void **) ((u8 *) g_actorManager + 0x10), actor);

    obj = AllocExtraBuffer(actor, 0x180, 0);
    {
        f32 scale = lbl_8029ED4C;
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
