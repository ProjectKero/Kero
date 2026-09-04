#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/GameState.h>

extern void Mtx44Identity(register Mtx44 dst);
extern s32 SetChannelMtx(s32 chan, Mtx44 mtx);
extern void SetTexCoordGenValue(s32 slot, s32 value);

/* shared message/UI GX-render-state-cache blob - see MessageChannelParams.c
 * (MaybeSetChannelParams) and kero_message_channel_params memory. */
extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x80007700
 * @note Size: 0x74
 *
 * Builds an identity matrix, overwrites its [2][0] element with a float
 * read from g_levelData+0x860C, and installs it as channel 6's matrix
 * via SetChannelMtx. Sets bit 0x1 of lbl_8029A810's own +0x6EB byte
 * (part of the shared message/UI GX-state blob, field not otherwise
 * documented). Sets texcoord-gen slot 0 to value 0x1E via
 * SetTexCoordGenValue. Always returns 1. Real field names beyond the
 * confirmed offsets are unconfirmed. True 100%.
 */
s32 fn_80007700(void) {
    Mtx44 mtx __attribute__((aligned(16)));

    Mtx44Identity(mtx);
    mtx[2][0] = *(f32 *) ((u8 *) g_levelData + 0x860C);
    SetChannelMtx(6, mtx);

    lbl_8029A810[0x6EB] = lbl_8029A810[0x6EB] | 1;
    SetTexCoordGenValue(0, 0x1E);

    return 1;
}
