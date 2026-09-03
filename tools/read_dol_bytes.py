"""Standalone DOL data-address reader.

Parses build/orig_main.dol's section headers directly (7 text + 11 data
sections) to map a virtual address to a file offset, then reads raw bytes
at that address. Useful for confirming compile-time CONSTANT data (float
tables, string-pointer tables, struct blobs) against the real retail ROM
bytes - no decompilation ambiguity once the address is known.

Usage: python tools/read_dol_bytes.py <hex_addr> <size> [--f32|--u32|--str]
"""
import struct
import sys

DOL_PATH = "build/orig_main.dol"


def load_dol(path=DOL_PATH):
    with open(path, "rb") as f:
        data = f.read()
    text_off = struct.unpack(">7I", data[0x00:0x1C])
    data_off = struct.unpack(">11I", data[0x1C:0x48])
    text_addr = struct.unpack(">7I", data[0x48:0x64])
    data_addr = struct.unpack(">11I", data[0x64:0x90])
    text_size = struct.unpack(">7I", data[0x90:0xAC])
    data_size = struct.unpack(">11I", data[0xAC:0xD8])
    sections = list(zip(text_off, text_addr, text_size)) + list(
        zip(data_off, data_addr, data_size)
    )
    return data, sections


def find_and_read(data, sections, vaddr, size):
    for off, addr, sz in sections:
        if addr != 0 and addr <= vaddr < addr + sz:
            file_off = off + (vaddr - addr)
            return data[file_off : file_off + size]
    return None


def read_cstring(data, sections, vaddr, maxlen=256):
    raw = find_and_read(data, sections, vaddr, maxlen)
    if raw is None:
        return None
    end = raw.find(b"\x00")
    if end != -1:
        raw = raw[:end]
    return raw.decode("latin-1")


if __name__ == "__main__":
    if len(sys.argv) < 3:
        print(__doc__)
        sys.exit(1)
    addr = int(sys.argv[1], 16)
    size = int(sys.argv[2])
    mode = sys.argv[3] if len(sys.argv) > 3 else "--hex"

    data, sections = load_dol()
    raw = find_and_read(data, sections, addr, size)
    if raw is None:
        print(f"0x{addr:08X} not found in any DOL section")
        sys.exit(1)

    if mode == "--f32":
        n = size // 4
        vals = struct.unpack(f">{n}f", raw[: n * 4])
        print(vals)
    elif mode == "--u32":
        n = size // 4
        vals = struct.unpack(f">{n}I", raw[: n * 4])
        print([hex(v) for v in vals])
    elif mode == "--str":
        print(read_cstring(data, sections, addr, size))
    else:
        print(raw.hex())
