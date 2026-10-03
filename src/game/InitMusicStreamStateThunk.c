#include <dolphin/types.h>
#include "game/InitMusicStreamState.h"
#include "game/InitMusicStreamStateThunk.h"

/**
 * @note Address: 0x800CCF74
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Transparent void(void) forwarder to InitMusicStreamState. Confirmed
 * caller is game/GameBoot.c's boot-sequence dispatch table (case 7).
 */
void InitMusicStreamStateThunk(void) {
    InitMusicStreamState();
}
