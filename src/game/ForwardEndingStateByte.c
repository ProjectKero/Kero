#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 MaybeGetEndingStateByte(void);

/**
 * @note Address: 0x8002A1DC
 * @note Size: 0x30
 *
 * Event-forwarder: stores the already-named MaybeGetEndingStateByte()'s
 * return value into dest->result. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardEndingStateByte(ActorEventRecord *dest) {
    dest->result = MaybeGetEndingStateByte();
}
