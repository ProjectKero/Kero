#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/RenderSlotFlags.h"

typedef struct BitFlagByte0x1F {
    u8 rest : 7;
    u8 bit0 : 1;
} BitFlagByte0x1F;

/**
 * @note Address: 0x80028B58
 * @note Size: 0x88
 *
 * Entry 256 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `actor = list[-2]`; if
 * non-NULL, calls `fn_8003E6B8(actor, 0x1F)` then reads `val =
 * list[-1]` (re-read fresh from memory, not cached). If `val` has bit
 * 0x8000 set, stores the low 15 bits into `actor->unk74->unk1C` (a u16)
 * and sets bit 0 of `actor->unk74->unk1F` (a real single-bit bitfield -
 * confirmed via the exact `rlwimi` MWCC emits for it); otherwise stores
 * `val` verbatim (truncated to u16) into `actor->unk74->unk1C`.
 * `actor->unk74` is re-read fresh from memory for each use, never
 * cached. True 100%.
 */
void fn_80028B58(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *actor = (void *) args[-2];

    if (actor != NULL) {
        fn_8003E6B8(actor, 0x1f);

        if (args[-1] != 0) {
            if (args[-1] & 0x8000) {
                u8 *p = (u8 *) *(void **) ((u8 *) actor + 0x74);

                *(u16 *) (p + 0x1c) = (u16) (args[-1] & 0x7fff);
                p = (u8 *) *(void **) ((u8 *) actor + 0x74);
                ((BitFlagByte0x1F *) (p + 0x1f))->bit0 = 1;
            } else {
                u8 *p = (u8 *) *(void **) ((u8 *) actor + 0x74);

                *(u16 *) (p + 0x1c) = (u16) args[-1];
            }
        }
    }
}
