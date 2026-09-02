#include <dolphin/types.h>
#include "game/SoundEngineState.h"
#include "game/AmbientSoundChannel.h"

/**
 * @note Address: 0x8002A2C0
 * @note Size: 0x40
 *
 * Event-forwarder shape: if g_soundEngineState's own +0xB6 flags byte
 * has bit 2 set, forwards `list[-1]` (the requested channel+1) to
 * MaybeSetAmbientSoundChannel; otherwise forwards 0 (stop). TRUE 100%
 * match, confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_8002A2C0_text.s).
 */
void MaybeForwardAmbientSoundChannelIfEnabled(void *owner, void *list) {
    s32 channelPlusOne;

    if (*(u8 *) ((u8 *) g_soundEngineState + 0xB6) & 2) {
        channelPlusOne = *(s32 *) ((u8 *) list - 4);
    } else {
        channelPlusOne = 0;
    }
    MaybeSetAmbientSoundChannel(0, channelPlusOne);
}
