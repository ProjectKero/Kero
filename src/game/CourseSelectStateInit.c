#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <string.h>
#include "game/CourseSelectState.h"
#include "game/MaybeResetActorManager.h"
#include "game/SetTaskManagerSlot.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/GameHeap.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/GetMessageTexCacheSlot.h"
#include "game/BuildRotationMatrices.h"
#include "game/fn_800AD458.h"
#include "game/fn_8012C390.h"
#include "game/fn_8013F684.h"
#include "game/fn_8013F718.h"
#include "game/AmbientSoundChannel.h"
#include "game/MaybeSetBgmVolume.h"
#include "game/MaybeSetSeVolume.h"
#include "game/GameSystem.h"
#include "game/fn_800BB260.h"
#include "game/fn_800BC7EC.h"
#include "game/SaveSlotState.h"
#include "game/fn_800BDC50.h"
#include "game/fn_800BDC60.h"
#include "game/game.h"
#include "game/Message.h"

extern void *lbl_8029C0A8; /* the real CourseSelectState blob pointer - shared slot with CharacterSelectState's own lbl_8029C0A8 */
extern s32 g_actorManager;
extern u8 lbl_80167448[]; /* g_levelAssetTable, see game/LevelState.c's own extern comment */
extern u8 lbl_80167548[0x48]; /* shared per-course-kind descriptor table (0xC-byte stride: +0 kind id, +4 a word forwarded straight to fn_800ABFE0/AllocRenderSlotFromKey as its own 3rd arg, +8 a float used as a per-kind position/scale value) - see game/sweep_data/sweep_data_80167448.c */
extern u8 lbl_80262718[0x3C0]; /* the shared "resolved course handle" blob - see game/fn_800AD458.c/game/LevelStateAttractMode.c's own extern comment. Own +0x54 byte = course count for the currently-selected world, own +0x180+i*0x18 = per-course template array this function's own spawn loop walks (fields: +0 kind, +1 a byte copied to the actor's own +0x17, +2 a halfword bit-packed into +0x1a and also used (when <=0x280) as a lbl_80262AD8 render-slot index, +4 a halfword OR'd into the actor's own +0x10 flags, +6 a signed halfword copied to the actor's own +0x18, +8/+0xc/+0x10 a float (x,y,z) position copied to the actor's own +0x38/+0x3c/+0x40, +0x14 the per-course Y-axis carousel rotation ANGLE fed to fn_801420F8). */
extern s32 lbl_80262AD8[]; /* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment */
extern u8 lbl_8029A810[0x1420]; /* MessageChannelParams - shared message/UI GX-state blob, see game/MessageChannelParams.c's own extern comment; own +0x1168 field is a message-texture-cache base this function reads twice */
extern u8 g_levelTransitionParams[0xAC]; /* see include/game/GameState.h's own declaration */
extern u8 lbl_802624E0[0x40]; /* shared fade-state widget, see game/CharacterSelectState.c's own extern comment */
extern u8 lbl_80262520[0xA0]; /* shared ambient "grow state" progress-bar widget, see game/CharacterSelectState.c's own extern comment */
extern s8 g_frameTimeNeedsReset;
extern f32 lbl_8029D390; /* 0.0 */
extern f32 lbl_8029D384; /* 1.0 */
extern f32 lbl_8029D3AC; /* 3.14159274 = pi - fixed initial Y-axis rotation angle for the primary spawned planet actor (the SAME angle as lbl_80168548[0], carousel slot 0's own position - see game/MaybeUpdateCourseSelectSelection.c's own struct-level writeup) */
extern f32 lbl_8029D3A0;
extern f32 lbl_8029D3DC;
extern f32 lbl_8029D380; /* 1.5 */
extern f32 lbl_8029D400; /* 0.01 */
extern f32 lbl_8029D3E0; /* 2.5 */
extern f32 lbl_8029D3F8; /* 1.2 */
extern f32 lbl_8029D3FC; /* -4.5 */

extern void fn_80043F9C(void *state, void *actorManager, void *slotRec, f32 a, f32 b); /* real 5-arg signature confirmed via game/CharacterSelectState.c's own direct call site */
extern void fn_800B1B38(void *entity); /* game/LevelStateStrokePlay.c/game/LevelStateAttractMode.c's own local extern - no shared header */
extern void fn_8013F710(s8 *widget, s32 flag); /* game/ActorEventHandlerCluster_80029FFC.c/game/ResultsState.c's own local extern - no shared header */
extern void *fn_800ABFE0(void *unused, void *b, void *c); /* real signature, game/fn_800ABFE0.c (no shared header) - forwards (b,c) to AllocRenderSlotFromKey, finishes via fn_8012C2B0 on success */
extern s32 fn_800B0888(void *a, s32 b); /* still-unclaimed neighbor, real 2-arg signature confirmed via this file's own 3 call sites */
extern s32 fn_800B9AEC(s32 slot); /* game/MaybeFlushActorMarkerQueue.c's own extern */
extern void fn_800B9AAC(s32 slot); /* game/MaybeFlushActorMarkerQueue.c's own extern */
extern s32 fn_800B9B10(s32 index); /* GetStride0xCArrayElementAddress */
extern void MaybeFlushMessageTextureCacheEntry(void *entry, void *value, s32 count, s32 flags); /* real per-call-site 4-arg shape used at this function's own 5 call sites, same class as game/CharacterSelectState.c's own local override of the canonical 3-arg include/game/FlushMessageTextureCacheEntry.h declaration - see that file's own comment */
extern void *lbl_8029BC60; /* this screen's own DVD asset table entry - see this function's own comment about the shared address with CharacterSelectState.c */
extern s32 lbl_8029C040; /* cleared to 0 right before the LoadDvdAssetEntry call below - real meaning unconfirmed */

/**
 * @note Address: 0x80047010
 * @note Size: 0x688
 *
 * GAME_STATE_COURSE_SELECT (3)'s real init. Allocates+zeroes the 0x230-byte
 * CourseSelectState blob, resets the actor manager/font atlases (same
 * shell as game/CharacterSelectState.c's own Init), preloads this screen's
 * asset tables via fn_800AD458, then does the REAL 3D CAROUSEL SETUP:
 *
 * 1) Spawns/configures a PRIMARY planet actor via
 *    fn_800ABFE0(actorManager, lbl_80167548, lbl_80167548[1]) and builds
 *    its own Y-axis rotation submatrix by calling
 *    game/BuildRotationMatrices.c's own `fn_801420F8(mtx, pi)` - a REAL
 *    Mtx44 rotation-matrix build (Mtx44Identity + SinCosPoly), copying the
 *    resulting 9-float 3x3 submatrix into the actor's own render-transform
 *    fields (+0x44..+0x64). This is concrete evidence this screen's
 *    rotating carousel is a genuine 3D transform, not a 2D color/sprite
 *    effect (contrast with GAME_STATE_CHARACTER_SELECT's own ruled-out
 *    "carousel" field, see include/game/CharacterSelectState.h).
 * 2) Spawns one further planet actor per entry in `lbl_80262718`'s own
 *    per-course template array (`+0x180`, bounded by its own `+0x54`
 *    count byte), again via fn_800ABFE0 - each one gets its OWN fixed
 *    (x,y,z) position (template +8/+0xc/+0x10) AND its own fixed Y-axis
 *    rotation submatrix built the SAME way from the template's own +0x14
 *    angle. This is the real per-planet carousel placement: every visible
 *    planet actor independently carries a real Mtx-based world position +
 *    orientation, not a shared 2D sprite sheet. See
 *    game/MaybeUpdateCourseSelectSelection.c for how ONE specific render
 *    slot (`lbl_80262AD8[2]`, the current-selection highlight slot) later
 *    gets its own rotation submatrix smoothly re-blended between
 *    `lbl_80168548`'s 5 real 72-degree-apart carousel-slot angles as the
 *    player switches worlds.
 * 3) Loads this screen's own DVD asset table entry, unpacking 5 of its 6
 *    message-texture-cache slots (same MaybeFlushMessageTextureCacheEntry
 *    shell as game/CharacterSelectState.c's own Init), then 2 more
 *    GetMessageTexCacheSlot lookups (gated on lbl_80262AD8[1]/[0x1D] being
 *    non-NULL) that reset/cache a couple of message-channel slot fields -
 *    real call shape confirmed via disasm, exact field semantics kept as
 *    raw offset casts (flagged, not guessed).
 * 4) A per-world-unlock-flag scan (0x22 = 34 entries, tested via a real
 *    64-bit-wide `g_currentSaveSlot+0xC0/+0xC4` bitmask pair) that clears
 *    a render slot's own "unlocked" bit (or, for a 3-entry sub-range,
 *    resets a message-channel slot's own cached id) when the matching
 *    world/course isn't yet unlocked - real bit-test/branch structure
 *    confirmed via disasm, the exact struct identity behind `lbl_80262AD8
 *    + i*4 + 0xC8` (i.e. `lbl_80262AD8[i+0x32]`) past its own confirmed
 *    640-s32-handle shape is unconfirmed here (raw offset cast, flagged).
 * 5) The usual level-transition-params reset, ambient-sound-channel/BGM/SE
 *    volume restore, and grow/fade-state task registration tail shared
 *    with several other menu-screen Init functions in this project.
 *
 * NonMatching: real control flow, the real fn_801420F8 rotation-matrix
 * calls and their confirmed field mapping/per-template-entry data, and
 * every call target/global reference confirmed via full disasm cross-
 * check; a handful of sub-object (`actor->0x74`) fields and the savedata
 * scan's own array identity are raw offset casts, flagged honestly rather
 * than guessed. Not byte-tuned against retail (honest first-cut landing,
 * same bar as game/UpdateVsArenaSetupState.c).
 */
void MaybeInitCourseSelectState(void *gameStates, s32 prevState, s32 initFlag, s32 stateIndex) {
    s32 actorManager = g_actorManager;
    CourseSelectState *state;
    void *primaryActor;
    s32 i;

    MaybeResetActorManager((void *) actorManager);
    MaybeSetTaskManagerSlot(0, (void *) fn_800B9B10(1));
    ResetFontAtlases();
    fn_800BB260();
    fn_800BC7EC();

    state = (CourseSelectState *) GameHeapAlloc(sizeof(CourseSelectState));
    lbl_8029C0A8 = state;
    memset(state, 0, sizeof(CourseSelectState));
    state->phase = 0;
    SetDvdReadMode(1);

    fn_800AD458((void *) actorManager, lbl_80167448, 0, 0);

    primaryActor = fn_800ABFE0((void *) actorManager, lbl_80167548,
        (void *) *(s32 *) (lbl_80167548 + 4));
    state->field0x1C = primaryActor;
    if (primaryActor != NULL) {
        u8 *a = (u8 *) primaryActor;
        Mtx44 rotMtx;
        u8 *sub;

        *(f32 *) (a + 0x38) = lbl_8029D390;
        *(f32 *) (a + 0x3c) = lbl_8029D390;
        *(f32 *) (a + 0x40) = lbl_8029D390;

        fn_801420F8(rotMtx, lbl_8029D3AC);
        *(f32 *) (a + 0x44) = rotMtx[0][0];
        *(f32 *) (a + 0x48) = rotMtx[0][1];
        *(f32 *) (a + 0x4c) = rotMtx[0][2];
        *(f32 *) (a + 0x50) = rotMtx[1][0];
        *(f32 *) (a + 0x54) = rotMtx[1][1];
        *(f32 *) (a + 0x58) = rotMtx[1][2];
        *(f32 *) (a + 0x5c) = rotMtx[2][0];
        *(f32 *) (a + 0x60) = rotMtx[2][1];
        *(f32 *) (a + 0x64) = rotMtx[2][2];

        *(u32 *) (a + 0x10) |= 0x08000000;
        a[0x17] = 8;
        sub = *(u8 **) (a + 0x74);
        *(f32 *) (sub + 0x18) = lbl_8029D390;
        *(f32 *) (sub + 0x80) = *(f32 *) (lbl_80167548 + 8);
        *(f32 *) (sub + 0x128) = *(f32 *) (a + 0x30) - *(f32 *) (a + 0x24);

        fn_800B1B38(a);
        fn_8012C390(a, 0, 0);
        state->planetActorCount = 1;
    }

    for (i = 0; i < (s32) lbl_80262718[0x54]; i++) {
        u8 *tmpl = lbl_80262718 + 0x180 + i * 0x18;
        u8 *kindRow = lbl_80167548 + tmpl[0] * 0xc;
        void *actor = fn_800ABFE0((void *) actorManager, kindRow, (void *) *(s32 *) (kindRow + 4));

        state->planetActors[i] = actor;
        if (actor == NULL) {
            continue;
        }

        {
            u8 *a = (u8 *) actor;
            u8 *sub;
            Mtx44 rotMtx;
            u16 slotIndex;

            a[0x17] = tmpl[1];
            *(u32 *) (a + 0x10) |= *(u16 *) (tmpl + 4);
            *(s16 *) (a + 0x18) = *(s16 *) (tmpl + 6);
            if (*(s16 *) (a + 0x18) >= 0) {
                *(u32 *) (a + 0x10) |= 0x00800000;
            }

            slotIndex = *(u16 *) (tmpl + 2);
            if (slotIndex != 0) {
                *(u16 *) (a + 0x1a) = (u16) ((*(u16 *) (a + 0x1a) & ~0x3fc0) | ((slotIndex << 6) & 0x3fc0));
                if (slotIndex <= 0x280) {
                    lbl_80262AD8[slotIndex - 1] = (s32) a;
                }
            }

            sub = *(u8 **) (a + 0x74);
            *(f32 *) (sub + 0x18) = lbl_8029D384;
            *(u16 *) (sub + 0x78) = tmpl[0];
            *(f32 *) (sub + 0x80) = *(f32 *) (kindRow + 8);
            *(f32 *) (sub + 0x128) = *(f32 *) (a + 0x30) - *(f32 *) (a + 0x24);

            fn_801420F8(rotMtx, *(f32 *) (tmpl + 0x14));
            *(f32 *) (a + 0x44) = rotMtx[0][0];
            *(f32 *) (a + 0x48) = rotMtx[0][1];
            *(f32 *) (a + 0x4c) = rotMtx[0][2];
            *(f32 *) (a + 0x50) = rotMtx[1][0];
            *(f32 *) (a + 0x54) = rotMtx[1][1];
            *(f32 *) (a + 0x58) = rotMtx[1][2];
            *(f32 *) (a + 0x5c) = rotMtx[2][0];
            *(f32 *) (a + 0x60) = rotMtx[2][1];
            *(f32 *) (a + 0x64) = rotMtx[2][2];

            *(f32 *) (a + 0x38) = *(f32 *) (tmpl + 8);
            *(f32 *) (a + 0x3c) = *(f32 *) (tmpl + 0xc);
            *(f32 *) (a + 0x40) = *(f32 *) (tmpl + 0x10);

            fn_800B1B38(a);
            state->planetActorCount += 1;
        }
    }

    /* 2 message-texture-cache slot resets gated on 2 specific
     * lbl_80262AD8 handles being non-NULL - real call shape confirmed via
     * disasm, exact field semantics on the returned slot kept as raw
     * offset casts (flagged, not guessed). */
    if (lbl_80262AD8[1] != 0) {
        s32 idx = fn_800B0888((void *) lbl_80262AD8[1], 0);
        if (idx >= 0) {
            u8 *slot = (u8 *) GetMessageTexCacheSlot(*(void **) (lbl_8029A810 + 0x1168), idx);
            f32 blend = lbl_8029D384 - lbl_8029D3A0;
            u8 byteVal = (u8) (s32) (lbl_8029D3DC * blend);
            *(f32 *) (slot + 0x14) = lbl_8029D3A0;
            slot[3] = byteVal;
            slot[0xf] = byteVal;
            *(u16 *) (slot + 0x1c) |= 0x10;
            (*(u8 **) (slot + 0x20))[4] = 3;
        }
    }
    if (lbl_80262AD8[0x1D] != 0) {
        s32 idx = fn_800B0888((void *) lbl_80262AD8[0x1D], 0);
        if (idx >= 0) {
            u8 *slot = (u8 *) GetMessageTexCacheSlot(*(void **) (lbl_8029A810 + 0x1168), idx);
            state->msgTexCacheSlot = slot;
            state->field0x1BC = *(s16 *) (*(u8 **) (slot + 0x20) + 8);
        }
    }

    /* fresh course DVD asset entry, unpack 5 of the 6 message-texture-
     * cache slots (skipping texCacheEntry16C's own [off1,off2) byte range
     * entirely - real, not a bug, see that field's own struct comment) -
     * same shell as game/CharacterSelectState.c's own Init. `lbl_8029BC60`
     * is the SAME real address CharacterSelectState.c's own Init loads its
     * asset table entry from - either a genuinely shared "current menu
     * screen's own DVD asset slot" global reused across several one-
     * screen-at-a-time UI states, or a naming collision worth revisiting;
     * not chased further here since both states are never live at once
     * regardless. */
    {
        s32 sizeOut;
        u8 *asset;
        s32 off0, off1, off2, off3, off4, off5;

        lbl_8029C040 = 0;
        asset = (u8 *) LoadDvdAssetEntry(&lbl_8029BC60, &sizeOut);

        if (asset != NULL) {
            off0 = *(s32 *) (asset + 4);
            off1 = *(s32 *) (asset + 8);
            off2 = *(s32 *) (asset + 0xc);
            off3 = *(s32 *) (asset + 0x10);
            off4 = *(s32 *) (asset + 0x14);
            off5 = *(s32 *) (asset + 0x18);
            MaybeFlushMessageTextureCacheEntry(state->texCacheEntry160, asset + off0, off1 - off0, 0x530);
            MaybeFlushMessageTextureCacheEntry(state->texCacheEntry178, asset + off2, off3 - off2, 0x530);
            MaybeFlushMessageTextureCacheEntry(state->texCacheEntry184, asset + off3, off4 - off3, 0x530);
            MaybeFlushMessageTextureCacheEntry(state->texCacheEntry190, asset + off4, off5 - off4, 0x530);
            MaybeFlushMessageTextureCacheEntry(state->texCacheEntry19C, asset + off5, *(s32 *) (asset + 0x1c) - off5, 0x530);
        }
        state->dvdAssetEntry = asset;
    }
    SetSyncDvdRead();

    /* actorManager->0xC is the same real player/render sub-object
     * game/fn_800AD458.c's own comment already documents at that offset -
     * fed here to fn_800BDC50/fn_800BDC60 as an f32* / actor pointer, then
     * to fn_80043F9C alongside `state`. fn_80043F9C's real 5-arg signature
     * is already confirmed via game/CharacterSelectState.c's own direct
     * call site (`fn_80043F9C(state, actorManager, slot, a, b)`); this
     * call site doesn't explicitly set the 3rd-5th arguments, so real
     * retail relies on whatever's coincidentally still live in
     * r5/f1/f2 - passing NULL/0.0f/1.0f here is a flagged, honest
     * simplification, not a byte-exact transcription. */
    {
        u8 *playerObj = *(u8 **) ((u8 *) actorManager + 0xc);
        playerObj[0x2f0] = 5;
        fn_800BDC50((f32 *) playerObj, lbl_8029D390, lbl_8029D3F8, lbl_8029D3FC);
        fn_800BDC60(playerObj, state->field0x1C, lbl_8029D390, lbl_8029D384, lbl_8029D390);
        fn_80043F9C(state, (void *) actorManager, NULL, lbl_8029D390, lbl_8029D384);
    }

    /* per-world-unlock-flag scan: 0x22 (34) entries tested against a real
     * 64-bit-wide g_currentSaveSlot+0xC0/+0xC4 unlock bitmask pair -
     * clears a render slot's own "unlocked" bits (+0x10, real mask
     * unconfirmed beyond the 3 bits retail clears here) when NOT unlocked;
     * a 3-entry sub-range (0x1A..0x1C) instead resets a message-channel
     * slot's own cached id via the same fn_800B0888/GetMessageTexCacheSlot
     * shape used above. Real identity of `lbl_80262AD8[i+0x32]` past its
     * own confirmed 640-s32-handle shape is unconfirmed (raw offset cast,
     * flagged rather than guessed). */
    for (i = 0; i < 0x22; i++) {
        void *obj = (void *) lbl_80262AD8[i + 0x32];
        u32 lo = *(u32 *) ((u8 *) g_currentSaveSlot + 0xc0);
        u32 hi = *(u32 *) ((u8 *) g_currentSaveSlot + 0xc4);
        s32 unlocked = (i < 0x20) ? ((lo >> i) & 1) : ((hi >> (i - 0x20)) & 1);

        if (unlocked) {
            continue;
        }
        if (i >= 0x1a && i < 0x1d) {
            s32 idx = fn_800B0888((void *) lbl_80262718, i - 0x1a);
            if (idx >= 0 && state->msgTexCacheSlot != NULL) {
                u8 *slot = (u8 *) GetMessageTexCacheSlot(*(void **) (lbl_8029A810 + 0x1168), 0);
                *(s16 *) (*(u8 **) ((u8 *) state->msgTexCacheSlot + 0x20) + 8) =
                    *(s16 *) (*(u8 **) (slot + 0x20) + 8);
            }
            continue;
        }
        if (obj != NULL) {
            *(u32 *) ((u8 *) obj + 0x10) &= ~0x07000000;
        }
    }

    g_levelTransitionParams[0x94] = 0xff;
    g_levelTransitionParams[0x95] = 0xff;
    *(u16 *) (g_levelTransitionParams + 0x96) = 0;

    if (!fn_800B9AEC(8)) {
        fn_800B9AAC(8);
    }

    MaybeSetBgmVolume(((SaveSlotData *) g_currentSaveSlot)->bgmVolume);
    MaybeSetSeVolume(((SaveSlotData *) g_currentSaveSlot)->seVolume);

    fn_8013F684(lbl_802624E0, fn_800B9B10(5));
    fn_8013F718(lbl_802624E0, 1, lbl_8029D380, lbl_8029D400, lbl_8029D390, lbl_8029D3E0);
    fn_8013F710((s8 *) lbl_802624E0, 1);
    g_frameTimeNeedsReset = 1;
    lbl_802624E0[3] |= 1;
    lbl_80262520[0] = 0;
}
