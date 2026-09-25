#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/fn_80006414.h"
#include "game/SwitchAnimChannel.h"
#include "game/SharedConstants.h"

extern u8 lbl_80168990[0x258]; /* 15-entry, 0x28-byte-stride preset table (per "kind"), see this function's own use below */

/* Register-tiebreak struct-copy helpers (see kero_register_tiebreak_playbook's
 * "field-to-field assignment can compile as interleaved load-store" lever) -
 * not a claim about the real field semantics of the ranges they cover. */
typedef struct { u32 a, b; } WordPair;
typedef struct { u32 a, b, c; } WordTriple;

/**
 * @note Address: 0x80006414
 * @note Size: 0x1B8
 * @note Match: 100% (fuzzy)
 *
 * Swaps in a new actor object (`newChannel`) for the active player's own
 * actor object (`PlayerRecord.field0x24` - see that field's own comment
 * in include/game/GameState.h), returning the OLD actor that was
 * previously installed there. Despite the parameter names, this is NOT
 * audio playback-channel machinery - `newChannel`/`oldChannel` are
 * plain actor objects; "channel" is just this project's own informally
 * overloaded term for this kind of lightweight linked game-object
 * pointer. Computed via the active player's own `+0x14` working
 * sub-record (`g_levelData + activePlayer*0xA0 + 0x14`; `rec+0x10` ==
 * `PlayerRecord.field0x24`). Copies 12 words (+0x38..+0x64) from the
 * old actor into the new one (carrying over whatever per-actor state
 * lives there), then copies a 10-word preset entry from
 * `lbl_80168990[kind]` (a small, 0x28-byte-stride table of per-"kind"
 * float parameters) into the record's own +0x40..+0x64 fields.
 * `kind == 0xB` is special-cased to preserve the record's own last
 * preset byte (`field0x7B`) instead of resetting it to a fixed `3`.
 * Finally re-targets both actors' own "target" extra-data sub-object
 * (`+0x74`) so the new actor's target inherits the old one's
 * position/flags/scale, and re-parents it via `SwitchAnimChannel`.
 */
void *fn_80006414(s32 kind, void *newChannel) {
    /* Retail evaluates this comparison FIRST, before `kind` gets
     * multiplied into a table offset below - the condition-code result
     * stays live in cr0 across the whole function body, letting the
     * register holding `kind` be freed for reuse by the multiply. */
    s32 isKindB = (kind == 0xB);
    u8 *ctx = (u8 *) g_levelData;
    u8 *preset = lbl_80168990 + kind * 0x28;
    u8 *rec = ctx + (*(u8 *) (ctx + 0xE) * 0xA0) + 0x14;
    void *oldChannel = *(void **) (rec + 0x10);
    u8 *nc = (u8 *) newChannel;
    u8 *oc = (u8 *) oldChannel;

    /* Retail's real field layout here is a repeating {8-byte pair,
     * 4-byte single} x4 group (confirmed via ground-truth disasm: a
     * genuine load-load/store-store block-copy for the pair half, then
     * a separate load-store for the single half) - not 12 independent
     * word copies. WordPair/WordTriple below are register-tiebreak
     * struct-copy helpers (see kero_register_tiebreak_playbook), not a
     * claim about the real field semantics. */
    {
        WordTriple *d = (WordTriple *) (nc + 0x38);
        WordTriple *s = (WordTriple *) (oc + 0x38);
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
    }

    *(void **) (rec + 0x10) = newChannel;

    /* Same block-copy pattern, but a uniform 8-byte (2-word) stride x5
     * here - retail's disasm shows a consistent load-load/store-store
     * pair for every one of the 5 groups, no interleaved singles. */
    {
        WordPair *d = (WordPair *) (rec + 0x40);
        WordPair *s = (WordPair *) (preset + 0x0);
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
        d[4] = s[4];
    }

    /* Retail physically duplicates the store to +0x67 in both arms
     * instead of sharing one store after a ternary/merge point (see
     * kero_branch_duplication_pattern) - real disasm shows lbz+stb in
     * one arm and li+stb in the other, not lbz/li converging on one
     * shared stb. */
    if (isKindB) {
        *(u8 *) (rec + 0x67) = *(u8 *) (rec + 0);
    } else {
        *(u8 *) (rec + 0x67) = 3;
    }

    *(u32 *) (nc + 0x10) &= 0xDFFFFFBF;
    *(u32 *) (oc + 0x10) |= 0x20000040;

    {
        u8 *newTarget = *(u8 **) (nc + 0x74);
        u8 *oldTarget = *(u8 **) (oc + 0x74);

        *(f32 *) (newTarget + 0x18) = *(f32 *) (rec + 0x40);
        if ((ctx[0x85F0] >= 0x18) && (ctx[0x85F0] < 0x1D)) {
            *(f32 *) (newTarget + 0x18) *= lbl_8029C8C8;
        }

        *(u32 *) (newTarget + 0) = *(u32 *) (oldTarget + 0);
        newTarget[0x7A] = oldTarget[0x7A];
        newTarget[0x7B] = oldTarget[0x7B];
        SwitchAnimChannel(newChannel, *(s32 *) (oldTarget + 0xBC));
        *(f32 *) (newTarget + 0xC4) = *(f32 *) (oldTarget + 0xC4);
    }

    return oldChannel;
}
