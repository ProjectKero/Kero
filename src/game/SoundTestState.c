#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <string.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/SetScreenFadeOverlayThresholds_6arg.h"
#include "game/MaybeInitSoundTestState.h"
#include "game/SetVec3.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"

#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
#include "game/ConfigurePadRepeatState.h"
extern void SetScreenFadeOverlayEasingType(void *overlay, s32 easingType); /* no shared header exists project-wide for this one yet - see game/WaitAndFadeSaveScreenTransition.c's own copy of this same extern */

/**
 * @note Address: 0x800C6DC0
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Exit handler for game state 6 (sound test debug menu, confirmed via
 * "SFX %3d:%s"/"VOX %3d:%s" sprintf format strings): silences ambient
 * sound channel 0, calls ForwardToMaybeSetDebugFlagByte0x4 (already landed, game/
 * LevelExitDebugFlagAndSoundThunks.c), clears pad-slot 1's flags, resets
 * the actor manager, then frees and clears this state's own context
 * (lbl_8029C1A8, allocated by MaybeInitSoundTestState below).
 */
void MaybeExitSoundTestState(void) {
    extern void *lbl_8029C1A8;

    SetAmbientSoundChannel(0, 0);

    ForwardToMaybeSetDebugFlagByte0x4();

    ClearPadSlotFlags(1U);

    MaybeResetActorManager(g_actorManager);

    GameHeapFree(lbl_8029C1A8);

    lbl_8029C1A8 = 0;

}

/**
 * @note Address: 0x800C6E0C
 * @note Size: 0x15C
 * @note Match: 86%
 *
 * Init handler for game state 6 (sound test debug menu) - allocates and
 * zeroes this state's own 0x24-byte context (GameHeapAlloc, stored to
 * lbl_8029C1A8, freed by MaybeExitSoundTestState above), resets the actor
 * manager/font atlases (same shared per-state-entry cleanup every other
 * landed Init*State function in this project does), then sets up a
 * substructure fetched from `g_actorManager+0xc` (real 0xC-0x2C field
 * layout confirmed via disasm as a hand-inlined 3x3 identity-matrix-shaped
 * float fill, real struct/field names unconfirmed) via SetVec3 (now a
 * real, landed Vec3 setter - see game/SetVec3.c) and
 * still-undecompiled ConfigurePadRepeatState, and finally sets up the shared
 * g_screenFadeOverlay fade-in via the newly-landed
 * SetScreenFadeOverlayThresholds_6arg (kind=1, thresholds {0,0,0,1}->
 * {0,0,0,0} - opaque-black-to-transparent, same real pooled constants
 * confirmed via direct DOL float read) and
 * SetScreenFadeOverlayEasingType(overlay, 1).
 *
 * NonMatching: every confirmed-named callee/global matches disasm exactly;
 * ConfigurePadRepeatState's own real role is unconfirmed (kept opaque, same class of
 * gap this project already accepts elsewhere for adjacent texture/
 * render-setup clusters) - not chased further.
 */
void MaybeInitSoundTestState(void) {
    extern void *lbl_8029C1A8;
    void *ctx = GameHeapAlloc(0x24);
    void *sub;

    memset(ctx, 0, 0x24);
    lbl_8029C1A8 = ctx;

    MaybeResetActorManager(g_actorManager);
    ResetFontAtlases();

    sub = g_actorManager->primaryWidget;
    *(u8 *) ((u8 *) sub + 0x2f0) = 0;
    SetVec3((f32 *) sub, 0.0f, -1.4f, 0.5f);

    *(f32 *) ((u8 *) sub + 0xc) = 1.0f;
    *(f32 *) ((u8 *) sub + 0x10) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x14) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x18) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x1c) = 1.0f;
    *(f32 *) ((u8 *) sub + 0x20) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x24) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x28) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x2c) = 1.0f;
    ConfigurePadRepeatState(1, 0xf, 8, 4);

    {
        s32 colorStart[4] = {0, 0, 0, 0x3F800000}; /* {0,0,0,1.0f} */
        s32 colorEnd[4] = {0, 0, 0, 0};
        SetScreenFadeOverlayThresholds_6arg(&g_screenFadeOverlay, 1, colorStart, colorEnd, 1.0f, -1.4f);
    }

    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);

    g_fadeState.phase = 0;
}
