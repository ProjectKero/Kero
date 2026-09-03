#include <dolphin/types.h>

/**
 * @note Address: 0x8006DC00
 * @note Size: 0x34
 *
 * True 100% except 1 accepted anonymous-vs-named pooled-float-constant
 * relocation gap (0.0f - same class as game/Mtx33ToMtx44.c). Guarded reset:
 * if actor extra-data byte+2 (sign-extended) != -1, sets byte+1 = -1,
 * float+0x38 = 0.0f, byte+2 = 0, byte+3 = 4. Real struct/field names
 * unconfirmed. 2 callers found (0x8005A930, 0x80060710), both still
 * unclaimed.
 */
void MaybeResetActorExtraDataGroup0x38(void *ctx) {
    if ((s8) *((u8 *) ctx + 2) != -1) {
        *((s8 *) ctx + 1) = -1;
        *(f32 *) ((u8 *) ctx + 0x38) = 0.0f;
        *((u8 *) ctx + 2) = 0;
        *((s8 *) ctx + 3) = 4;
    }
}
