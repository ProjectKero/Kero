#include <dolphin/types.h>

extern void MaybeSetUnlockFlag(s32 a);
extern void *g_soundEngineState;

/**
 * @note Address: 0x80025DC0
 * @note Size: 0x84
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * If g_soundEngineState is non-NULL, ORs a mask (the s32 at `end`-4, a
 * stack-relative request block field like MaybeForwardSpawnEffectParams'
 * own trailing-field pattern) into its +0x7C field and copies the
 * result into ctx->0x10, then calls MaybeSetUnlockFlag(8)/(7) for mask
 * bits 0x10/0x20 respectively. If g_soundEngineState is NULL, just zeroes
 * ctx->0x10. Retail re-reads `end`-4 fresh for each of its 3 uses
 * rather than caching it in a local - reproduced here to match (see
 * the project's "don't cache pointer fields" precedent). Real
 * struct/field names unconfirmed.
 */
void MaybeApplyUnlockMask(void *ctx, u8 *end) {
    if (g_soundEngineState != NULL) {
        *(s32 *) ((u8 *) g_soundEngineState + 0x7C) |= *(s32 *) (end - 4);
        *(s32 *) ((u8 *) ctx + 0x10) = *(s32 *) ((u8 *) g_soundEngineState + 0x7C);
        if (*(s32 *) (end - 4) & 0x10) {
            MaybeSetUnlockFlag(8);
        }
        if (*(s32 *) (end - 4) & 0x20) {
            MaybeSetUnlockFlag(7);
        }
    } else {
        *(s32 *) ((u8 *) ctx + 0x10) = 0;
    }
}
