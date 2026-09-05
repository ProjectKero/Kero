#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/fn_80006414.h"
#include "game/fn_8012C2B0.h"

extern u8 lbl_80168990[0x258]; /* 15-entry, 0x28-byte-stride preset table (per "kind"), see this function's own use below */
extern f32 lbl_8029C8C8;

/**
 * @note Address: 0x80006414
 * @note Size: 0x1B8
 *
 * Swaps in a new "sound channel" record (`newChannel`) for the active
 * player's own per-throw sub-record (`g_levelData + activePlayer*0xA0 +
 * 0x14`, the same working record fn_80069BE0/fn_8006CE34/fn_8006D15C all
 * share), returning the OLD channel that was previously installed there.
 * Copies 12 words (+0x38..+0x64) from the old channel into the new one
 * (carrying over whatever per-channel playback state lives there), then
 * copies a 10-word preset entry from `lbl_80168990[kind]` (a small,
 * 0x28-byte-stride table of per-"kind" float parameters) into the
 * record's own +0x40..+0x64 fields. `kind == 0xB` is special-cased to
 * preserve the record's own first byte instead of resetting it to a
 * fixed `3`. Finally re-targets both channels' own "target" sub-record
 * (`+0x74`) so the new channel's target inherits the old one's position/
 * flags/scale, and re-parents it via `fn_8012C2B0`. Real struct shapes
 * not independently confirmed - kept as raw offset casts, same
 * convention as game/LevelStateUpdateSuddenDeath.c's own top comment.
 * Confirmed via direct disasm (build/GKREB2/asm/auto_01_80006414_text.s);
 * NonMatching, first cut.
 */
void *fn_80006414(s32 kind, void *newChannel) {
    u8 *ctx = (u8 *) g_levelData;
    u8 *preset = lbl_80168990 + kind * 0x28;
    u8 *rec = ctx + (*(u8 *) (ctx + 0xE) * 0xA0) + 0x14;
    void *oldChannel = *(void **) (rec + 0x10);
    u8 *nc = (u8 *) newChannel;
    u8 *oc = (u8 *) oldChannel;

    *(u32 *) (nc + 0x38) = *(u32 *) (oc + 0x38);
    *(u32 *) (nc + 0x3C) = *(u32 *) (oc + 0x3C);
    *(u32 *) (nc + 0x40) = *(u32 *) (oc + 0x40);
    *(u32 *) (nc + 0x44) = *(u32 *) (oc + 0x44);
    *(u32 *) (nc + 0x48) = *(u32 *) (oc + 0x48);
    *(u32 *) (nc + 0x4C) = *(u32 *) (oc + 0x4C);
    *(u32 *) (nc + 0x50) = *(u32 *) (oc + 0x50);
    *(u32 *) (nc + 0x54) = *(u32 *) (oc + 0x54);
    *(u32 *) (nc + 0x58) = *(u32 *) (oc + 0x58);
    *(u32 *) (nc + 0x5C) = *(u32 *) (oc + 0x5C);
    *(u32 *) (nc + 0x60) = *(u32 *) (oc + 0x60);
    *(u32 *) (nc + 0x64) = *(u32 *) (oc + 0x64);

    *(void **) (rec + 0x10) = newChannel;

    *(u32 *) (rec + 0x40) = *(u32 *) (preset + 0x0);
    *(u32 *) (rec + 0x44) = *(u32 *) (preset + 0x4);
    *(u32 *) (rec + 0x48) = *(u32 *) (preset + 0x8);
    *(u32 *) (rec + 0x4C) = *(u32 *) (preset + 0xC);
    *(u32 *) (rec + 0x50) = *(u32 *) (preset + 0x10);
    *(u32 *) (rec + 0x54) = *(u32 *) (preset + 0x14);
    *(u32 *) (rec + 0x58) = *(u32 *) (preset + 0x18);
    *(u32 *) (rec + 0x5C) = *(u32 *) (preset + 0x1C);
    *(u32 *) (rec + 0x60) = *(u32 *) (preset + 0x20);
    *(u32 *) (rec + 0x64) = *(u32 *) (preset + 0x24);

    *(u8 *) (rec + 0x67) = (kind == 0xB) ? *(u8 *) (rec + 0) : 3;

    *(u32 *) (nc + 0x10) &= 0xDFFFFFBF;
    *(u32 *) (oc + 0x10) |= 0x20000040;

    {
        u8 *newTarget = *(u8 **) (nc + 0x74);
        u8 *oldTarget = *(u8 **) (oc + 0x74);

        *(f32 *) (newTarget + 0x18) = *(f32 *) (rec + 0x40);
        if ((ctx[0x85F0] >= 0x18) && (ctx[0x85F0] < 0x1D)) {
            *(f32 *) (newTarget + 0x18) *= lbl_8029C8C8;
        }

        *(u32 *) (newTarget + 0) = *(u32 *) (oldTarget + 0);
        newTarget[0x7A] = oldTarget[0x7A];
        newTarget[0x7B] = oldTarget[0x7B];
        fn_8012C2B0(newChannel, *(s32 *) (oldTarget + 0xBC));
        *(f32 *) (newTarget + 0xC4) = *(f32 *) (oldTarget + 0xC4);
    }

    return oldChannel;
}
