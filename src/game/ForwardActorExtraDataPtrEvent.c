#include <dolphin/types.h>

/**
 * @note Address: 0x80028CE0
 * @note Size: 0x1C
 *
 * Real logic confirmed via ground-truth disasm. Event-forwarder shape
 * (owner, list), same "actor = *(list-4)" convention as
 * game/GetActorExtraDataField.c. Directly installs a new extra-data
 * buffer pointer (list-8) into actor+0x74 (same field
 * game/AllocExtraBuffer.c manages) and sets actor+0x10's top bit
 * (same 0x80000000 flag AllocExtraBuffer.c documents).
 */
void MaybeForwardActorExtraDataPtrEvent(void *owner, void *list) {
    void *actor = *(void **) ((u8 *) list - 4);

    *(void **) ((u8 *) actor + 0x74) = *(void **) ((u8 *) list - 8);
    *(u32 *) ((u8 *) actor + 0x10) |= 0x80000000;
}
