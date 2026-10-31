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
            FREE(data);
        }
        if (sizeOut != NULL) {
            *sizeOut = size;
        }
    }
    return data;
}

/* Picks the first part's model when it has one, else the second's, into
 * `actor` and `extra`, and returns that extra data. */
static inline RenderSlotExtraData *PickResultsPart(Actor **actor, ResultsScreenContext *ctx, RenderSlotExtraData **extra) {
    RenderSlotExtraData *partExtra;

    (*actor) = ((RenderSlotExtraData *) ctx->characterParts[1][0]->extraData)->modelKind != 0 ? ctx->characterParts[1][0] : ctx->characterParts[2][0];
    partExtra = (*actor)->extraData;
    (*extra) = partExtra;
    return partExtra;
}

/**
 * @note Address: 0x8006E930
 * @note Size: 0x634
 * @note Match: 100%
 *
 * Loads the demo archive ("demoN.cat", N the stage) the results screen
 * shows, whole into one heap buffer through a free stream slot. When the
 * level ended with exit reason 1 it rebuilds the animation skeletons of
 * the results characters' models from the archive's sections 1, 2, 7 and 8
 * (the second character's from 7 and 8, when its model part table row
 * says it has them) and spawns the "item" prop model from sections 3-4
 * into `characterParts[5]`. Every exit reason then spawns the "box" prop
 * from sections 5-6 into `characterParts[6]`. Marks the screen's assets
 * loaded (`demoLoadState` = 2).
 *
 * Each model's second skeleton is built from its section into its
 * link's skeletons[1].
 */
s32 LoadResultsDemoArchive(ResultsScreenContext *ctx) {
    StreamBuffer *slot = OpenDvdAudioStream(&g_demoCatPaths[ctx->demoIndex], "rb");

    if (slot != NULL) {
        s32 size = GetStreamBufferLimit(slot);
        u8 *archive = Z_Malloc(size);

        if (archive != NULL) {
            ServiceLargeStreamBuffer(archive, size, 1, slot);
        }
        CloseStreamBufferSlot(slot);
        if (archive != NULL) {
            if (g_levelTransitionParams.exitReason == LEVEL_MODE_CHAMPION) {
                Actor *actor;
                RenderSlotExtraData *extra;
                ParsedBlobHeader *link;
                void *data = InflateArchiveSection(archive, 1, NULL);

                if (data != NULL) {
                    extra = ((RenderSlotExtraData *) ctx->characterParts[1][0]->extraData)->modelKind == 0 ? ctx->characterParts[1][0]->extraData : ctx->characterParts[2][0]->extraData;
                    link = extra->link;
                    link->skeletonData[1] = BuildAnimSkeleton(&link->skeletons[1], data);
                }
                data = InflateArchiveSection(archive, 2, NULL);
                if (data != NULL) {
                    link = PickResultsPart(&actor, ctx, &extra)->link;
                    link->skeletonData[1] = BuildAnimSkeleton(&link->skeletons[1], data);
                    if (g_characterModelParts[extra->modelKind][1] >= 0) {
                        data = InflateArchiveSection(archive, 7, NULL);
                        if (data != NULL) {
                            actor = ((RenderSlotExtraData *) ctx->characterParts[1][0]->extraData)->modelKind != 0 ? ctx->characterParts[1][1] : ctx->characterParts[2][1];
                            extra = actor->extraData;
                            link = ((RenderSlotExtraData *) actor->extraData)->link;
                            link->skeletonData[1] = BuildAnimSkeleton(&link->skeletons[1], data);
                        }
                    }
                    if (g_characterModelParts[extra->modelKind][2] >= 0) {
                        data = InflateArchiveSection(archive, 8, NULL);
                        if (data != NULL) {
                            actor = ((RenderSlotExtraData *) ctx->characterParts[1][0]->extraData)->modelKind != 0 ? ctx->characterParts[1][2] : ctx->characterParts[2][2];
                            link = ((RenderSlotExtraData *) actor->extraData)->link;
                            link->skeletonData[1] = BuildAnimSkeleton(&link->skeletons[1], data);
                        }
                    }
                }
                {
                    void *data = InflateArchiveSection(archive, 3, &size);

                    if (data != NULL) {
                        Actor *actor = AllocActorSlot(g_scene->actorPool);

                        if (actor != NULL) {
                            Scene *scene = g_scene;
                            ParsedBlobHeader *link = InsertRenderSlotKeyRecordFast(scene->renderSlotLookupTable, "item", data, size, &actor->extentMin, &actor->extentMax);

                            Z_Free(data);
                            data = InflateArchiveSection(archive, 4, &size);
                            if (data != NULL) {
                                AnimSkeleton *rec = InsertRenderSlotKeyRecordSlow(scene->renderSlotLookupTable, "item", data, size, link->skeletonData);

                                *(RawWords8 *) &link->skeletons[0] = *(RawWords8 *) rec;
                                Z_Free(data);
                            }
                            InitActorFromTemplate(actor, link);
                            actor->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                            actor->subtype = 6;
                        } else {
                            Z_Free(data);
                        }
                        ctx->characterParts[5][0] = actor;
                    }
                }
            }
            {
                void *data = InflateArchiveSection(archive, 5, &size);

                if (data != NULL) {
                    Actor *actor = AllocActorSlot(g_scene->actorPool);

                    if (actor != NULL) {
                        Scene *scene = g_scene;
                        ParsedBlobHeader *link = InsertRenderSlotKeyRecordFast(scene->renderSlotLookupTable, "box", data, size, &actor->extentMin, &actor->extentMax);

                        Z_Free(data);
                        data = InflateArchiveSection(archive, 6, &size);
                        if (data != NULL) {
                            AnimSkeleton *rec = InsertRenderSlotKeyRecordSlow(scene->renderSlotLookupTable, "box", data, size, link->skeletonData);

                            *(RawWords8 *) &link->skeletons[0] = *(RawWords8 *) rec;
                            Z_Free(data);
                        }
                        InitActorFromTemplate(actor, link);
                        actor->flags |= ACTOR_FLAG_DISABLED | ACTOR_FLAG_HIDDEN;
                        actor->subtype = 6;
                    } else {
                        Z_Free(data);
                    }
                    ctx->characterParts[6][0] = actor;
                }
            }
            Z_Free(archive);
        }
    }
    ctx->demoLoadState = 2;
    return 0;
}
