---
name: kero-register-tiebreak
description: Use when a Kero decomp function is "logic correct, only register allocation/instruction scheduling differs" from retail - a catalogue of confirmed techniques to close these MWCC -O4 tie-breaks, tried roughly in order, before ever calling one permanently unfixable.
---

# Register/codegen tie-break playbook (Kero decomp)

**Meta-rule: never accept a register/codegen tie-break as permanent without
exhausting these levers AND a real permuter run** (see
`kero-permuter-workflow`). Try roughly in the order below (cheapest/most
general first); some cases need TWO independent fixes stacked.

**Meta-rule 2: never accept a mismatched/inconsistent `extern` signature
across call sites as "technical debt."** Re-verify from fresh ground-truth
disassembly (callee's real body AND the caller's real register setup)
before writing it off. "Callee called with fewer/zero args than its real
body implies" is very often a genuine dead pass-through parameter the
caller should also declare and forward explicitly (reproduces identical
bytes - a pass-through costs zero instructions when the value's already in
the right register). When two interpretations compile identically, prefer
the portable one.

**Meta-rule 3: a codegen-SHAPE fix is evidence of retail's real type, not
just a byte-match trick.** When "instruction form differs" gets fixed by
writing more strongly-typed C (a struct-array subscript instead of raw
pointer arithmetic, a real bitfield instead of mask/or), that's proof
retail's own source used that real type - MWCC's optimizer picks different
instructions based on declared types, not the resulting address. Once
found, grep for every OTHER accessor of the same base pointer/global and
consolidate onto the real shared type in the same pass.

## Declaration-order and scope levers

- **Retyping a pointer to a real struct type via an added internal
  local (`RealType *x = (RealType *) arg;`) can regress register
  allocation even when a plain rename/no-op cast wouldn't.** If a
  parameter arrives as `void *` (or another loosely-typed pointer) and
  you want its real struct type for field access, first try declaring
  the PARAMETER ITSELF with the real type (`void
  Fn(RealType *arg)`/updating the `.h` prototype to match) instead of
  keeping the parameter's original type and adding an internal
  cast-local. An added local gives MWCC's allocator one more distinct
  value to place, which can flip which callee-saved register two
  competing locals (e.g. this pointer vs. another one derived from a
  call return) land in relative to retail - confirmed on a real 2-local
  function where retail keeps arg1 in r30/arg2 in r31, and an added
  cast-local swapped them (one extra `mr`), while retyping the
  parameter directly reproduced retail's exact assignment.
- **Local declaration order controls stack-slot/register assignment,
  independent of statement/fill order.** For 2+ struct/Vec locals passed
  by-pointer to the same call, MWCC assigns each a stack slot by
  DECLARATION order, separate from FILL order - fix declaration order
  FIRST (confirm via the `addi rN,r1,0xXX` setup instructions), THEN check
  independently whether fill-statement order also needs to move. Fixing
  only one, or in the wrong order, can regress further.
- **Block-scope a local to its true live-range block, not function-top.**
  A loop counter or local only ever live inside one `if`/loop body is a
  candidate to move its declaration into that block, even against the
  codebase's usual top-of-function style. Try after exhaustive
  statement-order search has plateaued.
- **A local's exact typedef can change register assignment at identical
  size/semantics.** `s32` vs plain `int` (both 4-byte signed) can get a
  different saved register. Try swapping the exact typedef before
  concluding unfixable - not a guarantee (one 131-instruction case ran
  11,000+ permuter iterations with this symptom and never closed).
- **Linkage (`static` vs non-static/extern) is a real codegen-shape lever,
  not a free/cosmetic choice - CodeWarrior only aggressively inlines a
  `static` function when it has exactly one call site.** A helper shared by
  2+ call sites in the same TU can get a real out-of-line copy where a
  single-call-site version would be fully inlined, or vice versa. This can
  move a NonMatching function's shape closer to retail OR further away -
  treat a linkage change as a real experiment, verified per function via
  `kero-verification-discipline`'s method (fresh `src/` recompile vs `obj/`,
  `raw_bytes_match`'s unpacked tuple), not something assumed safe either
  way. Confirm via `nm` symbol sizes directly rather than trusting
  `report.json` alone - a stale report step can otherwise look unchanged.

## Statement-order and computation-order levers

- **A commutative AND/OR/multiply (`fmuls`) operand-order tie-break is
  NOT fixed by swapping the C-level expression's left/right operand
  order** - MWCC canonicalizes commutative op operand order by its own
  rule, regardless of source order (confirmed for both bitwise ops and
  float multiply). What works: changing the RELATIVE COMPUTATION order -
  compute one operand as its OWN named local, declared/assigned as a
  separate statement BEFORE the full expression that uses it, instead of
  inlining that operand's whole sub-expression directly into the larger
  one (direction matters, try both operands). Real case: `a * b * c`
  where `b` was a pooled float constant - inlining `(constB * fieldB) *
  c` kept the wrong operand order even after naming the constant, but
  `f32 tmp = constB * fieldB; ... tmp * c` (computed 1-2 statements
  earlier, not inline) reproduced retail's order.
- **A named temp for a call's return value can force an extra `mr`
  register round-trip at the very next call site.** `s32 x = Fn(...);
  Fn2(a, x);` can compile with an extra shuffle retail doesn't have;
  inlining the first call directly as the second's argument
  (`Fn2(a, Fn(...))`, no named local) can free the allocator.
- **Positive-condition nesting removes a needless `cror` combine.**
  `if (cond) continue;`/`if (cond) return X;` at a loop top, when `cond` is
  a float comparison or compound `A && B`, often compiles with an extra
  combine retail's direct branch doesn't have. Restructure into
  `if (!cond) { ...rest... }` (nesting the surviving logic positively
  instead of early-exiting on the negation).
- **Single trailing return, not multiple early `return SAMEVALUE;`.**
  Retail -O4 funnels every early-out to ONE shared return-value-set+
  epilogue-jump. **The result variable's assignment location matters**:
  initializing it at its DECLARATION (`T *result = NULL;` up top, then
  overwriting it in the success path) can let MWCC collapse the failure
  branch into an inline conditional-return (`bgelr`/`beqlr`) instead of a
  real branch to the shared tail - assign the fallback value in an
  explicit `else` branch instead (declare uninitialized, set it in both
  arms) to force the real shared-tail shape. Confirmed on `fn_8012C390`:
  top-declared `= NULL` was WORSE than the original two-early-returns
  form (15->20 diffs); moving the same `NULL` assignment into an `else`
  branch reached TRUE 100%.
- **Don't cache a nested pointer/scalar field in a local "for cleanliness"
  - retail often re-reads it fresh before every use.** The tell in a diff:
  source shows one load reused vs. disasm showing the identical `lwz`
  repeated before each use. Try "never cache, always inline the full
  dereference chain" first on a suspiciously-close 95-99% match. The
  OPPOSITE also happens for plain scalar GLOBALS (not struct fields through
  a pointer) - sometimes retail DOES cache a global into a local. No
  shortcut for which applies; diff both ways. This doesn't contradict
  hoisting a function's OWN expensive base-address computation (a single
  `lis/addi` repeated ~40x across a large function) into one entry-time
  local - different scale/repetition situation.
- **Two separate scalar field-to-field assignments can compile as an
  interleaved load-store-load-store where retail loads both words first
  then stores both.** Declaration/temp-order permutation alone won't fix
  this. What works: a genuine struct-copy via ONE named struct typedef
  (an anonymous `struct{...}` at each cast site is rejected as "illegal
  implicit conversion" - must be one reused named type) and
  `*(PairType*)&dst->a = *(PairType*)src;` to force a block-move.

## Anonymous-vs-named pooled constant relocation gap - ALWAYS FIX, never accept

A bare float/double literal that retail loads from a REAL named
`.sdata`/`.sdata2` symbol compiles to an unlinked anonymous MWCC pool label
(`@11`) at the exact same instruction position - a real, closeable
relocation-name mismatch, not a residual to accept. Fix: declare
`extern const <type> <realDescriptiveName>;` mapped to the real address in
`symbols.txt`, reference that name instead of the literal - closes the gap
with ZERO byte/instruction change in the overwhelming majority of cases.

**ALWAYS use `const` - never a bare `extern <type> lbl_XXXXXXXX;`.** A
non-`const` extern can genuinely reschedule the load and produce a false
"this is strictly worse, must keep the literal" result. `const` has never
been observed to cause a regression in this project, only ever to fix one -
every pooled read-only constant gets `extern const`, full stop.

**How to spot a live case**: `rawdiff`/`raw_bytes_match` reports
`relocation differs: target=[('lbl_ADDRESS', ...)] base=[('@N', ...)]` (or
vice versa) on a word that's otherwise byte-identical. Look up the address
in `symbols.txt`, give it a real descriptive name, declare
`extern const <type> <name>;`. To find candidates project-wide: run
`python tools/scan_pool_constants.py` - reruns `rawdiff` across
`report.json`'s near-match functions, ranks by anonymous-`@N` relocation
gap count. Only works for a standalone scalar constant referenced directly
- a multi-element local array initializer is a harder, generally-not-worth-
chasing case (tried twice, both regressed or didn't reproduce the real
shape).

**A double-sized (8-byte) relocation hit is frequently MWCC's own
compiler-synthesized int-to-double magic bias constant**
(`0x4330000000000000`/`0x4330000080000000`, auto-generated by a
`(f32)(s32/u32)` cast) - not a real fixable constant, no C-level literal
exists to attach `extern const` to. Always read the FULL 8 bytes (not just
the first 4 as a float) before judging a double-sized hit.

## Structural levers

- **A quantized (non-zero GQR type) `psq_l`/`psq_st` pair for an s16
  fixed-point decode is hand-transcribable, same as any other `ps_*`
  asm block - don't assume "no precedent" means "not worth trying."**
  Every early example in this project used a plain `qr0` (type 0, no
  quantization/scale) load/store, which can make a genuinely
  quantized one (e.g. GQR7 configured for signed-16-bit, scale 10 -
  the hardware doing an integer fixed-point decode AND the 2^-N scale
  in the load itself) look unprecedented. It isn't: the syntax is
  identical, just with a real non-zero GQR index as the last operand
  (`psq_l fD, offset(rA), WD, 7` - a plain numeric literal, NOT a named
  `qr7` register, confirmed via `game/ActorEventHandlerCluster_8002772C.c`'s
  own landed GQR2 example, `OpAllocTaskAndApplySpawnTemplateInlineQuantized1`).
  Set the real GQR value via `mtspr GQRn, <register holding the exact
  retail immediate>` first (register-local pattern: `register s32 gqrN =
  0x0A070A07;` matching the exact value from disasm). Confirmed via
  `game/MaybeCacheAnimChannelOrigin.c` (GQR7/type-7/scale-10, previously
  3 separate scalar magic-constant int-to-float conversions replaced
  with the real 2-wide+1-wide `psq_l`/`psq_st` pair) - closed that
  specific tail block to byte-for-byte identical with zero remaining
  diffs in it.
- **Before reaching for `offsetof` at all: check whether the gap is
  actually a MISSED NESTED TYPE, not a codegen tie-break.** If closing
  a residual would require `offsetof(TypeA, fieldB) - fixedConst`
  (subtracting/reconciling 2 different reference points within one
  struct) to make a raw sub-pointer line up, that composition is itself
  the tell: the sub-region at `fixedConst` is almost certainly its OWN
  real, separate struct type embedded in `TypeA`, not raw arithmetic on
  `TypeA` directly. Model it as that real nested type instead (a plain
  `TypeB *sub = (TypeB *)((u8*)base + fixedConst);` then ordinary
  `sub->fieldB` access) - this is usually BOTH more idiomatic AND
  byte-exact, no offsetof needed at all. Confirmed case: `fn_8008787C.c`
  (Kero project) - first attempt used exactly this offsetof-minus-const
  composition; the real fix was recognizing `extraData+0x10` as its own
  separate `ActorType8Kind1DData` type, not an offset into the outer
  struct. **Only once that's genuinely ruled out** (the walking pointer
  provably starts at the SAME struct's own base with no dereference in
  between - confirm directly from disasm, don't assume) does a real
  `offsetof` use become appropriate, and even then only as a last
  resort for a loop scanning consecutive same-typed fields, after plain
  `p = base->field` (and the usual declaration/statement-order levers)
  have genuinely been tried and still diverge: `p = (u8*)base; ...;
  *(T*)(p + offsetof(Type, field))` - naming ONE real field's offset
  directly, never composed/subtracted. Real struct-member access
  (`base->field`) computes the offset ONCE at the pointer's own
  initialization; retail can instead defer it to EVERY load inside the
  loop (`p = base` with no offset added, then `lwz reg, OFFSET(p)` each
  iteration) - a real, occasional -O4 choice, not something to reach
  for by default. Use the real MSL header (`include/stddef.h` if not
  already present) rather than a bare magic-number cast. Don't conclude
  a gap like this is "impossible via legal C" just because 1-2 forms
  failed - retail's own binary is direct proof some real, plain C
  source produced the shape; the burden is to find the right
  expression, not to declare defeat - but also don't assume the
  compiler "helpfully" rerolled unrolled code into the loop you see:
  tested that theory once (rewrote a confirmed loop as 5 unrolled
  `if`s) and it failed decisively (312 bytes vs retail's real 208) -
  MWCC does not appear to synthesize loops from repeated code, so a
  loop-shaped retail disasm means loop-shaped retail source, full stop.
  Confirmed offsetof use on 3 sibling functions in one pass
  (`fn_8013AFD4`/`fn_8013B24C`/`fn_8013B0A4`, Kero project, walking
  pointer confirmed at the object's own base) - one of the three also
  needed a declaration-order fix on top (`i` before the pointer locals)
  for a second, independent register tie-break stacked on the same loop.
- **Factor a repeated `(T*)base + offset` cast into a `static inline`
  helper when a wholesale register swap between 2+ locals resists every
  ordering fix.** Even with `-inline auto`, MWCC's front-end treats a real
  (even trivially-inlined) call boundary differently for register-coloring
  than repeated identical inline expressions.
- **The counted-array-allocator wrapper trick**: wrapping a single-call
  allocator in a trivial `static inline` same-TU forwarder and calling THAT
  instead can close an r30/r31-style tie-break across many sibling
  functions in one pass. Watch the wrapper's declared return type when the
  caller's local is a narrower pointer type - mismatching it inserts a real
  extra `mr`.
- **Changing a function's DECLARED RETURN TYPE (even with no actual
  `return` statement) can close a residual** - return type is part of the
  ABI contract and affects scratch-register assignment even when nothing
  sets r3 on exit.
- **A 16-byte-aligned local matrix/array is often load-bearing, not
  decorative.** Several functions need `__attribute__((aligned(16)))` on a
  local (typically a 4x4/4x3 matrix) to reproduce retail's DYNAMIC
  stack-realignment prologue (`clrlwi`/`subfic`/`stwux`) instead of a plain
  `stwu` frame - if a function's very FIRST instructions differ (prologue
  shape/frame size), try this before chasing anything else.
- **`mtctr`/`bdnz` (counted loop) requires a compile-time LITERAL loop
  bound**, not just a hoisted never-modified local. `for(i=0;i<6;i++)` with
  a literal gets `mtctr`; a trip count read from memory into a variable
  never does, regardless of hoisting.
- **Before accepting "retail spills X into a callee-saved register, ours
  reloads fresh" (or the reverse) - independently re-derive which side
  actually does the spilling from raw disasm before trying any lever.** The
  fix (and whether one's even needed) is opposite depending on which
  direction is true - don't inherit an earlier pass's framing uncritically.
- **`switch` vs chained `if/else if` produce genuinely different branch
  shapes** even when logically identical - a real `switch` can lower to an
  ordered range-check chain while `if/else if` lowers to sequential
  equality tests. If retail shows `bge`-style range comparisons for what
  looks like a small enum dispatch, write a real `switch`.
- **A standalone early-return `if` sitting right before a switch, whose
  condition is actually one of the switch's own dispatch values, should
  be folded INTO the switch as a real case - not kept as a separate
  check.** Keeping both produces a genuine duplicate compare (the switch's
  own compare-chain still tests that value even though the preceding `if`
  already excluded it) and regresses the match. Once folded in, PUT AN
  EMPTY-BODY CASE (`break;`/`return;`, no assignment) LAST in the switch,
  not first or in the middle - MWCC can leave dead trailing code (an extra
  `blr`/no-op) for an empty case that isn't the final one, since it still
  allocates real code space for a body block nothing branches into once
  the earlier compare already short-circuited it. Confirmed on
  `MaybeAdvanceViewportTextScrollStatus`: kept-separate-if = 13 diffs,
  folded-in-but-not-last = 5 diffs (one dead `blr`), folded-in-and-last =
  TRUE 100%. `break` and `return` are interchangeable for that last case
  when nothing follows the switch either way - prefer `break` as the
  more idiomatic "do nothing" spelling.
- **Bit-clear as `&= ~(1<<n)`, not a precomputed literal mask** - letting
  MWCC choose `rlwinm` from the shifted-NOT form matches retail more often.
- **Struct-by-value passed as one inline expression avoids an extra stack
  copy** - `Fn(*(StructType*)&someExternWord)` with no named local of that
  type, at the cost of per-word symbol-name precision if the struct spans
  2 separate globals.

## Negative result worth knowing

Loop-invariant hoisting that disasm CLEARLY shows retail does can still
make a match WORSE, not better, on a big register-pressure-heavy nested
loop - confirming retail's disasm shape doesn't guarantee reproducing the
hoist in C reproduces the rest of retail's register allocation. Revert fast
if a "confirmed correct" structural change regresses the diff count rather
than stacking further changes on a worse baseline.

## Where to look for more

Wider catalogue of 85-99%-partial diff-fixing patterns (signed/unsigned
compare mnemonic choice, dead-first-register K&R shape, argument-load
scheduling order, string/constant-pool position drift): see
`kero_sweep_based_matching_session` memory. Ground-truth tooling bugs to
watch for while chasing any of the above: see
`kero_raw_bytes_match_two_bugs_fixed` memory if a "relocation differs" diff
shows up on a function `report.json` says is already 100%.
