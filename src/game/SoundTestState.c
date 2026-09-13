#include <dolphin/types.h>
#include <string.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/MaybeSetScreenFadeOverlayThresholds_6arg.h"
#include "game/MaybeInitSoundTestState.h"

extern u8 g_screenFadeOverlay[0xA0];
extern u8 g_fadeState[0x40];
extern void *fn_800BDC50(void *ctx, f32 a, f32 b, f32 c); /* still-undecompiled, real role unconfirmed */
extern void fn_8012ED64(s32 a, s32 b, s32 c, s32 d); /* still-undecompiled, real role unconfirmed */
extern void SetScreenFadeOverlayEasingType(void *overlay, s32 easingType); /* no shared header exists project-wide for this one yet - see game/fn_8009EF48.c's own copy of this same extern */

/* Exit handler for game state 6 (sound test debug menu, confirmed via
 * "SFX %3d:%s"/"VOX %3d:%s" sprintf format strings). Real logic confirmed
 * via disasm; init/update not yet ported to real C. */
void MaybeExitSoundTestState(void) {
    M2C_UNK MaybeResetActorManager(s32);                           /* extern */

    M2C_UNK Thunk_800CC500();                              /* static */

    extern s32 g_actorManager;

    extern void *lbl_8029C1A8;

    MaybeSetAmbientSoundChannel(0, 0);

    Thunk_800CC500();

    ClearPadSlotFlags(1U);

    MaybeResetActorManager(g_actorManager);

    GameHeapFree(lbl_8029C1A8);

    lbl_8029C1A8 = 0;

}

/**
 * @note Address: 0x800C6E0C
 * @note Size: 0x15C
 *
 * Init handler for game state 6 (sound test debug menu) - allocates and
 * zeroes this state's own 0x24-byte context (GameHeapAlloc, stored to
 * lbl_8029C1A8, freed by MaybeExitSoundTestState above), resets the actor
 * manager/font atlases (same shared per-state-entry cleanup every other
 * landed Init*State function in this project does), then sets up a
 * substructure fetched from `g_actorManager+0xc` (real 0xC-0x2C field
 * layout confirmed via disasm as a hand-inlined 3x3 identity-matrix-shaped
 * float fill, real struct/field names unconfirmed) via still-undecompiled
 * fn_800BDC50/fn_8012ED64, and finally sets up the shared g_screenFadeOverlay
 * fade-in via the newly-landed MaybeSetScreenFadeOverlayThresholds_6arg
 * (kind=1, thresholds {0,0,0,1}->{0,0,0,0} - opaque-black-to-transparent,
 * same real pooled constants confirmed via direct DOL float read) and
 * SetScreenFadeOverlayEasingType(overlay, 1).
 *
 * NonMatching: every confirmed-named callee/global matches disasm exactly;
 * fn_800BDC50/fn_8012ED64's own real roles are unconfirmed (kept opaque,
 * same class of gap this project already accepts elsewhere for adjacent
 * texture/render-setup clusters) - not chased further.
 */
void MaybeInitSoundTestState(void) {
    extern void *g_actorManager;
    extern void *lbl_8029C1A8;
    void *ctx = GameHeapAlloc(0x24);
    void *sub;

    memset(ctx, 0, 0x24);
    lbl_8029C1A8 = ctx;

    MaybeResetActorManager(g_actorManager);
    ResetFontAtlases();

    sub = *(void **) ((u8 *) g_actorManager + 0xc);
    *(u8 *) ((u8 *) sub + 0x2f0) = 0;
    fn_800BDC50(sub, 0.0f, -1.4f, 0.5f);

    *(f32 *) ((u8 *) sub + 0xc) = 1.0f;
    *(f32 *) ((u8 *) sub + 0x10) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x14) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x18) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x1c) = 1.0f;
    *(f32 *) ((u8 *) sub + 0x20) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x24) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x28) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x2c) = 1.0f;
    fn_8012ED64(1, 0xf, 8, 4);

    {
        s32 thresholdsA[4] = {0, 0, 0, 0x3F800000}; /* {0,0,0,1.0f} */
        s32 thresholdsB[4] = {0, 0, 0, 0};
        MaybeSetScreenFadeOverlayThresholds_6arg(g_screenFadeOverlay, 1, thresholdsA, thresholdsB, 1.0f, -1.4f);
    }

    g_screenFadeOverlay[3] |= 1;
    SetScreenFadeOverlayEasingType(g_screenFadeOverlay, 1);

    g_fadeState[0] = 0;
}
