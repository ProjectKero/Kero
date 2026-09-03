#include <dolphin/types.h>

extern void fn_80086658(void);

/**
 * @note Address: 0x80053624
 * @note Size: 0x40
 *
 * Calls fn_80086658 (still unclaimed elsewhere), then sets the actor's
 * own +0x17 field (the same byte game/AllocActor.c zero-initializes and
 * game/ForwardActorFields0x16And0x17.c/ForwardSwapActorField0x17.c
 * read/write) to 0x13, and its own extra-data
 * (*(void**)((u8*)actor+0x74)) +0x56 s16 field to 4. Looks like a
 * state-transition helper (field 0x17 written to a specific constant),
 * but no decompiled `bl` caller found yet. True 100%. Graduated out of
 * the sweep pile.
 */
void MaybeSetActorField0x17AndExtraDataShortField0x56(void *actor) {
    fn_80086658();
    *(s8 *) ((u8 *) actor + 0x17) = 0x13;
    *(s16 *) ((u8 *) *(void **) ((u8 *) actor + 0x74) + 0x56) = 4;
}
