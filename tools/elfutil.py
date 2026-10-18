#!/usr/bin/env python3
"""
Shared ELF/DOL bit-banging helpers, built to stop rewriting the same
30-40 line one-offs for raw byte inspection and symbol table dumps.

Usage as a library:
    import sys; sys.path.insert(0, "tools")
    from elfutil import read_dol_bytes, dump_elf_symbols, hexdump

Functions available:
    read_elf_sections(data) -> (sections, shstrtab_off)
      Parse section headers from raw ELF bytes.
    get_str(data, name_off, strtab_off) -> str
      Resolve a string table entry.
    section_by_name(data, wanted) -> section tuple | None
      Find a section by name.
    dump_elf_symbols(path, name_filter=None)
      Print every symbol's name/addr/size/shndx from a .o's .symtab,
      optionally filtered by substring.
    read_dol_bytes(dol_path, text_addr, text_off, addr, size) -> bytes
      Extract raw bytes from a DOL at a virtual address (text_addr/text_off
      come from `dtk dol info <path>`'s Sections: table).
    hexdump(chunk, base_addr=0, word_size=4)
      Print big-endian words with addresses.
    disasm(chunk, base_addr=0)
    disasm_dol(dol_path, text_addr, text_off, addr, size)
      Word-by-word PPC disassembly (pip install "capstone>=6.0.0a"; v6, not
      v5 - see disasm()'s own docstring for why). Plain capstone with
      CS_MODE_PS | CS_MODE_BOOKE, one instruction at a time, so it always
      advances exactly 4 bytes and never silently stops early - safe to run
      over any byte range, including ones with embedded data (those just
      show up as `.long 0xXXXXXXXX`). No hand-rolled Gekko-paired-single or
      fcmpo/fcmpu decoder is needed any more - capstone v6 handles all of it
      natively (verified against this project's own retail DOL; see
      disasm()'s docstring for the numbers).
    find_bl_callers(dol_path, text_addr, text_off, text_size, target) -> [addr, ...]
      Scan a .text region for every 'bl' whose PC-relative target equals
      target. "Who calls this function."
    find_address_taken_refs(dol_path, text_addr, text_off, text_size, targets,
                             window=10) -> {target: [(lis_addr, addi_addr), ...]}
      Scan a .text region for `lis rX,addr@ha` ... `{addi,ori} rY,rX,addr@l`
      pairs (not necessarily adjacent - MWCC often schedules independent
      instructions between them) whose combined value equals one of
      `targets` (single int or iterable). "Who takes this function's address
      instead of calling it" - catches qsort/BinarySearch-style comparators,
      function-pointer-table entries, and callback registrations that
      find_bl_callers is blind to.
    find_sda_refs(dol_path, text_addr, text_off, text_size, target_addr,
                  sda_base=0x802A3C40, sda2_base=0x802A48A0)
                  -> [(addr, mnemonic, reg, is_store, base_reg), ...]
      Scan a .text region for every D-form load/store (lwz/stw/lbz/stb/lhz/
      sth/lha/lfs/stfs/lfd/stfd) referencing target_addr via r13/r2 small-data
      addressing. "Who reads/writes this global." Immune to the linear-
      disassembly-desync problem since it matches raw instruction encodings
      directly rather than disassembling.
    find_sda_addr_taken_refs(dol_path, text_addr, text_off, text_size, target_addr,
                              sda_base=0x802A3C40, sda2_base=0x802A48A0)
                              -> [(addr, rD, base_reg), ...]
      Scan a .text region for a plain `addi rD, r13/r2, imm` that builds
      target_addr's own ADDRESS (not a load/store through it) - how a string
      literal's or small array's address is taken via small-data addressing
      in one instruction (no lis needed since r13/r2 already hold the base).
      find_sda_refs is blind to this (loads/stores only); find_address_taken_refs
      needs a lis+addi/ori pair, which isn't emitted here.
    compile_test(version, flags, src_path, out_path=None) -> out_path
      Compile a single file with build/compilers/GC/<version>/mwcceppc.exe.
    diff_symbol(target_path, base_path, symbol, full=False) -> (mismatch_count, total_count)
      objdiff-cli wrapper; prints a side-by-side instruction diff. Auto-cross-
      checks with raw_bytes_match() and prints a note when they disagree
      (objdiff-cli can show false-positive branch-target mismatches between
      two unlinked .o's - trust the note over the raw mismatch count).
    raw_bytes_match(target_path, base_path, symbol) -> (identical, diff_word_offsets)
      Ground-truth byte-for-byte symbol comparison, bypassing objdiff-cli
      entirely. Use this directly when you don't need the instruction listing.
    split_c_top_level(text) -> [(kind, chunk_text), ...]
      Brace/comment/string-aware top-level C source splitter (kind is
      'directive'/'decl'/'func'/'trailing'); a doc comment glues onto the
      chunk it precedes. The parser fuse_files() is built on.
    fuse_files(new_name, dir_prefix, file_names, ...) -> summary dict
      Merge N address-contiguous single/multi-function source files into
      one, collapsing their splits.txt and configure.py entries. Refuses
      (raises ValueError) rather than guesses on a non-contiguous range, a
      multi-section splits.txt entry, or a naming collision. Always leaves
      the merged object NonMatching with a TODO summary - never sets
      Matching itself. Flags (doesn't silently resolve) cross-file extern
      prototype conflicts on the same symbol name.
    rename_symbol(old, new, ...) -> summary dict
      Project-wide identifier rename across every .c/.h under BOTH src/ and
      include/ (catches stray K&R-style callers and mismatched extern
      redeclarations that used to only surface as a link failure, AND a
      dedicated header's own now-stale, unused prototype), plus the .c
      and/or .h file itself (git mv, if named exactly '<old>.c'/'<old>.h'),
      plus splits.txt/configure.py/symbols.txt, kero_native_table.txt and
      docs/event_scripts_c. Refuses if `new` already
      collides with an existing identifier.
    find_unclaimed_perfect_permutes(work_root=..., configure_path=...) -> [dict, ...]
      Scans permuter_work/<Func>/output-*-*/score.txt for score==0 (byte-
      exact) results and flags any whose function isn't already Matching in
      configure.py - a permuter's coordinator writes its output the moment
      it finds a win, so this survives the coordinator/agent dying right
      after; what doesn't survive on its own is anyone noticing. Run before
      tearing down ANY worktree that ever ran a permuter job.

Usage from the command line:
    python tools/elfutil.py --help   (or no args; or an unknown command name)
      Prints this docstring plus a concise mode table.
    python tools/elfutil.py symbols <path.o> [substring_filter]
    python tools/elfutil.py dolbytes <path.dol> <text_addr> <text_off> <addr> <size>
    python tools/elfutil.py dolval <path.dol> <addr> [size=4]
      (like dolbytes, but auto-locates the segment - no (text_addr, text_off)
      lookup needed first. Use build/orig_main.dol for ground-truth values;
      this project's own build/GKREB2/main.dol shifts layout while unfinished.)
    python tools/elfutil.py hex <path> <offset> <size>
    python tools/elfutil.py diff <target.o> <base.o> <symbol> [--full]
    python tools/elfutil.py rawdiff <target.o> <base.o> <symbol>
      (ground-truth byte comparison, bypassing objdiff-cli)
    python tools/elfutil.py compile <version> <flags...> -- <src.c> <out.o>
    python tools/elfutil.py disasm <path.dol> <text_addr> <text_off> <addr> <size>
      (requires: pip install "capstone>=6.0.0a" - v6, not v5; see disasm()'s
      own docstring for why)
    python tools/elfutil.py callers <path.dol> <text_addr> <text_off> <text_size> <target_addr>
      (scans a .text region for every 'bl' targeting target_addr)
    python tools/elfutil.py refs <path.dol> <text_addr> <text_off> <text_size> <target_addr>
      (scans a .text region for every load/store referencing target_addr via
       r13/r2 small-data addressing - "who reads/writes this global")
    python tools/elfutil.py sdaaddrtaken <path.dol> <text_addr> <text_off> <text_size> <target_addr>
      (scans a .text region for a plain `addi rD, r13/r2, imm` that builds
       target_addr's own address - "who takes this small-data object's address")
    python tools/elfutil.py addrtaken <path.dol> <text_addr> <text_off> <text_size> <target_addr> [more_targets...]
      (scans a .text region for lis/addi|ori pairs building one of the given
       target addresses - "who takes this function's address instead of
       calling it")
    python tools/elfutil.py fuse <new_name> <dir_prefix> <file1> <file2> ... [--dry-run]
      (merge address-contiguous src/<dir_prefix>/<fileN>.c files - given
       without '.c' - into src/<dir_prefix>/<new_name>.c, collapsing their
       splits.txt/configure.py entries. Always NonMatching afterward; you
       still write the real doc comment and reverify each function.)
    python tools/elfutil.py rename <old_name> <new_name> [--dry-run]
      (rename a function/symbol everywhere under src/ AND include/, plus
       its .c/.h file if named exactly '<old_name>.c'/'<old_name>.h', plus
       splits.txt/configure.py/symbols.txt. Always rebuild afterward to
       confirm nothing broke.)
    python tools/elfutil.py permcheck [permuter_work_dir]
      (scan for score-0 permuter results not yet landed as Matching in
       configure.py - run this before tearing down any worktree that ran a
       permuter job, so a perfect match found right before a crash/timeout
       isn't lost)

Notes:
- For build/orig_main.dol, the .text segment covering most game code is
  text_addr=0x800056C0 text_off=0x26C0 (NOT 0x2620 - that's a known-bad value
  that silently produced plausible-looking-but-wrong disassembly for an entire
  investigation once; always re-derive text_off from `dtk dol info` or a raw
  DOL header parse before trusting it, and sanity-check the first few
  instructions against a stwu/mflr prologue or a known dtk-side disassembly).
- Always pass Windows-style paths (C:/... or C:\\...) to python.exe, not
  git-bash-style (/c/...) paths - native Windows python can't resolve those.
- diff/compile assume they're run from the project root (uses build/tools/objdiff-cli.exe
  and build/compilers/GC/<version>/mwcceppc.exe relative to cwd).
"""
import os
import re
import struct
import subprocess
import sys
import tempfile



def _tool_path(name):
    """build/tools/<name>.exe on Windows, build/tools/<name> elsewhere."""
    exe = os.path.abspath("build/tools/%s.exe" % name)
    return exe if os.path.exists(exe) else os.path.abspath("build/tools/" + name)

def read_elf_sections(data: bytes):
    """Returns (sections, shstrtab_off). Each section is
    (name_off, type, offset, size, link)."""
    e_shoff = struct.unpack(">I", data[0x20:0x24])[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack(">HHH", data[0x2E:0x34])
    sections = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        name, typ, flags, addr, offset, size, link, info, align, entsize = struct.unpack(
            ">10I", data[off : off + 40]
        )
        sections.append((name, typ, offset, size, link, addr))
    shstrtab_off = sections[e_shstrndx][2]
    return sections, shstrtab_off


def get_str(data: bytes, name_off: int, strtab_off: int) -> str:
    end = data.index(b"\0", strtab_off + name_off)
    return data[strtab_off + name_off : end].decode()


def section_by_name(data: bytes, wanted: str):
    sections, shstrtab_off = read_elf_sections(data)
    for s in sections:
        if get_str(data, s[0], shstrtab_off) == wanted:
            return s  # (name_off, type, offset, size, link, addr)
    return None


_FILE_CACHE = {}


def _read_cached(path: str) -> bytes:
    """The bytes of `path`, read once per process unless the file changed."""
    key = (path, os.stat(path).st_mtime_ns)
    if key not in _FILE_CACHE:
        _FILE_CACHE[key] = open(path, "rb").read()
    return _FILE_CACHE[key]


_SYMBOLS_CACHE = {}


def list_symbols(path: str, name_filter: str = None) -> list:
    """Returns [(name, value, size, info, shndx, section_name), ...] for every
    symbol in path's .symtab. info's low nibble is the ELF STT_* type (2=FUNC,
    1=OBJECT). section_name is the resolved section name for shndx, or "" for
    SHN_UNDEF(0)/special indices this file doesn't bother resolving."""
    data = _read_cached(path)
    key = (path, id(data))
    if key not in _SYMBOLS_CACHE:
        _SYMBOLS_CACHE[key] = _parse_symbols(data)
    out = _SYMBOLS_CACHE[key]
    if name_filter is not None:
        out = [sym for sym in out if name_filter in sym[0]]
    return out


def _parse_symbols(data: bytes) -> list:
    sections, shstrtab_off = read_elf_sections(data)
    out = []
    for s in sections:
        if get_str(data, s[0], shstrtab_off) == ".symtab":
            symtab_off, symtab_size, strtab_idx = s[2], s[3], s[4]
            strtab_off = sections[strtab_idx][2]
            for j in range(0, symtab_size, 16):
                off = symtab_off + j
                name, value, size, info, other, shndx = struct.unpack(
                    ">IIIBBH", data[off : off + 16]
                )
                symname = get_str(data, name, strtab_off) if name else ""
                secname = ""
                if 0 < shndx < len(sections):
                    secname = get_str(data, sections[shndx][0], shstrtab_off)
                out.append((symname, value, size, info, shndx, secname))
    return out


def dump_elf_symbols(path: str, name_filter: str = None):
    """Prints (name, address, size, shndx) for every symbol in path's .symtab.
    If name_filter is given, only prints symbols containing that substring."""
    for symname, value, size, info, shndx, secname in list_symbols(path, name_filter):
        print(f"{symname:<30} addr={value:#06x} size={size:#x} shndx={shndx} ({secname})")


def read_dol_bytes(dol_path: str, text_addr: int, text_off: int, addr: int, size: int) -> bytes:
    """Extract raw bytes from a DOL at a given virtual address, given the
    known (text_addr, text_off) pair for whichever raw DOL segment contains it.
    Get these from `dtk dol info <path>` output's Sections: table."""
    data = open(dol_path, "rb").read()
    off = text_off + (addr - text_addr)
    return data[off : off + size]


def read_dol_value(dol_path: str, addr: int, size: int = 4) -> bytes:
    """Extract raw bytes at a virtual address from a DOL, auto-locating which
    of its 7 text + 11 data segments contains it - no need to hand-derive a
    (seg_addr, seg_off) pair from `dtk dol info` first. Use `build/orig_main.dol`
    (the verbatim retail DOL) as `dol_path` for ground-truth values; this
    project's own `build/GKREB2/main.dol` can differ in overall layout while
    still under construction (its .sdata/.sdata2/.bss/etc. addresses shift as
    unfinished sections change size) and silently gives the wrong answer for
    an address that hasn't shifted into place yet."""
    data = open(dol_path, "rb").read()
    offs = struct.unpack(">7I", data[0x00:0x1C]) + struct.unpack(">11I", data[0x1C:0x48])
    addrs = struct.unpack(">7I", data[0x48:0x64]) + struct.unpack(">11I", data[0x64:0x90])
    sizes = struct.unpack(">7I", data[0x90:0xAC]) + struct.unpack(">11I", data[0xAC:0xD8])
    for seg_off, seg_addr, seg_size in zip(offs, addrs, sizes):
        if seg_size and seg_addr <= addr < seg_addr + seg_size:
            file_off = seg_off + (addr - seg_addr)
            return data[file_off : file_off + size]
    raise ValueError(
        f"address {addr:#x} not covered by any segment in {dol_path} "
        f"(.bss/.sbss/.sbss2 addresses hold no file bytes - this only reads initialized segments)"
    )


def read_dol_cstring(dol_path: str, seg_addr: int, seg_off: int, addr: int, max_len: int = 4096) -> str:
    """Reads a single NUL-terminated C string from a DOL at a given virtual
    address, given the (seg_addr, seg_off) pair for whichever raw DOL segment
    contains it (e.g. .rodata's from `dtk dol info`). Decodes as latin-1 so
    every byte value round-trips (avoids UnicodeDecodeError on stray
    high-byte/SJIS bytes in game text)."""
    data = open(dol_path, "rb").read()
    off = seg_off + (addr - seg_addr)
    end = data.index(b"\0", off, off + max_len)
    return data[off:end].decode("latin-1")


def hexdump(chunk: bytes, base_addr: int = 0, word_size: int = 4):
    for i in range(0, len(chunk), word_size):
        word = chunk[i : i + word_size]
        print(f"{base_addr + i:08x}: {word.hex()}")


def disasm(chunk: bytes, base_addr: int = 0):
    """Disassembles raw big-endian PowerPC (Gekko/Broadway) code, word by
    word, via capstone (CS_ARCH_PPC with CS_MODE_PS, CS_MODE_BOOKE). Always
    advances exactly 4 bytes per iteration, so it never desyncs or silently
    stops early even when it hits an opcode capstone doesn't recognize
    (embedded data, genuinely novel instructions) - those print as
    `.long 0xXXXXXXXX`.

    Requires capstone v6 (pip install "capstone>=6.0.0a"), not v5:
    - CS_MODE_PS makes capstone decode Gekko paired-single opcodes (psq_l/
      psq_lu/psq_st/psq_stu, the opcode-4 ps_* family) correctly, instead of
      misdecoding them as unrelated POWER ISA VSX instructions like
      `xsmsubasp`/`xxsel`. This mode flag exists since capstone 5.0.9 too,
      but v5's PPC backend has a separate, real bug (below) that makes v5
      unusable here regardless.
    - fcmpo/fcmpu (opcode 63, not Gekko-specific) fail to decode at all
      under v5 even with CS_MODE_PS (capstone-engine/capstone#3052) - fixed
      in v6's rewritten PPC backend.
    - CS_MODE_BOOKE is needed for `rfi` (used in this game's OS-level
      exception handlers) to decode under v6; without it, v6 regresses on
      this one instruction relative to v5 (which decoded it fine even
      without CS_MODE_BOOKE).
    All verified against this project's own retail DOL: with both mode
    flags, only 2 of 325552 instructions in the main .text segment fail to
    decode (both `0x7c000400` at 0x8011fb3c/0x8011fcd4 - capstone can't
    decode this word under v5 either, with or without CS_MODE_BOOKE/PS, so
    it's a pre-existing gap, not a v6 regression; not yet identified, may be
    literal data rather than an instruction). No hand-rolled fallback
    decoder is needed for anything else any more."""
    import capstone

    md = capstone.Cs(
        capstone.CS_ARCH_PPC,
        capstone.CS_MODE_BIG_ENDIAN
        | capstone.CS_MODE_32
        | capstone.CS_MODE_PS
        | capstone.CS_MODE_BOOKE,
    )
    md.detail = False
    for i in range(0, len(chunk) - 3, 4):
        addr = base_addr + i
        word_bytes = chunk[i : i + 4]
        insns = list(md.disasm(word_bytes, addr))
        if insns:
            insn = insns[0]
            print(f"{addr:08x}: {insn.bytes.hex():<10} {insn.mnemonic} {insn.op_str}")
        else:
            word = int.from_bytes(word_bytes, "big")
            print(f"{addr:08x}: {word_bytes.hex():<10} .long 0x{word:08x}  /* capstone could not decode */")


def disasm_dol(dol_path: str, text_addr: int, text_off: int, addr: int, size: int):
    """Convenience: read_dol_bytes + disasm in one call."""
    chunk = read_dol_bytes(dol_path, text_addr, text_off, addr, size)
    disasm(chunk, addr)


def find_address_taken_refs(dol_path: str, text_addr: int, text_off: int, text_size: int, targets, window: int = 10):
    """Scans a whole .text region for `lis rX, addr@ha` followed - within
    `window` instructions, NOT necessarily adjacent (MWCC's -O4 scheduler
    routinely interleaves independent instructions between the two halves of
    an address materialization, exactly like a normal @ha/@l SDA load) - by
    a `{addi,ori} rY, rX, addr@l` reading rX as its base register, whose
    combined 32-bit value equals one of `targets`. This is how a compiler
    builds a function's address to pass BY POINTER (qsort-style comparator, a
    function-pointer-table entry written at runtime, a callback registration)
    rather than calling it directly via `bl` - invisible to find_bl_callers.
    `targets` may be a single int or an iterable of ints (checking many
    addresses in one pass over .text is much cheaper than one pass per
    address). Returns {target: [(lis_addr, addi_addr), ...]} for every
    target with at least one hit (targets with zero hits are omitted).

    Conservative by construction (false negatives over false positives):
    if any intervening instruction's own destination-register field (bits
    25:21, the common rD slot for D-form/X-form arithmetic - close enough
    for a filter, not a full decoder) equals rX before the addi/ori is
    found, that lis is dropped as a candidate (rX was clobbered/reused for
    something else first) rather than risking a wrong pairing."""
    if isinstance(targets, int):
        targets = [targets]
    target_set = set(targets)
    data = read_dol_bytes(dol_path, text_addr, text_off, text_addr, text_size)
    hits = {}
    n = len(data)
    words = [int.from_bytes(data[i : i + 4], "big") for i in range(0, n - (n % 4), 4)]
    for i, w0 in enumerate(words):
        op0 = w0 >> 26
        if op0 != 15:  # addis (lis is addis with rA=0)
            continue
        rA0 = (w0 >> 16) & 0x1F
        if rA0 != 0:
            continue  # not a plain `lis`, a real addis with a base register
        rD = (w0 >> 21) & 0x1F
        if rD == 0:
            continue  # r0 as target of lis is almost always a false positive
        hi = w0 & 0xFFFF
        for j in range(i + 1, min(i + 1 + window, len(words))):
            w1 = words[j]
            op1 = w1 >> 26
            if op1 in (14, 24):  # addi (14) or ori (24)
                rA1 = (w1 >> 16) & 0x1F
                if rA1 == rD:
                    lo = w1 & 0xFFFF
                    if op1 == 14 and (lo & 0x8000):
                        lo -= 0x10000  # addi sign-extends; ori does not
                    addr = ((hi << 16) + lo) & 0xFFFFFFFF
                    if addr in target_set:
                        hits.setdefault(addr, []).append((text_addr + i * 4, text_addr + j * 4))
                    break
            # bail out of this lis's search window if rD looks clobbered
            # (crude rD-slot check, not a real operand decoder - see docstring)
            if (w1 >> 21) & 0x1F == rD and 14 <= op1 <= 63:
                break
    return hits


def find_bl_callers(dol_path: str, text_addr: int, text_off: int, text_size: int, target: int):
    """Scans a whole .text region for every 'bl' instruction (opcode 18, LK=1,
    AA=0) whose PC-relative target equals `target`. Returns a list of caller
    addresses. Much faster than disassembling every object individually."""
    data = read_dol_bytes(dol_path, text_addr, text_off, text_addr, text_size)
    callers = []
    for i in range(0, len(data) - 3, 4):
        word = int.from_bytes(data[i : i + 4], "big")
        opcode = word >> 26
        if opcode != 18:
            continue
        aa = (word >> 1) & 1
        lk = word & 1
        if not lk or aa:
            continue
        li = word & 0x03FFFFFC
        if li & 0x02000000:
            li -= 0x04000000  # sign extend 26-bit field
        addr = text_addr + i
        if (addr + li) == target:
            callers.append(addr)
    return callers


_SDA_LOAD_STORE_OPCODES = {
    32: ("lwz", False), 34: ("lbz", False), 36: ("stw", True), 38: ("stb", True),
    40: ("lhz", False), 42: ("lha", False), 44: ("sth", True),
    48: ("lfs", False), 50: ("lfd", False), 52: ("stfs", True), 54: ("stfd", True),
}


def find_sda_refs(
    dol_path: str,
    text_addr: int,
    text_off: int,
    text_size: int,
    target_addr: int,
    sda_base: int = 0x802A3C40,
    sda2_base: int = 0x802A48A0,
):
    """Scans a .text region for every D-form load/store instruction that
    references target_addr via r13 (small-data, sda_base=_SDA_BASE_) or r2
    (sda2_base=_SDA2_BASE_) relative addressing - the @sda21-style access
    MWCC emits for small globals. This is the data-reference analog of
    find_bl_callers: use it to answer "who reads/writes this global" instead
    of manually deriving offsets and grepping raw bytes each time.
    Returns a sorted list of (addr, mnemonic, reg, is_store, base_reg) tuples."""
    data = read_dol_bytes(dol_path, text_addr, text_off, text_addr, text_size)
    hits = []
    for base_reg, base_addr in ((13, sda_base), (2, sda2_base)):
        delta = target_addr - base_addr
        if not (-0x8000 <= delta < 0x8000):
            continue
        off_field = delta & 0xFFFF
        for opcode, (mnem, is_store) in _SDA_LOAD_STORE_OPCODES.items():
            for reg in range(32):
                word = (opcode << 26) | (reg << 21) | (base_reg << 16) | off_field
                pattern = struct.pack(">I", word)
                pos = 0
                while True:
                    idx = data.find(pattern, pos)
                    if idx == -1:
                        break
                    if idx % 4 == 0:
                        hits.append((text_addr + idx, mnem, reg, is_store, base_reg))
                    pos = idx + 1  # step by 1, not 4: a real hit can start right after a misaligned false match
    hits.sort()
    return hits


def find_sda_addr_taken_refs(
    dol_path: str,
    text_addr: int,
    text_off: int,
    text_size: int,
    target_addr: int,
    sda_base: int = 0x802A3C40,
    sda2_base: int = 0x802A48A0,
):
    """Scans a .text region for every plain `addi rD, r13/r2, imm` (opcode 14,
    rA != 0) that MATERIALIZES target_addr via small-data addressing, without
    a load/store - i.e. taking a small-data OBJECT's ADDRESS (a string literal,
    an array, `&global`) rather than reading/writing through it. This is the
    single-instruction sibling of find_address_taken_refs (which needs a
    lis+addi/ori PAIR for a full 32-bit address): since r13/r2 already hold
    sda_base/sda2_base, MWCC only needs one `addi` to build an address that's
    within +-0x8000 of either base. find_sda_refs is blind to this case since
    it only matches load/store opcodes, not addi. Returns a sorted list of
    (addr, rD, base_reg) tuples."""
    data = read_dol_bytes(dol_path, text_addr, text_off, text_addr, text_size)
    hits = []
    for base_reg, base_addr in ((13, sda_base), (2, sda2_base)):
        delta = target_addr - base_addr
        if not (-0x8000 <= delta < 0x8000):
            continue
        off_field = delta & 0xFFFF
        for rD in range(32):
            word = (14 << 26) | (rD << 21) | (base_reg << 16) | off_field
            pattern = struct.pack(">I", word)
            pos = 0
            while True:
                idx = data.find(pattern, pos)
                if idx == -1:
                    break
                if idx % 4 == 0:
                    hits.append((text_addr + idx, rD, base_reg))
                pos = idx + 1
    hits.sort()
    return hits


def compile_test(flags: list, src_path: str, out_path: str = None, version: str = "2.6") -> str:
    """Compiles src_path with build/compilers/GC/<version>/mwcceppc.exe (version
    defaults to 2.6, the compiler this project actually builds with) and the
    given extra flags (base flags like -proc gekko/-fp hardware/-nodefaults are
    NOT added automatically - pass everything you need). Returns out_path.
    If out_path is None, writes to a fresh temp file and returns that path."""
    if out_path is None:
        with tempfile.NamedTemporaryFile(suffix=".o", delete=False) as f:
            out_path = f.name
    exe = os.path.abspath(f"build/compilers/GC/{version}/mwcceppc.exe")
    subprocess.run([exe, "-c", *flags, "-o", out_path, src_path], capture_output=True)
    return out_path


def raw_symbol_bytes(path: str, symbol: str):
    """Returns (bytes, sec_shndx, sym_value) for `symbol` in a relocatable
    .o's own section (found via list_symbols' (value, size, shndx)),
    independent of objdiff-cli. Raises if the symbol isn't found."""
    data = _read_cached(path)
    sections, shstrtab_off = read_elf_sections(data)
    for name, value, size, info, shndx, secname in list_symbols(path, symbol):
        if name == symbol and 0 < shndx < len(sections):
            sec_off = sections[shndx][2]
            return data[sec_off + value : sec_off + value + size], shndx, value
    raise ValueError(f"symbol {symbol!r} not found in {path}")


_RELOC_CACHE = {}


def read_relocations(path: str, target_shndx: int, locate_data: bool = False):
    data = _read_cached(path)
    key = (path, id(data), target_shndx, locate_data)
    if key not in _RELOC_CACHE:
        _RELOC_CACHE[key] = _read_relocations(data, target_shndx, locate_data)
    return _RELOC_CACHE[key]


def _read_relocations(data: bytes, target_shndx: int, locate_data: bool):
    """Returns {r_offset: (sym_name, r_type, r_addend)} for every RELA entry
    in whichever .rela<section> targets section index target_shndx (PPC EABI
    .o files use SHT_RELA, 12-byte entries: r_offset/r_info/r_addend).

    With `locate_data`, a target defined in one of the object's own data
    sections is reported as `<section+offset>` with the addend folded in,
    instead of by name. The name of such a target says nothing about the
    linked bytes: MWCC numbers its labels per compile (`@238`, `lens$59`),
    dtk names some of retail's (`kPointTwo` where we have `@406`) and can
    duplicate them, and MWCC sometimes refers to the section symbol plus an
    offset (`...data.0`). Where it lives is what matters."""
    sections, shstrtab_off = read_elf_sections(data)
    symtab_off = symtab_size = strtab_off = None
    for name_off, typ, off, size, link, addr in sections:
        if get_str(data, name_off, shstrtab_off) == ".symtab":
            symtab_off, symtab_size, symtab_strtab_idx = off, size, link
            strtab_off = sections[symtab_strtab_idx][2]
    out = {}
    for idx, (name_off, typ, off, size, link, addr) in enumerate(sections):
        if typ != 4:  # SHT_RELA
            continue
        # sh_info (not unpacked by read_elf_sections) holds the target section
        # index for SHT_RELA; re-read it directly from the section header.
        e_shoff = struct.unpack(">I", data[0x20:0x24])[0]
        e_shentsize = struct.unpack(">H", data[0x2E:0x30])[0]
        sh_info = struct.unpack_from(">I", data, e_shoff + idx * e_shentsize + 0x1C)[0]
        if sh_info != target_shndx:
            continue
        for j in range(0, size, 12):
            r_offset, r_info, r_addend = struct.unpack_from(">III", data, off + j)
            sym_idx = r_info >> 8
            r_type = r_info & 0xFF
            sym_base = symtab_off + sym_idx * 16
            sname_off = struct.unpack_from(">I", data, sym_base)[0]
            sym_name = get_str(data, sname_off, strtab_off) if sname_off else ""
            if locate_data:
                st_value = struct.unpack_from(">I", data, sym_base + 4)[0]
                st_shndx = struct.unpack_from(">H", data, sym_base + 14)[0]
                if 0 < st_shndx < len(sections):
                    secname = get_str(data, sections[st_shndx][0], shstrtab_off)
                    if secname in _DATA_SECTIONS:
                        out[r_offset] = (f"<{secname}+{st_value + r_addend:#x}>", r_type, 0)
                        continue
            out[r_offset] = (sym_name, r_type, r_addend)
    return out


_DATA_SECTIONS = {".data", ".sdata", ".sdata2", ".rodata", ".bss", ".sbss", ".sbss2"}


_SYMBOLS_TXT_ADDR_CACHE = None


def _symbols_txt_name_to_addr():
    """Parses config/GKREB2/symbols.txt into {name: address}. Cached per
    process. Used to resolve a relocation's target symbol NAME to its real
    address, so two differently-named symbols at the SAME real address
    (e.g. retail's auto-suffixed `__OSArenaHi_8029C218` passthrough name vs
    our clean `__OSArenaHi`) compare as identical instead of a false
    mismatch - dtk itself doesn't care about the name, only the resolved
    address, and this project's own ground-truth check shouldn't either."""
    global _SYMBOLS_TXT_ADDR_CACHE
    if _SYMBOLS_TXT_ADDR_CACHE is not None:
        return _SYMBOLS_TXT_ADDR_CACHE
    out = {}
    path = os.path.join(os.path.dirname(__file__), "..", "config", "GKREB2", "symbols.txt")
    try:
        with open(path, encoding="utf-8") as f:
            for line in f:
                line = line.strip()
                if not line or "=" not in line or ":" not in line:
                    continue
                name, rest = line.split("=", 1)
                name = name.strip()
                if ":" not in rest:
                    continue
                addr_part = rest.split(":", 1)[1].strip()
                addr_str = addr_part.split(";", 1)[0].split()[0]
                try:
                    out[name] = int(addr_str, 16)
                except ValueError:
                    continue
    except FileNotFoundError:
        pass
    _SYMBOLS_TXT_ADDR_CACHE = out
    return out


def _resolve_symbol_name_to_addr(name):
    """Resolves a relocation-target symbol NAME to its real numeric address,
    trying two sources in order:
    1. dtk's own auto-generated display-name convention: an anonymous
       symbol gets displayed as `<basename>_<8 hex digits>` (e.g.
       `__OSArenaHi_8029C218`, `FifoObj_8026B240`) - the trailing 8 hex
       digits (possibly after a `$N` local-static disambiguator, e.g.
       `resetFuncRegistered$70_8029C4D4`) ARE the real address; this is a
       display-only suffix dtk invents on the fly, so it never appears as a
       literal symbols.txt entry and must be parsed out directly rather
       than looked up.
    2. config/GKREB2/symbols.txt, for a real, explicitly-named symbol - also
       a real ADDRESS-based name (e.g. `lbl_80167B98`) that MWCC appends its
       OWN `$N` local-static disambiguator directly onto (`lbl_80167B98$11`)
       when the same source file gains/loses other function-local statics
       (e.g. after a file-fusion merge) - stripped here BEFORE the trailing-
       8-hex-digit check below, since `$N` glued onto the address's own tail
       would otherwise swallow it and prevent resolution (name$N_ADDRESS,
       the case in bullet 1 above, is unaffected: its `$N` sits mid-name,
       never at the very end).
    Returns None if neither source resolves it (keep the raw name as a
    fallback in that case - still correct for a symbol that's genuinely
    the same clean name on both sides)."""
    base = name
    head, sep, suffix = base.rpartition("$")
    if sep and suffix.isdigit():
        base = head
    tail = base.rsplit("_", 1)[-1] if "_" in base else ""
    if len(tail) == 8:
        try:
            return int(tail, 16)
        except ValueError:
            pass
    addrs = _symbols_txt_name_to_addr()
    return addrs.get(base)


_SECTION_LOCAL_NAME_RE = re.compile(r"^\.\.\.(\w+)\.(\d+)$")
_SECTION_LOCAL_SYMBOL_CACHE = {}


def _resolve_section_local_symbol(path, name):
    """Resolves a section-relative relocation name (MWCC's own synthetic
    form for a same-object reference it emits against the SECTION symbol
    plus offset rather than the real data symbol, e.g. `...bss.0` meaning
    ".bss section, offset 0") to the real named STT_OBJECT/STT_FUNC symbol
    that occupies that exact (section, offset) in `path`'s own symtab, so it
    can be resolved through the normal name pipeline afterward. This is the
    other half of the "same real address, different relocation name" false
    positive `_reloc_key` already handles for dtk-auto-suffix/symbols.txt
    aliasing - here both aliases live in the SAME object, just one of them
    (the section-symbol form) never got a real name from the linker at all.
    Returns the real name, or the original `name` unchanged if it doesn't
    match the pattern, the object can't be read, or the offset doesn't
    resolve to exactly one real symbol (ambiguous - safer to fall back to
    comparing the raw section-relative form as-is)."""
    m = _SECTION_LOCAL_NAME_RE.match(name)
    if not m:
        return name
    section, offset = "." + m.group(1), int(m.group(2))
    cache_key = (path, section, offset)
    if cache_key in _SECTION_LOCAL_SYMBOL_CACHE:
        return _SECTION_LOCAL_SYMBOL_CACHE[cache_key]
    matches = []
    try:
        for sym_name, value, size, info, shndx, secname in list_symbols(path):
            if sym_name and secname == section and value == offset and (info & 0xF) in (1, 2):
                matches.append(sym_name)
    except (FileNotFoundError, OSError):
        pass
    resolved = matches[0] if len(matches) == 1 else name
    _SECTION_LOCAL_SYMBOL_CACHE[cache_key] = resolved
    return resolved


_DEFINED_SYMBOLS_CACHE = {}


def _defined_symbols(path):
    """Names of symbols DEFINED (not merely referenced) in the object at path."""
    if path not in _DEFINED_SYMBOLS_CACHE:
        data = open(path, "rb").read()
        sections, _ = read_elf_sections(data)
        out = set()
        for sec in sections:
            if sec[1] != 2:  # SHT_SYMTAB
                continue
            off, size, strtab = sec[2], sec[3], sections[sec[4]][2]
            for i in range(size // 16):
                name_off, _val, _sz, _info, _other, shndx = struct.unpack(">IIIBBH", data[off + i * 16 : off + i * 16 + 16])
                if shndx != 0:
                    out.add(get_str(data, name_off, strtab))
        _DEFINED_SYMBOLS_CACHE[path] = out
    return _DEFINED_SYMBOLS_CACHE[path]


def _is_shadow_static(name, t_reloc, target_path):
    """True when `name` is an MWCC function-local static `X$N` but retail's
    relocation at the same spot targets a symbol retail's own object does NOT
    define - i.e. our source carries a private copy of data retail keeps in
    another unit (an m2c artifact that reads zeroes/stale data at runtime),
    not the same object. `_resolve_symbol_name_to_addr` strips `$N` and would
    otherwise treat the two as equal."""
    head, sep, suffix = name.rpartition("$")
    if not (sep and suffix.isdigit()):
        return False
    defined = _defined_symbols(target_path)
    return any(r[0] not in defined for r in t_reloc)


def _reloc_key(reloc, path=None):
    """Turns a (name, type, addend) relocation tuple into a comparison key
    that resolves the name to its real address when possible, falling back
    to the raw name otherwise - so two differently-named aliases of the
    same real address (dtk's auto-suffixed passthrough name vs our clean
    symbols.txt name, a section-relative `...bss.0` form vs the real data
    symbol it refers to, or vice versa) compare equal instead of a false
    "relocation differs". `path` (the .o this relocation came from) is
    needed to resolve the section-relative form - omit it to skip that step
    (e.g. when the name is already known not to need it)."""
    name, r_type, r_addend = reloc
    if path is not None:
        name = _resolve_section_local_symbol(path, name)
    resolved = _resolve_symbol_name_to_addr(name)
    return (resolved if resolved is not None else name, r_type, r_addend)


def _fix_target_base_order(target_path: str, base_path: str):
    """Sanity-checks (and if needed, corrects) which of target_path/base_path
    is really the retail reference vs. our own compile, based on this
    project's build layout convention (build/GKREB2/obj/ = retail
    passthrough, build/GKREB2/src/ = our compile - see
    kero_viinit_and_link_model memory).

    This exists because it's trivially easy to call `diff`/`rawdiff` with
    the two paths backwards, and every downstream label ("REAL GAME
    (target)" / relocation-differs target=/base=) then confidently reports
    the wrong side as retail with no indication anything is off - this bit
    a real investigation once (see verify_disasm_before_trusting memory:
    the __GXSetViewport __fmadds false lead). Rather than rely on always
    remembering the right argument order, detect the obj/ vs src/ path
    convention here and auto-correct, printing a loud warning so it's never
    silently wrong.

    Returns (target_path, base_path), possibly swapped from the input."""

    def _role(path):
        norm = path.replace("\\", "/")
        if "/obj/" in norm:
            return "obj"
        if "/src/" in norm:
            return "src"
        return None

    t_role, b_role = _role(target_path), _role(base_path)
    if t_role == "src" and b_role == "obj":
        print(
            f"WARNING: elfutil.py diff/rawdiff arguments look swapped "
            f"({target_path!r} is under src/ [ours], {base_path!r} is under "
            f"obj/ [retail]) - auto-correcting so target=retail, base=ours. "
            f"Pass obj/ first, src/ second to silence this.",
            file=sys.stderr,
        )
        return base_path, target_path
    return target_path, base_path


def raw_bytes_match(target_path: str, base_path: str, symbol: str):
    """Byte-for-byte AND relocation-aware ground truth for whether `symbol`
    really compiles identically, bypassing objdiff-cli entirely. Handles two
    distinct failure modes objdiff-cli's own display can get wrong:
    1. Intra-function branches (bl/b/bne/...) are resolved by the assembler
       at assemble time (no relocation entry) - raw bytes alone are the
       correct ground truth, and objdiff-cli can show a false-positive
       mismatch here even when bytes are identical (see
       objdiff_branch_target_false_positive memory).
    2. Cross-section/external references (e.g. `lis r3, str@ha` addressing a
       string literal in .rodata) are deferred to link time - the assembler
       zeroes the immediate field and emits a relocation entry instead, so
       comparing raw bytes alone is BLIND to a real difference in which
       symbol the relocation targets (two different targets both show as
       0x00000000 pre-link). This function cross-checks relocation entries
       (target symbol name + addend) for any word that has one, on either
       side, instead of trusting the zeroed placeholder bytes.
    FIXED 2026-08-31, two separate bugs found in one project-wide audit
    (see kero_raw_bytes_match_two_bugs_fixed memory for the full story):
    1. (found by a background agent doing DVD-cluster work) for D-form
       instructions (lis/addi/lwz/stw/... with an ADDR16_LO(4)/ADDR16_HI(5)/
       ADDR16_HA(6)/EMB_SDA21(109) relocation), the relocation only covers
       the LOWER half-word (the 16-bit immediate, at byte offset+2..+4) -
       the UPPER half-word (opcode + rD/rS + rA, byte offset+0..+2) is NOT
       part of the relocation and was previously skipped entirely once ANY
       relocation was found in the word, hiding real differences like
       `lis r3, X@ha` vs `lis r4, X@ha` (same relocation, different
       register - a real byte difference). Now compared as plain raw bytes
       even when a matching half-word relocation is present. R_PPC_ADDR32(1)
       legitimately covers the whole word (nothing left to compare);
       R_PPC_REL24(11)/REL14(12) branch relocations are left as-is - a
       branch's opcode has no register-selection freedom the way a D-form
       instruction does, so there's no analogous blind spot there.
    2. (found immediately after, via a project-wide sweep of all 362
       Matching-labeled files using fix #1 - 24 functions showed a NEW
       "relocation differs" diff that dtk's own report.json said were still
       100%) the relocation-tuple comparison compared raw symbol NAMES, not
       resolved addresses - so retail's own auto-suffixed passthrough name
       for an unnamed symbol (e.g. `__OSArenaHi_8029C218`) never equalled
       our clean symbols.txt name for the SAME real address
       (`__OSArenaHi`), a false "relocation differs" even though both sides
       link to the identical byte. Now resolves both names through
       symbols.txt (see `_reloc_key`/`_resolve_symbol_name_to_addr`) before
       comparing, falling back to the raw name if either isn't resolvable.
       All 24 false positives from the sweep were confirmed to be this bug,
       not real regressions - fixing it made 8 of them line back up with
       dtk's own 100% verdict.
    FIXED: a same-object `static`/non-`static` global reference (e.g.
    `Scb` in OSRtc.c, `HeapArray` in OSAlloc.c) can compile to a
    section-relative relocation (`...bss.0`, meaning ".bss section, offset
    0") instead of a reference to the real named symbol - `_reloc_key`
    resolves this side of the comparison too now, via
    `_resolve_section_local_symbol` (looks up which real symbol in that
    SAME object occupies that exact section+offset before the usual
    dtk-suffix/symbols.txt resolution runs).
    Returns (identical: bool, diffs: [(word_offset, reason), ...])."""
    # Relocation types whose immediate field is ONLY the lower half-word of
    # its 4-byte instruction word: R_PPC_ADDR16_LO, _HI, _HA, R_PPC_EMB_SDA21.
    HALFWORD_LO_RELOC_TYPES = {4, 5, 6, 109}

    t, t_shndx, t_val = raw_symbol_bytes(target_path, symbol)
    b, b_shndx, b_val = raw_symbol_bytes(base_path, symbol)
    t_relocs = read_relocations(target_path, t_shndx, locate_data=True)
    b_relocs = read_relocations(base_path, b_shndx, locate_data=True)
    def relocs_in_word(relocs, sym_val, i):
        # PPC ADDR16_HA/LO relocations target the half-word *within* an
        # instruction (offset+2), not the instruction's own word-aligned
        # start - so scan all 4 byte offsets in this word, not just i.
        return [relocs[sym_val + i + k] for k in range(4) if (sym_val + i + k) in relocs]

    diffs = []
    for i in range(0, min(len(t), len(b)), 4):
        t_reloc = relocs_in_word(t_relocs, t_val, i)
        b_reloc = relocs_in_word(b_relocs, b_val, i)
        if t_reloc or b_reloc:
            shadow = [r for r in b_reloc if _is_shadow_static(r[0], t_reloc, target_path)]
            if shadow:
                diffs.append((i, f"shadow static copy: base references its own function-local "
                                 f"{shadow[0][0]} where retail references the real {shadow[0][0].rpartition('$')[0]} "
                                 f"defined elsewhere: target={t_reloc} base={b_reloc}"))
                continue
            t_keys = [_reloc_key(r, target_path) for r in t_reloc]
            b_keys = [_reloc_key(r, base_path) for r in b_reloc]
            if t_keys != b_keys:
                diffs.append((i, f"relocation differs: target={t_reloc} base={b_reloc}"))
                continue
            # Same relocation on both sides - if it's a half-word-only type,
            # the non-relocated upper half-word can still legitimately
            # differ (e.g. a different register) and must be compared.
            reloc_types = {r[1] for r in t_reloc}
            if reloc_types and reloc_types <= HALFWORD_LO_RELOC_TYPES:
                if t[i : i + 2] != b[i : i + 2]:
                    diffs.append((i, "raw bytes differ (non-relocated half of relocated word)"))
            continue
        if t[i : i + 4] != b[i : i + 4]:
            diffs.append((i, "raw bytes differ"))
    if len(t) != len(b):
        diffs.append((min(len(t), len(b)), f"length differs: target={len(t)} base={len(b)}"))
    return len(diffs) == 0 and len(t) == len(b), diffs


def register_only_diff(target_path: str, base_path: str, symbol: str):
    """Classifies how `symbol` differs between two objects, for the "register
    numbering only" NonMatching note. Disassembles both copies with capstone
    and compares them instruction by instruction with every GPR/FPR number
    replaced by `R`. Relocated immediates are zero in both .o files, so they
    compare equal; use rawdiff to check the relocation targets.
    Returns (verdict, mismatches) where verdict is "identical",
    "register-only", "size" (different instruction counts) or "structural",
    and mismatches is [(offset, target_text, base_text), ...] for the
    normalized lines that differ."""
    import re
    import capstone

    md = capstone.Cs(
        capstone.CS_ARCH_PPC,
        capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_32 | capstone.CS_MODE_PS | capstone.CS_MODE_BOOKE,
    )

    def lines(path):
        chunk = raw_symbol_bytes(path, symbol)[0]
        out = []
        for i in range(0, len(chunk) - 3, 4):
            insns = list(md.disasm(chunk[i : i + 4], i))
            out.append(f"{insns[0].mnemonic} {insns[0].op_str}" if insns else chunk[i : i + 4].hex())
        return chunk, out

    t_bytes, t_lines = lines(target_path)
    b_bytes, b_lines = lines(base_path)
    if t_bytes == b_bytes:
        return "identical", []
    norm = lambda text: re.sub(r"\b[rf]\d+\b", "R", text)
    mismatches = [
        (i * 4, t, b) for i, (t, b) in enumerate(zip(t_lines, b_lines)) if norm(t) != norm(b)
    ]
    if len(t_lines) != len(b_lines):
        return "size", mismatches
    return ("structural" if mismatches else "register-only"), mismatches


def small_data_addressing_mismatches(report_path="build/GKREB2/report.json"):
    """For every unit with a non-matching function, compares how each symbol
    is addressed in retail (build/GKREB2/obj) and in our build
    (build/GKREB2/src): full `lis`/`addi` (@ha) or small-data (@sda21). A
    symbol addressed differently usually has the wrong declared size (an
    extern of at most 8 bytes is addressed as small data; an unsized or
    larger one is not) or the wrong type (a pointer re-declared as an
    array). Returns [(unit, retail_ha_ours_sda, retail_sda_ours_ha), ...]."""
    import json
    import os
    import re
    import subprocess
    import tempfile

    dtk = _tool_path("dtk")
    report = json.load(open(report_path))

    def addressing(path):
        ha, sda = set(), set()
        with tempfile.TemporaryDirectory() as tmp:
            out = os.path.join(tmp, "o.s")
            subprocess.run([dtk, "elf", "disasm", path, out], capture_output=True)
            if not os.path.exists(out):
                return ha, sda
            for m in re.finditer(r"([A-Za-z_][\w.$]*)@(ha|sda21)", open(out, encoding="utf-8").read()):
                (ha if m.group(2) == "ha" else sda).add(m.group(1))
        return ha, sda

    results = []
    for unit in report["units"]:
        fuzzy = [f.get("fuzzy_match_percent", 0) for f in unit.get("functions", [])]
        if not fuzzy or min(fuzzy) == 100:
            continue
        name = unit["name"].split("/", 1)[1]
        target = f"build/GKREB2/obj/{name}.o"
        base = f"build/GKREB2/src/{name}.o"
        if not (os.path.exists(target) and os.path.exists(base)):
            continue
        t_ha, t_sda = addressing(target)
        b_ha, b_sda = addressing(base)
        a, b = sorted(t_ha & b_sda), sorted(t_sda & b_ha)
        if a or b:
            results.append((name, a, b))
    return results


def diff_symbol(target_path: str, base_path: str, symbol: str, full: bool = False):
    """Diffs `symbol` between target_path (real game object) and base_path (our
    compiled object) using objdiff-cli. Prints a side-by-side instruction diff
    (unless full=False, which only prints mismatching lines) and returns the
    (mismatch_count, total_count) tuple.

    CAVEAT (confirmed via raw_bytes_match, see objdiff_branch_target_false_positive
    memory): objdiff-cli can report a mismatch on an intra-function branch
    instruction (mnemonic identical, only the displayed target address
    differs) between two separately-compiled/unlinked .o files even when the
    raw encoded bytes are 100% identical - likely a difference in how it
    resolves/labels a relative branch target absent a real link. When the
    only mismatches reported are branch instructions, this function
    automatically cross-checks with raw_bytes_match and prints a note; trust
    that note over the instruction-count line above it."""
    exe = _tool_path("objdiff-cli")
    with tempfile.NamedTemporaryFile(suffix=".json", delete=False) as f:
        out_path = f.name
    subprocess.run(
        [exe, "diff", "-1", target_path, "-2", base_path, symbol, "-o", out_path, "--format", "json-pretty"],
        capture_output=True,
    )
    import json

    try:
        with open(out_path) as fh:
            data = json.load(fh)
    finally:
        os.remove(out_path)

    def instrs(side):
        for sym in data[side]["symbols"]:
            if sym["name"] == symbol:
                return sym.get("instructions", [])
        return []

    def present(side):
        return any(sym["name"] == symbol for sym in data[side]["symbols"])

    for side, path in (("left", target_path), ("right", base_path)):
        if not present(side):
            print(f"{symbol} not found in {path}")
            return None, 0

    left, right = instrs("left"), instrs("right")
    # zip() below stops at the shorter side; the extra instructions are
    # mismatches too.
    mismatches = abs(len(left) - len(right))
    print(f"{'REAL GAME (target)':<40}{'OUR SOURCE (base)'}")
    print("-" * 80)
    for a, b in zip(left, right):
        fa = a.get("instruction", {}).get("formatted", "")
        fb = b.get("instruction", {}).get("formatted", "")
        mark = fa == fb
        if not mark:
            mismatches += 1
        if full or not mark:
            print(f"{fa:<38}{'  ' if mark else '<>'}  {fb}")
    print(f"\n{mismatches} mismatches of {len(left)} instructions")

    if mismatches > 0:
        try:
            identical, diffs = raw_bytes_match(target_path, base_path, symbol)
            if identical:
                print(
                    "NOTE: raw_bytes_match (byte- and relocation-aware) says the actual "
                    "compiled output IS identical - the mismatch(es) above are objdiff-cli "
                    "display artifacts, not real differences. Trust this, not the count above."
                )
            else:
                print(f"NOTE: raw_bytes_match confirms {len(diffs)} real difference(s), not a display artifact:")
                for off, reason in diffs:
                    print(f"  +0x{off:x}: {reason}")
        except ValueError:
            pass  # symbol not resolvable via raw section lookup (e.g. spans multiple sections) - skip the cross-check

    return mismatches, len(left)


# ---------------------------------------------------------------------------
# File fusion and symbol renaming
#
# These automate the mechanical, error-prone bookkeeping that repeated
# manual/agent-driven file-fusion and rename passes kept getting wrong:
# splits.txt/configure.py/symbols.txt staying in sync, brace-matched
# (not line-based) dedup of typedefs so two different anonymous typedefs
# sharing an opening line don't corrupt each other, comment-depth-aware
# scanning so a multi-line trailing comment on an extern doesn't get
# truncated, and a project-wide (not single-file) identifier rename so a
# stray K&R-style caller or an extern redeclaration elsewhere in src/
# doesn't silently keep the old name until a link failure surfaces it.
# ---------------------------------------------------------------------------

import re as _re


def split_c_top_level(text: str):
    """Split C source `text` into a list of (kind, chunk_text) tuples, where
    kind is 'directive' (#include/#define line), 'decl' (top-level statement
    ending in ';', e.g. extern/typedef/global), or 'func' (a top-level
    function definition, brace-matched body, no trailing ';').

    A comment block immediately preceding a chunk (its own doc comment) is
    glued onto that chunk's text rather than emitted separately - this is
    what lets a per-function @note doc comment survive a fuse/re-split
    intact. Brace depth and string/char/line/block-comment state are
    tracked char-by-char so a brace or ';' inside a comment or string
    literal never causes a false split; only what's inside a function body
    is opaque (never descended into), so a function-local extern (this
    project's convention for resolving a conflicting cross-TU prototype)
    is preserved as part of that function's own chunk, not hoisted out.
    """
    chunks = []
    n = len(text)
    i = 0
    top_start = 0
    pending_comment = ""
    in_line_comment = False
    in_block_comment = False
    in_string = False
    in_char = False
    brace_depth = 0

    def is_directive_start(start):
        # lstrip() (not just " \t") - a blank line can sit between the
        # previous split point and this '#', and a bare '\n' must not
        # block recognizing the directive that follows it.
        return text[start:].lstrip().startswith("#")

    def emit(end, kind):
        nonlocal top_start, pending_comment
        body = text[top_start:end]
        if body.strip():
            chunks.append((kind, pending_comment + body))
            pending_comment = ""
        elif pending_comment.strip() and kind != "_ws":
            chunks.append((kind, pending_comment + body))
            pending_comment = ""
        top_start = end

    while i < n:
        c = text[i]
        if in_line_comment:
            if c == "\n":
                in_line_comment = False
            i += 1
            continue
        if in_block_comment:
            if c == "*" and i + 1 < n and text[i + 1] == "/":
                in_block_comment = False
                i += 2
                continue
            i += 1
            continue
        if in_string:
            if c == "\\":
                i += 2
                continue
            if c == '"':
                in_string = False
            i += 1
            continue
        if in_char:
            if c == "\\":
                i += 2
                continue
            if c == "'":
                in_char = False
            i += 1
            continue

        if c == "/" and i + 1 < n and text[i + 1] == "/":
            in_line_comment = True
            i += 2
            continue
        if c == "/" and i + 1 < n and text[i + 1] == "*":
            in_block_comment = True
            i += 2
            continue
        if c == '"':
            in_string = True
            i += 1
            continue
        if c == "'":
            in_char = True
            i += 1
            continue

        if brace_depth == 0:
            if c == "#" and not _re.sub(r"/\*.*?\*/|//[^\n]*", "", text[top_start:i], flags=_re.S).strip():
                # a directive runs to the first newline not continued by a
                # backslash; braces inside a multi-line #define are its own
                j = i
                while True:
                    j = text.find("\n", j)
                    if j == -1:
                        j = n
                        break
                    if text[:j].rstrip("\r").endswith("\\"):
                        j += 1
                        continue
                    # a trailing /* comment that wraps onto further lines
                    line = text[text.rfind("\n", 0, j) + 1:j]
                    if line.rfind("/*") > line.rfind("*/"):
                        close = text.find("*/", j)
                        if close != -1:
                            j = close + 2
                            continue
                    break
                # a conditional block (#if ... #endif) is one unit: split or
                # deduplicated line by line it would come out unbalanced
                if _re.match(r"#\s*if", text[i:]):
                    depth = 0
                    for m in _re.finditer(r"^[ \t]*#\s*(if|ifdef|ifndef|endif)\b[^\n]*\n?", text[i:], _re.M):
                        depth += 1 if m.group(1) != "endif" else -1
                        if depth == 0:
                            j = i + m.end() - 1
                            break
                emit(min(j + 1, n), "directive")
                i = min(j + 1, n)
                continue
            if c == "{":
                brace_depth = 1
                i += 1
                continue
            if c == ";":
                kind = "directive" if is_directive_start(top_start) else "decl"
                # a comment that starts on the same line belongs to this
                # declaration, even if it wraps onto further lines
                end = i + 1
                j = end
                while j < n and text[j] in " \t":
                    j += 1
                if text.startswith("/*", j) and text.find("*/", j + 2) != -1:
                    end = text.find("*/", j + 2) + 2
                elif text.startswith("//", j):
                    end = text.find("\n", j) if text.find("\n", j) != -1 else n
                emit(end, kind)
                i = end
                continue
            if c == "\n" and is_directive_start(top_start):
                stripped = text[top_start:i]
                if stripped.strip():
                    emit(i + 1, "directive")
                i += 1
                continue
            if c == "\n" and not text[top_start:i].strip():
                # pure whitespace since the last split point - if a comment
                # was pending (a standalone doc-comment block) and now a
                # blank line follows it with nothing else, keep it pending;
                # a NEW comment run needs to be captured separately below.
                i += 1
                continue
            i += 1
            continue
        else:
            # inside a function/struct body - opaque except for nested
            # braces (still needs comment/string state above to avoid
            # miscounting braces embedded in a string/comment inside the
            # body, which is already handled by the checks above running
            # first every iteration).
            if c == "{":
                brace_depth += 1
                i += 1
                continue
            if c == "}":
                brace_depth -= 1
                i += 1
                if brace_depth == 0:
                    # peek past a trailing typedef name / array suffix up to
                    # the next ';' (e.g. `} Name;` / `} Name[4];`); otherwise
                    # this is a function's closing brace - split right here.
                    j = i
                    while j < n and (text[j].isspace() or text[j].isalnum() or text[j] in "_[]"):
                        if text[j] == ";":
                            break
                        j += 1
                    if j < n and text[j] == ";":
                        emit(j + 1, "decl")
                        i = j + 1
                    else:
                        emit(i, "func")
                continue
            i += 1
            continue

    tail = text[top_start:]
    if tail.strip() or pending_comment.strip():
        chunks.append(("trailing", pending_comment + tail))

    # Second pass: comment-only chunks (a 'decl'/'directive' chunk whose
    # body, once you strip comments, is empty) get folded into the next
    # chunk's leading text instead of standing alone - this is how a
    # function's own doc comment travels with it through a fuse.
    def _strip_comments(s):
        return _re.sub(r"/\*.*?\*/|//[^\n]*", "", s, flags=_re.S)

    merged = []
    carry = ""
    for kind, body in chunks:
        if kind in ("decl", "trailing") and not _strip_comments(body).strip():
            carry += body
            continue
        merged.append((kind, carry + body))
        carry = ""
    if carry.strip():
        merged.append(("trailing", carry))

    return merged


def _extern_symbol_name(decl_text: str):
    """Best-effort symbol name out of a top-level `extern ...;` declaration,
    for cross-file conflict detection during fuse. Returns None if it
    doesn't look like a simple extern function/variable declaration."""
    body = _re.sub(r"/\*.*?\*/|//[^\n]*", "", decl_text, flags=_re.S).strip()
    if not body.startswith("extern"):
        return None
    m = _re.search(r"\b(\w+)\s*(\(|\[|;)", body[len("extern"):])
    return m.group(1) if m else None


def _read_splits(splits_path: str):
    """Parse config/GKREB2/splits.txt into an ordered list of
    (file_key, heading_line, section_lines_text) where file_key is e.g.
    'game/Foo.c' (the text between 'game/Foo.c:' heading) - preserves
    everything verbatim for exact reassembly."""
    text = open(splits_path, encoding="utf-8").read()
    entries = []
    for m in _re.finditer(r"^([\w./]+\.c):\n((?:[ \t]+\..*\n)*)\n?", text, flags=_re.M):
        entries.append((m.group(1), m.start(), m.end(), m.group(0)))
    return text, entries


def _parse_text_range(section_text: str):
    """Pull the sole `.text start:0xN end:0xM` line out of a splits.txt
    entry's section body. Returns (start, end) or None if the entry has
    other sections too (.data/.bss/.rodata/...) or more than one .text
    range - those are too risky to auto-fuse and must be handled by hand."""
    lines = [l for l in section_text.splitlines() if l.strip()]
    if len(lines) != 1:
        return None
    m = _re.match(r"\s*\.text\s+start:(0x[0-9A-Fa-f]+)\s+end:(0x[0-9A-Fa-f]+)\s*$", lines[0])
    if not m:
        return None
    return int(m.group(1), 16), int(m.group(2), 16)


def fuse_files(new_name: str, dir_prefix: str, file_names: list, src_root: str = "src",
               splits_path: str = "config/GKREB2/splits.txt", configure_path: str = "configure.py",
               dry_run: bool = False):
    """Fuse N address-contiguous single/multi-function source files into one
    new file, collapsing their splits.txt and configure.py entries.

    file_names: base names without '.c', in address order (game files are
      merged highest address first, for deferred codegen), e.g.
      ["fn_80028138", "fn_8002817C"] for src/<dir_prefix>/fn_80028138.c etc.
    dir_prefix: the splits.txt/configure.py directory, e.g. "game" or
      "dolphin/gx".

    Refuses (raises ValueError) rather than guesses when: a file's
    splits.txt entry has anything but exactly one .text range (other
    sections need manual handling), the files aren't exactly address-
    contiguous (file[i].end must equal file[i+1].start), or the new
    filename already has a splits.txt/configure.py entry.

    Always writes the new object as NonMatching with a TODO summary
    comment - fusion is a pure source reorganization and never itself
    proves byte-exactness, so Matching must be set by hand only after
    independently reverifying every function post-merge.

    Prints a summary including any cross-file extern prototype CONFLICTs
    (same symbol name, different declaration text) it found and left for
    manual resolution rather than silently picking one.
    """
    paths = [os.path.join(src_root, dir_prefix, f"{f}.c") for f in file_names]
    for p in paths:
        if not os.path.isfile(p):
            raise ValueError(f"missing source file: {p}")

    splits_text, entries = _read_splits(splits_path)
    entry_by_key = {k: (start, end, raw) for (k, start, end, raw) in entries}
    ranges = []
    used_entries = []
    extra_sections = []
    for f in file_names:
        key = f"{dir_prefix}/{f}.c"
        if key not in entry_by_key:
            raise ValueError(f"no splits.txt entry for {key}")
        start, e_idx, raw = entry_by_key[key]
        section_text = raw.split(":\n", 1)[1] if ":\n" in raw else ""
        rng = _parse_text_range(section_text)
        if rng is None:
            # Extra data-like sections next to exactly one .text range are
            # carried over to the fused entry as they are.
            text_lines = [l for l in section_text.split("\n") if l.strip().startswith(".text")]
            if len(text_lines) != 1:
                raise ValueError(f"{key}: splits.txt entry isn't a single plain .text range - fuse by hand")
            m = _re.search(r"start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", text_lines[0])
            rng = (int(m.group(1), 16), int(m.group(2), 16))
            extra_sections.extend(l.strip() for l in section_text.split("\n")
                                  if l.strip() and not l.strip().startswith(".text"))
        ranges.append(rng)
        used_entries.append((key, start, e_idx, raw))

    # the same data section in several files must be one contiguous range
    merged_sections = {}
    for l in extra_sections:
        m = _re.match(r"(\.\w+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", l)
        merged_sections.setdefault(m.group(1), []).append((int(m.group(2), 16), int(m.group(3), 16)))
    extra_sections = []
    sec_order = [".ctors", ".dtors", ".rodata", ".data", ".bss", ".sdata", ".sbss", ".sdata2", ".sbss2"]
    for sec, rs in sorted(merged_sections.items(), key=lambda kv: sec_order.index(kv[0]) if kv[0] in sec_order else 99):
        rs.sort()
        for a, b in zip(rs, rs[1:]):
            if a[1] != b[0]:
                raise ValueError(f"{sec} ranges aren't contiguous: 0x{a[1]:X} vs 0x{b[0]:X} - fuse by hand")
        extra_sections.append(f"{sec:<11} start:0x{rs[0][0]:08X} end:0x{rs[-1][1]:08X}")

    for i in range(len(ranges) - 1):
        if ranges[i][1] != ranges[i + 1][0]:
            raise ValueError(
                f"not contiguous: {file_names[i]} ends 0x{ranges[i][1]:X} but "
                f"{file_names[i+1]} starts 0x{ranges[i+1][0]:X}"
            )

    new_key = f"{dir_prefix}/{new_name}.c"
    if new_key in entry_by_key:
        raise ValueError(f"{new_key} already has a splits.txt entry")

    # --- merge source ---
    preamble = []  # list of (kind, text) kept verbatim, dedup'd
    functions = []  # list of text, in order
    conflicts = []  # human-readable warnings
    seen_exact = set()
    extern_by_name = {}  # name -> (normalized_body, source_file)

    # game code is compiled with deferred codegen, which emits functions in
    # reverse definition order: the highest-address file comes first
    merge_order = list(zip(file_names, paths))
    if dir_prefix == "game" or dir_prefix.startswith("game/"):
        merge_order.reverse()
    for f, path in merge_order:
        src = open(path, encoding="utf-8").read()
        # a pragma a file sets and never resets ended with that file; in the
        # fused file it must end at the same place
        open_pragmas = []
        for m in _re.finditer(r"^[ \t]*#pragma[ \t]+(\w+)[ \t]+(\w+)", _re.sub(r"/\*.*?\*/", "", src, flags=_re.S), _re.M):
            name, arg = m.group(1), m.group(2)
            if arg == "reset":
                if name in open_pragmas:
                    open_pragmas.remove(name)
            elif arg in ("on", "off"):
                open_pragmas.append(name)
        if f is not merge_order[-1][0]:
            src = src.rstrip("\n") + "\n" + "".join("#pragma %s reset\n" % n for n in reversed(open_pragmas))
        for kind, chunk in split_c_top_level(src):
            if kind == "func":
                functions.append(chunk.strip("\n"))
                continue
            # a #pragma governs the code after it (opt_common_subs off /
            # reset around some functions): it stays where it was, in the
            # function stream, never hoisted with the includes
            if kind == "directive" and _re.sub(r"/\*.*?\*/|//[^\n]*", "", chunk, flags=_re.S).strip().startswith("#pragma"):
                functions.append(chunk.strip("\n"))
                continue
            # an #if block holding code (an `asm` function and its C
            # fallback) stays among the functions; only a block of plain
            # directives (#define ASM asm / #else / ...) joins the preamble
            if kind == "directive":
                code = _re.sub(r"/\*.*?\*/|//[^\n]*", "", chunk, flags=_re.S)
                if any(l.strip() and not l.strip().startswith("#") for l in code.split("\n")):
                    functions.append(chunk.strip("\n"))
                    continue
            norm = chunk.strip()
            if not norm:
                continue
            if norm in seen_exact:
                continue  # exact-duplicate include/extern/typedef across files
            name = _extern_symbol_name(chunk)
            if name:
                normalized_sig = _re.sub(r"\s+", " ", _re.sub(r"/\*.*?\*/|//[^\n]*", "", chunk, flags=_re.S)).strip()
                # `extern const f32 a, b, c;` lists: two files listing
                # different names of one type don't conflict - compare the
                # type the name is declared with, not the whole list
                lm = _re.match(r"extern\s+([^;(]*?)\b\w+\s*(?:\[[^\]]*\])?\s*,", normalized_sig)
                if lm:
                    normalized_sig = "extern %s%s;" % (lm.group(1), name)
                if name in extern_by_name and extern_by_name[name][0] != normalized_sig:
                    conflicts.append(
                        f"CONFLICT: '{name}' has differing extern prototypes - "
                        f"in {extern_by_name[name][1]}: {extern_by_name[name][0]!r} "
                        f"vs in {f}: {normalized_sig!r}. Resolve by hand (this project's "
                        f"convention: demote both to function-local scope)."
                    )
                    preamble.append((kind, f"/* {conflicts[-1]} */\n" + chunk))
                    seen_exact.add(norm)
                    continue
                extern_by_name[name] = (normalized_sig, f)
            seen_exact.add(norm)
            preamble.append((kind, chunk))

    # includes first (in first-seen order), preserving relative order of
    # everything else as encountered
    includes = [c for k, c in preamble if k == "directive"]
    rest = [c for k, c in preamble if k != "directive"]

    new_source = "".join(includes)
    if includes and (rest or functions):
        new_source += "\n"
    new_source += "".join(c.rstrip("\n") + "\n\n" for c in rest)
    new_source += "\n".join(fn.strip("\n") + "\n" for fn in functions)
    new_source = new_source.rstrip("\n") + "\n"

    summary_comment = (
        f"{new_name}: fused from {', '.join(f + '.c' for f in file_names)} "
        f"(address-contiguous 0x{ranges[0][0]:X}-0x{ranges[-1][1]:X}). "
        f"TODO: replace this with the real reason these are believed to share one "
        f"retail source file, and verify Matching/NonMatching per function before "
        f"committing - fuse_files() never sets Matching itself."
    )

    if dry_run:
        print(f"[dry-run] would write {os.path.join(src_root, dir_prefix, new_name + '.c')}")
        print(f"[dry-run] {len(functions)} functions, {len(includes)} includes, {len(rest)} other preamble items")
        for c in conflicts:
            print(f"[dry-run] {c}")
        print(f"[dry-run] splits.txt: collapse {len(file_names)} entries into one, "
              f"0x{ranges[0][0]:X}-0x{ranges[-1][1]:X}")
        return {"conflicts": conflicts, "functions": len(functions), "source": new_source}

    # --- write new source, remove old ---
    new_path = os.path.join(src_root, dir_prefix, f"{new_name}.c")
    with open(new_path, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(new_source)
    for path in paths:
        try:
            subprocess.run(["git", "rm", "-q", path], check=True, cwd=os.getcwd())
        except subprocess.CalledProcessError:
            os.remove(path)

    # --- splits.txt: replace the N entries with one, where the lowest-offset
    # old entry used to be ---
    spans = sorted(((s, ei) for (k, s, ei, r) in used_entries), key=lambda t: t[0])
    new_entry_text = (f"{new_key}:\n\t.text       start:0x{ranges[0][0]:X} end:0x{ranges[-1][1]:X}\n"
                      + "".join("\t" + l + "\n" for l in extra_sections) + "\n")
    out = []
    cursor = 0
    inserted = False
    for s, e in spans:
        out.append(splits_text[cursor:s])
        if not inserted:
            out.append(new_entry_text)
            inserted = True
        cursor = e
    out.append(splits_text[cursor:])
    new_splits_text = "".join(out)
    with open(splits_path, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(new_splits_text)

    # --- configure.py: replace the N Object() lines with one ---
    cfg_text = open(configure_path, encoding="utf-8").read()
    cfg_lines = cfg_text.split("\n")
    keep = []
    indent = "            "
    inserted = False
    old_key_set = {f"{dir_prefix}/{f}.c" for f in file_names}
    for line in cfg_lines:
        m = _re.match(r'^(\s*)Object\((Matching|NonMatching), "([\w./]+)"\)', line)
        if m and m.group(3) in old_key_set:
            indent = m.group(1)
            if not inserted:
                keep.append(f'{indent}Object(NonMatching, "{new_key}"),  # {summary_comment}')
                inserted = True
            continue
        keep.append(line)
    if not inserted:
        raise ValueError("none of the old files had a configure.py Object() entry - aborting, nothing written there")
    with open(configure_path, "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(keep))

    print(f"Fused {len(file_names)} files into {new_path}")
    print(f"  {len(functions)} functions, range 0x{ranges[0][0]:X}-0x{ranges[-1][1]:X}")
    if conflicts:
        print(f"  {len(conflicts)} CONFLICT(s) need manual resolution (marked inline in the new file):")
        for c in conflicts:
            print(f"    {c}")
    print("  Object() written as NonMatching with a TODO summary - rebuild, verify every")
    print("  function's byte-match via report.json / diff_symbol, write a real doc comment,")
    print("  and only then flip to Matching if EVERY function in the file is byte-exact.")
    return {"conflicts": conflicts, "functions": len(functions), "new_path": new_path}


def rename_symbol(old: str, new: str, roots=("src", "include"),
                   splits_path: str = "config/GKREB2/splits.txt",
                   configure_path: str = "configure.py",
                   symbols_path: str = "config/GKREB2/symbols.txt",
                   dry_run: bool = False):
    """Rename a function/symbol PROJECT-WIDE: every occurrence in every .c/.h
    under EVERY directory in `roots` (definition, extern declarations, call
    sites, and header prototypes - this is what catches the stray-caller
    class of bug that only used to surface as a link failure, e.g. a
    K&R-style thunk calling the old name, or an unrelated file's own
    `extern ... old_name(...)` decl). Defaults to both src/ and include/ -
    a function's own dedicated header (e.g. include/game/<Name>.h) is just
    as real a "file named after it" as its .c file, and a header-only miss
    leaves a stale, unused, misleading prototype behind (harmless to the
    build only because nothing actually depends on an unused declaration -
    don't count on that always being true).

    Renames the .c AND/OR .h file too, if either is named exactly
    '<old>.c'/'<old>.h' (git mv'd), updating splits.txt's path and
    configure.py's Object() path string for the .c rename, plus the
    symbols.txt entry (`old = .text:0xN; ...` -> `new = ...`) regardless.

    Refuses (raises ValueError) if `new` is already used as an identifier
    anywhere under any root, to avoid a silent collision.
    """
    if not _re.match(r"^[A-Za-z_]\w*$", old) or not _re.match(r"^[A-Za-z_]\w*$", new):
        raise ValueError("old/new must be valid C identifiers")

    word_old = _re.compile(r"\b" + _re.escape(old) + r"\b")
    word_new_check = _re.compile(r"\b" + _re.escape(new) + r"\b")
    # #include "path/Name.h" / <path/Name.h> path text, and doc-comment
    # cross-reference prose (this project constantly writes things like
    # "see game/GetElapsedTimeUnits.c's own MaybeGetElapsedTimeUnits" or
    # "same shape as game/SetPoolNodeReleaseHook.c"), are not C identifier
    # USES of `new` - they're just text mentioning a file/symbol by name,
    # often because that Maybe<X>'s own .c/.h file is already pre-named
    # after the eventual graduated name while the function body inside it
    # keeps the Maybe prefix. Strip include-directive paths and comments
    # before the collision scan only; `touched`/old-name counting below
    # still scans the real, unstripped text so nothing is under-renamed.
    include_path_re = _re.compile(r'^\s*#\s*include\s*[<"][^>"]*[>"]', _re.MULTILINE)
    comment_re = _re.compile(r"/\*.*?\*/|//[^\n]*", _re.DOTALL)

    touched = {}
    file_to_rename = None  # .c
    header_to_rename = None  # .h
    for root in roots:
        if not os.path.isdir(root):
            continue
        for dirpath, _, filenames in os.walk(root):
            for fn in filenames:
                if not (fn.endswith(".c") or fn.endswith(".h")):
                    continue
                path = os.path.join(dirpath, fn)
                text = open(path, encoding="utf-8").read()
                text_for_collision = comment_re.sub("", include_path_re.sub("", text))
                if word_new_check.search(text_for_collision):
                    raise ValueError(f"'{new}' already appears in {path} - pick a name with no collision")
                n = len(word_old.findall(text))
                if n:
                    touched[path] = n
                if fn == f"{old}.c":
                    file_to_rename = path
                elif fn == f"{old}.h":
                    header_to_rename = path

    if not touched:
        raise ValueError(f"'{old}' not found anywhere under {roots}")

    if dry_run:
        print(f"[dry-run] would rename '{old}' -> '{new}' in {len(touched)} file(s):")
        for p, n in touched.items():
            print(f"    {p}: {n} occurrence(s)")
        for f in (file_to_rename, header_to_rename):
            if f:
                ext = os.path.splitext(f)[1]
                print(f"[dry-run] would git mv {f} -> {os.path.join(os.path.dirname(f), new + ext)}")
        return {"touched": touched, "file_renamed": file_to_rename, "header_renamed": header_to_rename}

    for path in touched:
        text = open(path, encoding="utf-8").read()
        open(path, "w", encoding="utf-8", newline="\n").write(word_old.sub(new, text))

    def _do_rename(old_path, ext):
        new_path = os.path.join(os.path.dirname(old_path), f"{new}{ext}")
        try:
            subprocess.run(["git", "mv", old_path, new_path], check=True, cwd=os.getcwd())
        except subprocess.CalledProcessError:
            os.rename(old_path, new_path)
        return new_path

    new_file_path = _do_rename(file_to_rename, ".c") if file_to_rename else None
    new_header_path = _do_rename(header_to_rename, ".h") if header_to_rename else None

    if file_to_rename and os.path.isfile(splits_path):
        splits_text = open(splits_path, encoding="utf-8").read()
        splits_text2 = _re.sub(
            r"(^|/)" + _re.escape(old) + r"\.c:", lambda m: f"{m.group(1)}{new}.c:", splits_text, flags=_re.M
        )
        if splits_text2 != splits_text:
            open(splits_path, "w", encoding="utf-8", newline="\n").write(splits_text2)

    if file_to_rename and os.path.isfile(configure_path):
        cfg_text = open(configure_path, encoding="utf-8").read()
        cfg_text2 = _re.sub(
            r'("[\w./]*/)' + _re.escape(old) + r'(\.c")', lambda m: f"{m.group(1)}{new}{m.group(2)}", cfg_text
        )
        if cfg_text2 != cfg_text:
            open(configure_path, "w", encoding="utf-8", newline="\n").write(cfg_text2)

    symbols_updated = False
    if os.path.isfile(symbols_path):
        sym_text = open(symbols_path, encoding="utf-8").read()
        # Matches any section (.text/.sdata/.sdata2/.bss/.sbss/.rodata/...),
        # not just .text: - a symbols.txt entry for a renamed DATA object
        # (pooled float literal, plain global) needs updating exactly the
        # same way a function's does, and silently skipping it here means
        # rawdiff keeps reporting a real "relocation differs" gap against
        # the old auto-generated name even after every .c/.h occurrence of
        # the symbol has been renamed.
        sym_text2 = _re.sub(
            r"^" + _re.escape(old) + r"(\s*=\s*\.\w+:)", lambda m: f"{new}{m.group(1)}", sym_text, flags=_re.M
        )
        if sym_text2 != sym_text:
            open(symbols_path, "w", encoding="utf-8", newline="\n").write(sym_text2)
            symbols_updated = True

    # Native names in the script opcode table, and the decompiled event
    # scripts that call them
    extra_files = [os.path.join(os.path.dirname(symbols_path), "kero_native_table.txt")]
    if os.path.isdir("docs/event_scripts_c"):
        extra_files += [os.path.join("docs/event_scripts_c", f) for f in sorted(os.listdir("docs/event_scripts_c"))]
    for path in extra_files:
        if not os.path.isfile(path):
            continue
        text = open(path, encoding="utf-8").read()
        text2 = word_old.sub(new, text)
        if text2 != text:
            open(path, "w", encoding="utf-8", newline="\n").write(text2)
            touched[path] = len(word_old.findall(text))

    print(f"Renamed '{old}' -> '{new}' in {len(touched)} file(s):")
    for p, n in touched.items():
        print(f"    {p}: {n} occurrence(s)")
    if file_to_rename:
        print(f"  file renamed: {file_to_rename} -> {new_file_path}")
        print("  splits.txt / configure.py updated")
    if header_to_rename:
        print(f"  header renamed: {header_to_rename} -> {new_header_path}")
    if symbols_updated:
        print(f"  symbols.txt entry updated ('{old}' -> '{new}')")
    if not file_to_rename and not header_to_rename:
        print("  (no file named exactly '{0}.c' or '{0}.h' found - only in-source occurrences renamed;".format(old))
        print("   this symbol likely lives inside an already-fused multi-function file.)")
    print("  Now rebuild (python configure.py && ninja build/GKREB2/main.dol) to confirm nothing broke.")
    return {
        "touched": touched,
        "file_renamed": file_to_rename,
        "new_file_path": new_file_path,
        "header_renamed": header_to_rename,
        "new_header_path": new_header_path,
    }


def find_unclaimed_perfect_permutes(work_root: str = "tools/permuter_work", configure_path: str = "configure.py"):
    """Scan a decomp-permuter `permuter_work/<ScratchName>/output-*-*/` tree
    for score-0 (byte-exact) results and cross-reference each one's REAL
    target function - read from that run's own settings.toml `func_name`
    key, NOT the scratch directory name, which is often a free-form label
    (e.g. a directory named "DoubledQuadNatural" whose settings.toml
    target is actually `MaybeDrawUnrolledDoubledQuadStream`) - against a
    loose text search of configure.py.

    Exists because a permuter's coordinator writes an output-0-N/ directory
    to disk the moment it finds a winning candidate - that write already
    survives the coordinator or its worker pool dying moments later. What
    does NOT survive on its own is anyone ever noticing the result: if the
    agent that started the run is killed/crashes/times out before reading
    its own output and landing it, a genuine perfect match can sit
    forgotten in a scratch directory indefinitely, especially if that
    scratch directory's whole worktree later gets torn down. Run this BEFORE
    removing/cleaning up any worktree that ever ran a permuter job, not just
    at the end of a job you started yourself - it costs nothing and the
    alternative is losing a confirmed win with no way to reconstruct it.

    IMPORTANT - "likely_landed" is a HEURISTIC TRIAGE HINT, not a verdict,
    in EITHER direction: validated against this project's own real data,
    every one of an initial batch of 5 "likely_landed=False" hits turned
    out to already be landed, just not detectable by a simple text search
    (one whole class: the function is individually TRUE 100% per its own
    doc comment, but the file's overall Object() status is NonMatching
    because an unrelated sibling function in the same file still has a
    gap; another: the file is Matching but carries no per-function comment
    text at all to search). So a False here is NOT proof of an unclaimed
    win, and (symmetrically) a True is not proof it's truly redundant -
    always independently confirm via a fresh build + raw_bytes_match
    before either landing a "likely_landed=False" result or discarding a
    "likely_landed=True" one.

    Returns a list of dicts: {"scratch_name": dir name under work_root,
    "func_name": real target from settings.toml (falls back to
    scratch_name if unreadable), "output_dir": path, "likely_landed": bool}.
    """
    results = []
    if not os.path.isdir(work_root):
        return results
    cfg_text = open(configure_path, encoding="utf-8").read() if os.path.isfile(configure_path) else ""
    # This project also documents a permuter-found match directly in the
    # landed .c file's own doc comment (sometimes ONLY there, with nothing
    # said in configure.py's Object() line) - fold every src/ file's text in
    # too so that class of already-landed result isn't reported as unseen.
    src_root = os.path.join(os.path.dirname(os.path.abspath(configure_path)) or ".", "src")
    if os.path.isdir(src_root):
        chunks = [cfg_text]
        for dirpath, _, filenames in os.walk(src_root):
            for fn in filenames:
                if fn.endswith(".c"):
                    try:
                        chunks.append(open(os.path.join(dirpath, fn), encoding="utf-8").read())
                    except (UnicodeDecodeError, OSError):
                        pass
        cfg_text = "\n".join(chunks)
    for scratch_name in sorted(os.listdir(work_root)):
        func_dir = os.path.join(work_root, scratch_name)
        if not os.path.isdir(func_dir):
            continue
        func_name = scratch_name
        settings_path = os.path.join(func_dir, "settings.toml")
        if os.path.isfile(settings_path):
            m = _re.search(r'func_name\s*=\s*"([^"]+)"', open(settings_path, encoding="utf-8").read())
            if m:
                func_name = m.group(1)
        for entry in sorted(os.listdir(func_dir)):
            out_dir = os.path.join(func_dir, entry)
            score_path = os.path.join(out_dir, "score.txt")
            if not os.path.isfile(score_path):
                continue
            try:
                score = int(open(score_path, encoding="utf-8").read().strip())
            except ValueError:
                continue
            if score != 0:
                continue
            # Loose heuristic: does this function's real name appear ANYWHERE
            # within a small window of language suggesting it's already
            # confirmed (an Object() marked Matching, or a comment saying
            # "100%"/"byte-identical"/"found via [decomp-]permuter"/etc.)?
            # Window-based and order-independent, since this project's doc
            # comments put the confirming phrase before OR after the name
            # depending on whether it's a file-level Object() comment or a
            # function's own preceding doc comment. Intentionally generous
            # (prefers false "likely_landed=True" over false "=False", since
            # the former just means "double check a build" while the latter
            # is what actually risks a forgotten win) - see the docstring's
            # IMPORTANT note; NEITHER outcome is a verdict.
            confirm_re = _re.compile(r"100%|byte-identical|byte-for-byte|\bIDENTICAL\b|found via[\w -]*permuter", _re.I)
            likely_landed = False
            for m in _re.finditer(r"\b" + _re.escape(func_name) + r"\b", cfg_text):
                window = cfg_text[max(0, m.start() - 250) : m.end() + 250]
                if confirm_re.search(window):
                    likely_landed = True
                    break
            results.append(
                {
                    "scratch_name": scratch_name,
                    "func_name": func_name,
                    "output_dir": out_dir,
                    "likely_landed": likely_landed,
                }
            )
    return results


def _print_help():
    """Concise CLI mode table. The module docstring above has the full
    per-mode argument detail; this is the quick at-a-glance index."""
    modes = [
        ("symbols",    "<path.o> [filter]",                 "dump a .o's .symtab, optionally filtered"),
        ("dolbytes",   "<path.dol> <text_addr> <text_off> <addr> <size>", "raw DOL bytes at a vaddr (hexdump)"),
        ("dolval",     "<path.dol> <addr> [size=4]",        "like dolbytes but auto-locates the segment; prints typed interpretations"),
        ("hex",        "<path> <offset> <size>",            "hexdump an arbitrary file region"),
        ("diff",       "<target.o> <base.o> <symbol> [--full]", "objdiff-cli instruction diff + rawdiff cross-check note"),
        ("rawdiff",    "<target.o> <base.o> <symbol>",      "ground-truth byte comparison, bypasses objdiff-cli"),
        ("objcmp",     "<unit> | <target.o> <base.o>",      "rawdiff every function in an object, code vs relocation-name-only"),
        ("sdascan",    "",                                  "units whose symbols are addressed @ha in one build and @sda21 in the other (declared-size/type bugs)"),
        ("regonly",    "<unit> [symbol...] | <target.o> <base.o> [symbol...]", "is a function's diff register numbering only? (capstone, registers normalized)"),
        ("disasm",     "<path.dol> <text_addr> <text_off> <addr> <size>", "capstone-v6 word-by-word PPC disasm of a DOL region"),
        ("callers",    "<path.dol> <text_addr> <text_off> <text_size> <target>", "every 'bl' targeting <target> in a .text region"),
        ("refs",       "<path.dol> <text_addr> <text_off> <text_size> <target>", "D-form small-data loads/stores of <target> (who reads/writes this global)"),
        ("sdaaddrtaken", "<path.dol> <text_addr> <text_off> <text_size> <target>", "plain addi-via-r13/r2 address-takes of <target>"),
        ("addrtaken",  "<path.dol> <text_addr> <text_off> <text_size> <target> [...]", "lis+addi/ori pairs building any of the given addresses"),
        ("compile",    "<version> <flags...> -- <src.c> <out.o>", "compile one file with build/compilers/GC/<version>/mwcceppc.exe"),
        ("fuse",       "<new_name> <dir_prefix> <file1> ... [--dry-run]", "merge address-contiguous src files into one; collapses splits.txt/configure.py"),
        ("rename",     "<old> <new> [--dry-run]",           "rename an identifier across src/, include/, .c/.h filenames, splits/config/symbols"),
        ("permcheck",  "[permuter_work_dir]",               "list score-0 permuter results not yet landed in configure.py"),
    ]
    print("\nelfutil CLI modes (no args / --help / unknown command all show the full docstring above):\n")
    for name, usage, desc in modes:
        print(f"  {name:<13} {usage}")
        print(f"  {'':<13} {desc}")
    print("\nAll DOL-scanning modes take text_addr/text_off from `dtk dol info`'s")
    print("Sections: table. For build/orig_main.dol .text that is 0x800056C0 / 0x26C0.")
    print("Pass Windows-style paths to python.exe, not git-bash /c/... paths.")


if __name__ == "__main__":
    if len(sys.argv) < 2 or sys.argv[1] in ("-h", "--help", "help"):
        print(__doc__)
        _print_help()
        sys.exit(0 if len(sys.argv) >= 2 else 1)
    cmd = sys.argv[1]
    if cmd == "symbols":
        dump_elf_symbols(sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else None)
    elif cmd == "dolbytes":
        _, _, path, text_addr, text_off, addr, size = sys.argv
        chunk = read_dol_bytes(path, int(text_addr, 0), int(text_off, 0), int(addr, 0), int(size, 0))
        hexdump(chunk, int(addr, 0))
    elif cmd == "dolval":
        # dolval <dol_path> <addr> [size] - auto-locates the segment, no
        # need to look up a (text_addr, text_off) pair first. Defaults to 4
        # bytes and prints raw hex plus u32/s32/f32/u16x2/u8x4 interpretations.
        path = sys.argv[2]
        addr = int(sys.argv[3], 0)
        size = int(sys.argv[4], 0) if len(sys.argv) > 4 else 4
        chunk = read_dol_value(path, addr, size)
        print(f"{addr:#x}: {chunk.hex()}")
        if size == 4:
            print("  u32:", struct.unpack(">I", chunk)[0])
            print("  s32:", struct.unpack(">i", chunk)[0])
            print("  f32:", struct.unpack(">f", chunk)[0])
            print("  u16x2:", struct.unpack(">2H", chunk))
            print("  u8x4:", struct.unpack(">4B", chunk))
        elif size == 8:
            print("  f32x2:", struct.unpack(">2f", chunk))
            print("  u32x2:", struct.unpack(">2I", chunk))
    elif cmd == "hex":
        _, _, path, offset, size = sys.argv
        data = open(path, "rb").read()
        off = int(offset, 0)
        hexdump(data[off : off + int(size, 0)], off)
    elif cmd == "diff":
        args = sys.argv[2:]
        full = "--full" in args
        args = [a for a in args if a != "--full"]
        target_path, base_path, symbol = args
        target_path, base_path = _fix_target_base_order(target_path, base_path)
        diff_symbol(target_path, base_path, symbol, full=full)
    elif cmd == "regonly":
        # regonly game/Foo [symbol]  (or: regonly <target.o> <base.o> [symbol])
        args = sys.argv[2:]
        if args and args[0].endswith(".o"):
            target_path, base_path = _fix_target_base_order(args[0], args[1])
            args = args[2:]
        else:
            unit = args[0].removesuffix(".c").removeprefix("src/")
            target_path = f"build/GKREB2/obj/{unit}.o"
            base_path = f"build/GKREB2/src/{unit}.o"
            args = args[1:]
        if args:
            names = args
        else:
            names = [n for n, v, size, info, shndx, sec in list_symbols(target_path) if info & 0xF == 2 and size]
        for name in names:
            verdict, mismatches = register_only_diff(target_path, base_path, name)
            if verdict == "identical" and not args:
                continue
            print(f"{name}: {verdict}" + (f" ({len(mismatches)} lines)" if mismatches else ""))
            if args:
                for off, t, b in mismatches[:40]:
                    print(f"  +0x{off:x}: {t:<32} | {b}")
    elif cmd == "sdascan":
        for name, a, b in small_data_addressing_mismatches():
            print(f"{name}: retail lis/addi, ours sda: {a}; retail sda, ours lis/addi: {b}")
    elif cmd == "rawdiff":
        target_path, base_path, symbol = sys.argv[2:5]
        target_path, base_path = _fix_target_base_order(target_path, base_path)
        identical, diffs = raw_bytes_match(target_path, base_path, symbol)
        if identical:
            print(f"{symbol}: IDENTICAL")
        else:
            print(f"{symbol}: {len(diffs)} real difference(s):")
            for off, reason in diffs:
                print(f"  +0x{off:x}: {reason}")
    elif cmd == "objcmp":
        # objcmp game/Foo  (or: objcmp <target.o> <base.o>) - rawdiff every
        # function symbol the target object defines.
        if len(sys.argv) == 3:
            unit = sys.argv[2].removesuffix(".c").removeprefix("src/")
            target_path = f"build/GKREB2/obj/{unit}.o"
            base_path = f"build/GKREB2/src/{unit}.o"
        else:
            target_path, base_path = _fix_target_base_order(sys.argv[2], sys.argv[3])
        n_bad = 0
        for symname, value, size, info, shndx, secname in list_symbols(target_path):
            if info & 0xF != 2 or size == 0:
                continue
            identical, diffs = raw_bytes_match(target_path, base_path, symname)
            # A relocation that differs only in its symbol name (a pooled
            # constant this TU doesn't own yet, `@NNN` vs `lbl_X`) is a
            # data-ownership artifact, not a code difference.
            code = [d for d in diffs if not d[1].startswith("relocation differs")]
            if identical:
                print(f"{symname}: IDENTICAL")
            elif not code:
                print(f"{symname}: code identical ({len(diffs)} relocation name(s) differ)")
            else:
                n_bad += 1
                print(f"{symname}: {len(code)} code difference(s), {len(diffs) - len(code)} relocation")
        print("ALL CODE IDENTICAL" if n_bad == 0 else f"{n_bad} function(s) differ in code")
    elif cmd == "disasm":
        _, _, path, text_addr, text_off, addr, size = sys.argv
        disasm_dol(path, int(text_addr, 0), int(text_off, 0), int(addr, 0), int(size, 0))
    elif cmd == "callers":
        _, _, path, text_addr, text_off, text_size, target = sys.argv
        callers = find_bl_callers(
            path, int(text_addr, 0), int(text_off, 0), int(text_size, 0), int(target, 0)
        )
        for c in callers:
            print(f"{c:08x}")
        print(f"total: {len(callers)}")
    elif cmd == "refs":
        _, _, path, text_addr, text_off, text_size, target = sys.argv
        hits = find_sda_refs(
            path, int(text_addr, 0), int(text_off, 0), int(text_size, 0), int(target, 0)
        )
        for addr, mnem, reg, is_store, base_reg in hits:
            kind = "store" if is_store else "load"
            print(f"{addr:08x}: {mnem} r{reg} ({kind} via r{base_reg})")
        print(f"total: {len(hits)}")
    elif cmd == "sdaaddrtaken":
        _, _, path, text_addr, text_off, text_size, target = sys.argv
        hits = find_sda_addr_taken_refs(
            path, int(text_addr, 0), int(text_off, 0), int(text_size, 0), int(target, 0)
        )
        for addr, rD, base_reg in hits:
            print(f"{addr:08x}: addi r{rD}, r{base_reg}, ... (address-take via r{base_reg})")
        print(f"total: {len(hits)}")
    elif cmd == "addrtaken":
        _, _, path, text_addr, text_off, text_size, *rest = sys.argv
        targets = [int(t, 0) for t in rest]
        hits = find_address_taken_refs(
            path, int(text_addr, 0), int(text_off, 0), int(text_size, 0), targets
        )
        for target in targets:
            refs = hits.get(target, [])
            print(f"{target:08x}: {len(refs)} ref(s)")
            for lis_addr, addi_addr in refs:
                print(f"    lis@{lis_addr:08x} addi/ori@{addi_addr:08x}")
    elif cmd == "compile":
        args = sys.argv[2:]
        version = args[0]
        sep = args.index("--")
        flags = args[1:sep]
        src_path, out_path = args[sep + 1 :]
        compile_test(flags, src_path, out_path, version)
        print(out_path)
    elif cmd == "fuse":
        args = sys.argv[2:]
        dry_run = "--dry-run" in args
        args = [a for a in args if a != "--dry-run"]
        new_name, dir_prefix, *file_names = args
        try:
            fuse_files(new_name, dir_prefix, file_names, dry_run=dry_run)
        except ValueError as e:
            print(f"error: {e}")
            sys.exit(1)
    elif cmd == "rename":
        args = sys.argv[2:]
        dry_run = "--dry-run" in args
        args = [a for a in args if a != "--dry-run"]
        old, new = args
        try:
            rename_symbol(old, new, dry_run=dry_run)
        except ValueError as e:
            print(f"error: {e}")
            sys.exit(1)
    elif cmd == "permcheck":
        work_root = sys.argv[2] if len(sys.argv) > 2 else "tools/permuter_work"
        hits = find_unclaimed_perfect_permutes(work_root)
        worth_checking = [h for h in hits if not h["likely_landed"]]
        if not hits:
            print(f"No score-0 permuter outputs found under {work_root}")
        else:
            for h in hits:
                tag = "looks already landed - still worth a quick confirm" if h["likely_landed"] else "NOT found in configure.py - check this one first"
                print(f"{h['scratch_name']} (target: {h['func_name']}): {h['output_dir']} ({tag})")
        if worth_checking:
            print(
                f"\n{len(worth_checking)} result(s) not obviously already landed - this is a triage "
                f"hint, not a verdict (see find_unclaimed_perfect_permutes' docstring). Independently "
                f"confirm each via a fresh build + raw_bytes_match before landing OR discarding."
            )
    else:
        print(f"Unknown command: {cmd}")
        _print_help()
        sys.exit(1)
