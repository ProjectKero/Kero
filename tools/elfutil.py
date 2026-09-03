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

Usage from the command line:
    python tools/elfutil.py symbols <path.o> [substring_filter]
    python tools/elfutil.py dolbytes <path.dol> <text_addr> <text_off> <addr> <size>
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
    python tools/elfutil.py addrtaken <path.dol> <text_addr> <text_off> <text_size> <target_addr> [more_targets...]
      (scans a .text region for lis/addi|ori pairs building one of the given
       target addresses - "who takes this function's address instead of
       calling it")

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
import struct
import subprocess
import sys
import tempfile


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


def list_symbols(path: str, name_filter: str = None) -> list:
    """Returns [(name, value, size, info, shndx, section_name), ...] for every
    symbol in path's .symtab. info's low nibble is the ELF STT_* type (2=FUNC,
    1=OBJECT). section_name is the resolved section name for shndx, or "" for
    SHN_UNDEF(0)/special indices this file doesn't bother resolving."""
    data = open(path, "rb").read()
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
                if name_filter is not None and name_filter not in symname:
                    continue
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
                    hits.append((text_addr + idx, mnem, reg, is_store, base_reg))
                    pos = idx + 4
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
    data = open(path, "rb").read()
    sections, shstrtab_off = read_elf_sections(data)
    for name, value, size, info, shndx, secname in list_symbols(path, symbol):
        if name == symbol and 0 < shndx < len(sections):
            sec_off = sections[shndx][2]
            return data[sec_off + value : sec_off + value + size], shndx, value
    raise ValueError(f"symbol {symbol!r} not found in {path}")


def read_relocations(path: str, target_shndx: int):
    """Returns {r_offset: (sym_name, r_type, r_addend)} for every RELA entry
    in whichever .rela<section> targets section index target_shndx (PPC EABI
    .o files use SHT_RELA, 12-byte entries: r_offset/r_info/r_addend)."""
    data = open(path, "rb").read()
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
            out[r_offset] = (sym_name, r_type, r_addend)
    return out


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
    2. config/GKREB2/symbols.txt, for a real, explicitly-named symbol.
    Returns None if neither source resolves it (keep the raw name as a
    fallback in that case - still correct for a symbol that's genuinely
    the same clean name on both sides)."""
    tail = name.rsplit("_", 1)[-1] if "_" in name else ""
    if len(tail) == 8:
        try:
            return int(tail, 16)
        except ValueError:
            pass
    addrs = _symbols_txt_name_to_addr()
    return addrs.get(name)


def _reloc_key(reloc):
    """Turns a (name, type, addend) relocation tuple into a comparison key
    that resolves the name to its real address when possible, falling back
    to the raw name otherwise - so two differently-named aliases of the
    same real address (dtk's auto-suffixed passthrough name vs our clean
    symbols.txt name, or vice versa) compare equal instead of a false
    "relocation differs"."""
    name, r_type, r_addend = reloc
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
    KNOWN RESIDUAL LIMITATION (checked, not chased further): 16 functions
    still show a false "relocation differs" after both fixes above - all
    confirmed dtk-100% via report.json, so still false positives, not real
    regressions. Root cause: a `static` global DEFINED in the same file
    (e.g. `HeapArray` in OSAlloc.c) with no symbols.txt entry (none needed -
    it's a real compiled definition, not a placeholder) and no dtk
    auto-suffix (it's OUR name, not retail's anonymous one) can't be
    resolved to an absolute address by either method above; doing so
    properly would need computing this SPECIFIC object's own .sbss/.sdata
    section placement (from splits.txt) plus the symbol's section-relative
    offset from its own local symtab entry - real but meaningfully more
    complex, and left undone since the current fixes already close the
    large majority of cases.
    Returns (identical: bool, diffs: [(word_offset, reason), ...])."""
    # Relocation types whose immediate field is ONLY the lower half-word of
    # its 4-byte instruction word: R_PPC_ADDR16_LO, _HI, _HA, R_PPC_EMB_SDA21.
    HALFWORD_LO_RELOC_TYPES = {4, 5, 6, 109}

    t, t_shndx, t_val = raw_symbol_bytes(target_path, symbol)
    b, b_shndx, b_val = raw_symbol_bytes(base_path, symbol)
    t_relocs = read_relocations(target_path, t_shndx)
    b_relocs = read_relocations(base_path, b_shndx)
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
            t_keys = [_reloc_key(r) for r in t_reloc]
            b_keys = [_reloc_key(r) for r in b_reloc]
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
    exe = os.path.abspath("build/tools/objdiff-cli.exe")
    with tempfile.NamedTemporaryFile(suffix=".json", delete=False) as f:
        out_path = f.name
    subprocess.run(
        [exe, "diff", "-1", target_path, "-2", base_path, symbol, "-o", out_path, "--format", "json-pretty"],
        capture_output=True,
    )
    import json

    data = json.load(open(out_path))

    def instrs(side):
        for sym in data[side]["symbols"]:
            if sym["name"] == symbol:
                return sym.get("instructions", [])
        return []

    left, right = instrs("left"), instrs("right")
    mismatches = 0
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


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print(__doc__)
        sys.exit(1)
    cmd = sys.argv[1]
    if cmd == "symbols":
        dump_elf_symbols(sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else None)
    elif cmd == "dolbytes":
        _, _, path, text_addr, text_off, addr, size = sys.argv
        chunk = read_dol_bytes(path, int(text_addr, 0), int(text_off, 0), int(addr, 0), int(size, 0))
        hexdump(chunk, int(addr, 0))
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
        compile_test(version, flags, src_path, out_path)
        print(out_path)
    else:
        print(f"Unknown command: {cmd}")
        sys.exit(1)
