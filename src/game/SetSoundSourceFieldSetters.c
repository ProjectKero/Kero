#include <dolphin/types.h>
#include "game/Message.h"

/**
 * @note Address: 0x8008AE08
 * @note Size: 0x8
 * @note Match: 100%
 *
 * Trivial single-field setter on the same "sound source" handle
 * game/ConfigureSoundSource.c's ConfigureSoundSource and
 * game/SetSoundSourceParams.c's MaybeSetSoundSourceParams operate on
 * (real struct/field name unconfirmed). Confirmed 2nd-to-last call in
 * both ConfigureSoundSource's own 5-call setup sequence and
 * MaybeInitSaveScreenSoundSource's identical-shaped sequence
 * (game/ForwardActorResultFromGameStateSaveScreen.c) - same 5 functions,
 * same call order, different constants at each site.
 */
void SetSoundSourceField0x18(f32 *handle, f32 value) {
    handle[6] = value;
}

/**
 * @note Address: 0x8008AE10
 * @note Size: 0x8
 * @note Match: 100%
 *
 * Sibling of SetSoundSourceField0x18 above - same handle, offset 0x14.
 */
void SetSoundSourceField0x14(f32 *handle, f32 value) {
    handle[5] = value;
}

/**
 * @note Address: 0x8008AE18
 * @note Size: 0x8
 * @note Match: 100%
 *
 * Sibling of SetSoundSourceField0x18 above - same handle, offset 0x10.
 * Both known callers (ConfigureSoundSource and
 * MaybeInitSaveScreenSoundSource) always pass the same literal constant,
 * 0xC800 - possibly a fixed max-distance/pitch-base default rather than
 * a real per-call variable.
 */
void SetSoundSourceField0x10(s32 *handle, s32 value) {
    handle[4] = value;
}

/**
 * @note Address: 0x8008AE20
 * @note Size: 0x8
 * @note Match: 100%
 *
 * Sibling of SetSoundSourceField0x18 above - same handle, offset 0x26
 * (a single byte). Unlike offset 0x10 above, the 2 known callers pass
 * DIFFERENT constants here (0xA vs 0x12 - ConfigureSoundSource vs
 * MaybeInitSaveScreenSoundSource respectively), consistent with a real
 * per-preset value (sound bank/priority/type selector?). Called
 * immediately AFTER SetSoundSourceFontAtlasFields below at both known
 * call sites, so whatever that function itself writes to this same
 * offset 0x26 is always overwritten right away - see its own comment.
 */
void SetSoundSourceField0x26(s8 *handle, s8 value) {
    handle[38] = value;
}

/**
 * @note Address: 0x8008AE28
 * @note Size: 0x54
 * @note Match: 100%
 *
 * The odd one out in this cluster: confirmed via disasm to call the
 * independently-landed GetFontAtlas (game/Message.h) with `fontId`, then
 * cache 2 of the returned FontAtlasContext's own fields (measureCellWidth
 * truncated to u8, measureCellHeight truncated to s8) into this SAME
 * "sound source" handle at offsets 0x24/0x25, plus a 3rd copy of the
 * width byte at 0x26 (immediately overwritten by SetSoundSourceField0x26
 * above at both known call sites - see its comment). Both known callers
 * (ConfigureSoundSource, MaybeInitSaveScreenSoundSource) always pass
 * fontId=0.
 *
 * This is genuinely hard to reconcile with a pure "sound source" struct -
 * caching a font atlas's cell-size metrics makes no sense for audio
 * alone. Most likely explanation: the struct these 5 functions and
 * MaybeSetSoundSourceParams share isn't a pure sound-source object but a
 * combined UI widget that both renders text/digits from a font atlas
 * AND plays an associated sound (e.g. a score/combo counter with a
 * per-increment "ding") - consistent with the struct also being
 * initialized by something counter-shaped (game/InitCounterState.c's
 * MaybeInitCounterState is a *different*, smaller 0x28-byte struct
 * though, so NOT the same object - just a similar shape elsewhere in the
 * project). Not independently confirmed; flagging for the next
 * investigator rather than forcing a name onto the whole cluster.
 *
 * Kept in its own file (NOT merged into game/SetSoundSourceParams.c's
 * `-schedule off`) because it needs MWCC's instruction scheduler ON to
 * reorder its own epilogue's 2 independent `lwz` restores into retail's
 * exact order - the opposite requirement from that file's own
 * MaybeSetSoundSourceParams, which needs scheduling OFF to stop an
 * unwanted `fsubs` hoist. Confirmed via raw_bytes_match: merging this
 * function into the `-schedule off` file produced a real 2-word diff at
 * its epilogue (`lwz r0,0x14(r1)`/`lwz r31,0xc(r1)` order swapped) that
 * disappeared once split back out here.
 */
void SetSoundSourceFontAtlasFields(void *handle, s32 fontId) {
    /* Deliberately re-reads handle+0x1C fresh for each of the next 2
     * fields rather than caching GetFontAtlas's return in a local -
     * matches retail's own real codegen (confirmed byte-exact this way;
     * caching it regresses the match, same class of gotcha as this
     * project's kero_dont_cache_pointer_fields memory). */
    *(void **) ((u8 *) handle + 0x1C) = GetFontAtlas(fontId);
    *(u8 *) ((u8 *) handle + 0x24) = (u8) *(u16 *) ((u8 *) *(void **) ((u8 *) handle + 0x1C) + 0);
    *(s8 *) ((u8 *) handle + 0x25) = (s8) *(u16 *) ((u8 *) *(void **) ((u8 *) handle + 0x1C) + 2);
    *(u8 *) ((u8 *) handle + 0x26) = *(u8 *) ((u8 *) handle + 0x24);
}
