#include <dolphin/types.h>
#include "game/StateAssetTable.h"
#include "game/Scene.h"
#include "game/DvdReadMode.h"
#include <string.h>
#include "game/InitBottleCapState.h"
#include "game/BottleCapGallery.h"
#include "doom/z_zone.h"
#include "game/ResetScene.h"
#include "game/Message.h"
#include "game/AmbientSoundChannel.h"
#include "game/fn_800AD458.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/ActivateSceneView.h"
#include "game/SetVec3.h"
#include "game/UpdateSceneViewProjection.h"
#include "game/Mtx33ToMtx44Alt.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
#include "game/FadeColors.h"
#include "game/Color4f.h"
#include "game/DolphinRuntimeState.h"
#include "game/BottleCapState.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/SaveSlotState.h"



/* Real pooled .sdata2 float constants (each a real named symbol retail
 * references directly, not an anonymous literal-pool slot - required
 * for the relocation to match, see kero_register_tiebreak_playbook's
 * "anonymous-vs-named pooled constant" rule). Real per-constant purpose
 * unconfirmed beyond their one use site each below. */

/**
 * @note Address: 0x8008C3C0
 * @note Size: 0x294
 * @note Match: 91.99% (fuzzy)
 *
 * GAME_STATE_BOCAP (15)'s real init handler - see game/GameStates.c's
 * own dispatch table. Allocates+zeros a 0x1F90-byte state blob into
 * g_bottleCapState, resets the scene/font atlases, and runs the
 * same SetDvdReadMode(1)/fn_800AD458/SetSyncDvdRead sequence game/
 * InitVsArenaState.c's own comment already documents (here with
 * `g_stateAssetTable+0x18`, a different sub-field of that shared config
 * table than VS Arena's own `+0xCC`).
 *
 * Builds the state's own 50-entry, 0xA0-byte-stride gallery slot array
 * (state+0x50 - the SAME real "0xA0-byte grid slot record" game/
 * DrawBottleCapGalleryPanel.c/game/UpdateBottleCapGallery.c's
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
 * call other Init*State siblings use, different literal args),
 * ActivateSceneView(g_scene, 0) to get a real actor pointer, several
 * fixed-constant field writes on it (+0x2F0 clear, SetVec3 3-float
 * setup, +0x164, UpdateSceneViewProjection, then a literal 3x4 identity-ish matrix
 * written to +0xC..+0x2C), a fade from opaque to transparent black on
 * g_screenFadeOverlay (kBottleCapFadeInStart -> kBottleCapFadeInEnd), and
 * SetAmbientSoundChannel(0, 7).
 *
 * Remaining gap: register allocation inside the 50-entry loop and the
 * register holding the identity-matrix constant; the tail from the fade
 * setup through the epilogue matches.
 */
void InitBottleCapState(void) {
    Scene *scene = g_scene;
    void *saveSlot = g_currentSaveSlot;
    void *state;
    u8 unlockedCount;
    s32 i;
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;

    state = Z_Malloc(0x1F90);
    g_bottleCapState = state;
    memset(state, 0, 0x1F90);
    *(u8 *) ((u8 *) state + 0x18) = 1;
    *(u16 *) ((u8 *) state + 0x20) = 0xFF;

    ResetScene(scene);
    ResetFontAtlases();
    SetDvdReadMode(1);
    fn_800AD458(scene, &g_stateAssetTable[6], FALSE, NULL);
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

    ActivateSceneView(scene, 0);

    {
        void *actor = scene->activeView;

        *(u8 *) ((u8 *) actor + 0x2F0) = 0;
        SetVec3(actor, kBottleCapActorZero, kBottleCapActorHalf, kBottleCapActorNegZ);
        *(f32 *) ((u8 *) actor + 0x164) = kBottleCapActorFieldD;
        UpdateSceneViewProjection(actor);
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

    colorStart.c = kBottleCapFadeInStart;
    colorEnd.c = kBottleCapFadeInEnd;

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
    SetAmbientSoundChannel(0, 7);
}
