/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include <game/ActorEventRecord.h>

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): both of this
 * function's 2 real bl callers (0x8002C6A0, 0x8002CC08) share an
 * identical shape: allocate/look up an object via `bl 0x80136270`
 * (still undecompiled), then call `fn_80135074(templateBase->0x28,
 * someIndex)` (also still undecompiled) and pass ITS return value as
 * this function's own `arg1` - i.e. `arg1` is a POINTER returned by
 * another lookup, not a raw argSlots pointer as the #include<game/
 * ActorEventRecord.h> guess might suggest (m2c's own include is
 * unconfirmed/spurious here; kept only because removing it isn't
 * necessary for the byte match). fn_80135074 and fn_80136270 both live
 * in the 0x80135300-0x8013627 range, the SAME narrow address range as a
 * ~56-entry function-pointer table found at 0x8025EDD8 while checking
 * (and ruling out) whether this cluster was part of
 * g_actorInitValueHandlers - it is NOT that table (that table's real
 * entries, when read directly from the retail .data, are all addresses
 * in 0x80135394-0x8013615C, nowhere near g_actorInitValueHandlers'
 * documented members like Thunk_80026B38); this looks instead like a
 * SEPARATE, not-yet-explored "per-actor-type template/constructor"
 * dispatch table. Given that, `fn_80028054(dest, arg1)` copying 18
 * fields from a tightly-packed, sequential 0x48-byte source block
 * (arg1+4,+8,+0xC,...+0x48, i.e. 18 consecutive words) into a widely
 * scattered set of destination offsets (many well past 0x100) reads as
 * "initialize a new actor instance's fields from its per-type template
 * resource" - a plausible, but NOT independently confirmed, role. Next
 * step if revisited: decompile fn_80135074 (small-ish template-field
 * accessor) or fn_80136270 (the apparent per-type allocator/lookup) to
 * learn the real source struct's layout, which would very likely also
 * explain the ~56-entry table at 0x8025EDD8. */
void fn_80028054(void *arg0, void *arg1) {

    M2C_FIELD(arg0, s32 *, 0x34) = (s32) M2C_FIELD(arg1, s32 *, 4);

    M2C_FIELD(arg0, f32 *, 0x54) = (f32) M2C_FIELD(arg1, f32 *, 8);

    M2C_FIELD(arg0, f32 *, 0x58) = (f32) M2C_FIELD(arg1, f32 *, 0xC);

    M2C_FIELD(arg0, f32 *, 0x50) = (f32) M2C_FIELD(arg1, f32 *, 0x10);

    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) M2C_FIELD(arg1, f32 *, 0x14);

    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(arg1, f32 *, 0x18);

    M2C_FIELD(arg0, f32 *, 0x64) = (f32) M2C_FIELD(arg1, f32 *, 0x1C);

    M2C_FIELD(arg0, f32 *, 0x68) = (f32) M2C_FIELD(arg1, f32 *, 0x20);

    M2C_FIELD(arg0, f32 *, 0x70) = (f32) M2C_FIELD(arg1, f32 *, 0x24);

    M2C_FIELD(arg0, f32 *, 0xE0) = (f32) M2C_FIELD(arg1, f32 *, 0x28);

    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(arg1, f32 *, 0x2C);

    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(arg1, f32 *, 0x30);

    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) M2C_FIELD(arg1, f32 *, 0x34);

    M2C_FIELD(arg0, f32 *, 0x100) = (f32) M2C_FIELD(arg1, f32 *, 0x38);

    M2C_FIELD(arg0, f32 *, 0x104) = (f32) M2C_FIELD(arg1, f32 *, 0x3C);

    M2C_FIELD(arg0, f32 *, 0x108) = (f32) M2C_FIELD(arg1, f32 *, 0x40);

    M2C_FIELD(arg0, f32 *, 0x10C) = (f32) M2C_FIELD(arg1, f32 *, 0x44);

    M2C_FIELD(arg0, s16 *, 0xA) = (s16) M2C_FIELD(arg1, s32 *, 0x48);

}
