#include <dolphin/types.h>

extern s32 fn_80134D70(s32 a, s16 b, void *c, s32 d);
extern void fn_80022460(s32 kind, s32 b, s32 c);
extern void *g_actorManager;

/**
 * @note Address: 0x8005AE5C
 * @note Size: 0x8C
 *
 * Plausible counterpart to MaybeFinishHitReaction (game/FinishHitReaction.c):
 * same ctx->0x74 sub-struct, same g_actorManager->{0x44,0x48} access shape,
 * and the same fn_80134D70(g_actorManager->0x44, ctx->0x18, ctx, N) dispatch
 * (N=1 here vs Finish's N=2), suggesting a Start/Finish event pair. Field
 * offsets touched here (0x1C/0x20/0x22/0x24/0x2C) do not overlap with the
 * ones Finish touches (0x26/0x28/0x40), consistent with a constructor
 * initializing state a destructor doesn't need to clear - but this pairing
 * is a plausible hypothesis, not confirmed. Real struct/field names and
 * fn_80022460/fn_80134D70's own semantics are still unconfirmed.
 *
 * Sets sub->0x20 = 1, sub->0x24 = 0.0f (retail's real object references
 * this shared pool constant by its dtk-assigned name lbl_8029DB5C; our
 * isolated single-object compile of a bare 0.0f literal instead emits an
 * unlinked anonymous "@N" pool symbol at the exact same instruction
 * position - same accepted anonymous-vs-named-pooled-constant relocation
 * gap already documented for dolphin/dvd/dvdqueue.c, game/fn_800ABD74.c and
 * MSL/k_cos.c; declaring `extern f32 lbl_8029DB5C` and reading it directly
 * instead compiles correctly-named but reschedules the load 6 instructions
 * later, a strictly worse match - so the literal is kept). If ctx->0x10 bit
 * 0x800000 is set, dispatches via fn_80134D70 and stores its result into
 * sub->0x2C. Always sets sub->0x1C = kind (arg1), calls
 * fn_80022460(kind, -1, 1), then ORs bit 0x1 into sub->0x22.
 */
void MaybeStartHitReaction(void *ctx, s32 kind) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(u8 *) ((u8 *) sub + 0x20) = 1;
    *(f32 *) ((u8 *) sub + 0x24) = 0.0f;
    if (*(s32 *) ((u8 *) ctx + 0x10) & 0x800000) {
        *(s32 *) ((u8 *) sub + 0x2C) = fn_80134D70(
            *(s32 *) ((u8 *) g_actorManager + 0x44),
            *(s16 *) ((u8 *) ctx + 0x18),
            ctx, 1);
    }
    *(s32 *) ((u8 *) sub + 0x1C) = kind;
    fn_80022460(kind, -1, 1);
    *(u16 *) ((u8 *) sub + 0x22) |= 1;
}
