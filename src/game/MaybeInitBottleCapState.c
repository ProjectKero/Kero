#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <string.h>
#include "game/MaybeInitBottleCapState.h"
#include "game/GameHeap.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/AmbientSoundChannel.h"
#include "game/fn_800AD458.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/fn_800ABF8C.h"
#include "game/SetVec3.h"
#include "game/SetupActorFogCurveParams.h"
#include "game/Mtx33ToMtx44Alt.h"

extern void *g_currentSaveSlot;
extern void *lbl_8029C138; /* the Bottle Cap gallery state's own private blob pointer, size 0x8 per symbols.txt, see game/ExitBottleCapState.c's own extern comment - this function's only write site */
extern u8 g_stateAssetTable[0xD0]; /* .data, see game/PicwickState.c's own extern comment */
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
extern s32 g_renderSlotHandleTable[]; /* real .bss render-slot-handle array (640 s32 entries), see game/DrawHolePreviewModeSelector.c's own extern comment - this function reads one render-model handle per bottle-cap slot via `*(void**)((u8*)&g_renderSlotHandleTable[i] + 0x31C)` (i.e. index i+199, but retail's own real compiled form keeps a running per-i BASE pointer and folds +0x31C into the load's own displacement, not into the pointer's start value - matters for byte-exact match) */

extern s32 lbl_8014A9E0[4]; /* .rodata, fed to SetScreenFadeOverlayThresholds's own colorStart slot - see game/MaybeInitLoadingScreenState.c's own extern comment on g_screenFadeOverlay for the confirmed lerp-to-GX-color mechanism this feeds (real per-field content not read here) */
extern s32 lbl_8014A9F0[4]; /* .rodata, fed to SetScreenFadeOverlayThresholds's own colorEnd slot, see lbl_8014A9E0 */

/* Real pooled .sdata2 float constants (each a real named symbol retail
 * references directly, not an anonymous literal-pool slot - required
 * for the relocation to match, see kero_register_tiebreak_playbook's
 * "anonymous-vs-named pooled constant" rule). Real per-constant purpose
 * unconfirmed beyond their one use site each below. */
extern const f32 kBottleCapEntryOffsetX;   /* 0x8029E71C, 3.6f - slot+8 */
extern const f32 kBottleCapEntryOffsetY;   /* 0x8029E718, 640.1f - slot+0xC */
extern const f32 kBottleCapEntryScale;     /* 0x8029E738, 1.8f - slot+0x10 */
extern const f32 kBottleCapStateFieldA;    /* 0x8029E714, -5.1f - state+0x38 */
extern const f32 kBottleCapStateFieldB;    /* 0x8029E798, 480.1f - state+0x3C */
extern const f32 kBottleCapActorFieldD;    /* 0x8029E79C, 0.9599311f - actor+0x164 */
extern const f32 kBottleCapActorZero;      /* 0x8029E734, 0.0f - SetVec3's x arg */
extern const f32 kBottleCapActorHalf;      /* 0x8029E72C, 0.5f - SetVec3's y arg */
extern const f32 kBottleCapActorNegZ;      /* 0x8029E764, -1.4f - SetVec3's z arg */
extern const f32 kBottleCapActorOne;       /* 0x8029E730, 1.0f - the 3x4 identity-ish matrix's diagonal entries */

/**
 * @note Address: 0x8008C3C0
 * @note Size: 0x294
 * @note Match: 91.48% (fuzzy)
 *
 * GAME_STATE_BOCAP (15)'s real init handler - see game/GameStates.c's
 * own dispatch table. Allocates+zeros a 0x1F90-byte state blob into
 * lbl_8029C138, resets the actor manager/font atlases, and runs the
 * same SetDvdReadMode(1)/fn_800AD458/SetSyncDvdRead sequence game/
 * MaybeInitVsArenaState.c's own comment already documents (here with
 * `g_stateAssetTable+0x18`, a different sub-field of that shared config
 * table than VS Arena's own `+0xCC`).
 *
 * Builds the state's own 50-entry, 0xA0-byte-stride gallery slot array
 * (state+0x50 - the SAME real "0xA0-byte grid slot record" game/
 * MaybeDrawBottleCapGalleryPanel.c/game/MaybeUpdateBottleCapGallery.c's
 * own comments already document reading via `ctx+0x50+i*0xA0`, not yet
 * given real per-field names in either file - kept as raw offset casts
 * here too for consistency): for each of the 50 real Bottle Cap ids,
 * tests bit `id&7` of `g_currentSaveSlot`'s own `+(id>>3)+0x32` byte
 * (the CONFIRMED 50-bit unlock bitmask, see include/game/
 * SaveSlotState.h's own extensive writeup) and marks the slot's own
 * +5 byte + counts it in a running "how many unlocked" total (stored
 * to the state's own +0x1B byte after the loop) if set. Unconditionally
 * (whether unlocked or not) for every slot: copies a per-cap render-
 * model handle from `g_renderSlotHandleTable[199+i]` into the slot's own +0, sets
 * 3 fixed per-slot floats (+8/+0xC/+0x10), expands that render model's
 * own +0x44 Mtx33 into the slot's own +0x60 Mtx44 (Mtx33ToMtx44Alt),
 * and (if the render model handle is non-NULL) ORs 2 fixed bits into
 * its own +0x10 field.
 *
 * Tail: ConfigurePadRepeatState(1, 0xF, 8, 4) (same shared sound-channel-setup
 * call other MaybeInit*State siblings use, different literal args),
 * fn_800ABF8C(g_actorManager, 0) to get a real actor pointer, several
 * fixed-constant field writes on it (+0x2F0 clear, SetVec3 3-float
 * setup, +0x164, SetupActorFogCurveParams, then a literal 3x4 identity-ish matrix
 * written to +0xC..+0x2C), the same real 10-arg SetScreenFadeOverlayThresholds overlay-
 * setup call game/MaybeInitVsArenaState.c's own comment documents
 * (here fed from lbl_8014A9E0/lbl_8014A9F0 instead of that function's
 * own kFadeColorBlackOpaqueVsArena/kFadeColorBlackTransparentVsArena), then the shared
 * g_screenFadeOverlay/g_fadeState tail and SetAmbientSoundChannel(0, 7).
 *
 * NonMatching, 49/170 real instruction diffs (elfutil.py diff_symbol) -
 * the tail (from the SetScreenFadeOverlayThresholds overlay-setup call through the
 * epilogue) is byte-exact; all remaining diffs are within the 50-entry
 * loop's own register allocation and the identity-matrix constant's
 * register choice, a tie-break class. Landed with m2c assistance
 * (build/GKREB2/asm/auto_01_8008C3C0_text.s) plus a full hand disasm
 * cross-check. Real bugs found and fixed during landing: (1) missing
 * `__attribute__((aligned(16)))` on colorStart/colorEnd caused a
 * completely different (non-dynamic-realigned) prologue shape - the
 * WHOLE function diffed until fixed; (2) 10 pooled sdata2 float
 * constants were compiling to anonymous literal-pool slots instead of
 * retail's own named symbols; (3) 2 missing field writes (state's own
 * +0x38/+0x3C); (4) fn_800ABF8C(actorManager, 0) was wrongly inlined
 * as a direct `*(void**)(actorManager+0xC)` dereference instead of a
 * real call whose return value is discarded (the +0xC read is a
 * SEPARATE statement immediately after) - a real logic difference,
 * not just a codegen residual, since the call's own side effects were
 * being skipped entirely.
 */
void MaybeInitBottleCapState(void) {
    ActorManager *actorManager = g_actorManager;
    void *saveSlot = g_currentSaveSlot;
    void *state;
    u8 unlockedCount;
    s32 i;
    s32 colorStart[4] __attribute__((aligned(16)));
    s32 colorEnd[4] __attribute__((aligned(16)));

    state = GameHeapAlloc(0x1F90);
    lbl_8029C138 = state;
    memset(state, 0, 0x1F90);
    *(u8 *) ((u8 *) state + 0x18) = 1;
    *(u16 *) ((u8 *) state + 0x20) = 0xFF;

    MaybeResetActorManager(actorManager);
    ResetFontAtlases();
    SetDvdReadMode(1);
    fn_800AD458(actorManager, g_stateAssetTable + 0x18, 0, 0);
    SetSyncDvdRead();

    unlockedCount = 0;
    {
        u8 *slot = (u8 *) state + 0x50;
        s32 *modelSlot = g_renderSlotHandleTable;

        for (i = 0; i < 0x32; i++, slot += 0xA0, modelSlot += 1) {
            void *model;

            if (*(u8 *) ((u8 *) saveSlot + (i >> 3) + 0x32) & (1 << (i & 7))) {
                slot[5] = 1;
                unlockedCount += 1;
            }

            model = *(void **) ((u8 *) modelSlot + 0x31C);
            *(void **) slot = model;
            *(f32 *) (slot + 8) = kBottleCapEntryOffsetX;
            *(f32 *) (slot + 0xC) = kBottleCapEntryOffsetY;
            *(f32 *) (slot + 0x10) = kBottleCapEntryScale;
            Mtx33ToMtx44Alt(slot + 0x60, (u8 *) model + 0x44);
            if (model != NULL) {
                *(u32 *) ((u8 *) model + 0x10) |= 0x60100040;
            }
        }
    }
    *(u8 *) ((u8 *) state + 0x1B) = unlockedCount;
    *(f32 *) ((u8 *) state + 0x38) = kBottleCapStateFieldA;
    *(f32 *) ((u8 *) state + 0x3C) = kBottleCapStateFieldB;

    ConfigurePadRepeatState(1, 0xF, 8, 4);

    fn_800ABF8C(actorManager, 0);

    {
        void *actor = actorManager->primaryWidget;

        *(u8 *) ((u8 *) actor + 0x2F0) = 0;
        SetVec3(actor, kBottleCapActorZero, kBottleCapActorHalf, kBottleCapActorNegZ);
        *(f32 *) ((u8 *) actor + 0x164) = kBottleCapActorFieldD;
        SetupActorFogCurveParams(actor);
        *(f32 *) ((u8 *) actor + 0xC) = kBottleCapActorOne;
        *(f32 *) ((u8 *) actor + 0x10) = kBottleCapActorZero;
        *(f32 *) ((u8 *) actor + 0x14) = kBottleCapActorZero;
        *(f32 *) ((u8 *) actor + 0x18) = kBottleCapActorZero;
        *(f32 *) ((u8 *) actor + 0x1C) = kBottleCapActorOne;
        *(f32 *) ((u8 *) actor + 0x20) = kBottleCapActorZero;
        *(f32 *) ((u8 *) actor + 0x24) = kBottleCapActorZero;
        *(f32 *) ((u8 *) actor + 0x28) = kBottleCapActorZero;
        *(f32 *) ((u8 *) actor + 0x2C) = kBottleCapActorOne;
    }

    colorStart[0] = lbl_8014A9E0[0];
    colorStart[1] = lbl_8014A9E0[1];
    colorStart[2] = lbl_8014A9E0[2];
    colorStart[3] = lbl_8014A9E0[3];
    colorEnd[0] = lbl_8014A9F0[0];
    colorEnd[1] = lbl_8014A9F0[1];
    colorEnd[2] = lbl_8014A9F0[2];
    colorEnd[3] = lbl_8014A9F0[3];

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, colorStart, colorEnd,
                lbl_8014A9F0[2], lbl_8014A9F0[1], lbl_8014A9F0[0], lbl_8014A9F0, 1.0f, 0.5f);
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
    SetAmbientSoundChannel(0, 7);
}
