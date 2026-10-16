#include <dolphin/types.h>
#include "game/SoundSystem.h"
#include "game/InitMusicStream.h"

/**
 * @note Address: 0x800CCF74
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Transparent void(void) forwarder to InitMusicStreamState. Confirmed
 * caller is GameBoot's boot-sequence dispatch table (case 7).
 */
void InitMusicStream(void) {
    InitMusicStreamState();
}
