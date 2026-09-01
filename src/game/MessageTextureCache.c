#include <dolphin/types.h>
#include "game/game.h"

/* same shared 0x1420-byte blob as MaybeSetChannelParams, see
 * game/MessageChannelParams.c's own comment */
extern u8 lbl_8029A810[0x1420];

/* real name/purpose unconfirmed - returns &texArray[idx] offset by a fixed
 * 0x14 into each 0x24-byte element, confirmed via disasm of its own tiny
 * body (mulli idx,0x24; addi 0x14; add base) */
extern void* fn_8012D54C(void* texArrayBase, s32 idx);

/* real name/purpose unconfirmed - takes the shared state blob pointer
 * itself (not the texobj pointer), presumably commits/binds the just-
 * cached texture object; 0xB5C bytes, not yet independently investigated */
extern void fn_80130930(void* blob);

void MaybeBindMessageTexture(s32 texId) {
    u8* blob = lbl_8029A810;
    u16* cachedId = (u16*) (blob + 0x1CE);

    if (*cachedId == texId) {
        return;
    }

    if (texId < 0) {
        *cachedId = (u16) -1;
        *(u32*) (blob + 0x1D0) = 0;

        MaybeSetSlotOption(0, 1, 4);
        MaybeSetSlotOption(0, 4, 4);
        MaybeSetSlotOption(0, 0x1C, 1);
        MaybeSetSlotOption(0, 0xD, 0);
        MaybeSetSlotOption(0, 0xE, 0);
        MaybeSetSlotOption(0, 0xB, 0);
        MaybeSetSlotOption(0, 0x18, 0);
        MaybeSetSlotOption(0, 0x10, 1);
        MaybeSetSlotOption(0, 0x11, 1);
        MaybeSetSlotOption(1, 1, 1);
        MaybeSetSlotOption(1, 4, 1);

        if (lbl_8029A810[0x70D] != 0) {
            lbl_8029A810[0x70C] = lbl_8029A810[0x70D];
            lbl_8029A810[0x70D] = 0;
        }
        lbl_8029A810[0x1040] = 0;
    } else {
        s32 temp_r3;

        *cachedId = (u16) texId;
        temp_r3 = (s32) fn_8012D54C(*(void**) (blob + 0x1168), texId);
        *(s32*) (blob + 0x1D0) = temp_r3;
        if (temp_r3 != 0) {
            fn_80130930(blob);
        }
    }
}
