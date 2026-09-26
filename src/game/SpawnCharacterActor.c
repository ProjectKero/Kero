#include <dolphin/types.h>
#include "game/SpawnCharacterActor.h"
#include "game/ModelAsset.h"
#include "game/ActorManager.h"
#include "game/fn_800ABFE0.h"
#include "game/SetAnimChannelNodeFlag.h"
#include "game/SnapActorToGroundHeight.h"
#include "game/PoolNodeList.h"
#include "game/DolphinRuntimeState.h"
#include "game/ResultsScreenContext.h"


extern u8 g_characterModelParts[0x4C]; /* see game/sweep_data/sweep_data_8016A5F8.c's own comment - only the
                                 * first 0x3C bytes (20 rows of 3 signed part-id bytes, -1/0xFF
                                 * terminated) are used by this function */
extern u32 lbl_8016998C[6]; /* see game/sweep_data/sweep_data_801696EC.c - really a 24-byte table,
                                byte-indexed here by part id; 0xFF is a per-part "no anim channel"
                                sentinel */

extern const f32 kFloatZero; /* .sdata2:0x8029DFC8 */
extern const f32 kFloatHalf; /* .sdata2:0x8029DFD4, see game/fn_8006F690.c's own extern */
extern const f32 lbl_8029DFD0; /* .sdata2:0x8029DFD0, real meaning unconfirmed */
extern const f32 lbl_8029E00C; /* .sdata2:0x8029E00C, real meaning unconfirmed */

/**
 * @note Address: 0x80070E44
 * @note Size: 0x1DC
 * @note Match: 99.44% (fuzzy)
 *
 * Spawns the model actors for `character` into the next slot of the
 * results context's `characterParts`.
 *
 * `g_characterModelParts[character*3 .. +2]` lists up to 3 model ids
 * (negative = stop): most characters are one model, Pepe, Pappy and Papoo
 * (stacked) are three and Sparky & Whoosh two. Each id selects a `g_characterModels`
 * entry, spawned via `fn_800ABFE0`.
 *
 * Model actor `j` goes to `characterParts[characterCount][j]`; the first
 * also registers into `g_renderSlotHandleTable[characterCount]`.
 *
 * Every spawned part gets the same field setup already confirmed by
 * `game/CourseSelectStateInit.c`'s own sibling spawn call (`+0x10`/`+0x18`
 * flags reset, `+0x74`-sub-record `+0x18`/`+0x80`/`+0x128` init, `+0x38`/
 * `+0x3c`/`+0x40` position zeroed, `+0x44..0x64` scale-diagonal floats,
 * `SnapActorToGroundHeight` finalize) plus a `+0x17` byte (1 for the first/primary
 * part, 0xf for any secondary part) and an anim-channel flag via
 * `SetAnimChannelNodeFlag` (looked up per part id through
 * `lbl_8016998C`, skipped when that byte is 0xFF; Pappy and Pepe, Pappy and
 * Papoo additionally always flag channel 6). Secondary parts (`j` > 0) are unlinked from the
 * global pool-node list and re-linked as children of the group's own
 * first part via `UnlinkPoolNode`/`LinkPoolNode`.
 *
 * Finally increments `characterCount` and returns the character's first
 * (primary) model actor.
 *
 * NonMatching: register allocation only. Retail keeps the parts pointer
 * in r30 and the part offset in r29 (swapped here), and loads partId
 * straight into its own register.
 */
void *SpawnCharacterActor(Character character) {
    u8 *partPtr = &g_characterModelParts[character * 3];
    void *actorManager = g_actorManager;
    void *rec;
    s32 j;
    s8 partId;

    j = 0;

    for (;;) {
        partId = (s8) *partPtr;

        if (partId < 0) {
            break;
        }

        {
            ModelAsset *part = &g_characterModels[partId];
            rec = fn_800ABFE0(actorManager, &part->msfPath, part->name);

            /* Retail reloads the context pointer and characterCount at each
             * use below, so neither is cached in a local. */
            if (rec != NULL) {
                u8 *a = (u8 *) rec;
                u8 animByte;

                g_resultsScreenContext->characterParts[g_resultsScreenContext->characterCount][j] = rec;

                if (j == 0) {
                    g_renderSlotHandleTable[g_resultsScreenContext->characterCount] = (s32) rec;
                }

                animByte = ((u8 *) lbl_8016998C)[partId];
                if (animByte != 0xff) {
                    SetAnimChannelNodeFlag(rec, animByte, 0);
                }

                if (character == CHARACTER_PAPPY || character == CHARACTER_PEPE_PAPPY_PAPOO) {
                    SetAnimChannelNodeFlag(rec, 6, 0);
                }

                a[0x17] = (u8) ((j == 0) ? 1 : 0xf);

                *(u32 *) (a + 0x10) = 0;
                *(u16 *) (a + 0x18) = 0;

                /* `a+0x74`'s own sub-record pointer is genuinely re-read
                 * fresh from `a` before EACH of these 4 writes (confirmed
                 * via disasm: 4 separate `lwz r4, 0x74(r27)`), not cached
                 * into a local - see kero_dont_cache_pointer_fields memory. */
                *(f32 *) (*(u8 **) (a + 0x74) + 0x18) = lbl_8029DFD0;
                *(u16 *) (*(u8 **) (a + 0x74) + 0x78) = (u16) character;
                *(f32 *) (*(u8 **) (a + 0x74) + 0x80) = kFloatHalf;
                *(f32 *) (*(u8 **) (a + 0x74) + 0x128) = *(f32 *) (a + 0x30) - *(f32 *) (a + 0x24);

                *(f32 *) (a + 0x44) = lbl_8029E00C;
                *(f32 *) (a + 0x48) = kFloatZero;
                *(f32 *) (a + 0x4c) = kFloatZero;
                *(f32 *) (a + 0x50) = kFloatZero;
                *(f32 *) (a + 0x54) = lbl_8029DFD0;
                *(f32 *) (a + 0x58) = kFloatZero;
                *(f32 *) (a + 0x5c) = kFloatZero;
                *(f32 *) (a + 0x60) = kFloatZero;
                *(f32 *) (a + 0x64) = lbl_8029E00C;

                *(f32 *) (a + 0x38) = kFloatZero;
                *(f32 *) (a + 0x3c) = kFloatZero;
                *(f32 *) (a + 0x40) = kFloatZero;

                SnapActorToGroundHeight(rec);

                if (j > 0) {
                    UnlinkPoolNode(rec);
                    LinkPoolNode(g_resultsScreenContext->characterParts[g_resultsScreenContext->characterCount][0], rec);
                }
            }
        }

        j += 1;
        partPtr += 1;
        if (j >= 3) {
            break;
        }
    }

    {
        ResultsScreenContext *ctx = g_resultsScreenContext;
        s32 count = ctx->characterCount;
        void *result = ctx->characterParts[ctx->characterCount][0];

        ctx->characterCount = count + 1;
        return result;
    }
}

#include "game/sweep_data/fn_80071020.h"
#include "game/ActorEventRecord.h"
#include "game/LevelTransitionParams.h"

extern s32 g_gameStateFlags;
extern s16 g_nextGameStateIndex;

/**
 * @note Address: 0x80071020
 * @note Size: 0x84
 * @note Match: 45.88% (fuzzy)
 *
 * NonMatching: MWCC's -O4 fuses the exitReason-based if/else into a
 * branchless conditional-select sequence instead of retail's own real
 * branches with a shared/duplicated tail (tried a goto-based
 * restructuring and a fully-duplicated-branch form; both compiled
 * further from retail, not closer). 17/41-instruction, 4-byte-size
 * residual - every field/global/condition independently confirmed
 * correct via disasm. Accepted as an honest control-flow-shape
 * tiebreak, no fabricated percentage.
 *
 * If `g_actorManager->eventRecords`'s own +0x4d4 word is nonzero, OR
 * `a`'s own +4 word has bit 0x10 set: clears that same bit 0x10 on
 * `a`'s own +4 word and returns -1 (no-op path). Otherwise, if `b`'s
 * own +8 word does NOT have bit 0x100 set, also returns -1 without
 * acting. Otherwise (bit 0x100 IS set), queues a game-state
 * transition: if `g_levelTransitionParams.exitReason` is 2, sets
 * `g_nextGameStateIndex` to 0, else to 3; either way ORs bit 0x1000
 * into `g_gameStateFlags`. Always returns -1. Was previously
 * unclaimed, address-contiguous right after this file's own
 * SpawnCharacterActor; the pre-existing header stub's `void(void)`
 * signature was stale/wrong (fixed to its real 2-arg shape here) -
 * only stored as a function-pointer table entry (game/sweep_data/
 * sweep_data_8016A5F8.c's own table), so no other file needed
 * updating. Real struct/field names past the confirmed globals
 * unconfirmed - kept as raw offsets.
 */
s32 fn_80071020(void *a, void *b) {
    u8 *aB = (u8 *) a;

    if (*(s32 *) ((u8 *) g_actorManager->eventRecords + 0x4d4) != 0 ||
        (*(s32 *) (aB + 4) & 0x10) != 0) {
        *(s32 *) (aB + 4) &= ~0x10;
        return -1;
    }

    if (!(*(s32 *) ((u8 *) b + 8) & 0x100)) {
        return -1;
    }

    if (g_levelTransitionParams.exitReason == 2) {
        g_nextGameStateIndex = 0;
    } else {
        g_nextGameStateIndex = 3;
    }

    g_gameStateFlags |= 0x1000;

    return -1;
}
