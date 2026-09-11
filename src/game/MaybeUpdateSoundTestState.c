#include <dolphin/types.h>
#include <stdio.h>
#include "game/MaybeUpdateSoundTestState.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/DrawGradientQuad.h"
#include "game/ForwardSimpleEvent1.h"
#include "game/MaybeDrawColorFadeWidget.h"

extern u8 g_colorFadeWidget[0xA0];
extern u8 g_fadeStateWidget[0x40];
extern volatile BOOL g_frameUpdateSuspended;
extern void fn_800C69D4(void *soundTestState, s32 elapsedFrames); /* real 0x3EC-byte function, still not independently decompiled - the menu's own input/selection-scrolling logic */
extern void fn_8013F0F0(u8 *widget); /* g_fadeStateWidget's own draw function, MaybeDrawColorFadeWidget's sibling - still not independently decompiled */
extern u8 lbl_8029BDD8[8]; /* real SFX name-table entry (index-0 only guaranteed by symbols.txt's own size guess - runtime-indexed by soundTestState->0x1a, real full extent not independently confirmed), 8-byte stride {unk0, char *name} */
extern char *lbl_80250F88[]; /* real VOX name table, 4-byte-stride array of string pointers, runtime-indexed by soundTestState->0x1c */

/**
 * @note Address: 0x800C6888
 * @note Size: 0x14C
 *
 * Update handler for game state 6 (sound test debug menu). Real 1-arg
 * signature (s32 elapsedFrames) - was void(void), a stale placeholder
 * (dropped a real argument, see this function's own header comment).
 *
 * Forwards straight into fn_800C69D4(soundTestState, elapsedFrames) (the
 * menu's own input/selection-scrolling logic, still not independently
 * decompiled) unconditionally, then - unless frame updates are globally
 * suspended (g_frameUpdateSuspended) - draws the menu chrome
 * (MaybeResetTextWindows/MaybeSetTextRenderState/
 * MaybeDrawFullscreenGradientQuad with 2 packed ARGB constants) and, based
 * on soundTestState's own category byte (+0x18: 0=SFX tab, 1=VOX tab),
 * looks up a name string from one of 2 parallel tables (real
 * "SFX %3d:%s"/"VOX %3d:%s" sprintf format strings, confirmed via direct
 * DOL string reads) and draws it via MaybeForwardSimpleEvent1. Finally
 * draws the shared g_colorFadeWidget/g_fadeStateWidget fade overlays
 * (same dirty-byte-gated pattern this project's own already-landed
 * MaybeDrawColorFadeWidget establishes) and calls
 * MaybeRestoreRenderState/MaybeFinishFrameCopy.
 *
 * NonMatching: every confirmed-named callee/global/branch matches disasm
 * exactly; fn_800C69D4's own body (address-contiguous right after this
 * function, still unclaimed) and the 2 name tables' real full extent/
 * element type aren't independently confirmed - not chased further.
 */
void MaybeUpdateSoundTestState(s32 elapsedFrames) {
    extern void *lbl_8029C1A8; /* the sound-test state's own context, see game/SoundTestState.c */
    void *soundTestState = lbl_8029C1A8;

    fn_800C69D4(soundTestState, elapsedFrames);

    if (!g_frameUpdateSuspended) {
        MaybeResetTextWindows();
        MaybeSetTextRenderState();
        MaybeDrawFullscreenGradientQuad(0x32645AFF, 0x1E5046FF);

        if (*((u8 *) soundTestState + 0x18) == 0) {
            s32 index = *(s16 *) ((u8 *) soundTestState + 0x1a);
            char buf[256];

            SetFontAtlas(0);
            sprintf(buf, "SFX %3d:%s", index, *(char **) (lbl_8029BDD8 + index * 8 + 4));
            MaybeForwardSimpleEvent1(0x1e, 0x32, 0x12, 0x14, 0, buf, 0xFFFFFFFF);
        } else if (*((u8 *) soundTestState + 0x18) == 1) {
            s32 index = *(s16 *) ((u8 *) soundTestState + 0x1c);
            char buf[256];

            SetFontAtlas(0);
            sprintf(buf, "VOX %3d:%s", index, lbl_80250F88[index]);
            MaybeForwardSimpleEvent1(0x1e, 0x32, 0x12, 0x14, 0, buf, 0xFFFFFFFF);
        }
    }

    if (g_colorFadeWidget[0] != 0) {
        MaybeDrawColorFadeWidget(g_colorFadeWidget);
    }
    if (g_fadeStateWidget[0] != 0) {
        fn_8013F0F0(g_fadeStateWidget);
    }

    MaybeRestoreRenderState();
    MaybeFinishFrameCopy();
}
