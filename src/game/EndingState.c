#include <dolphin/types.h>
#include <string.h>
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/MaybeSetScreenFadeOverlayThresholds_6arg.h"
#include "game/fn_800AD458.h"
#include "game/MaybeInitEndingState.h"

extern u8 g_screenFadeOverlay[0xA0];
extern u8 g_fadeState[0x40];
extern u8 g_stateAssetTable[0xD0];
extern void SetDvdReadMode(s32 mode);
extern void SetSyncDvdRead(void);
extern void SetScreenFadeOverlayEasingType(void *overlay, s32 easingType); /* no shared header exists project-wide for this one yet - see game/fn_8009EF48.c's own copy of this same extern */
extern void *fn_800BDC50(void *ctx, f32 a, f32 b, f32 c); /* still-undecompiled, real role unconfirmed - see game/SoundTestState.c's own copy of this same extern */
extern void fn_8012D2B4(void *ctx); /* still-undecompiled, real role unconfirmed */
extern u8 lbl_8029C174; /* real meaning unconfirmed - a small per-ending-variant selector flag, feeds MaybeInitEndingState's own g_stateAssetTable index computation */

/**
 * @note Address: 0x800A0044
 * @note Size: 0x23C
 *
 * Init handler for game state 18 (ending) - allocates+zeroes a 0x70-byte
 * context (GameHeapAlloc, stored to lbl_8029C170, freed by
 * MaybeExitEndingState below), fills most of it with a fixed 480.0f
 * default value (offsets 0x10-0x6c) plus 2 exceptions (offset 4 = -2.0f,
 * offsets 8/0xc = 0.0f) and a variant-selector byte (from lbl_8029C174)
 * at offset 0, resets actor manager/font atlases, forces synchronous DVD
 * reads while loading a per-variant g_stateAssetTable entry (index
 * `(blob[0]+0x26)*4`), sets up a g_actorManager+0xc substructure (same
 * hand-inlined fn_800BDC50 call and hand-inlined 3x3-identity-matrix
 * float fill this project's newly-landed MaybeInitSoundTestState/
 * MaybeInitHolePreviewState already establish, plus one extra field at
 * +0x164 and a call to still-undecompiled fn_8012D2B4), sets up the
 * shared g_screenFadeOverlay fade-in (same MaybeSetScreenFadeOverlayThresholds_6arg
 * kind=1 {0,0,0,1}->{0,0,0,0} pattern, e=1.0/f=0.5), and resets the
 * ambient sound channel (channel 2 if the blob's own variant byte is
 * nonzero, else 0xd).
 *
 * NonMatching: every confirmed-named callee/global matches disasm
 * exactly; fn_800BDC50/fn_8012D2B4's own real roles are unconfirmed
 * (kept opaque, same class of gap this project already accepts for the
 * sibling Init*State functions) - not chased further.
 */
void MaybeInitEndingState(void) {
    extern void *g_actorManager;
    extern void *lbl_8029C170;
    void *blob = GameHeapAlloc(0x70);
    void *sub;

    memset(blob, 0, 0x70);
    lbl_8029C170 = blob;

    *(u8 *) blob = lbl_8029C174;
    *((u8 *) blob + 1) = 0;
    *(f32 *) ((u8 *) blob + 4) = -2.0f;
    *(f32 *) ((u8 *) blob + 8) = 0.0f;
    *(f32 *) ((u8 *) blob + 0xc) = 0.0f;
    *(f32 *) ((u8 *) blob + 0x10) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x14) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x18) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x1c) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x20) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x24) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x28) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x2c) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x30) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x34) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x38) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x3c) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x40) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x44) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x48) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x4c) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x50) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x54) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x58) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x5c) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x60) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x64) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x68) = 480.0f;
    *(f32 *) ((u8 *) blob + 0x6c) = 480.0f;

    MaybeResetActorManager(g_actorManager);
    ResetFontAtlases();

    SetDvdReadMode(1);
    fn_800AD458(g_actorManager, g_stateAssetTable + (*(u8 *) blob + 0x26) * 4, 0, 0);
    SetSyncDvdRead();

    sub = *(void **) ((u8 *) g_actorManager + 0xc);
    *(u8 *) ((u8 *) sub + 0x2f0) = 0;
    fn_800BDC50(sub, 0.0f, 0.5f, -1.4f);
    *(f32 *) ((u8 *) sub + 0x164) = 0.9599310755729675f;
    fn_8012D2B4(sub);

    *(f32 *) ((u8 *) sub + 0xc) = 1.0f;
    *(f32 *) ((u8 *) sub + 0x10) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x14) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x18) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x1c) = 1.0f;
    *(f32 *) ((u8 *) sub + 0x20) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x24) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x28) = 0.0f;
    *(f32 *) ((u8 *) sub + 0x2c) = 1.0f;

    {
        s32 thresholdsA[4] = {0, 0, 0, 0x3F800000}; /* {0,0,0,1.0f} */
        s32 thresholdsB[4] = {0, 0, 0, 0};
        MaybeSetScreenFadeOverlayThresholds_6arg(g_screenFadeOverlay, 1, thresholdsA, thresholdsB, 1.0f, 0.5f);
    }

    g_screenFadeOverlay[3] |= 1;
    SetScreenFadeOverlayEasingType(g_screenFadeOverlay, 1);
    g_fadeState[0] = 0;

    MaybeSetAmbientSoundChannel(0, *(u8 *) blob != 0 ? 2 : 0xd);
}

/* Exit handler for game state 18 (ending). Real logic confirmed via disasm;
 * init/update not yet ported to real C. */
void MaybeExitEndingState(void) {
    M2C_UNK MaybeResetActorManager(s32);                           /* static */

    extern s32 g_actorManager;

    extern void *lbl_8029C170;

    MaybeSetAmbientSoundChannel(0, 0);

    MaybeResetActorManager(g_actorManager);

    GameHeapFree(lbl_8029C170);

    lbl_8029C170 = 0;

}
