---
name: kero-mwcc-register-numbering
description: Use when a source edit in Kero makes a Matching function differ from retail only in registers or instruction order, so main.dol stops matching. How MWCC GC/1.3.2 numbers and colours registers, the source levers that move them, and the oracle tools in tools/oracle/ that tell you which one to pull.
---

# MWCC register numbering (GC/1.3.2)

Every unit matches, so this matters only when an edit changes codegen. If a
change leaves the same instructions but different registers, the fix is
almost always a source shape (declaration order, a local, an inline helper),
not a compiler flag. Read the compiler's decisions with the oracle before
guessing; guessing cost hours during the decomp.

## How colours are chosen (backend/Coloring.c)

- Simplify scans virtual registers in ascending number; a node with degree
  below K (29 GPRs) is pushed, the rest wait for a later pass. Select pops
  in reverse, so higher-numbered nodes in the same pass are coloured first.
- Select takes the lowest free register; a new callee-saved register is
  claimed (r31 downward) only when none is free. Retail's callee-saved
  registers therefore read as a claim order.
- Nodes deferred past pass 1 (a parameter used everywhere, the pool base)
  are selected before every pass-1 node, which is why a parameter often
  lands in r31 despite its low number.

## How nodes are numbered (backend/CodeGen.c)

Lowest to highest:

1. Parameters.
2. Named locals in reverse declaration order: the last declared is lowest,
   inner scopes are lower. A scalar with a single definition numbers at its
   definition, so its declaration order does nothing.
3. `@` temporaries in reverse creation order: inline-helper locals (reverse
   declaration order, later expansions higher, nested inlines expanded in a
   later round), then inlined-return temps, loop temps, CSE temps (labelled
   by each expression's first repeat), then split lifetime webs.
4. Codegen registers in emission order. Only statement or expression order
   moves these. Every non-void call allocates one, and a call result can
   never become a named object: copy propagation folds it into the call's
   register.

## Levers that worked

- Declare a local earlier, or at function scope instead of in a block, to
  raise its number; declare it in the block that uses it to lower it.
- A parameter retail keeps above some local was held in a typed local copy
  declared first (`u8 *vertices = vertexBuffer;`). A `void *` copy is
  propagated away and does nothing.
- An inline accessor makes the value an inlined-return temp; writing the
  expression directly keeps a named local. Pick whichever band retail wants.
- Re-read a field instead of caching it in a local, or the reverse for a
  global retail holds in a saved register.
- A helper's local declaration order changes every caller. Change the shared
  helper and rebuild all callers rather than adding a per-site copy.
- Two expansions of one helper whose values interleave usually means the
  loops were a nested helper.

## The oracle (tools/oracle/)

The oracle is the real 1.3.2 compiler relinked with trace hooks
(PrimeDecomp/mwcc-tools). Setup, about 10 minutes:

```
git clone https://github.com/PrimeDecomp/mwcc-tools <dir> && cd <dir>
git apply <kero>/tools/oracle/patches/mwcc-spill-cost.patch   # required for the colouring replay
cargo build --locked --release -p mwcc-tools
curl -sSL -o build/tools/wibo https://github.com/decompals/wibo/releases/download/1.2.0/wibo-x86_64 && chmod +x build/tools/wibo
apt-get install -y unshield
export MWCC_ORACLE_ROOT=<dir>
```

Variant files are Python: `VARIANTS = {'base': [], 'name': [(old, new), ...]}`,
each `old` occurring once in the unit's source. `UNIT` is report.json's name
(`main/game/CourseMesh`).

| Script | Answers |
|---|---|
| `vtrace.py UNIT FUNC V.py [GPR] [FPR]` | Which registers are wrong per variant, and the renumbering that fixes them. |
| `numbering.py FUNC [--class FPR]` | Every register in numbering order, named (param, local, CSE temp, inline local, codegen). |
| `stages.py SRC FUNC [STAGE...] [--names] [--graph G.json]` | The PCode at each optimizer stage; shows which copies die. |
| `colour_dfs.py G.json T.json orders` | Every select order that gives retail's registers, as "numbered above" constraints. |
| `band_search.py FUNC [--strict]` | Whether any source-reachable numbering fixes it. None exact means the graph itself differs. |
| `lever_sweep.py FUNC` | Scores the common levers above automatically. |
| `block.py UNIT FUNC V.py BLOCK` | One block's schedule with the scheduler's reason for each pick. |
| `equiv.py WORKTREE V.py NAME SRC FUNC` | The real build of one variant: rawdiff and asm_equiv against retail. Run it before landing. |

Check the result with the forced `ninja build/GKREB2/ok` (see README.md);
only `main.dol: OK` counts.
