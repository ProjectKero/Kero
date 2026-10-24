---
name: kero-shape-search
description: Use on a NonMatching Kero function whose residual is "same instructions, different order or registers" (typically 60-99% fuzzy with the same instruction count as retail) - drives tools/shape_search.py, which searches statement positions, declaration styles and declaration orders automatically and scores each candidate by compiling the real unit. Load before touching such a function by hand.
---

# Shape search (Kero decomp)

MWCC schedules instructions before it allocates registers. When a landed
function has the same instructions as retail in a different order, or the
same order with different registers, the fix is almost always one of:
moving a scalar assignment to a different statement position, writing a
local as a bare declaration plus a later assignment instead of
`f32 x = expr;`, or reordering declarations. `tools/shape_search.py` tries
those moves automatically. It never changes what the function computes.

## When to use it

- `report.json` shows the function below 100% and `python tools/elfutil.py
  diff build/GKREB2/obj/<unit>.o build/GKREB2/src/<unit>.o <Func> --full`
  shows the same instruction count with reordered lines or swapped
  register numbers. If instructions are missing or extra, the source is
  wrong, not its shape: fix that first (see `kero-register-tiebreak`).
- The function has scalar locals assigned once. `init` tells you how many
  are movable; "Nothing movable" means this tool cannot help.

## Commands, in order

```
ninja build/GKREB2/report.json
python tools/shape_search.py candidates 40        # same-size NonMatching functions, closest first
python tools/shape_search.py init src/<path>.c <Func>
python tools/shape_search.py run tools/shape_work/<Func> --hours 1 --workers 10 --seed 1
python tools/shape_search.py progress tools/shape_work/<Func>     # % done, best so far
python tools/shape_search.py show tools/shape_work/<Func>         # best source
python tools/shape_search.py apply tools/shape_work/<Func>        # write it into the file
```

- `init` must print `regenerated` with the same score as `original`. If
  it warns that they differ, the parser mis-read a statement: read
  `tools/shape_work/<Func>/baseline.c` against the source, simplify the
  odd statement in the source (one statement per line, no comma
  expressions, no declarations after statements), and rerun `init`.
- Run the search in the background (`run_in_background`) and poll with
  `progress`. One hour is a normal first run; a function that has not
  improved in 30 minutes across two seeds has exhausted this tool.
  Several seeds may run on the same directory at once; they share
  `best.json`. Keep `--workers` at or below 10 per run and at most two
  runs at once: each worker is a compiler process and the machine has
  about 16 GB.
- `apply` only writes the file. It is never a verification.

- `best.json` survives `init`: a rerun on a function searched before
  starts from the old best, which may come from older source. Re-measure
  `show`'s result with `equiv.py` (it must stay EQUIVALENT) before
  applying.

## Reading the score

`score = sched*1000 + full`. `sched` is the register-blind instruction
order distance to retail (plus 20 per instruction of length difference);
`full` counts registers too; `pos-exact` is how many instructions sit in
their exact retail slot. 0 is byte-identical code. Lower `sched` is the
goal; a lower `sched` with a higher `full` is still progress, because the
registers follow the order.

The score is NOT `report.json`'s fuzzy percent. The fuzzy percent can drop
a little on a step that lowers `sched`. Report the real percent honestly
after applying; do not pick candidates by it.

## Landing (same as any change: `kero-verification-discipline`)

```
ninja build/GKREB2/src/<unit>.o
python tools/elfutil.py rawdiff build/GKREB2/obj/<unit>.o build/GKREB2/src/<unit>.o <Func>
python tools/elfutil.py rawdiff ... <every other function in the unit>   # must be unchanged
ninja build/GKREB2/report.json && python tools/update_match_note.py <Func>
python tools/sync_match_percentages.py --apply
python tools/find_control_chars.py
```

A `relocation differs` hit on `@NN` pool labels can be dtk-vs-MWCC
numbering of the same `.sdata2` offset, not a real difference: dump both
objects' `.sdata2` symbols before believing it (memory:
`kero-rawdiff-pool-label-alias`). Only commit if every other function in
the unit is byte-identical to before and the applied function's rawdiff
improved. Tidy the applied source by hand if the search left a stylistic
oddity (its statement positions are load-bearing; its blank lines are
not), rebuild, and rawdiff again after tidying.

## Limits

- Moves only single-assignment scalars; field stores, calls, control flow
  and multiply-assigned locals keep their relative order.
- Cannot find a missing statement, a wrong type, or a different helper
  shape. If the search bottoms out above 0, read the disasm; the
  remaining gap is in the data flow, not the order (memory:
  `kero-mwcc-scheduler-facts`).
- Pure calls: a call in an initializer anchors the statement unless the
  callee is ALL-CAPS (a macro) or one of s_curve/lerp/MIN/MAX/ABS/CLAMP.
  To let a known-pure static inline helper move, add its name to `PURE`
  in the tool.
