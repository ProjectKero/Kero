# Event scripts, decompiled

One file per stage `.db`, produced by
`python tools/kerovm_decompile.py --all docs/event_scripts_c` (or one file:
`python tools/kerovm_decompile.py orig/GKREB2/files/city1.db`). The same
scripts as `docs/event_scripts/`, raised from the KeroVM instruction stream
into C-like code:

- `event_N(arg0, arg1)` is entry N of the file's event table
  (`StartActorEvent(owner, N, arg0, arg1)`); `end;` stops the event.
- `sub_XXXXX(...)` is a script subroutine at that code address (OpCall);
  its parameter count comes from its callers.
- Native calls are named after their handler in `g_actorEventOpcodeTable`
  (src/game/ActorInitValueHandlers.c) without the `Op` prefix; arguments
  are in push order (the handler reads the last one as `stack[-1]`).
- Readability rewrites of native calls: the float/int arithmetic handlers
  (`FloatAdd`, `IntMul`, ...) print as infix operators, `IntToFloat` /
  `FloatToIntCast` as `(float)` / `(int)` casts, and the selector
  multiplexers `DispatchLevelDataField(code, v)` and
  `GetLevelDataValue(code, player)` print as one named pseudo-call per code
  (`SetShotSpeed(v)`, `PlayerScore(player)`, ...; see `LEVEL_CMDS` /
  `LEVEL_VALUES` in the tool).
- `local_N` are frame slots. `g_name` / `g[N]` are the scene's shared
  variables (`ActorEventRecordManager.vars`, refs of 0x1000 and up); the 16
  the stage AI uses are named (`SHARED_VARS` in the tool). Native code gives
  some slots its own meaning per scene (`enum ScriptVar`).
- `x | HI` is an argument with its top bit set (on a float constant that is
  a negative literal, shown as such). Large immediates that read as floats
  are shown as floats.
- if/else, else-if chains, switch, while and do-while are recovered. A
  loop whose early exits skip code that only its normal exit runs prints as
  `for (;;)` with that code inside, after the loop test, so every exit is a
  `break`; no `goto`s remain.

The output is for reading only; it is not meant to be compiled back.
