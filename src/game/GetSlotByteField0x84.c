#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

/**
 * @note Address: 0x8002AB54
 * @note Size: 0x38
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. Indexes g_levelData's per-player record
 * array (`list[-1]` selects the player). If that player's own `+0x8B`
 * byte is 0, writes `dest->result = 0`; otherwise adds that same byte
 * as a raw pointer offset from the player record (real retail
 * behavior - not independently understood why) and writes the
 * resulting sub-record's `+0x84` byte into `dest->result`.
 */
void MaybeGetSlotByteField0x84(ActorEventRecord *dest, s32 *list) {
    PlayerRecord *records = (PlayerRecord *) g_levelData;
    u8 *player = (u8 *) &records[list[-1]];
    u8 flag = *(u8 *) (player + 0x8B);

    if ((s32) flag == 0) {
        dest->result = 0;
    } else {
        player += flag;
        dest->result = *(u8 *) (player + 0x84);
    }
}
