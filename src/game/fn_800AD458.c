#include <dolphin/types.h>
#include <string.h>
#include "m2c_macros.h"
#include "dolphin/gx/GXMisc.h"
#include "dolphin/gx/GXTexture.h"
#include "game/fn_800A631C.h"
#include "game/fn_80134D70.h"
#include "game/fn_8012D2B4.h"
#include "game/fn_800AD458.h"

extern u8 lbl_80262718[0x3C0]; /* real backing storage, see game/DolphinRuntimeState.c */
extern f32 lbl_8029ED04;
extern f32 lbl_8029ED08;
extern f32 lbl_8029ED0C;
extern f32 lbl_8029ED10;

/* Real 0x48-byte struct-assignment idiom, not a memcpy() call - MWCC
 * compiles a plain struct copy of this size to a real ctr/lwz-lwzu/
 * stw-stwu paired-word loop, matching retail exactly; an explicit
 * memcpy() call compiles to a real `bl memcpy` instead, which also
 * forces the destination pointer into a needlessly-preserved register
 * across the call (retail keeps it live in r3 the whole time since
 * there's no real call in between). */
typedef struct {
    u8 raw[0x48];
} Blob0x48;

/**
 * @note Address: 0x800AD458
 * @note Size: 0x284
 *
 * Confirmed caller: MaybeInitPicwickState (game/PicwickState.c), passing
 * `(actorManager, lbl_80167448 + 4, 0, 0)` - so `arg2`/`arg3` are both
 * inert at that call site (the whole `arg2`-gated node-walk block and
 * the `arg3` function-pointer call are skipped there); `arg1` is a
 * genuinely dead parameter never read by this function body at all
 * (confirmed via disasm - r4 is never touched after the prologue).
 *
 * Real logic, in order:
 * 1) Zeroes actorManager's own +0x14/+0x18/+0x20/+0x24 fields and calls
 *    fn_800A150C (still undecompiled).
 * 2) For each of lbl_80262718's first 3 records (0x48-byte stride) whose
 *    own +0x70 flag is set: resolves an object via
 *    fn_800A631C(actorManager->0x58), and if found, copies the record's
 *    own +0x70..+0xB8 (0x48 bytes) into it and ORs 0x8000 into the
 *    copied object's own +0x44 field.
 * 3) Copies lbl_80262718's own (record-0) +0x6C field into
 *    actorManager->0x8.
 * 4) If actorManager->0x40 (used throughout this function as an opaque
 *    pointer/handle, not a plain bool, despite the non-null checks) is
 *    set: calls fn_8013B0A4 with that handle, 2 ints, and 5 shared
 *    float constants: then, for up to 5 slots (bounded by
 *    lbl_80262718's own +0x55 byte count), calls fn_8013A4D4 per-slot
 *    with a u16 pulled from lbl_80262718's own +0x5A array (2-byte
 *    stride); finally calls fn_8013AFCC with that same handle and a
 *    bool derived from whether +0x55 was itself non-zero.
 * 5) If lbl_80262718's own +0x50 signed halfword is >= 0: calls the
 *    already-landed fn_80134D70 (game/fn_80134D70.h) with
 *    actorManager->0x44 as `a`; `b` is a genuinely uninitialized/dead
 *    2nd argument at this call site (confirmed via disasm - r4 is never
 *    set here, so whatever value is left over from an earlier unrelated
 *    computation goes through unread by real retail code, not a
 *    deliberate value).
 * 6) If `arg3` is non-zero, calls it as a bare function pointer.
 * 7) If `arg2` is non-zero: walks a singly-linked node list rooted at
 *    `actorManager->0x10`'s own +0x8 field (next pointer at each node's
 *    own +0x4), and for every node whose own +0x16 state byte == 3 and
 *    whose own +0x10 flags word does NOT have bit 0x20000000 set:
 *    allocates (once per call, lazily) a shared "owner" object via the
 *    already-landed fn_800AA7CC, attaches it to the node's own +0x74
 *    field, stamps its own +0x2D8 field with actorManager->0x4C, ORs
 *    0x80000000 into the node's own +0x10 flags and sets its own +0x16
 *    state to 7, then calls fn_800A9E1C(owner, node) - on subsequent
 *    matching nodes (owner already allocated), instead calls
 *    fn_800A9E1C(owner, node) followed by
 *    MaybeReleasePoolNode(actorManager->0x48, node) (real minimal
 *    signature, game/ReleasePoolNode.c). After the walk, calls
 *    fn_800A9A04(owner) if one was ever allocated, and stores it (or
 *    NULL) into actorManager->0x1C. If `arg2` is 0, actorManager->0x1C
 *    is simply cleared instead.
 * 8) If actorManager->0x10 is non-NULL, calls the still-undecompiled
 *    fn_800AD1C4(actorManager).
 * 9) Calls fn_800B2058(actorManager->0x48), then the already-landed
 *    fn_8012D48C (real 5-arg signature, game/sweep/sweep_8012D48C.c)
 *    with (actorManager->0xC, 0, 0xFFFFFF, lbl_80262718's own +0x148/
 *    +0x14C floats), then fn_8012D2B4(actorManager->0xC) (game/
 *    fn_8012D2B4.c) again - the SAME "player" sub-object
 *    MaybeInitPicwickState's own caller re-runs fn_8012D2B4 on right
 *    after this function returns.
 * 10) Finishes with GXInvalidateVtxCache/GXInvalidateTexAll.
 *
 * Confirmed via m2c + ground-truth disasm cross-check
 * (build/GKREB2/asm/auto_01_800AC1A8_text.s): several real m2c bugs
 * fixed by hand -
 *   - fn_8012D48C's call here had a spurious 4th pointer argument
 *     (`&lbl_80262718`) m2c inferred from 2 float loads that were
 *     simply still live in f1/f2 going into the call, not real
 *     arguments - real signature is the already-confirmed 5-arg one.
 *   - fn_8013AFCC's 1st argument is `actorManager->0x40` itself (a
 *     pointer, matching its own already-confirmed `s8 *` signature),
 *     not a dereferenced/cast scalar as m2c guessed.
 *   - fn_8013B0A4's call here was missing its real 1st argument
 *     entirely (`actorManager->0x40`, still live in r3 from an earlier
 *     null-check) - m2c's guess started from what should be the 2nd
 *     argument.
 *   - the node-walk's first-time (`owner == NULL`) branch's
 *     fn_800A9E1C call had both arguments wrong (m2c produced
 *     `fn_800A9E1C(node, node->0x10 | 0x80000000)`); ground-truth
 *     disasm shows r3/r4 going into that `bl` are unclobbered since the
 *     new owner object was allocated and the node pointer was cached,
 *     i.e. the exact same `fn_800A9E1C(owner, node)` shape as the
 *     sibling (`owner != NULL`) branch's own already-correct call.
 *
 * NonMatching (raw_bytes_match: 120 real word differences, our compile
 * 652 bytes vs retail's 644): every step from the node-walk (7) onward
 * is now register-for-register identical (confirmed via full
 * instruction diff after reordering this function's own local
 * declarations to match retail's register numbering) - the entire
 * remaining gap is steps 1-2's own record-copy setup. Real retail
 * hoists the 0x48-byte copy's word-pair-loop count (`li r27, 0x9`) and
 * base pointer ONCE above the whole 3-record loop and reuses both
 * across all 3 iterations (a loop-invariant-code-motion optimization on
 * an ordinary struct-assignment statement, `Blob0x48` here); every
 * structural variant tried (a plain array-multiply record pointer,
 * strength-reduced to a real per-iteration `+= 0x48` pointer, an
 * explicit locally-scoped source-pointer local at the copy site) still
 * gets its own fresh count/base computed inside the conditional each
 * time instead. Logic/every field offset/argument confirmed correct via
 * full instruction diff - real, but unchased, LICM-shape gap.
 */
void fn_800AD458(void *actorManager, void *arg1, s32 arg2, s32 arg3) {
    extern void fn_800A150C(void);
    extern void fn_800B2058(void *a);
    extern void fn_8012D48C(void *arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);
    extern void fn_8013A4D4(void *a, s32 b, s32 c, u16 d);
    extern void fn_8013AFCC(s8 *a, s32 b);
    extern void fn_8013B0A4(void *a, s32 b, s32 c, f32 d, f32 e, f32 f, f32 g, f32 h);
    extern void fn_800AD1C4(void *actorManager);
    extern void fn_800A9E1C(void *owner, void *node);
    extern void fn_800A9A04(void *owner);
    extern void *fn_800AA7CC(void);
    extern void MaybeReleasePoolNode(s32 unused, void *node);

    s32 i;
    u8 *rec;
    void *nextNode;
    void *node;
    void *owner;

    M2C_FIELD(actorManager, s32 *, 0x24) = 0;
    M2C_FIELD(actorManager, s32 *, 0x20) = 0;
    M2C_FIELD(actorManager, s32 *, 0x18) = 0;
    M2C_FIELD(actorManager, s32 *, 0x14) = 0;
    fn_800A150C();

    for (i = 0; i < 3; i++) {
        rec = lbl_80262718 + i * 0x48;

        if (M2C_FIELD(rec, u32 *, 0x70) != 0) {
            void *obj = fn_800A631C(M2C_FIELD(actorManager, s32 *, 0x58));

            if (obj != NULL) {
                M2C_FIELD(obj, Blob0x48 *, 0) = M2C_FIELD(rec, Blob0x48 *, 0x70);
                M2C_FIELD(obj, u32 *, 0x44) |= 0x8000;
            }
        }
    }
    M2C_FIELD(actorManager, s32 *, 8) = M2C_FIELD(lbl_80262718, s32 *, 0x6C);

    if (M2C_FIELD(actorManager, void **, 0x40) != NULL) {
        fn_8013B0A4(M2C_FIELD(actorManager, void **, 0x40), 6, 8, lbl_8029ED04, lbl_8029ED04, lbl_8029ED08,
                    lbl_8029ED0C, lbl_8029ED10);

        for (i = 0; i < 5 && i < M2C_FIELD(lbl_80262718, u8 *, 0x55); i++) {
            fn_8013A4D4(M2C_FIELD(actorManager, void **, 0x40), M2C_FIELD(actorManager, s32 *, 0x50), i,
                        M2C_FIELD(lbl_80262718, u16 *, 0x5A + i * 2));
        }
        fn_8013AFCC((s8 *) M2C_FIELD(actorManager, void **, 0x40), M2C_FIELD(lbl_80262718, u8 *, 0x55) != 0);
    }

    if ((s16) M2C_FIELD(lbl_80262718, s16 *, 0x50) >= 0) {
        s16 unusedArg;
        fn_80134D70(M2C_FIELD(actorManager, s32 *, 0x44), unusedArg, NULL, 0);
    }

    if (arg3 != 0) {
        ((void (*)(void)) arg3)();
    }

    if (arg2 != 0) {
        owner = NULL;
        node = M2C_FIELD(M2C_FIELD(actorManager, void **, 0x10), void **, 8);

        while (node != NULL) {
            nextNode = M2C_FIELD(node, void **, 4);

            if (M2C_FIELD(node, u8 *, 0x16) == 3 && !(M2C_FIELD(node, u32 *, 0x10) & 0x20000000)) {
                if (owner == NULL) {
                    owner = fn_800AA7CC();
                    M2C_FIELD(node, void **, 0x74) = owner;
                    M2C_FIELD(owner, s32 *, 0x2D8) = M2C_FIELD(actorManager, s32 *, 0x4C);
                    M2C_FIELD(node, u32 *, 0x10) |= 0x80000000;
                    M2C_FIELD(node, u8 *, 0x16) = 7;
                    fn_800A9E1C(owner, node);
                } else {
                    fn_800A9E1C(owner, node);
                    MaybeReleasePoolNode(M2C_FIELD(actorManager, s32 *, 0x48), node);
                }
            }
            node = nextNode;
        }
        if (owner != NULL) {
            fn_800A9A04(owner);
        }
        M2C_FIELD(actorManager, void **, 0x1C) = owner;
    } else {
        M2C_FIELD(actorManager, void **, 0x1C) = NULL;
    }

    if (M2C_FIELD(actorManager, void **, 0x10) != NULL) {
        fn_800AD1C4(actorManager);
    }
    fn_800B2058(M2C_FIELD(actorManager, void **, 0x48));
    fn_8012D48C(M2C_FIELD(actorManager, void **, 0xC), 0, 0xFFFFFF, M2C_FIELD(lbl_80262718, f32 *, 0x148),
                M2C_FIELD(lbl_80262718, f32 *, 0x14C));
    fn_8012D2B4(M2C_FIELD(actorManager, void **, 0xC));
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
}
