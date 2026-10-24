#include <stddef.h>

#include "doom/z_zone.h"
#include "game/Actor.h"
#include "game/AllocActorSlot.h"
#include "game/AnimSkeleton.h"
#include "game/AssetTables.h"
#include "game/GetStreamBufferLimit.h"
#include "game/InflateBuffer.h"
#include "game/ActorTreeOps.h"
#include "game/LevelTransitionParams.h"
#include "game/LoadResultsDemoArchive.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/RenderSlotExtraData.h"
#include "game/InsertRenderSlotKeyRecordFast.h"
#include "game/InsertRenderSlotKeyRecordSlow.h"
#include "game/ResultsScreenContext.h"
#include "game/Results.h"
#include "game/Scene.h"
#include "game/ServiceLargeStreamBuffer.h"
#include "game/StreamBuffer.h"
#include "game/CloseStreamBufferSlot.h"
#include "game/OpenDvdAudioStream.h"
#include "musyx/musyx.h"


/* Eight raw words copied as one unit, as RawWords3 is. */
typedef struct RawWords8 {
    u32 w[8];
} RawWords8;

/* Section `index` of the demo archive, inflated into a new heap buffer: the
 * archive starts with a table of section offsets, and a section is its
 * decompressed size followed by the deflate stream. The decompressed size
 * is stored to `sizeOut` if given. NULL if the allocation or inflate fails. */
static inline void *InflateArchiveSection(u8 *archive, s32 index, s32 *sizeOut) {
    s32 start = ((s32 *) archive)[index];
    s32 length = ((s32 *) archive)[index + 1] - start;
    s32 *section = (s32 *) (archive + start);
    s32 size = *section;
    void *data = Z_Malloc(size);

    if (data != NULL) {
        if (InflateBuffer(data, &size, section + 1, length - 4) != 0) {
            Z_Free(data);
            data = NULL;
        }
        if (sizeOut != NULL) {
            *sizeOut = size;
        }
    }
    return data;
}

/* Builds the second skeleton of the model of `actor` from `data`. */
static inline void BuildActorSecondSkeleton(Actor *actor, void *data) {
    ParsedBlobHeader *link = ((RenderSlotExtraData *) actor->extraData)->link;
    link->skeletonData[1] = BuildAnimSkeleton(&((RenderSlotExtraData *) actor->extraData)->link->skeletons[1], data);
}

/* Builds the second skeleton of the model whose extra data is `extra` from `data`. */
static inline void BuildExtraSecondSkeleton(RenderSlotExtraData *extra, void *data) {
    ParsedBlobHeader *link = extra->link;
    link->skeletonData[1] = BuildAnimSkeleton(&extra->link->skeletons[1], data);
}

/* Spawns a render slot of the model in sections `index` (its bounds) and
 * `index + 1` (its skeleton record), keyed `key`, stored at `*out`. */
static inline void LoadPropModel(u8 *archive, s32 index, const char *key, Actor **out, s32 *sizePtr) {
    void *data = InflateArchiveSection(archive, index, sizePtr);

    if (data != NULL) {
        Actor *actor = AllocActorSlot(g_scene->actorPool);

        if (actor != NULL) {
            ParsedBlobHeader *link = InsertRenderSlotKeyRecordFast(g_scene->renderSlotLookupTable, key, data, *sizePtr, &actor->extentMin, &actor->extentMax);
            Scene *scene = g_scene;

            Z_Free(data);
            data = InflateArchiveSection(archive, index + 1, sizePtr);
            if (data != NULL) {
                AnimSkeleton *rec = InsertRenderSlotKeyRecordSlow(scene->renderSlotLookupTable, key, data, *sizePtr, link->skeletonData);

                *(RawWords8 *) &link->skeletons[0] = *(RawWords8 *) rec;
                Z_Free(data);
            }
            InitActorFromTemplate(actor, link);
            actor->flags |= 0x20000000 | 0x40;
            actor->subtype = 6;
        } else {
            Z_Free(data);
        }
        *out = actor;
    }
}

/**
 * @note Address: 0x8006E930
 * @note Size: 0x634
 * @note Match: 98.45% (fuzzy) 96 (objcmp) 96 (rawdiff)
 *
 * Loads the demo archive ("demoN.cat", N the stage) the results screen
 * shows, whole into one heap buffer through a free stream slot. When the
 * level ended with exit reason 1 it rebuilds the animation skeletons of
 * the results characters' models from the archive's sections 1, 2, 7 and 8
 * (the second character's from 7 and 8, when its model part table row
 * says it has them) and spawns the "item" prop model from sections 3-4
 * into `characterParts[5]`. Every exit reason then spawns the "box" prop
 * from sections 5-6 into `characterParts[6]`. Marks the screen's assets
 * loaded (`unk13B8` = 2).
 *
 * The first character's skeleton is built from the chosen extra data
 * (BuildExtraSecondSkeleton): retail loads the extra data of
 * characterParts[1][0] once, for the test and for the build.
 *
 * NonMatching: register numbering, and in LoadPropModel retail fetches the
 * scene before the first insert yet still copies the insert's result
 * through r0. Fetching it before (the natural form) loses that copy (217);
 * fetching it after keeps the copy (103). Also the "rb"/"item"/"box"
 * literals until a unit owns that .sdata2 range.
 */
s32 LoadResultsDemoArchive(ResultsScreenContext *ctx) {
    StreamBuffer *slot = OpenDvdAudioStream(&g_demoCatPaths[ctx->unk03], "rb");

    if (slot != NULL) {
        s32 size = GetStreamBufferLimit(slot);
        u8 *archive = Z_Malloc(size);

        if (archive != NULL) {
            ServiceLargeStreamBuffer(archive, size, 1, slot);
        }
        CloseStreamBufferSlot(slot);
        if (archive != NULL) {
            if (g_levelTransitionParams.exitReason == 1) {
                Actor *actor;
                RenderSlotExtraData *extra;
                void *data = InflateArchiveSection(archive, 1, NULL);

                if (data != NULL) {
                    extra = ((RenderSlotExtraData *) ctx->characterParts[1][0]->extraData)->modelKind == 0 ? ctx->characterParts[1][0]->extraData : ctx->characterParts[2][0]->extraData;
                    BuildExtraSecondSkeleton(extra, data);
                }
                data = InflateArchiveSection(archive, 2, NULL);
                if (data != NULL) {
                    actor = ((RenderSlotExtraData *) ctx->characterParts[1][0]->extraData)->modelKind != 0 ? ctx->characterParts[1][0] : ctx->characterParts[2][0];
                    extra = actor->extraData;
                    BuildActorSecondSkeleton(actor, data);
                    if (g_characterModelParts[extra->modelKind][1] >= 0) {
                        data = InflateArchiveSection(archive, 7, NULL);
                        if (data != NULL) {
                            actor = ((RenderSlotExtraData *) ctx->characterParts[1][0]->extraData)->modelKind != 0 ? ctx->characterParts[1][1] : ctx->characterParts[2][1];
                            extra = actor->extraData;
                            BuildActorSecondSkeleton(actor, data);
                        }
                    }
                    if (g_characterModelParts[extra->modelKind][2] >= 0) {
                        data = InflateArchiveSection(archive, 8, NULL);
                        if (data != NULL) {
                            actor = ((RenderSlotExtraData *) ctx->characterParts[1][0]->extraData)->modelKind != 0 ? ctx->characterParts[1][2] : ctx->characterParts[2][2];
                            BuildActorSecondSkeleton(actor, data);
                        }
                    }
                }
                LoadPropModel(archive, 3, "item", &ctx->characterParts[5][0], &size);
            }
            LoadPropModel(archive, 5, "box", &ctx->characterParts[6][0], &size);
            Z_Free(archive);
        }
    }
    ctx->unk13B8 = 2;
    return 0;
}
