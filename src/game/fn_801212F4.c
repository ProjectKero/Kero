#include <dolphin/types.h>
#include "game/SoundCmdInterp.h"

extern void fn_801210A8(void);  /* not yet decompiled, size 0x24C */
extern void fn_80121400(void);  /* game/fn_80121400.c - TRUE 100% */
extern void fn_80122E88(void);  /* game/fn_80122E88.c - TRUE 100% */
extern void fn_80124914(void);  /* game/fn_80124914.c - TRUE 100% */

extern s32 g_savedGqr5; /* lbl_8029C844 */
extern s32 g_savedGqr6; /* lbl_8029C848 */

/* First-time decompile of a previously fully-unclaimed gap - the
 * "finalize" call made once by game/fn_801202C4.c's
 * MaybeParseSoundCommandStream after its opcode-0xDA (channel-routing)
 * handler ends the interpreter loop. Stores the 3 caller-forwarded
 * arguments into the parse state, saves the current GQR5/GQR6 paired-
 * single quantize settings to globals, programs GQR5/GQR6 with fixed
 * quantize-type/scale values shared by the paired-single mixing kernels
 * below, calls the still-undecompiled fn_801210A8 (self-contained, no
 * further undecompiled callees, builds the block-table pointers consumed
 * by the mixing kernels), then repeatedly calls one of 3 already-landed
 * per-voice mixing kernels (game/fn_80121400.c/fn_80122E88.c/
 * fn_80124914.c - chosen by `sampleCount`/`endPos` matching one of 2
 * known format pairs, else the 3rd as a default) once per 16 units of
 * `[startPos, endPos)`, and finally restores GQR5/GQR6.
 *
 * NonMatching: structure/data-flow confirmed correct (correct branch
 * conditions, correct 3-way kernel dispatch, correct GQR save/restore
 * sequence reproduced via `asm{}` islands around the real mfspr/mtspr
 * instructions), remaining diffs are register-number tie-breaks around
 * the GQR save/restore and the still-undecompiled fn_801210A8 call site.
 *
 * @note Address: 0x801212F4
 * @note Size: 0x10C
 * @note Match: 80%
 */
void MaybeRunSoundCommandStream(s32 arg0, s32 arg1, s32 arg2) {
    u16 pos;
    u16 endPos;
    register s32 savedGqr5;
    register s32 savedGqr6;
    register u32 gqrValue;

    g_soundCmdParseState->outArg0 = arg0;
    g_soundCmdParseState->outArg1 = arg1;
    g_soundCmdParseState->outArg2 = arg2;
    pos = g_soundCmdParseState->startPos;
    endPos = g_soundCmdParseState->endPos;

    asm {
        mfspr savedGqr5, GQR5
        mfspr savedGqr6, GQR6
    }
    g_savedGqr5 = savedGqr5;
    g_savedGqr6 = savedGqr6;

    gqrValue = 7;
    gqrValue |= gqrValue << 16;
    asm {
        mtspr GQR5, gqrValue
    }
    gqrValue = 0x3D04;
    gqrValue |= gqrValue << 16;
    asm {
        mtspr GQR6, gqrValue
    }

    fn_801210A8();

    if (g_soundCmdParseState->sampleCount == 0x200 && endPos == 0x1C0) {
        while (pos < endPos) {
            fn_80121400();
            pos += 0x10;
        }
    } else if (g_soundCmdParseState->sampleCount == 0x280 && endPos == 0x1E0) {
        while (pos < endPos) {
            fn_80122E88();
            pos += 0x10;
        }
    } else {
        while (pos < endPos) {
            fn_80124914();
            pos += 0x10;
        }
    }

    savedGqr5 = g_savedGqr5;
    savedGqr6 = g_savedGqr6;
    asm {
        mtspr GQR5, savedGqr5
        mtspr GQR6, savedGqr6
    }
}
