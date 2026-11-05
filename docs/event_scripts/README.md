# Event script dumps

One file per stage/menu `.db`, produced by
`python tools/kerovm_sim.py --disasm orig/GKREB2/files/<name>.db`.
Each lists every instruction reachable from the file's event entry points, in address order:
`entry_N:` labels are event indexes (`Actor::eventIndex`, `StartKeroEvent`), `Lxxxxx:` labels are
jump and call targets, and opcodes of 0x100 and up are named from the g_keroNatives table in `src/game/KeroNativeTable.c` and prefixed `native`
(`op_0x...` where the table entry has no name yet). Operands of a native call are the pushes just
before it; the handler reads them as `stack[-N]` (see `include/game/KeroVM.h`).

Actors are named in scripts by their pool-node render slot (`OpPushImmediate16 60`, then
`OpInitTrampoline` makes slot 60 a code 0x02 spiderweb trampoline).
`tools/actor_shapes.py` pairs pool nodes with their shapes.

`docs/event_scripts_c/` has the same scripts decompiled to C-like code
(`tools/kerovm_decompile.py`).

`python tools/regen_event_scripts.py` rewrites both sets; `--check` lists the stale ones (run it after renaming a native or opcode).
