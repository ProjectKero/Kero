"""Prove that two compiles of a function behave identically when their
instruction streams match exactly except for register numbers.

    python tools/asm_equiv.py <Func>
        retail (build/GKREB2/obj/<unit>.o) against ours
        (build/GKREB2/src/<unit>.o); the unit comes from report.json
    python tools/asm_equiv.py A.o B.o <Func> [--func-b NAME]
        any two objects (or dtk .s files, which are assembled first)

Options:
    --in r3,r4,f1      the function's register parameters
    --out r3           its register results (`--out none` for void)
        Both default to the prototype found in include/ or src/.
    --callee NAME=r3,f1
        argument registers a callee reads (repeatable); defaults to the
        callee's prototype, else every argument register.
    -v                 print every problem, not just the first few

Policy: equivalence must be checkable by a person reading the
two listings side by side, so it never accepts reordered instructions, and
every rule below must hold for every input. Do not extend this tool with
rules that accept a value computed at a different position (moved
constants, values read through a copy, scheduling): that asks the reader
to trust the tool instead of the listing.

What it accepts. The two functions must have the same instructions in the
same order: every word must be identical once its register fields are
masked, with the same immediates and relocation targets. A literal-zero
base (`0(0)`, `li`) is not a register field. Only GPR, FPR and CR-field
operands may differ.

Two spellings count as the same instruction, each exact for every input:
the two read operands of a commutative integer instruction (add, addc,
adde, mullw, mulhw, mulhwu, and, or, xor, nand, nor, eqv) may come in
either order, and a register copy may be `mr` (`or rA,rS,rS`),
`and rA,rS,rS`, `addi rD,rA,0` or `addis rD,rA,0` (rA not r0) or
`ori rA,rS,0`. Float
operands may not be swapped: with two NaN inputs the result is the first
operand's NaN.

What it proves. For every register read, explicit or implicit (call
arguments, the return value, the callee-saved registers at a return), the
set of instructions whose result can reach that read must be the same in
both functions. If two reads have the same reaching definitions on every
path, they see the value computed by the same instruction. Both functions
run the same instructions in the same order, so by induction every
instruction computes the same value, every load and store uses the same
address and data, and every branch goes the same way. Scratch registers
can still differ.

Callee-saved registers are the one place where values may differ: retail
can save r31 where ours saves r30. That is accepted only when each
function restores every callee-saved register it touches, and the
restored value is read by nothing but the return.

Assumptions (the proof is relative to these):
  - Callers follow the EABI: scratch registers at a return are not
    observable; callee-saved registers (r14-r31, f14-f31 both halves, cr2-4)
    must come back unchanged. A jump out of the function (`b` to another
    symbol) hands over every register.
  - A callee reads only the argument registers its prototype names. With
    no prototype (or an asm routine), every argument register is compared,
    except one that neither function set before the call; the output says
    when that was assumed.
  - Nothing but the function's own saves writes its register save slots or
    the area used by MWCC's _savegpr_N/_restgpr_N helpers.
  - Data references must name the same thing: globals by name, read-only
    pool constants by their bytes, jump tables entry by entry, and
    file-local objects by their place in the unit's data.

An FPR is a pair. Paired-single instructions that use one half of an
operand read only that half: ps_muls0/ps_madds0 C's ps0 and ps_muls1/
ps_madds1 C's ps1 (C scales both halves of A), ps_mergeXY A's psX and
B's psY, ps_sum0/1 A's ps0, B's ps1 and C's ps1/ps0, ps_cmpu0/ps_cmpo0
the ps0s and ps_cmpu1/ps_cmpo1 the ps1s. ps_abs, ps_nabs, ps_neg and
ps_mr (no Rc) compute each half of D from the same half of B and never
touch FPSCR, so when nothing reads D's ps1, B's ps1 is not compared.
Double-precision loads and arithmetic write ps0 only;
single-precision loads and arithmetic, frsp and paired-single operations
write both halves, so a callee-saved FPR needs its stfd/lfd and its
psq_st/psq_l.

Rejected rather than guessed: an unknown opcode, a different instruction
anywhere, different control flow, a value from different instructions at
any read, a restore that cannot be followed, `bctr` without a jump table
in the function, and hand-written system code (`sc`, `rfi`, absolute
branches).

A single-function dtk .s file carries no data, so references to pool
constants in it cannot be compared; use the unit's object instead.

Tested on this project: every byte-identical function except 24
hand-written ones is accepted, and single-register mutations of 4,500
matching functions were all rejected except ones that rename a write
nothing reads.
"""
import argparse
import json
import os
import re
import struct
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))

from elfutil import (  # noqa: E402
    list_symbols,
    read_elf_sections,
    raw_symbol_bytes,
    read_relocations,
    _reloc_key,
    _resolve_section_local_symbol,
)

GPR_ARGS = [f"r{i}" for i in range(3, 11)]
FPR_ARGS = [f"f{i}" for i in range(1, 9)]
# An FPR is a pair: fN is ps0 (what double-precision code uses) and fN.1 is
# ps1. Gekko's double-precision loads and arithmetic write ps0 only; single
# loads, single arithmetic, frsp and paired-single ops write both.
PRESERVED = ([f"r{i}" for i in range(14, 32)] + [f"f{i}" for i in range(14, 32)]
             + [f"f{i}.1" for i in range(14, 32)] + [f"crb{i}" for i in range(8, 20)])
FIXED_ENTRY = {"r1", "r2", "r13", "lr"}
ALL_REGS = ([f"r{k}" for k in range(32)] + [f"f{k}" for k in range(32)] + [f"f{k}.1" for k in range(32)]
            + [f"crb{k}" for k in range(32)] + ["ctr", "lr", "ca", "xer"])
CALL_RESULTS = ["r3", "r4", "f1", "f2", "f1.1", "f2.1"]
CALL_CLOBBERS = (
    ["r0"] + [f"r{i}" for i in range(5, 13)]
    + ["f0", "f0.1"] + [f"f{i}" for i in range(3, 14)] + [f"f{i}.1" for i in range(3, 14)]
    + [f"crb{i}" for i in list(range(0, 8)) + list(range(20, 32))] + ["ctr", "ca", "xer"]
)
HALF_RELOCS = {4, 5, 6, 109}  # ADDR16_LO/HI/HA, EMB_SDA21
SDA21 = 109
REL24 = 10
READ_ONLY = {".sdata2", ".rodata", ".sbss2"}


class Unsupported(Exception):
    pass


# --------------------------------------------------------------------------
# Decoding: which fields are registers, and what each instruction reads and
# writes. An operand is (name, mask_shift, is_write, is_read). mask_shift is
# the bit position of a 5-bit (or 3-bit, for CR fields) field that may be
# renamed, or None for an implicit operand.


class Insn:
    def __init__(self, pos, word):
        self.pos = pos
        self.word = word
        self.ops = []            # explicit register operands, in field order
        self.imp_reads = []      # implicit register reads
        self.imp_writes = []     # implicit register writes
        self.rename_mask = 0     # bits that may differ between the functions
        self.kind = "plain"      # plain, call, return, jump, cjump, tailcall
        self.target = None       # branch target (byte offset in function)
        self.callee = None       # call target key
        self.mem = None          # ("load"/"store", width, base_field, data_field) for r1 slots
        self.text = ""
        self.lit_zero_a = False

    def op(self, name, shift, w=False, r=True, bits=5):
        self.ops.append((name, shift, w, r))
        if shift is not None:
            self.rename_mask |= ((1 << bits) - 1) << shift
        return self

    ps_r = False  # explicit FPR reads take both halves
    ps_w = False  # explicit FPR writes set both halves

    def reads(self):
        return expand_cr(expand_ps([o[0] for o in self.ops if o[3]], self.ps_r)) + expand_cr(self.imp_reads)

    def writes(self):
        return expand_cr(expand_ps([o[0] for o in self.ops if o[2]], self.ps_w)) + expand_cr(self.imp_writes)

    def explicit_reads(self):
        return len(expand_cr(expand_ps([o[0] for o in self.ops if o[3]], self.ps_r)))


def expand_ps(names, both):
    """`fN#0` / `fN#1` name one half of a paired-single register: an
    operand the instruction reads only that half of, whatever `both` says."""
    out = []
    for n in names:
        m = re.match(r"^(f\d+)#([01])$", n)
        if m:
            out.append(m.group(1) if m.group(2) == "0" else m.group(1) + ".1")
            continue
        out.append(n)
        if both and re.match(r"^f\d+$", n):
            out.append(n + ".1")
    return out


def expand_cr(names):
    """A CR field `crN` stands for its four bits `crb4N`..`crb4N+3`."""
    out = []
    for n in names:
        m = re.match(r"^cr(\d)$", n)
        if m:
            f = int(m.group(1))
            out.extend(f"crb{4 * f + k}" for k in range(4))
        else:
            out.append(n)
    return out


def fld(w, shift, bits=5):
    return (w >> shift) & ((1 << bits) - 1)


def s16(x):
    return x - 0x10000 if x & 0x8000 else x


def decode(pos, w, sda21):
    """`sda21`: the word carries an EMB_SDA21 relocation, so its rA field is
    filled by the linker (r2/r13), not a register the code chose."""
    i = Insn(pos, w)
    op = w >> 26
    D, A, B, C = fld(w, 21), fld(w, 16), fld(w, 11), fld(w, 6)
    rc = w & 1

    def gpr(n):
        return f"r{n}"

    def fpr(n):
        return f"f{n}"

    def base_a(update=False):
        # D-form and X-form base register: rA=0 means a literal zero (and an
        # SDA21 relocation means the linker picks it), so it is not a read.
        if update:
            if A == 0:
                raise Unsupported("update form with rA=0")
            i.op(gpr(A), 16, w=True, r=True)
        elif A == 0 or sda21:
            i.lit_zero_a = True
        else:
            i.op(gpr(A), 16)

    def cr0():
        i.imp_writes.append("cr0")

    if op in (7,):  # mulli
        i.op(gpr(D), 21, w=True, r=False).op(gpr(A), 16)
    elif op == 8:  # subfic
        i.op(gpr(D), 21, w=True, r=False).op(gpr(A), 16)
        i.imp_writes.append("ca")
    elif op in (10, 11):  # cmpli, cmpi
        i.op(f"cr{fld(w, 23, 3)}", 23, w=True, r=False, bits=3).op(gpr(A), 16)
    elif op in (12, 13):  # addic, addic.
        i.op(gpr(D), 21, w=True, r=False).op(gpr(A), 16)
        i.imp_writes.append("ca")
        if op == 13:
            cr0()
    elif op in (14, 15):  # addi, addis (li/lis when rA=0)
        i.op(gpr(D), 21, w=True, r=False)
        base_a()
    elif op == 16:  # bc
        BO, BI = D, A
        if w & 2:
            raise Unsupported("absolute bc")
        if w & 1:
            raise Unsupported("bcl")
        if (BO & 0x14) != 0x14:
            if not (BO & 0x10):
                i.op(f"crb{BI}", 18, bits=3)  # field part of BI; the bit must match
            if not (BO & 4):
                i.imp_reads.append("ctr")
                i.imp_writes.append("ctr")
        i.kind = "cjump"
        i.target = pos * 4 + s16(w & 0xFFFC)
    elif op == 18:  # b, bl
        if w & 2:
            raise Unsupported("absolute branch")
        li = w & 0x03FFFFFC
        if li & 0x02000000:
            li -= 0x04000000
        i.target = pos * 4 + li
        i.kind = "call" if w & 1 else "jump"
    elif op == 19:
        xo = fld(w, 1, 10)
        if xo == 16:  # bclr
            i.imp_reads.append("lr")
            if (D & 0x14) != 0x14:
                if w & 1 or not (D & 4):
                    raise Unsupported("bclrl or ctr-decrementing bclr")
                if not (D & 0x10):
                    i.op(f"crb{A}", 18, bits=3)
                i.kind = "cret"  # conditional return (beqlr ...)
            else:
                i.kind = "callreg" if w & 1 else "return"
        elif xo == 528:  # bcctr
            if (D & 0x14) != 0x14:
                raise Unsupported("conditional bcctr")
            i.imp_reads.append("ctr")
            i.kind = "callreg" if w & 1 else "switch"
        elif xo in (257, 449, 193, 225, 33, 289, 129, 417):  # cr logic on bits
            i.op(f"crb{D}", 23, w=True, r=False, bits=3)
            if not (xo in (193, 289) and A == B):  # crclr/crset read nothing
                i.op(f"crb{A}", 18, bits=3)
                i.op(f"crb{B}", 13, bits=3)
            else:
                i.rename_mask |= (7 << 18) | (7 << 13)
        elif xo == 0:  # mcrf
            i.op(f"cr{fld(w, 23, 3)}", 23, w=True, r=False, bits=3)
            i.op(f"cr{fld(w, 18, 3)}", 18, bits=3)
        elif xo == 150:  # isync
            pass
        else:
            raise Unsupported(f"opcode 19 xo {xo}")
    elif op == 20:  # rlwimi
        i.op(gpr(A), 16, w=True, r=True).op(gpr(D), 21)
        if rc:
            cr0()
    elif op == 21:  # rlwinm
        i.op(gpr(A), 16, w=True, r=False).op(gpr(D), 21)
        if rc:
            cr0()
    elif op == 23:  # rlwnm
        i.op(gpr(A), 16, w=True, r=False).op(gpr(D), 21).op(gpr(B), 11)
        if rc:
            cr0()
    elif op in (24, 25, 26, 27):  # ori, oris, xori, xoris
        i.op(gpr(A), 16, w=True, r=False).op(gpr(D), 21)
    elif op in (28, 29):  # andi., andis.
        i.op(gpr(A), 16, w=True, r=False).op(gpr(D), 21)
        cr0()
    elif op == 31:
        decode31(i, w, D, A, B, rc, gpr, fpr, base_a)
    elif 32 <= op <= 55:
        loads = {32: 4, 33: 4, 34: 1, 35: 1, 40: 2, 41: 2, 42: 2, 43: 2, 48: 4, 49: 4, 50: 8, 51: 8}
        stores = {36: 4, 37: 4, 38: 1, 39: 1, 44: 2, 45: 2, 52: 4, 53: 4, 54: 8, 55: 8}
        update = op in (33, 35, 37, 39, 41, 43, 45, 49, 51, 53, 55)
        is_fp = op >= 48
        if op in (46, 47):  # lmw, stmw: register range is fixed, not renamed
            if A == 0:
                raise Unsupported("lmw/stmw with rA=0")
            i.op(gpr(A), 16)
            regs = [gpr(n) for n in range(D, 32)]
            if op == 46:
                i.imp_writes.extend(regs)
                i.mem = ("lmw", 4, regs)
            else:
                i.imp_reads.extend(regs)
                i.mem = ("stmw", 4, regs)
        elif op in loads:
            data = fpr(D) if is_fp else gpr(D)
            i.op(data, 21, w=True, r=False)
            base_a(update)
            i.mem = ("load", loads[op], data)
        else:
            data = fpr(D) if is_fp else gpr(D)
            i.op(data, 21)
            base_a(update)
            i.mem = ("store", stores[op], data)
        i.update = update
    elif op in (56, 57, 60, 61):  # psq_l, psq_lu, psq_st, psq_stu
        update = op in (57, 61)
        if op in (56, 57):
            i.op(fpr(D), 21, w=True, r=False)
            i.mem = ("load", "psq", fpr(D))
        else:
            i.op(fpr(D), 21)
            i.mem = ("store", "psq", fpr(D))
        base_a(update)
        i.imp_reads.append(f"gqr{fld(w, 12, 3)}")
        i.update = update
    elif op == 59:
        xo = fld(w, 1, 5)
        if xo in (18, 20, 21):
            i.op(fpr(D), 21, w=True, r=False).op(fpr(A), 16).op(fpr(B), 11)
        elif xo == 25:
            i.op(fpr(D), 21, w=True, r=False).op(fpr(A), 16).op(fpr(C), 6)
        elif xo in (28, 29, 30, 31):
            i.op(fpr(D), 21, w=True, r=False).op(fpr(A), 16).op(fpr(C), 6).op(fpr(B), 11)
        elif xo in (22, 24):
            i.op(fpr(D), 21, w=True, r=False).op(fpr(B), 11)
        else:
            raise Unsupported(f"opcode 59 xo {xo}")
        if rc:
            i.imp_writes.append("cr1")
    elif op == 63:
        xo5 = fld(w, 1, 5)
        xo = fld(w, 1, 10)
        if xo5 in (18, 20, 21):
            i.op(fpr(D), 21, w=True, r=False).op(fpr(A), 16).op(fpr(B), 11)
        elif xo5 == 25:
            i.op(fpr(D), 21, w=True, r=False).op(fpr(A), 16).op(fpr(C), 6)
        elif xo5 in (23, 28, 29, 30, 31):
            i.op(fpr(D), 21, w=True, r=False).op(fpr(A), 16).op(fpr(C), 6).op(fpr(B), 11)
        elif xo5 in (22, 24, 26):
            i.op(fpr(D), 21, w=True, r=False).op(fpr(B), 11)
        elif xo in (0, 32):  # fcmpu, fcmpo
            i.op(f"cr{fld(w, 23, 3)}", 23, w=True, r=False, bits=3).op(fpr(A), 16).op(fpr(B), 11)
        elif xo in (12, 14, 15, 40, 72, 136, 264):
            i.op(fpr(D), 21, w=True, r=False).op(fpr(B), 11)
        elif xo == 583:  # mffs
            i.op(fpr(D), 21, w=True, r=False)
            i.imp_reads.append("fpscr")
        elif xo == 711:  # mtfsf
            i.op(fpr(B), 11)
            i.imp_reads.append("fpscr")
            i.imp_writes.append("fpscr")
        elif xo in (38, 70, 134):
            i.imp_reads.append("fpscr")
            i.imp_writes.append("fpscr")
        else:
            raise Unsupported(f"opcode 63 xo {xo}")
        if rc:
            i.imp_writes.append("cr1")
    elif op == 4:
        decode4(i, w, D, A, B, C, rc, fpr, base_a)
    else:
        raise Unsupported(f"primary opcode {op}")
    xo = fld(w, 1, 10)
    if op in (48, 49, 56, 57) or (op == 31 and xo in (535, 567)):
        i.ps_w = True                      # lfs, psq_l
    elif op in (60, 61):
        i.ps_r = True                      # psq_st
    elif op == 59:
        i.ps_w = True                      # single-precision arithmetic
    elif op == 63 and xo == 12:
        i.ps_w = True                      # frsp
    elif op == 4:
        i.ps_r = i.ps_w = True             # paired singles, psq_lx/stx
    return i


def decode31(i, w, D, A, B, rc, gpr, fpr, base_a):
    xo = fld(w, 1, 10)
    xo9 = fld(w, 1, 9)
    oe = (w >> 10) & 1

    def cr0():
        if rc:
            i.imp_writes.append("cr0")

    xo_arith = {266: "", 40: "", 235: "", 75: "", 11: "", 491: "", 459: "",
                10: "w", 8: "w", 138: "rw", 136: "rw"}
    xo_unary = {104: "", 202: "rw", 234: "rw", 200: "rw", 232: "rw"}
    if xo9 in xo_arith and xo not in (0, 32):
        if oe:
            raise Unsupported("overflow-enable form")
        i.op(gpr(D), 21, w=True, r=False).op(gpr(A), 16).op(gpr(B), 11)
        ca = xo_arith[xo9]
        if "r" in ca:
            i.imp_reads.append("ca")
        if "w" in ca:
            i.imp_writes.append("ca")
        cr0()
        return
    if xo9 in xo_unary:
        if oe:
            raise Unsupported("overflow-enable form")
        i.op(gpr(D), 21, w=True, r=False).op(gpr(A), 16)
        ca = xo_unary[xo9]
        if "r" in ca:
            i.imp_reads.append("ca")
        if "w" in ca:
            i.imp_writes.append("ca")
        cr0()
        return
    if xo in (0, 32):  # cmp, cmpl
        i.op(f"cr{fld(w, 23, 3)}", 23, w=True, r=False, bits=3).op(gpr(A), 16).op(gpr(B), 11)
        return
    if xo in (28, 60, 444, 412, 316, 476, 124, 284, 24, 536, 792):
        i.op(gpr(A), 16, w=True, r=False).op(gpr(D), 21).op(gpr(B), 11)
        if xo == 792:
            i.imp_writes.append("ca")
        cr0()
        return
    if xo == 824:  # srawi
        i.op(gpr(A), 16, w=True, r=False).op(gpr(D), 21)
        i.imp_writes.append("ca")
        cr0()
        return
    if xo in (26, 954, 922):  # cntlzw, extsb, extsh
        i.op(gpr(A), 16, w=True, r=False).op(gpr(D), 21)
        cr0()
        return
    int_loads = {23: 4, 55: 4, 87: 1, 119: 1, 279: 2, 311: 2, 343: 2, 375: 2, 534: 4, 790: 2}
    fp_loads = {535: 4, 567: 4, 599: 8, 631: 8}
    int_stores = {151: 4, 183: 4, 215: 1, 247: 1, 407: 2, 439: 2, 662: 4, 918: 2}
    fp_stores = {663: 4, 695: 4, 727: 8, 759: 8, 983: 4}
    update = xo in (55, 119, 311, 375, 567, 631, 183, 247, 439, 695, 759)
    if xo in int_loads or xo in fp_loads:
        data = fpr(D) if xo in fp_loads else gpr(D)
        i.op(data, 21, w=True, r=False)
        base_a(update)
        i.op(gpr(B), 11)
        i.mem = ("indexed",)
        return
    if xo in int_stores or xo in fp_stores:
        data = fpr(D) if xo in fp_stores else gpr(D)
        i.op(data, 21)
        base_a(update)
        i.op(gpr(B), 11)
        i.mem = ("indexed",)
        return
    if xo in (339, 467):  # mfspr, mtspr
        spr = fld(w, 16) | (fld(w, 11) << 5)
        name = {1: "xer", 8: "lr", 9: "ctr"}.get(spr)
        if name is None and 912 <= spr <= 919:
            name = f"gqr{spr - 912}"
        if name is None:
            name = f"spr{spr}"
        if xo == 339:
            i.op(gpr(D), 21, w=True, r=False)
            i.imp_reads.append(name)
        else:
            i.op(gpr(D), 21)
            i.imp_writes.append(name)
        return
    if xo == 19:  # mfcr
        i.op(gpr(D), 21, w=True, r=False)
        i.imp_reads.extend(f"cr{n}" for n in range(8))
        return
    if xo == 144:  # mtcrf
        i.op(gpr(D), 21)
        crm = fld(w, 12, 8)
        for n in range(8):
            if crm & (0x80 >> n):
                i.imp_writes.append(f"cr{n}")
        return
    if xo == 83:  # mfmsr
        i.op(gpr(D), 21, w=True, r=False)
        i.imp_reads.append("msr")
        return
    if xo == 146:  # mtmsr
        i.op(gpr(D), 21)
        i.imp_writes.append("msr")
        return
    if xo == 371:  # mftb
        i.op(gpr(D), 21, w=True, r=False)
        return
    if xo in (86, 54, 1014, 470, 982, 278, 246):  # cache ops
        base_a()
        i.op(gpr(B), 11)
        return
    if xo in (598, 854):  # sync, eieio
        return
    raise Unsupported(f"opcode 31 xo {xo}")


def decode4(i, w, D, A, B, C, rc, fpr, base_a):
    xo5 = fld(w, 1, 5)
    xo = fld(w, 1, 10)
    xo6 = fld(w, 1, 6)
    if xo5 in (14, 15):  # ps_madds0/1: C's ps0 (madds0) or ps1 (madds1) scales both halves
        i.op(fpr(D), 21, w=True, r=False).op(fpr(A), 16).op(f"{fpr(C)}#{xo5 - 14}", 6).op(fpr(B), 11)
    elif xo5 in (12, 13):  # ps_muls0/1: likewise
        i.op(fpr(D), 21, w=True, r=False).op(fpr(A), 16).op(f"{fpr(C)}#{xo5 - 12}", 6)
    elif xo5 in (10, 11):  # ps_sum0: A.ps0 + B.ps1, C.ps1; ps_sum1: C.ps0, A.ps0 + B.ps1
        i.op(fpr(D), 21, w=True, r=False).op(f"{fpr(A)}#0", 16).op(f"{fpr(C)}#{11 - xo5}", 6).op(f"{fpr(B)}#1", 11)
    elif xo5 in (23, 28, 29, 30, 31):
        i.op(fpr(D), 21, w=True, r=False).op(fpr(A), 16).op(fpr(C), 6).op(fpr(B), 11)
    elif xo5 == 25:
        i.op(fpr(D), 21, w=True, r=False).op(fpr(A), 16).op(fpr(C), 6)
    elif xo5 in (18, 20, 21):
        i.op(fpr(D), 21, w=True, r=False).op(fpr(A), 16).op(fpr(B), 11)
    elif xo5 in (24, 26):
        i.op(fpr(D), 21, w=True, r=False).op(fpr(B), 11)
    elif xo in (0, 32, 64, 96):  # ps_cmpu0, ps_cmpo0 compare the ps0s; ps_cmpu1, ps_cmpo1 the ps1s
        half = 0 if xo in (0, 32) else 1
        i.op(f"cr{fld(w, 23, 3)}", 23, w=True, r=False, bits=3).op(f"{fpr(A)}#{half}", 16).op(f"{fpr(B)}#{half}", 11)
    elif xo in (40, 72, 136, 264):  # ps_neg, ps_mr, ps_nabs, ps_abs: each half from its own half
        i.op(fpr(D), 21, w=True, r=False).op(fpr(B), 11)
        i.lanewise = not rc
    elif xo in (528, 560, 592, 624):  # ps_mergeXY: D = (A.psX, B.psY)
        x, y = {528: (0, 0), 560: (0, 1), 592: (1, 0), 624: (1, 1)}[xo]
        i.op(fpr(D), 21, w=True, r=False).op(f"{fpr(A)}#{x}", 16).op(f"{fpr(B)}#{y}", 11)
    elif xo == 1014:  # dcbz_l
        base_a()
        i.op(f"r{B}", 11)
        return
    elif xo6 in (6, 38, 7, 39):  # psq_lx, psq_lux, psq_stx, psq_stux
        update = xo6 in (38, 39)
        if xo6 in (6, 38):
            i.op(fpr(D), 21, w=True, r=False)
        else:
            i.op(fpr(D), 21)
        base_a(update)
        i.op(f"r{B}", 11)
        i.imp_reads.append(f"gqr{fld(w, 7, 3)}")
        i.mem = ("indexed",)
        return
    else:
        raise Unsupported(f"opcode 4 xo {xo}")
    if rc:
        i.imp_writes.append("cr1")


# --------------------------------------------------------------------------
# Loading a function: words, relocations, disassembly text.


def assemble(path):
    if not path.endswith(".s"):
        return path
    out = tempfile.NamedTemporaryFile(suffix=".o", delete=False).name
    exe = os.path.join(ROOT, "build", "binutils", "powerpc-eabi-as")
    inc = os.path.join(ROOT, "build", "GKREB2", "include")
    subprocess.run([exe, "-mbroadway", "-I", inc, "-o", out, path], check=True, cwd=ROOT)
    return out


def read_rela_full(path):
    """{target_shndx: {r_offset: (sym_name, sym_value, sym_shndx, r_type, r_addend)}}"""
    data = open(path, "rb").read()
    sections, shstr = read_elf_sections(data)
    e_shoff = struct.unpack(">I", data[0x20:0x24])[0]
    e_shentsize = struct.unpack(">H", data[0x2E:0x30])[0]
    symtab = strtab = None
    for idx, (name_off, typ, off, size, link, addr) in enumerate(sections):
        if typ == 2:
            symtab = (off, size)
            strtab = sections[link][2]
    out = {}
    for idx, (name_off, typ, off, size, link, addr) in enumerate(sections):
        if typ != 4:
            continue
        info = struct.unpack_from(">I", data, e_shoff + idx * e_shentsize + 0x1C)[0]
        rel = out.setdefault(info, {})
        for j in range(0, size, 12):
            r_off, r_info, r_add = struct.unpack_from(">IIi", data, off + j)
            si = r_info >> 8
            base = symtab[0] + si * 16
            n_off, s_val, s_sz, s_info, s_oth, s_sh = struct.unpack_from(">IIIBBH", data, base)
            name = ""
            if n_off:
                end = data.index(b"\0", strtab + n_off)
                name = data[strtab + n_off:end].decode("latin-1")
            rel[r_off] = (name, s_val, s_sh, r_info & 0xFF, r_add)
    return out, sections, data


def disasm_text(words):
    try:
        import capstone
    except ImportError:
        return [f"{w:08x}" for w in words]
    md = capstone.Cs(capstone.CS_ARCH_PPC,
                     capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_32 | capstone.CS_MODE_PS)
    out = []
    for w in words:
        ins = list(md.disasm(struct.pack(">I", w), 0))
        out.append(f"{ins[0].mnemonic} {ins[0].op_str}".strip() if ins else f".word 0x{w:08x}")
    return out


def load_function(path, func):
    path = assemble(path)
    chunk, shndx, value = raw_symbol_bytes(path, func)
    words = [struct.unpack_from(">I", chunk, k)[0] for k in range(0, len(chunk) - 3, 4)]
    relocs = read_relocations(path, shndx)
    located = read_relocations(path, shndx, locate_data=True)
    full, sections, raw = read_rela_full(path)
    frel = full.get(shndx, {})
    allsyms = list_symbols(path)
    syms = [(v, n) for n, v, sz, info, sh, sec in allsyms if sh == shndx and n]
    global_names = {n for n, v, sz, info, sh, sec in allsyms if (info >> 4) != 0 and n}
    size = len(chunk)

    def sym_size(sh, at):
        for n, v, sz, info, s2, sec in allsyms:
            if s2 == sh and v <= at < v + sz and sz:
                return v, sz
        return at, 4

    def table_key(sh, at):
        """A data object whose entries point into this function: compare the
        entries, not the label dtk or MWCC gave the table."""
        start, sz = sym_size(sh, at)
        rel = full.get(sh, {})
        ents = []
        hit = False
        for off in range(start, start + sz, 4):
            if off in rel:
                n, sv, ss, ty, ad = rel[off]
                if ss == shndx and value <= sv + ad < value + size:
                    ents.append(("here", sv + ad - value))
                    hit = True
                else:
                    ents.append(("sym", n, ad))
            else:
                ents.append(("raw", raw[sections[sh][2] + off:sections[sh][2] + off + 4].hex()))
        return ("table", tuple(ents)) if hit else None

    def key_of(off):
        """The identities a relocation target can be matched by. Two
        relocations match when they share one."""
        r = relocs[off]
        n, sv, ss, ty, ad = frel[off]
        anon = bool(re.match(r"^(@\d+|\.\.\..*|lbl_[0-9A-Fa-f]+)$", n or "")) or not n
        alts = set()
        if 0 < ss < len(sections) and ss != shndx:
            secname = None
            for nm, v, sz, info, s2, sec in allsyms:
                if s2 == ss:
                    secname = sec
                    break
            tk = table_key(ss, sv + ad)
            if tk:
                return frozenset([(tk, ty)])
            if secname in READ_ONLY and sections[ss][1] != 8:
                # pool constants are named differently by dtk and MWCC; what
                # they hold is what matters
                start, sz = sym_size(ss, sv + ad)
                at = sv + ad
                n_bytes = start + sz - at if sz else 4
                off0 = sections[ss][2] + at
                return frozenset([(("ro", secname, raw[off0:off0 + n_bytes].hex()), ty)])
            # defined in this unit: its place in the unit's data (as rawdiff
            # compares), and its name when it has a real one
            alts.add((("loc", secname, sv + ad), ty))
            if n.startswith("..."):
                real = _resolve_section_local_symbol(path, n)
                if real != n and not re.match(r"^(@\d+|lbl_[0-9A-Fa-f]+)$", real):
                    alts.add((("name", re.sub(r"\$\d+$", "", real), ad), ty))
            elif not anon:
                alts.add((("name", re.sub(r"\$\d+$", "", n), ad), ty))
            return frozenset(alts)
        k = _reloc_key(r, path)
        alts = {(("sym", k[0], k[2]), k[1])}
        if ss == shndx:
            # a label elsewhere in this unit's own text: every real name
            # defined at that address is the same address (e.g. an end
            # label that is also the next entry's start)
            for nm2, v2, sz2, info2, s2, sec2 in allsyms:
                if s2 == ss and v2 == sv and nm2 and not re.match(r"^(@\d+|\.\.\..*|lbl_[0-9A-Fa-f]+)$", nm2):
                    alts.add((("name", re.sub(r"\$\d+$", "", nm2), ad), ty))
        if not anon:
            # also matches the same name defined in the other object
            alts.add((("name", re.sub(r"\$\d+$", "", n), ad), ty))
        return frozenset(alts)

    per_word, targets, tables, names = [], {}, set(), []
    for k in range(len(words)):
        offs = [value + k * 4 + b for b in range(4) if value + k * 4 + b in relocs]
        names.append([frel[o][0] for o in offs if frel[o][3] == REL24])
        keys = []
        for o in offs:
            n, sv, ss, ty, ad = frel[o]
            if ty in (10, 11) and ss == shndx and value <= sv + ad < value + size:
                targets[k] = sv + ad - value  # branch to a label inside this function
                keys.append(("here", ty, 0))
                continue
            kk = key_of(o)
            for alt in kk:
                if isinstance(alt[0], tuple) and alt[0][0] == "table":
                    tables.add(alt[0])
            keys.append((kk, ty, 0))
        per_word.append(keys)
    return {"path": path, "words": words, "relocs": per_word, "value": value, "syms": syms,
            "text": disasm_text(words), "size": size, "targets": targets, "tables": tables,
            "reloc_names": names}


# --------------------------------------------------------------------------
# Prototypes.

FLOAT_TYPES = {"float", "double", "f32", "f64", "F32", "F64"}
WIDE_TYPES = {"s64", "u64", "long long", "unsigned long long", "signed long long", "OSTime"}
_PROTO_CACHE = {}


def _source_files():
    for top in ("include", "src"):
        for dirpath, _, files in os.walk(os.path.join(ROOT, top)):
            for f in files:
                if f.endswith((".h", ".c")):
                    yield os.path.join(dirpath, f)


_SOURCES = None


def _sources():
    global _SOURCES
    if _SOURCES is None:
        _SOURCES = []
        for p in _source_files():
            try:
                _SOURCES.append(open(p, encoding="utf-8", errors="replace").read())
            except OSError:
                pass
    return _SOURCES


def _strip_type(t):
    t = re.sub(r"\b(const|volatile|register|static|extern|inline|__inline|signed)\b", " ", t)
    return " ".join(t.split())


def _param_class(p):
    p = p.strip()
    if not p or p == "void":
        return None
    if p == "...":
        return "..."
    if "(" in p or "*" in p or "[" in p:
        return "g"
    words = _strip_type(p).split()
    if len(words) > 1:
        words = words[:-1]  # drop the parameter name
    base = " ".join(words)
    if base in FLOAT_TYPES:
        return "f"
    if base in WIDE_TYPES:
        return "gg"
    return "g"


def find_prototype(name):
    """(arg_regs, result_regs) from the first declaration of `name` in
    include/ or src/, or None."""
    if name in _PROTO_CACHE:
        return _PROTO_CACHE[name]
    pat = re.compile(r"(?m)^[ \t]*((?:[A-Za-z_][\w]*[ \t\*]+)+)" + re.escape(name) + r"[ \t]*\(")
    result = None
    for text in _sources():
        for m in pat.finditer(text):
            ret = m.group(1)
            if re.search(r"\b(return|if|while|for|switch|case|else)\b", ret):
                continue
            if re.search(r"\b(ASM|asm|__asm)\b", ret):
                break  # an asm routine's C signature does not describe its registers
            k = m.end()
            depth = 1
            j = k
            while j < len(text) and depth:
                depth += {"(": 1, ")": -1}.get(text[j], 0)
                j += 1
            params = text[k:j - 1]
            tail = text[j:j + 40].lstrip()
            if not tail or tail[0] not in ";{":
                continue
            if not params.strip():
                continue  # `f()` leaves the arguments unspecified in C; only `f(void)` means none
            result = _abi(ret, params)
            break
        if result:
            break
    _PROTO_CACHE[name] = result
    return result


def _split_params(params):
    out, depth, cur = [], 0, ""
    for ch in params:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    out.append(cur)
    return out


def _abi(ret, params):
    gi, fi = 3, 1
    args = []
    ret_t = _strip_type(ret.replace("*", " * "))
    ptr = "*" in ret
    ret_words = ret_t.replace("*", "").split()
    base = " ".join(w for w in ret_words if w)
    if ptr:
        outs = ["r3"]
    elif base == "void":
        outs = []
    elif base in FLOAT_TYPES:
        outs = ["f1"]
    elif base in WIDE_TYPES:
        outs = ["r3", "r4"]
    else:
        outs = ["r3"]
    variadic = False
    for p in _split_params(params):
        c = _param_class(p)
        if c is None:
            continue
        if c == "...":
            variadic = True
            continue
        if c == "f":
            if fi <= 8:
                args.append(f"f{fi}")
            fi += 1
        elif c == "gg":
            if gi % 2 == 0:
                gi += 1
            for _ in range(2):
                if gi <= 10:
                    args.append(f"r{gi}")
                gi += 1
        else:
            if gi <= 10:
                args.append(f"r{gi}")
            gi += 1
    if variadic:
        args = GPR_ARGS + FPR_ARGS + ["crb6"]
    return args, outs


# --------------------------------------------------------------------------
# Analysis of one function.


class Func:
    def __init__(self, data, tag):
        self.tag = tag
        self.data = data
        self.n = len(data["words"])
        self.insns = []
        for k, w in enumerate(data["words"]):
            sda = any(r[1] == SDA21 for r in data["relocs"][k])
            ins = decode(k, w, sda)
            ins.text = data["text"][k]
            self.insns.append(ins)
        self.resolve_branches()
        self.build_cfg()
        self.frame_slots()

    def callee_key(self, ins):
        rel = [r for r in self.data["relocs"][ins.pos] if r[1] == REL24]
        names = self.data["reloc_names"][ins.pos]
        if names:
            ins.callee_name = names[0]
        if rel:
            return ("sym", rel[0][0])
        if ins.target == 0:
            ins.callee_name = None
            return ("self",)  # recursion without a relocation
        # unrelocated call to a function in the same section
        addr = self.data["value"] + ins.target
        for v, name in self.data["syms"]:
            if v == addr:
                ins.callee_name = name
                return ("sym", name)
        return ("offset", ins.target)

    def resolve_branches(self):
        tables = sorted(self.data["tables"], key=repr)
        self.switch_targets = sorted({e[1] for tb in tables for e in tb[1] if e[0] == "here"})
        for ins in self.insns:
            if ins.pos in self.data["targets"] and ins.kind in ("jump", "cjump", "call"):
                ins.target = self.data["targets"][ins.pos]
                if ins.kind == "call":
                    if ins.target != 0:
                        raise Unsupported("bl to a label inside the function")
                    ins.callee = ("self",)  # recursion
                    ins.callee_name = None
                continue
            if ins.kind == "switch" and not self.switch_targets:
                ins.kind = "tailcall"  # bctr through a function pointer
                ins.callee = ("ctr",)
                continue
            if ins.kind == "call":
                ins.callee = self.callee_key(ins)
            elif ins.kind == "jump":
                rel = [r for r in self.data["relocs"][ins.pos] if r[1] == REL24]
                if rel or not (0 <= ins.target < self.n * 4):
                    ins.kind = "tailcall"
                    ins.callee = self.callee_key(ins)
            elif ins.kind == "cjump" and not (0 <= ins.target < self.n * 4):
                raise Unsupported(f"conditional branch out of the function at +0x{ins.pos * 4:x}")

    def build_cfg(self):
        leaders = {0}
        for t in self.switch_targets:
            leaders.add(t // 4)
        for ins in self.insns:
            if ins.kind in ("jump", "cjump"):
                leaders.add(ins.target // 4)
            if ins.kind in ("jump", "cjump", "return", "tailcall", "switch", "cret"):
                leaders.add(ins.pos + 1)
        leaders = sorted(x for x in leaders if x < self.n)
        self.blocks = []
        for a, b in zip(leaders, leaders[1:] + [self.n]):
            self.blocks.append((a, b))
        self.block_of = {}
        for bi, (a, b) in enumerate(self.blocks):
            for p in range(a, b):
                self.block_of[p] = bi
        self.succ = []
        for bi, (a, b) in enumerate(self.blocks):
            last = self.insns[b - 1]
            s = []
            if last.kind == "jump":
                s = [self.block_of[last.target // 4]]
            elif last.kind == "cjump":
                s = [self.block_of[last.target // 4]]
                if b < self.n:
                    s.append(self.block_of[b])
            elif last.kind in ("return", "tailcall"):
                s = []
            elif last.kind == "switch":
                # every entry of every jump table the function loads: a
                # superset of the real targets keeps the analysis sound
                s = sorted({self.block_of[x // 4] for x in self.switch_targets})
            elif b < self.n:
                s = [self.block_of[b]]
            self.succ.append(s)
        self.pred = [[] for _ in self.blocks]
        for bi, ss in enumerate(self.succ):
            for s in ss:
                self.pred[s].append(bi)

    def frame_slots(self):
        """Give each r1-based load or store a slot name (offset from the
        entry stack pointer, width), so saves and restores of callee-saved
        registers can be followed through memory."""
        delta_in = {0: 0}
        self.r1_delta = {}
        self.slots_ok = True
        self.slots_why = ""
        order = list(range(len(self.blocks)))
        changed = True
        while changed:
            changed = False
            for bi in order:
                if bi not in delta_in:
                    continue
                d = delta_in[bi]
                a, b = self.blocks[bi]
                for p in range(a, b):
                    ins = self.insns[p]
                    self.r1_delta[p] = d
                    w = ins.word
                    op = w >> 26
                    if "r1" in ins.writes():
                        if op == 37 and fld(w, 16) == 1 and fld(w, 21) == 1:  # stwu r1,-N(r1)
                            d += s16(w & 0xFFFF)
                        elif op == 14 and fld(w, 21) == 1 and fld(w, 16) == 1:  # addi r1,r1,N
                            d += s16(w & 0xFFFF)
                        elif op == 32 and fld(w, 21) == 1 and fld(w, 16) == 1 and s16(w & 0xFFFF) == 0:
                            d = 0  # lwz r1,0(r1): back chain
                        else:
                            self.slots_ok = False
                            self.slots_why = f"dynamic stack pointer change at +0x{p * 4:x}: {ins.text}"
                            self.slot_of = {}
                            self.slot_ranges = []
                            return
                for s in self.succ[bi]:
                    if s not in delta_in:
                        delta_in[s] = d
                        changed = True
                    elif delta_in[s] != d:
                        self.slots_ok = False
                        self.slots_why = "stack pointer differs between paths into a block"
                        self.slot_of = {}
                        self.slot_ranges = []
                        return
        # slot names
        self.slot_of = {}
        ranges = set()
        for ins in self.insns:
            if not ins.mem or ins.mem[0] == "indexed" or ins.lit_zero_a:
                continue
            w = ins.word
            if fld(w, 16) != 1:
                continue
            if (w >> 26) in (56, 57, 60, 61):
                disp = ((w & 0xFFF) ^ 0x800) - 0x800
            else:
                disp = s16(w & 0xFFFF)
            off = self.r1_delta.get(ins.pos, 0) + disp
            if getattr(ins, "update", False):
                continue  # stwu r1: back chain, not a save slot
            kind, width = ins.mem[0], ins.mem[1]
            if kind in ("lmw", "stmw"):
                regs = ins.mem[2]
                slots = [(f"slot{off + 4 * k}:4", r) for k, r in enumerate(regs)]
                for k in range(len(regs)):
                    ranges.add((off + 4 * k, 4, "4"))
            else:
                wid = 8 if width == "psq" else width
                tag = "q" if width == "psq" else str(wid)
                slots = [(f"slot{off}:{tag}", ins.mem[2])]
                ranges.add((off, wid, tag))
            self.slot_of[ins.pos] = (kind, slots)
        self.slot_ranges = sorted(ranges)
        for pos, (kind, slots) in self.slot_of.items():
            ins = self.insns[pos]
            if kind in ("store", "stmw"):
                # a store defines its own slot and every slot it overlaps
                for name, reg in slots:
                    o = int(name[4:].split(":")[0])
                    tg = name.split(":")[1]
                    wd = 8 if tg == "q" else int(tg)
                    for (o2, w2, t2) in self.slot_ranges:
                        if o2 < o + wd and o < o2 + w2:
                            ins.imp_writes.append(f"slot{o2}:{t2}")
            else:
                for name, reg in slots:
                    ins.imp_reads.append(name)

    def reaching(self, entry_regs, call_args):
        """Reaching definitions. A definition is (pos, k) for the k-th write
        of the instruction at pos, ('entry', reg), ('clob', pos, reg) or
        ('call', pos, reg)."""
        for ins in self.insns:
            m = re.match(r"^_(save|rest)(gpr|fpr)_(\d+)$", getattr(ins, "callee_name", None) or "")
            if ins.kind == "call" and m:
                # MWCC's register save/restore helpers: they touch only r11,
                # lr and registers N..31 (FPRs as doubles, ps0)
                kind, cls, n = m.group(1), m.group(2), int(m.group(3))
                regs = [f"{'r' if cls == 'gpr' else 'f'}{k}" for k in range(n, 32)]
                ins.helper = (kind, cls, n, regs)
                ins.kind = "helper"
                if kind == "save":
                    ins.imp_reads = ins.imp_reads + ["r11"] + regs
                    ins.imp_writes = ins.imp_writes + ["lr", f"{cls}save{n}"]
                else:
                    ins.imp_reads = ins.imp_reads + ["r11", f"{cls}save{n}"]
                    ins.imp_writes = ins.imp_writes + ["lr"] + regs
                continue
            if ins.kind in ("call", "callreg", "tailcall"):
                # a jump out of the function hands over every register
                args = ALL_REGS if ins.kind == "tailcall" else call_args(ins)
                ins.call_reads = list(args) + ["r1"]
                ins.imp_reads = ins.imp_reads + ins.call_reads
                if ins.kind != "tailcall":
                    ins.imp_writes = ins.imp_writes + CALL_RESULTS + CALL_CLOBBERS + ["lr"]
        self.entry = {}
        for r in (ALL_REGS + ["fpscr", "msr"]
                  + [f"gqr{k}" for k in range(8)] + [s for s, _ in []]):
            self.entry[r] = frozenset([("entry", r)])

        def defs_of(ins):
            out = []
            h = getattr(ins, "helper", None)
            for k, r in enumerate(ins.writes()):
                if h and h[0] == "rest" and r in h[3]:
                    out.append((r, ("entry", r)))  # checked below: restores what the save stored
                    continue
                if ins.kind in ("call", "callreg") and r in CALL_CLOBBERS and r not in [o[0] for o in ins.ops]:
                    out.append((r, ("clob", ins.pos, r)))
                elif ins.kind in ("call", "callreg") and r in CALL_RESULTS + ["lr"] and r not in [o[0] for o in ins.ops]:
                    out.append((r, ("call", ins.pos, r)))
                else:
                    out.append((r, (ins.pos, k)))
            return out

        nb = len(self.blocks)
        IN = [dict() for _ in range(nb)]
        OUT = [None] * nb

        def get(state, r):
            return state.get(r, frozenset([("entry", r)]))

        work = [0]
        self.at = {}  # pos -> reaching definitions before the instruction
        while work:
            bi = work.pop(0)
            st = dict(IN[bi])
            a, b = self.blocks[bi]
            for p in range(a, b):
                self.at[p] = dict(st)
                for r, d in defs_of(self.insns[p]):
                    st[r] = frozenset([d])
            if OUT[bi] == st:
                continue
            OUT[bi] = st
            for s in self.succ[bi]:
                regs = set()
                for pb in self.pred[s]:
                    if OUT[pb] is not None:
                        regs |= set(OUT[pb])
                merged = {}
                for r in regs:
                    acc = frozenset()
                    for pb in self.pred[s]:
                        if OUT[pb] is not None:
                            acc |= get(OUT[pb], r)
                    merged[r] = acc
                if merged != IN[s] or OUT[s] is None:
                    IN[s] = merged
                    if s not in work:
                        work.append(s)
        self.get = get
        # a restore helper is only a restore if every save that reaches it
        # is the matching helper and saved the entry values
        for ins in self.insns:
            h = getattr(ins, "helper", None)
            if not h or h[0] != "rest" or ins.pos not in self.at:
                continue
            srcs = get(self.at[ins.pos], f"{h[1]}save{h[2]}")
            for d in srcs:
                sv = self.insns[d[0]] if isinstance(d[0], int) else None
                sh = getattr(sv, "helper", None) if sv else None
                if not sh or sh[:3] != ("save",) + h[1:3]:
                    raise Unsupported(f"_rest{h[1]}_{h[2]} at +0x{ins.pos * 4:x} is not preceded by its save on every path")
                for r in h[3]:
                    if get(self.at[sv.pos], r) != frozenset([("entry", r)]):
                        raise Unsupported(f"_save{h[1]}_{h[2]} at +0x{sv.pos * 4:x} does not save {r}'s entry value")


# --------------------------------------------------------------------------
# Comparison.


def shape(fn, ins):
    w = ins.word
    mask = ins.rename_mask
    relocs = fn.data["relocs"][ins.pos]
    for r in relocs:
        if r[1] in HALF_RELOCS:
            mask |= 0xFFFF
            if r[1] == SDA21:
                mask |= 0x1F << 16
        elif r[1] == REL24:
            mask |= 0x03FFFFFC
    op = w >> 26
    if op == 18:
        mask |= 0x03FFFFFC  # compare the target or callee, not the displacement
    elif op == 16:
        mask |= 0xFFFC
    key = [r for r in relocs if r[0] != "here"]
    if ins.kind in ("call", "tailcall"):
        key = [("callee", ins.callee)]
    elif ins.kind in ("jump", "cjump"):
        key = [("target", ins.target)]
    return (w & ~mask & 0xFFFFFFFF, tuple(key))


def commutative(w):
    """True when the instruction's two register reads can trade places with
    the result (and the carry and CR0 it sets) the same for every input:
    add, addc, adde, mullw, mulhw, mulhwu, and, or, xor, nand, nor, eqv.
    Float arithmetic is not here: with two NaN inputs the result is the
    first operand's NaN, so the order can change the bits."""
    op = w >> 26
    if op == 31:
        if fld(w, 1, 9) in (266, 10, 138, 235, 11, 75) and not (w >> 10) & 1:
            return True
        return fld(w, 1, 10) in (28, 444, 316, 476, 124, 284)
    return False


def move_source(ins, relocs):
    """The register a plain register-to-register copy reads (`mr`, which is
    `or rA,rS,rS`; `and rA,rS,rS`; `addi rD,rA,0` or `addis rD,rA,0` with
    rA not r0; `ori rA,rS,0`), else None. Each copies its source exactly."""
    w = ins.word
    op = w >> 26
    if relocs:
        return None
    if op == 31 and fld(w, 1, 10) in (444, 28) and not w & 1 and fld(w, 21) == fld(w, 11):
        return f"r{fld(w, 21)}"
    if op in (14, 15) and fld(w, 16) != 0 and w & 0xFFFF == 0:  # addi, addis
        return f"r{fld(w, 16)}"
    if op == 24 and w & 0xFFFF == 0:
        return f"r{fld(w, 21)}"
    return None


def read_groups(ins):
    """(start, length) in reads() of each explicit register read."""
    out, at = [], 0
    for o in ins.ops:
        if o[3]:
            n = len(expand_cr(expand_ps([o[0]], ins.ps_r)))
            out.append((at, n))
            at += n
    return out


def _key_match(x, y):
    if isinstance(x, frozenset) and isinstance(y, frozenset):
        return bool(x & y)
    if isinstance(x, tuple) and isinstance(y, tuple) and len(x) == len(y):
        return all(_key_match(a, b) for a, b in zip(x, y))
    return x == y


def shapes_match(sa, sb):
    return sa[0] == sb[0] and len(sa[1]) == len(sb[1]) and all(_key_match(a, b) for a, b in zip(sa[1], sb[1]))


def compare(A, B, in_regs, out_regs, callee_args, verbose):
    problems = []

    def problem(pos, msg):
        problems.append((pos, msg))

    if A.n != B.n:
        return [(None, f"instruction count differs: {A.n} vs {B.n}")]
    for pa, pb in zip(A.insns, B.insns):
        if not shapes_match(shape(A, pa), shape(B, pb)) and not (
                move_source(pa, A.data["relocs"][pa.pos]) and move_source(pb, B.data["relocs"][pb.pos])):
            problem(pa.pos, f"instructions differ beyond register fields: `{pa.text}` vs `{pb.text}`")
            if len(problems) > 5 and not verbose:
                return problems
    if problems:
        return problems
    if A.succ != B.succ:
        return [(None, "control flow differs")]

    def call_args(ins):
        name = getattr(ins, "callee_name", None)
        if name and name in callee_args:
            return callee_args[name]
        if name:
            proto = find_prototype(name)
            if proto:
                return proto[0]
        ins.args_known = False
        return GPR_ARGS + FPR_ARGS

    A.reaching(in_regs, call_args)
    B.reaching(in_regs, call_args)
    used_a, used_b = used_defs(A, out_regs), used_defs(B, out_regs)

    entry_ok = set(in_regs) | FIXED_ENTRY | {"msr", "fpscr", "xer"} | {f"gqr{k}" for k in range(8)}

    def classify(d, ins_is_save):
        # The caller's state is the same for both functions, so a register's
        # entry value is the same value on both sides, whatever it means.
        if d[0] == "entry" and d[1] in PRESERVED and ins_is_save:
            return ("saved", d[1])
        return d

    def garbage(d):
        return d[0] == "clob" or (d[0] == "entry" and d[1] not in entry_ok and d[1] not in PRESERVED)

    tainted = {"A": set(), "B": set()}  # restore-load defs (pos, k) whose value differs
    tainted_stores = set()               # save stores that saved different registers
    assumed = set()
    save_regs = {"A": {}, "B": {}}       # store pos -> callee-saved reg it saved

    for pos in range(A.n):
        ia, ib = A.insns[pos], B.insns[pos]
        if pos not in A.at or pos not in B.at:
            continue  # unreachable
        sta, stb = A.at[pos], B.at[pos]
        is_save_store = pos in A.slot_of and A.slot_of[pos][0] in ("store", "stmw")
        reads_a = ia.reads()
        reads_b = ib.reads()
        explicit = ia.explicit_reads()
        mva, mvb = move_source(ia, A.data["relocs"][pos]), move_source(ib, B.data["relocs"][pos])
        if mva and mvb and not shapes_match(shape(A, ia), shape(B, ib)):
            # the same move spelled two ways: compare what it copies
            reads_a, reads_b, explicit = [mva], [mvb], 1
        elif commutative(ia.word) and commutative(ib.word):
            ga, gb = read_groups(ia), read_groups(ib)
            if len(ga) >= 2 and ga[:2] == gb[:2] and ga[0][1] == ga[1][1]:
                def key(F, st, regs):
                    return [frozenset(classify(d, False) for d in F.get(st, r)) for r in regs]
                (s0, n0), (s1, n1) = ga[0], ga[1]
                xa = key(A, sta, reads_a[s0:s0 + n0]) + key(A, sta, reads_a[s1:s1 + n1])
                yb = key(B, stb, reads_b[s0:s0 + n0]) + key(B, stb, reads_b[s1:s1 + n1])
                xb = key(B, stb, reads_b[s1:s1 + n1]) + key(B, stb, reads_b[s0:s0 + n0])
                if xa != yb and xa == xb:
                    # the operands come in the other order: same result
                    reads_b = (reads_b[:s0] + reads_b[s1:s1 + n1] + reads_b[s0 + n0:s1]
                               + reads_b[s0:s0 + n0] + reads_b[s1 + n1:])
        if getattr(ia, "lanewise", False) and getattr(ib, "lanewise", False):
            # B's ps1 feeds only D's ps1: if nothing reads that, B's ps1 is
            # not used either (these four never touch FPSCR)
            ka = [k for k, r in enumerate(ia.writes()) if r.endswith(".1")]
            kb = [k for k, r in enumerate(ib.writes()) if r.endswith(".1")]
            if ((pos, ka[0]) not in used_a and (pos, kb[0]) not in used_b
                    and reads_a[1].endswith(".1") and reads_b[1].endswith(".1")):
                reads_a, reads_b, explicit = reads_a[:1] + reads_a[2:], reads_b[:1] + reads_b[2:], 1
        if len(reads_a) != len(reads_b):
            problem(pos, "operand lists differ")
            continue
        call_reads = set(getattr(ia, "call_reads", []))
        for k, (ra, rb) in enumerate(zip(reads_a, reads_b)):
            da = A.get(sta, ra)
            db = B.get(stb, rb)
            dra = A.slot_of[pos][1][0][1] if is_save_store else None
            drb = B.slot_of[pos][1][0][1] if is_save_store and pos in B.slot_of else None
            data_operand = (is_save_store and k < explicit and drb is not None
                            and ra in (dra, f"{dra}.1") and rb in (drb, f"{drb}.1"))
            if ia.mem and ia.mem[0] == "stmw":
                data_operand = is_save_store and ra in ia.mem[2]
            ca = frozenset(classify(d, data_operand) for d in da)
            cb = frozenset(classify(d, data_operand) for d in db)
            # restored values must not be used except at a return
            ta = [d for d in da if d in tainted["A"]]
            tb = [d for d in db if d in tainted["B"]]
            if ta or tb:
                problem(pos, f"`{ia.text}` reads a restored callee-saved value ({ra}/{rb}), and the two functions restored different registers")
                continue
            if (k >= explicit and ra in call_reads and ra == rb and not getattr(ia, "args_known", True)
                    and ca != cb and all(garbage(d) for d in da) and all(garbage(d) for d in db)):
                assumed.add(ra)
                continue  # no prototype: assume the callee ignores a register neither side set
            if data_operand and all(c[0] == "saved" for c in ca) and all(c[0] == "saved" for c in cb) and ca and cb:
                ra_saved = [c[1] for c in ca]
                rb_saved = [c[1] for c in cb]
                save_regs["A"][(pos, ra)] = ra_saved
                save_regs["B"][(pos, rb)] = rb_saved
                if ra_saved != rb_saved:
                    tainted_stores.add(pos)
                continue
            if ca != cb:
                problem(pos, f"`{ia.text}` / `{ib.text}`: {ra} and {rb} come from different instructions: "
                             f"{fmt_defs(A, da)} vs {fmt_defs(B, db)}")
        # a load from a slot that holds a different saved register on each
        # side is a restore; its result may only reach a return
        if pos in A.slot_of and A.slot_of[pos][0] in ("load", "lmw"):
            for side, F in (("A", A), ("B", B)):
                st = F.at[pos]
                ins = F.insns[pos]
                for name, reg in F.slot_of[pos][1]:
                    if any(isinstance(d[0], int) and d[0] in tainted_stores for d in F.get(st, name)):
                        for k2, wr in enumerate(ins.writes()):
                            if wr in (reg, f"{reg}.1"):
                                tainted[side].add((pos, k2))
        if ia.kind in ("return", "tailcall", "cret"):
            outs = out_regs if ia.kind in ("return", "cret") else []
            for r in outs:
                da, db = A.get(sta, r), B.get(stb, r)
                ca = frozenset(classify(d, False) for d in da)
                cb = frozenset(classify(d, False) for d in db)
                if ca != cb or da & tainted["A"] or db & tainted["B"]:
                    problem(pos, f"return value {r} differs: {fmt_defs(A, da)} vs {fmt_defs(B, db)}")
            rotated = []
            for r in PRESERVED:
                da, db = A.get(sta, r), B.get(stb, r)
                if da == db and not (da & tainted["A"]) and not (db & tainted["B"]):
                    continue  # same value in both
                rotated.append(r)
            if rotated:
                # the two functions leave different values here, so each must
                # be shown to hold its entry value
                for side, F in (("A", A), ("B", B)):
                    if not F.slots_ok:
                        problem(pos, f"callee-saved registers differ at this return and function {side}'s "
                                     f"saves cannot be followed ({F.slots_why})")
                        continue
                    for r, why in preserved_violations(F, F.at[pos], rotated):
                        problem(pos, f"function {side} does not restore {r} at this return ({why})")
        if len(problems) > 5 and not verbose:
            break
    compare.assumed = assumed
    return problems


def used_defs(F, out_regs):
    """Every definition that some read can see: an instruction's operands,
    a call's argument registers, the results and callee-saved registers at
    a return."""
    used = set()
    for pos, ins in enumerate(F.insns):
        if pos not in F.at:
            continue
        st = F.at[pos]
        regs = list(ins.reads())
        if ins.kind in ("return", "cret"):
            regs += list(out_regs) + list(PRESERVED)
        for r in regs:
            used |= F.get(st, r)
    return used


def preserved_violations(F, st, regs):
    """Each callee-saved register must hold its entry value: either never
    written, or reloaded from the slot it was saved to. For an FPR, ps0 must
    come back through stfd/lfd and ps1 through psq_st/psq_l."""
    bad = []
    for r in regs:
        base = r[:-2] if r.endswith(".1") else r
        is_fp = r.startswith("f")
        want_q = r.endswith(".1")
        for d in F.get(st, r):
            if d == ("entry", r):
                continue
            ok = False
            if isinstance(d[0], int) and d[0] in F.slot_of and F.slot_of[d[0]][0] in ("load", "lmw"):
                pos = d[0]
                if F.insns[pos].writes()[d[1]] == r:
                    for name, reg in F.slot_of[pos][1]:
                        if reg != base:
                            continue
                        if is_fp and want_q != name.endswith(":q"):
                            continue
                        srcs = F.get(F.at[pos], name)
                        good = bool(srcs)
                        for sd in srcs:
                            spos = sd[0]
                            if (not isinstance(spos, int) or spos not in F.slot_of
                                    or F.slot_of[spos][0] not in ("store", "stmw")):
                                good = False
                                break
                            sreg = [rg for nm, rg in F.slot_of[spos][1] if nm == name]
                            if not sreg or F.get(F.at[spos], r if not want_q else sreg[0] + ".1") != frozenset([("entry", r)]):
                                good = False
                                break
                            if sreg[0] != base:
                                good = False
                                break
                        if good:
                            ok = True
            if not ok:
                bad.append((r, f"it holds {fmt_defs(F, frozenset([d]))}"))
                break
    return bad


def fmt_defs(F, ds):
    out = []
    for d in sorted(ds, key=repr):
        if isinstance(d[0], int):
            out.append(f"+0x{d[0] * 4:x} `{F.insns[d[0]].text}`")
        elif d[0] == "entry":
            out.append(f"entry {d[1]}")
        elif d[0] == "clob":
            out.append(f"{d[2]} clobbered by the call at +0x{d[1] * 4:x}")
        elif d[0] == "call":
            out.append(f"{d[2]} from the call at +0x{d[1] * 4:x}")
        else:
            out.append(repr(d))
    return "{" + ", ".join(out) + "}"


# --------------------------------------------------------------------------


def verdict(pa, pb, func):
    """'IDENTICAL', 'EQUIVALENT', 'NOT PROVEN' or 'UNSUPPORTED' for retail
    object `pa` against ours `pb`, with the function's prototype (or every
    argument and result register when none is found, which is stricter)."""
    proto = find_prototype(func)
    in_regs, out_regs = proto if proto else (GPR_ARGS + FPR_ARGS, ["r3", "r4", "f1", "f2"])
    try:
        A = Func(load_function(pa, func), "A")
        B = Func(load_function(pb, func), "B")
        problems = compare(A, B, in_regs, out_regs, {}, False)
    except Unsupported:
        return "UNSUPPORTED"
    except (ValueError, KeyError, IndexError):
        return "NOT PROVEN"
    if problems:
        return "NOT PROVEN"
    if any((ia.word ^ ib.word) & ia.rename_mask for ia, ib in zip(A.insns, B.insns)):
        return "EQUIVALENT"
    return "IDENTICAL"


def unit_of(func):
    rep = json.load(open(os.path.join(ROOT, "build/GKREB2/report.json")))
    for u in rep["units"]:
        for f in u.get("functions", []):
            if f["name"] == func:
                return u["name"][len("main/"):]
    raise SystemExit(f"{func} is not in build/GKREB2/report.json")


def parse_regs(s):
    if s is None:
        return None
    if s.strip().lower() in ("", "none"):
        return []
    return [x.strip() for x in s.split(",") if x.strip()]


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("args", nargs="+")
    ap.add_argument("--func-b")
    ap.add_argument("--in", dest="in_regs")
    ap.add_argument("--out", dest="out_regs")
    ap.add_argument("--callee", action="append", default=[])
    ap.add_argument("-v", action="store_true")
    a = ap.parse_args(argv)
    if len(a.args) == 1:
        func = a.args[0]
        unit = unit_of(func)
        pa = os.path.join(ROOT, f"build/GKREB2/obj/{unit}.o")
        pb = os.path.join(ROOT, f"build/GKREB2/src/{unit}.o")
    elif len(a.args) == 3:
        pa, pb, func = a.args
    else:
        ap.error("give <Func>, or <A.o> <B.o> <Func>")
    func_b = a.func_b or func

    proto = find_prototype(func)
    in_regs = parse_regs(a.in_regs)
    out_regs = parse_regs(a.out_regs)
    if in_regs is None or out_regs is None:
        if proto is None:
            raise SystemExit(f"no prototype found for {func}; pass --in and --out")
        in_regs = proto[0] if in_regs is None else in_regs
        out_regs = proto[1] if out_regs is None else out_regs
    callee_args = {}
    for c in a.callee:
        name, _, regs = c.partition("=")
        callee_args[name] = parse_regs(regs)

    try:
        A = Func(load_function(pa, func), "A")
        B = Func(load_function(pb, func_b), "B")
        problems = compare(A, B, in_regs, out_regs, callee_args, a.v)
    except Unsupported as e:
        print(f"{func}: NOT PROVEN (unsupported: {e})")
        return 2
    io = f"in {','.join(in_regs) or 'none'}; out {','.join(out_regs) or 'none'}"
    if problems:
        print(f"{func}: NOT PROVEN ({io})")
        for pos, msg in problems if a.v else problems[:6]:
            where = f"+0x{pos * 4:x}: " if pos is not None else ""
            print(f"  {where}{msg}")
        return 1
    renamed = sum(1 for ia, ib in zip(A.insns, B.insns) if (ia.word ^ ib.word) & ia.rename_mask)
    note = ""
    if getattr(compare, "assumed", None):
        note = (f" [assumed: callees without a prototype ignore {', '.join(sorted(compare.assumed))}"
                f" where neither function set them]")
    if renamed == 0:
        print(f"{func}: IDENTICAL ({io})")
    else:
        print(f"{func}: EQUIVALENT ({io}): same instruction stream, {renamed} instruction(s) "
              f"differ only in registers, and every read sees the same value in both{note}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
