#include "game/SoundSystem.h"
#include "game/InitMusicStream.h"

/**
 * @note Address: 0x800CCF74
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Forwards to InitMusicStreamState. Called from GameBoot's boot-sequence
 * dispatch table (case 7).
 */
void InitMusicStream(void) {
    InitMusicStreamState();
}
