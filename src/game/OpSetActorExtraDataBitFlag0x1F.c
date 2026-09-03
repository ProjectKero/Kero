#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/* Same real bitfield struct as game/ForwardIntEvent3.c's own
 * MaybeForwardSetExtraDataFlagBits0x1F (a 7-bit `field` followed by a
 * 1-bit reserved/flag bit sharing one byte) - reproduced locally here
 * per that file's own convention of keeping the struct file-local
 * since the struct/field names are still unconfirmed. */
typedef struct {
    u8 field : 7;
    u8 bit0 : 1;
} FlagByte;

/**
 * @note Address: 0x8002DD9C
 * @note Size: 0x20
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. `list[-1]` is an "actor" pointer; ORs
 * 0x10 into its extra-data buffer's (own `+0x74`, same buffer
 * game/GetActorExtraDataField.c reads) `+0x1F` byte's 7-bit `field`
 * sub-field, leaving the top `bit0` bit untouched. No NULL check on
 * the extra-data pointer. TRUE 100%, confirmed via raw_bytes_match.
 */
void MaybeSetActorExtraDataBitFlag0x1F(ActorEventRecord *dest, s32 *list) {
    FlagByte *extraData = *(void **) ((u8 *) list[-1] + 0x74);

    extraData[0x1F].field |= 0x10;
}
