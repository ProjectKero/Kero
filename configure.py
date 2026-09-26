#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

# dtk's "Alignment for X <section> expected 8, but starts at ..." warnings are
# real: MWCC gives .data/.bss/.sbss/.sdata 8-byte section alignment, so a
# Matching unit whose section starts at a non-8-aligned address can't link
# at its retail address - the split cuts through one original translation
# unit. Fold the piece into the unit before it (tools/merge_split_unit.py).

import argparse
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "GKREB2",  # 0
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-2"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.8.3"  # fallback release; superseded below while our gap-split fix is unreleased
# Pin dtk to our own fix ahead of its release: the stock v1.8.3 gap-split
# heuristic can over-claim data that merely sits in a gap next to one
# referencing unit (see kero_dtk_gap_split_fix_pending memory) - this commit
# tightens it to require the range actually look like a jump table. PR open
# upstream (github.com/encounter/decomp-toolkit); once it lands in a tagged
# release, delete these two lines and bump dtk_tag instead.
config.dtk_git_repo = "https://github.com/ProjectKero/decomp-toolkit.git"
config.dtk_git_rev = "12e735b90be64f18b6bca611e28f62c1912147c6"
config.objdiff_tag = "v3.6.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.3"

# This project never writes literal multibyte source characters - the
# handful of retail strings that decode to Shift-JIS text (see
# game/BannerLocalizedText.c and game/MessageStrings.c) are written as
# plain \xNN hex escapes, which are ordinary ASCII in the source file
# regardless of what they decode to once compiled; separate Unicode
# comments carry a human-readable transliteration. There is no actual
# multibyte content anywhere in the source for sjiswrap's UTF-8->Shift-JIS
# transcoding to do, and its encoding scanner can spuriously flag a real
# Unicode comment (raw UTF-8 Japanese bytes look like malformed Shift-JIS
# to a naive scanner) - see BannerLocalizedText.c's own history. Disabled
# project-wide rather than per-file.
config.shift_jis = False

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
# Library-wide flags (never per file). MetroTRK keeps small data in .bss/.data.
# OdemuExi2 uses deferred inlining (functions emitted in reverse definition
# order); Kero's MSL_C, PPCEABI runtime and TRK do not (unlike pikmin2).
TRK_CFLAGS = ["-sdata 0", "-sdata2 0"]
DEFERRED_INLINE_CFLAGS = ["-inline deferred"]

config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")  # Or -gdwarf-2 for Wii linkers
if args.map:
    config.ldflags.append("-mapunused")
    # config.ldflags.append("-listclosure") # For Wii linkers

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-cwd source",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-use_lmw_stmw on",
    "-multibyte",  # For Wii compilers, replace with `-enc SJIS`
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    # Or -sym dwarf-2 for Wii compilers
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# cflags_runtime for GC/1.2.5n, which lacks -gccinc; "-str reuse,pool,readonly"
# regresses dolphin/* functions there.
cflags_runtime_125n = [
    *cflags_base,
    "-str reuse,readonly",
    "-common off",
    "-inline auto",
]

# Dolphin SDK: dolsdk2004 sources include private headers as "__os.h" / "os/__os.h"
cflags_sdk_inc = ["-D__GEKKO__", "-DDOLPHIN_SDK", "-DSDK_REVISION=-1", "-i src/dolphin"] + ["-i src/dolphin/" + d for d in ("os", "gx", "dvd", "card", "si", "vi", "dsp", "ar", "ax")]
cflags_sdk = [*cflags_base, *cflags_sdk_inc]

# MSL library flags (matches Metrowerks' own MSL build settings)
cflags_msl = [
    *cflags_base,
    "-str reuse,pool,readonly",
    "-common off",
    "-inline deferred,auto",
    "-char signed",
]

# REL flags
# Factor 5 MusyX 2.0 (source: ttyd decomp, libs/musyx), built with its own flags
cflags_musyx = [
    "-nodefaults",
    "-proc gekko",
    "-nosyspath",
    "-i include",
    f"-i build/{config.version}/include",
    "-inline auto,depth=4",
    "-O4,p",
    "-fp hard",
    "-enum int",
    "-Cpp_exceptions off",
    "-str reuse,pool,readonly",
    "-fp_contract off",
    "-DMUSY_TARGET=MUSY_TARGET_DOLPHIN",
    "-DMUSY_VERSION_MAJOR=2",
    "-DMUSY_VERSION_MINOR=0",
    "-DMUSY_VERSION_PATCH=0",
]

cflags_rel = [
    *cflags_base,
    "-sdata 0",
    "-sdata2 0",
]

config.linker_version = "GC/2.6"


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": objects,
    }


# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": cflags_rel,
        "progress_category": "game",
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    {
        "lib": "TRK_MINNOW_DOLPHIN",
        "mw_version": "GC/1.3",
        "cflags": cflags_base + TRK_CFLAGS + ["-inline auto,deferred", "-str reuse,readonly", "-char signed"],
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/mem_TRK.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/mainloop.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/nubevent.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/support.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/mutex_TRK.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/notify.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/dispatch.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/msghndlr.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/ppc/Generic/targimpl.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/ppc/Export/targsupp.s"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/ppc/Generic/mpc_7xx_603e.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/ppc/Generic/flush_cache.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/main_TRK.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk_glue.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/msg.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/msgbuf.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk_bba.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/nubinit.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/serpoll.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/usr_put.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/targcont.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/target_options.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/MetroTRK/Export/mslsupp.c"),
        ],
    },
    {
        "lib": "Runtime.PPCEABI.H",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(Matching, "Runtime.PPCEABI.H/global_destructor_chain.c"),
            Object(Matching, "Runtime.PPCEABI.H/__mem.c"),
            Object(Matching, "Runtime.PPCEABI.H/eabi.s"),
            Object(Matching, "Runtime.PPCEABI.H/__va_arg.c"),
            Object(Matching, "Runtime.PPCEABI.H/runtime.c"),
            Object(Matching, "Runtime.PPCEABI.H/runtime_1.c"),
            Object(NonMatching, "dolphin/Runtime/GCN_mem_alloc.c"),  # __sys_free: 2nd OSReport string address takes 3 instructions (retail 2)
        ],
    },
    {
        "lib": "dolphin/base",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/base/PPCArch.c"),
        ],
    },
    {
        "lib": "dolphin/os",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/os/init/__start.c"),
            Object(NonMatching, "dolphin/os/OS.c"),  # File-fusion of OS_1.c+OS.c. ClearArena: 5/74 instructions differ, a persistent r0/r3/r4 register-allocation swap - reconfirmed a genuine plateau via a 257k-iteration permuter run (2026-09-11), not closable. __OSGetDIConfig: needed a LOCAL AT_ADDRESS(0xCC006000) on the __DIRegs extern, not just `extern vu32 __DIRegs[16];`. OSInit: real gap is retail keeping a 3rd nonvolatile register resident for an unclaimed anonymous string-literal blob; not applied since the blob has no name/type to declare a caching local against. OSExceptionInit: TRUE 100% once __OSVersion got a real definition (every sibling SDK module defines its own banner string in-file). AreWeInitialized/BI2DebugFlag/BI2DebugFlagHolder need scope:global in symbols.txt (were scope:local, the _ADDRESS-suffix footgun). __ArenaLo/__ArenaHi are real linker-provided far symbols, not sda21. __OSFPRInit: TRUE 100% - retail's real asm encodes `lfd f0, ZeroF(r0)`, not `r13` (a genuine SDK asm quirk; the sda21 relocation patches correctly regardless). .sdata claim now extends to 0x8029BE04, covering the pooled `"%08x\n"` literal (OSInit's own console-type diagnostic) plus its 2-byte alignment pad.
            Object(Matching, "dolphin/os/OSAlarm.c"),
            Object(Matching, "dolphin/os/OSAlloc.c"),
            Object(Matching, "dolphin/os/OSRtc.c"),
            Object(Matching, "dolphin/os/OSArena.c"),
            Object(Matching, "dolphin/os/OSCache.c"),
            Object(Matching, "dolphin/os/OSError.c"),
            Object(Matching, "dolphin/os/OSContext.c"),
            Object(Matching, "dolphin/os/OSInterrupt.c"),
            Object(NonMatching, "dolphin/os/OSFatal.c"),  # The full error-screen cluster, closed: MaybeDrawErrorScreenText (0x800D1C08)/ConfigureVideo (0x800D1FE4)/OSFatal (0x800D20E0, was MaybeShowErrorScreen) all TRUE 100%. Real SDK name/body, verbatim where confirmed (dolsdk2004's src/os/OSFatal.c, since pikmin2 never links OSFatal.c at all) - OSFatal's real signature/globals differ from that reference (see dolphin/os/OSFatal.h's own comment and dolphin/dvd/dvdFatal.c's real caller `fn_800DB564`, itself tww's real ShowMessage). MaybeDrawErrorScreenText (dolsdk2004's own `ScreenReport`) needed dolsdk2004's exact real parameter types (u16 width/height, s32 leading - guessing from the call site alone got these backwards) and its exact local-declaration order (k/l after image, not alongside i/j) - see that function's own doc comment. MaybeRenderErrorScreen (0x800D2234, dolsdk2004's own `Halt`): real logic 100% confirmed (every call target/argument, the 13 real RGB2YUV coefficients - confirmed via a direct retail-DOL float dump -, the EXI-lock sequence, and MaybeDrawErrorScreenText's own 8-arg call site all verified against ground-truth disasm), NonMatching - the real gap is concentrated in RGB2YUV's own float scheduling (MWCC's `-fp_contract on` fused-multiply-add selection doesn't reproduce retail's exact instruction grouping despite every formula matching verbatim - a notoriously fragile class, not chased to byte-parity) plus `g_osFatalState`'s address not materializing as early as retail's own prologue on a function this large - see that function's own doc comment. Calls VIConfigure (dolphin/vi/vi_5.c) and VIConfigurePan (real address 0x800DCFC8, landed in dolphin/vi/vi_5.c - NonMatching, 219 real word diffs, pure -O4 register-allocation tie-break with logic 100% confirmed correct; see that function's own doc comment). New .sdata claim 0x8029BE20-0x8029BE28 covers OSFatal's own pooled `"%s\n"` literal (`OSReport("%s\n", state->param.msg);`) plus its trailing 4-byte alignment pad, closing the OS.c->OSFont.c 44-byte .sdata gap.
            Object(NonMatching, "dolphin/os/OSFont.c"),  # OSGetFontEncode (0x800D2BC8)/ReadROM (0x800D2C20): both TRUE 100%. OSLoadFont (0x800D2CAC): real logic 100% confirmed (203/205 real instructions IDENTICAL via raw_bytes_match), 2 documented residuals at +0x130/+0x138 - the local `const u16 codes[4] = {0x2ABE,0x003D,0x003D,0x003D}` glyph-patch initializer compiles to ONE merged 8-byte anonymous literal-pool blob in our build, vs retail's real object showing 2 SEPARATE named 4-byte .sdata2 objects (lbl_8029F798/lbl_8029F79C, still unclaimed) - tried the standard kero_register_tiebreak_playbook "anonymous-vs-named pooled constant" fix (real named globals in place of the literal) 2 ways (pointer-cast writes into a non-const local array: regressed to a totally different 828-byte shape; file-scope named array referenced via pointer: wrong shape, doesn't reproduce the real stack-copy), both reverted - this is the SAME "harder case" the playbook's own char-array caveat already flags (a multi-element local-aggregate initializer, not a standalone scalar), not a fresh miss. See dolphin/os/GetFontCode.c's own comment for the full font-cluster graduation writeup. Deliberately NOT given -sdata 0 (unlike GetFontCode.c) - this file's own lbl_8029BE28/FontData/SheetImage/WidthTable/CharsInSheet globals are genuinely small enough that retail DOES sda-address them; the flag was only ever needed to stop the (much bigger) font tables from being wrongly promoted, and those live in GetFontCode.c now. OSGetFontEncode's own real switch needs ALL of pikmin2's own case labels written out (not collapsed to if/else or a 2-case switch) to reproduce retail's exact branch shape. FontData/SheetImage/WidthTable/CharsInSheet graduated out of game/OSInternalStateGap1c.c's .sbss gap once OSLoadFont identified them (see that file's own comment) - not static (unlike pikmin2's own source), same still-unclaimed-neighbor link-order constraint as lbl_8029BE28. MaybeBlitErrorScreenGlyph (0x800D2FE0): NOT from pikmin2 - this game's own glyph-blit routine, built from the same real font-lookup/palette-unpack pieces pikmin2's OSGetFontTexture/ExpandFontSheet use but fused into one glyph-at-a-time write into a caller-supplied destination image. NonMatching, real logic 100% confirmed (79/193 real words IDENTICAL, every mismatched word has retail's own exact mnemonic/operand shape, just a different register number) - a substantial register-allocation gap (retail's real footprint spans 2 more callee-saved registers) that 2 different loop-invariant-hoisting attempts (destWidth-derived row stride; row-only `row+cy` subexpressions) each made WORSE, not better, and were reverted; see this function's own doc comment.
            Object(Matching, "dolphin/os/OSMemory.c"),
            Object(Matching, "dolphin/os/OSLink.c"),
            Object(Matching, "dolphin/os/OSMessage.c"),
            Object(Matching, "dolphin/os/OSMutex.c"),
            Object(Matching, "dolphin/os/OSThread.c"),
            Object(Matching, "dolphin/os/OSTime.c"),
            Object(Matching, "dolphin/os/OSAudioSystem.c"),
            Object(Matching, "dolphin/os/OSReset.c"),
            Object(Matching, "dolphin/os/OSResetSW.c"),
            Object(Matching, "dolphin/os/OSSync.c"),
            Object(Matching, "dolphin/os/OSReboot.c"),
            Object(NonMatching, "dolphin/os/__ppc_eabi_init.c"),  # Fused 2026-09-12 from 3 address-contiguous split files (sweep_800D6EA8.c, this file's own former content, sweep_800D6F1C.c) spanning 0x800D6EA8-0x800D6F3C - real MSL/runtime functions confirmed against pikmin2's own src/Dolphin/os/__ppc_eabi_init.cpp. __init_user/_ExitProcess: TRUE 100%, unaffected by the merge. __init_cpp: real MSL/runtime function, ported directly, now restored to `static` (matching pikmin2's real declaration) since its only caller __init_user is back in the same TU. NonMatching: logic 100% confirmed (real _ctors-walking loop, every relocation/branch matches), but retail has a real -O4 instruction-scheduling difference (early _ctors address computation) plus 2 extra redundant no-op branches at the loop entry (84 vs our 76 bytes) - see file's own comment.
        ],
    },
    {
        "lib": "dolphin/dvd",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(NonMatching, "dolphin/dvd/dvd.c"),  # Merged from 7 address-contiguous split files into the real retail filename (confirmed via an embedded OSPanic string: "dvd.c"/"DVDChangeDisk(): FST in the new disc is too big."), then FUSED AGAIN 2026-09-12 with dvd_3.c (cbForStateError/stateTimeout/stateReadingFST/cbForStateReadingFST/stateGettingError, address-contiguous immediately before this file's own range) dvd_2.c (cbForStateMotorStopped/stateReady/stateBusy/InlinedStateCoverClosed, address-contiguous immediately after dvd_3.c's content) and cbForStateBusy.c (cbForStateBusy, address-contiguous immediately after dvd_2.c's content) - all real fragments of one retail TU, and dvd_2.c's own documented cyclic-link-order conflict was specifically with DVDReadAbsAsyncForBS/DVDReadDiskID (which ended up in dvd_5.c), not with dvd.c itself, so this merge doesn't hit that historical constraint. The dvd_2.c merge required reconciling a real `FatalErrorFlag` qualifier conflict (dvd_3.c's own non-volatile `extern BOOL` vs dvd_2.c's `extern volatile BOOL`) by keeping the single non-volatile declaration - re-verified neither cbForStateError (untouched, still TRUE 100%) nor stateReady/cbForStateMotorStopped/stateBusy (never TRUE 100% under `volatile` either) regressed. All 10 fused functions' prototypes were already visible via dolphin/dvd/dvdstate.h, no cross-TU inlining risk (except DVDInit, added via a direct extern in this file, see below); re-verified raw_bytes_match-identical to each file's own pre-fusion baseline. cbForStateBusy carries the exact same accepted register-allocation/switch-codegen gap class as stateBusy (its own caller), unaffected by this merge. DVDInit (dvd_4.c, address-contiguous immediately before this file's own extended range): its own comment said combining it with this file's AlarmHandler previously created a real dtk cyclic-link-order dependency with dvd_3.c's own separate link-order node sitting between them - since dvd_3.c is no longer a separate node (merged above), that specific cycle no longer exists, confirmed by a clean dtk split with zero errors. DVDInit's own 202/204-byte "load fst\n" string-pool-position gap carried over unchanged. The real DVDChangeDisk() disc-swap verification/retry state machine. Most residual diffs (cbForStateGettingError/stateCheckID/cbForStateCheckID2a/cbForStateCheckID1/cbForStateCheckID2/cbForStateCheckID3/stateCoverClosed/cbForStateMotorStopped/stateReady) share one real cause: a systemic early-register-allocation shift from BB2's materialization order - logic 100% confirmed correct, register-scheduling plateau, not chased. stateCoverClosed is a genuinely separate, real standalone global function - distinct from this file's own `InlinedStateCoverClosed` static (which independently matches retail's literal inlined body at its own same-TU call sites); this is the real out-of-line body cross-TU callers `bl` into. DVD_FATAL_RESET_CHECK/DVD_CANCEL_RESUME_CHECK macros now defined here (moved from dvdstate.h since the merge left them with only this one user).
            Object(Matching, "dolphin/dvd/fstload.c"),
            Object(NonMatching, "dolphin/dvd/dvdlow.c"),    # Fused 2026-09-12 from 7 address-contiguous split files (dvdlow_1.c, dvdlow_6.c, ProcessNextCommand.c, dvdlow_5.c, this file's own former 0x800D7864-0x800D7DF8 content, dolphin/sweep/sweep_800D7DF8.c, dvdlow_2.c) into the canonical single dvdlow.c name spanning the whole byte-contiguous 0x800D7028-0x800D7EA4 range, matching pikmin2's own real single-file layout - the earlier split (see prior version of this comment) was only needed to work around a link-order cycle with UNCLAIMED auto blobs between the pieces; now that every byte in the range is claimed, that risk no longer applies. All previously-documented per-function residuals carried over unchanged (re-verified via raw_bytes_match after fusion, zero regressions, __DVDInterruptHandler/ProcessNextCommand's own fuzzy-match%/byte-diff-counts identical to pre-fusion): __DVDInterruptHandler 89% (20/185 mismatched) - DI_COVER_STATUS lwzu-addressing gap closed via `*(p += DI_COVER_STATUS)`, remaining gap is ProcessNextCommand's inlined TRUE/FALSE-flag-vs-direct-return shape (see kero_undecompiled_leads memory). ProcessNextCommand (real standalone function, unlike pikmin2 where it's always-inlined-only): 20/33 real word diffs, MWCC CSE collapses 2 real array-index computations into 1 (see file's own doc comment). DVDLowWaitCoverClose: 4/11 raw diffs, a pure register-scheduling tie, 20 manual source variants + ~20000 permuter iterations never improved it. Every other function except IssueRead (__DVDInitWA, AlarmHandlerForTimeout, DVDLowRead, DVDLowSeek, DVDLowReadDiskID, DVDLowStopMotor, DVDLowRequestError, DVDLowInquiry, DVDLowAudioStream, DVDLowRequestAudioStatus, DVDLowAudioBufferConfig, DVDLowReset, DVDLowBreak, DVDLowClearCallback, __DVDLowSetWAType, __DVDLowTestAlarm): TRUE 100%. IssueRead (CORRECTED - was falsely claimed TRUE 100% here, actually NonMatching): retail computes `&CommandList` once early in the function then reaches `&AlarmForTimeout` via a `+0x68` offset from that same base (the two statics are laid out exactly 0x68 bytes apart in .bss, per symbols.txt) - a real inter-global address CSE this compile doesn't reproduce (it loads AlarmForTimeout's own address fresh via an anonymous local symbol instead), an 8-byte/several-relocation gap. Not yet source-fixed. CommandList/NextCommandNumber/WorkAroundType/WorkAroundSeekLocation stay extern/unclaimed via splits.txt (same link-order-cycle caution as before, now just a defensive habit rather than a live constraint) - standardized to one consistent type per global across the fused file (vu32/BOOL) since divergent per-former-file extern types would now conflict within a single TU; re-verified byte-identical after standardizing.
            Object(Matching, "dolphin/dvd/dvdfs.c"),
            Object(Matching, "dolphin/dvd/dvdqueue.c"),
            Object(Matching, "dolphin/dvd/dvderror.c"),
            Object(Matching, "dolphin/dvd/dvdidutils.c"),
            Object(Matching, "dolphin/dvd/dvdFatal.c"),
        ],
    },
    {
        "lib": "dolphin/vi",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_runtime_125n + cflags_sdk_inc,  # Promoted from cflags_base 2026-09-03: dolphin/vi/vi.c's getTiming had a switch compiling to a branch-chain instead of retail's real jump table despite byte-identical source to pikmin2 - the wrong compile flags, not source structure, caused the gap (pikmin2's own "vi" library block uses its equivalent cflags_runtime, not cflags_pikmin). Fixed getTiming (TRUE 100%) plus improved VIInit/__VIRetraceHandler with zero source changes. NOTE: this promotion was ORIGINALLY tried across ALL 11 "dolphin/*" SDK blocks at once, on the (reasonable but empirically wrong) assumption that the whole SDK subsystem shares one real build profile the way pikmin2's own Dolphin/* blocks visibly do - a full before/after diff of every dolphin/* function found ZERO improvements and 6 real regressions (SIBios.c/SISamplingRate.c/GXInit.c/OS.c) outside this one file, so the other 10 blocks were reverted back to cflags_base. dolphin/vi is the only block confirmed to actually want this profile - don't re-broaden without re-running that same full diff.
        "progress_category": "sdk",
        "objects": [
            Object(NonMatching, "dolphin/vi/vi.c"),  # Fused 2026-09-12 from 9 numbered-suffix split files (vi.c, vi_3/4/5/6/7/8/9/10.c) back into the real single Dolphin SDK vi.c TU (pikmin2/tww/ac-decomp all confirm one file) - full address-contiguous run 0x800DB8D0-0x800DDA38, verified byte-identical per-function against the pre-fusion baseline. Real functions in address order: getTiming, __VIInit, cntlzd (static inline, shared by VISetRegs/VIFlush - inlined at both call sites, no out-of-line copy), VISetRegs (static inline - inlined, no out-of-line symbol), VIWaitForRetrace (merged from vi_2.c previously), VIInit, __VIRetraceHandler, VISetPostRetraceCallback (renamed from fn_800DBB44 this pass, global, declared in dolphin/vi.h), setVerticalRegs (static), setFbbRegs, VIConfigure (confirmed via a verbatim OSPanic string match to pikmin2's own OSErrorLine message), VIConfigurePan, VIFlush, VISetNextFrameBuffer, VIGetRetraceCount, VISetBlack, GetCurrentDisplayPosition, getCurrentFieldEvenOdd, VIGetCurrentLine, VIGetNextField, VIGetTvFormat, __VIDisplayPositionToXY, __VIGetCurrentPosition. Per-function match status lives in each function's own @note Match line in this file, not here. Fusion consolidated each file's own partial/offset-based VIPositionInfo/VITiming struct view into the one real full struct (all field names/offsets already agreed exactly, confirming the single-TU theory) and removed now-redundant per-file extern/typedef/register-index-macro duplication (hw_regs.h already defines every VI_* register index macro). getTiming/getCurrentFieldEvenOdd left non-static for now (each promoted from static purely for the old cross-TU split, no longer structurally needed post-fusion, but not yet independently re-verified safe to revert - a candidate follow-up, not required for this pass). Kept whole-file NonMatching per project convention (worst constituent function governs).
        ],
    },
    {
        "lib": "dolphin/exi",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/exi/EXIBios.c", cflags=[x for x in cflags_sdk if x != "-O4,p"] + ["-O3,p"]),  # the SDK built EXIBios at -O3 (as ttyd)
            Object(NonMatching, "dolphin/exi/EXIUart.c"),  # __OSEnableBarnacle/ProbeBarnacle: both true 100%. ProbeBarnacle confirmed static, contiguous with EXIBios.c's end (0x80100E4C) via exact-size match against the retail passthrough's fn_80100E4C; also renamed EXIAttach/EXIDetach in symbols.txt (fn_800FFF04/fn_80100010, both exact-size matches against EXIBios.c's own already-landed functions - dtk hadn't auto-renamed them since EXIBios.c is NonMatching overall). Chan/Dev/Enabled/BarnacleEnabled (previously unnamed lbl_ .sbss entries) renamed+claimed via splits.txt. Note: renaming a static-scope function in symbols.txt needed scope:global to survive dtk's own auto-rewrite of the file on the next SPLIT pass - scope:local silently reverted back to fn_ for a brand-new (not-yet-independently-confirmed-by-dtk) rename, even though scope:local works fine for already-established renames elsewhere (e.g. UnlockedHandler in this same file's neighborhood). FUSED 2026-09-12 with dolphin/sweep/sweep_80101194.c (InitializeUART, real name/body already correctly recovered by m2c, TRUE 100%) and dolphin/exi/WriteUARTN.c (QueueLength/WriteUARTN, address-contiguous immediately after) - both real fragments of the same ac-decomp/pikmin2/tww EXIUart.c TU. WriteUARTN.c's own "own file to avoid a cyclic dependency through sweep_80101194.c" reasoning no longer applies once that file was absorbed above - confirmed by a clean dtk split with zero errors (same pattern as dvd.c absorbing dvd_4.c this session). WriteUARTN: NonMatching, 45/137 real instruction diffs, a register-allocation tie-break, unaffected by either merge - see that function's own doc comment.
        ],
    },
    {
        "lib": "dolphin/si",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/si/SIBios.c"),
            Object(Matching, "dolphin/si/SISamplingRate.c"),
        ],
    },
    {
        "lib": "musyx",
        "mw_version": "GC/1.3.2",
        "cflags": cflags_musyx,
        "progress_category": "musyx",
        "objects": [
            Object(Matching, "musyx/runtime/synth_ac.c"),
            Object(Matching, "musyx/runtime/synth_dbtab.c"),
            Object(Matching, "musyx/runtime/synth_adsr.c"),
            Object(Matching, "musyx/runtime/snd_math.c"),
            Object(Matching, "musyx/runtime/snd_service.c"),
            Object(Matching, "musyx/runtime/snd_midictrl.c"),
            Object(Matching, "musyx/runtime/seq.c"),
            Object(Matching, "musyx/runtime/synth.c"),
            Object(Matching, "musyx/runtime/seq_api.c"),
            Object(Matching, "musyx/runtime/snd_synthapi.c"),
            Object(Matching, "musyx/runtime/synthdata.c"),
            Object(Matching, "musyx/runtime/synth_vsamples.c"),
            Object(Matching, "musyx/runtime/s_data.c"),
            Object(Matching, "musyx/runtime/hw_dspctrl.c"),
            Object(Matching, "musyx/runtime/hw_volconv.c"),
            Object(Matching, "musyx/runtime/snd3d.c"),
            Object(Matching, "musyx/runtime/snd_init.c"),
            Object(Matching, "musyx/runtime/hardware.c"),
            Object(Matching, "musyx/runtime/hw_aramdma.c"),
            Object(Matching, "musyx/runtime/CheapReverb/creverb_fx.c"),
            Object(Matching, "musyx/runtime/CheapReverb/creverb.c"),
            Object(Matching, "musyx/runtime/Chorus/chorus_fx.c"),
            Object(Matching, "musyx/runtime/synthmacros.c"),
            Object(Matching, "musyx/runtime/synthvoice.c"),
            Object(Matching, "musyx/runtime/hw_dolphin.c"),
            Object(Matching, "musyx/runtime/hw_memory.c"),
            Object(Matching, "musyx/runtime/stream.c"),
        ],
    },
    {
        "lib": "dolphin/db",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/db/db.c"),
        ],
    },
    {
        "lib": "dolphin/pad",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/pad/Padclamp.c"),
            Object(Matching, "dolphin/pad/Pad.c"),
        ],
    },
    {
        "lib": "dolphin/mtx",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/mtx/mtx44.c"),
        ],
    },
    {
        "lib": "dolphin/gx",
        "mw_version": "GC/1.2.5n",
        "cflags": [*cflags_sdk, "-fp_contract off"],
        "progress_category": "sdk",
        "objects": [
            Object(NonMatching, "dolphin/gx/GXTexture.c"),  # Fused 2026-09-12 from 4 address-contiguous split files (GXTexture_2.c, GXInitTexObjWrapMode.c, GXTexture_3.c, this file's own former 0x800EE128-0x800EE888 content) spanning 0x800EDA14-0x800EE888, matching pikmin2's own real single-file layout - all 4 pieces' own comments already cited each other as "same TU as GXTexture.c/_2/_3.c". GXInitTexObjWrapMode/GXGetTexObjFmt/GXLoadTexObj/GXInitTlutRegion/GXInitTexCacheRegion/GXInvalidateTexAll/GXSetTexRegionCallback/GXSetTlutRegionCallback/__SetSURegs/__GXSetSUTexRegs/__GXSetTmemConfig/GXGetTexObjMipMap/GXLoadTexObjPreLoaded: TRUE 100% (raw_bytes_match IDENTICAL; GXGetTexObjMipMap landed 2026-09-12 via decomp-permuter - an `& 0xFFu` mask on the boolean return tips MWCC into retail's exact extrwi idiom instead of its own srwi, see the function's own doc comment. GXLoadTexObjPreLoaded ALSO landed 2026-09-12 - the old "CSE-scheduling gap" theory here was wrong; the real 11-word diff was a missing `u8 stackManipulation[0x18]` stack-padding local, confirmed present in pikmin2's own real src/Dolphin/gx/GXTexture.c, ported verbatim). __GetImageTileCount (2 diffs)/GXInitTexObj (4)/GXInitTexObjLOD (10)/GXGetTexObjLODAll (34): NonMatching, real logic 100% confirmed correct against pikmin2, remaining gaps are the accepted anonymous-vs-named-symbol / -O4 CSE-scheduling classes documented in each function's own comment - carried over unchanged. LANDED 2026-09-12: this file's own `.sdata 0x8029BEF8-0x8029BF40` (72 bytes, closing most of the confirmed-real 0x8029BEF4-0x8029BF58 unclaimed gap between GXAttr.c's and EXIBios.c's own .sdata claims) - GXTexMode0Ids/GXTexMode1Ids/GXTexImage0-3Ids/GXTexTlutIds (real pikmin2 GXTexture.c globals, were wrongly `static const` here which placed them in .sdata2 instead of retail's real .sdata - raw_bytes_match confirms this had NOT actually broken GXLoadTexObjPreLoaded's own 100% match pre-fix, since pre-link .o comparison can't see the sda21 base-register the linker patches in, but the section placement itself was still wrong) and GX2HWFiltConv/HW2GXFiltConv (both real SDK names, GX2HWFiltConv confirmed via pikmin2, HW2GXFiltConv - GXGetTexObjLODAll's own inverse-direction table - confirmed via ac-decomp's real GXTexture.c, the one reference decomp that still implements this function's body; both were previously anonymous `lbl_8029BF30`/`lbl_8029BF38` passthrough externs into the unclaimed gap) all now raw_bytes_match IDENTICAL at their real addresses. Remaining un-landed sliver: 0x8029BEF4-0x8029BEF8 (4 bytes, unexplained - possibly link-time .sdata alignment padding for this TU's own contribution) and 0x8029BF40-0x8029BF58 (24 bytes: an unexplained 8-byte zero block, then MSL_C float.c's real `__float_nan`/`__float_huge` s32[1] globals at 0x8029BF48/0x8029BF4C - confirmed exact value match against pikmin2's src/Dolphin/MSL_C/MSL_Common/float.c but with no consuming function landed anywhere in this project yet, so deliberately left unclaimed rather than guessing a home file - then OdemuExi2/DebuggerDriver.c's own already-documented `SendCount` byte at 0x8029BF50 plus 7 more unexplained bytes). See kero_gxtexture_sdata_gap_2026_09_12 memory for the full byte-level writeup.
            Object(NonMatching, "dolphin/gx/GXInit.c"),  # Real logic 100% confirmed correct (m2c + line-by-line vs pikmin2's byte-identical GXInit.c/__GXInitGX). Remaining gap is real but NOT source-fixable: (1) GXInit is genuinely 25 instructions longer in retail from a systematic MWCC -O4 filler "branch-to-next-instruction" sequence emitted before every for-loop body (5 loop sites), our identical source doesn't reproduce it. (2) __GXInitGX has the same filler-branch sites plus one real codegen-strategy difference for GXSetFieldMode's boolean arg (retail: cmpw/bne/li; ours: MWCC's branchless cntlzw/subf/rlwinm - same class as GXSetChanCtrl/GXSetCopyClamp elsewhere). FIXED: local statics (FifoObj/gxData/DefaultTexData/GXDefaultVATList/GXDefaultProjData/GXTexRegionAddrTable/GXResetFuncInfo) had no .data/.bss claim in splits.txt, giving them unmatchable auto-suffixed names - added `.data 0x80259CE0-0x80259F1C` + `.bss 0x8026B240-0x8026B870` claims. 2 remaining naming-only gaps confirmed not fixable in current scope: resetFuncRegistered's local-static mangling number (depends on the FULL original TU's local-static count, including still-unported neighbors like __GXShutdown) and anonymous .sdata2 float-literal-pool symbol numbers (MWCC assigns these sequentially per-TU, no source control). GXData struct gained ~25 confirmed fields - see include/dolphin/gx/GXInit.h. EXTENDED 2026-09-11: prepended __GXDefaultTexRegionCallback/__GXDefaultTlutRegionCallback/__GXShutdown (0x800E92D8/0x800E93D4/0x800E93F8, the real gap between CARDRename.c and this file's own old start, exactly filling it) - all 3 were real-named-but-unclaimed per symbols.txt, direct pikmin2 ports. __GXDefaultTlutRegionCallback: real logic 100%, 1 real residual byte (retail shares its epilogue via `b` from the early-return path, ours emits a direct `blr` instead - tried restructuring to a single-exit local var, no change, same not-fixable direct-return-vs-shared-epilogue tie-break class documented elsewhere). __GXDefaultTexRegionCallback: real logic 100% (every TexRegions0/1/2 offset - 0x208/0x288/0x308 - and switch-case structure confirmed correct), 252 vs our 244 bytes - retail keeps a redundant `mr r3,r29` reload before its first `bl GXGetTexObjFmt` and re-clears/re-compares the isMipMap GXBool separately inside EACH of the 2 switch cases that read it, where ours CSEs one shared clear+test ahead of the whole switch - a real MWCC -O4 CSE-across-switch-cases heuristic difference, not chased further. __GXShutdown: real logic 100% (m2c + disasm-confirmed both the calledOnce/newPeCount early-exit paths and the real final-else GX_WRITE_U32 x5/GX_SET_CP_REG/__GXAbort teardown) - GXReadMEMReg (dolphin/gx/GXData.h's own real static-inline SDK helper) is genuinely NOT auto-inlined by MWCC at either of its 2 real call sites here despite being marked `inline` (confirmed via isolated repro: including GXData.h directly and calling GXReadMEMReg produces a real out-of-line `bl GXReadMEMReg`, 320 bytes vs retail's real 400 - retail's own disasm confirms true inlining, tearing-safe do-while loop present directly). Worked around by hand-inlining the same loop body at both call sites via a new file-local `GX_GET_MEM_REG` macro (matches GXData.h's own real macro, kept file-local to avoid pulling in GXData.h's other unrelated static-inline helpers) instead of relying on the auto-inliner - closed the gap from 320 to 368 of 400 real bytes. Remaining residual is the SAME already-documented loop-filler-branch class as GXInit/__GXInitGX above (retail's 2 do-while loops here each get 2 extra "branch-to-next-instruction" filler ops before the loop body that identical C source doesn't reproduce) plus one correlated 8-byte stack-frame-size tie-break (retail's frame is -0x20, ours -0x18) and ordinary register-number tie-breaks inside the loop bodies - not chased further, same accepted GX-init-loop class.
            Object(Matching, "dolphin/gx/GXMisc.c"),
            Object(Matching, "dolphin/gx/GXTev.c"),
            Object(Matching, "dolphin/gx/GXPixel.c"),
            Object(NonMatching, "dolphin/gx/GXTransform.c"),  # GXSetScissor (prepended, real address 0x800EFEF4) true 100%. GXSetClipMode: TRUE 100% (2026-09-10, raw_bytes_match, 0 diffs) - the previously-documented "44,000+ permuter iterations, confirmed not source-fixable" __GXData-load-scheduling gap was a misdiagnosis of the project-wide GXWGFifo bug (see dolphin/gx/GXVert.h's own comment: GXWGFifo was missing its `#ifdef __MWERKS__` AT_ADDRESS bitfield form) - fixing that header closed this function with zero further source changes here. GXSetScissorBoxOffset (76.56% fuzzy) and __GXSetMatrixIndex (79.7% fuzzy) both improved from the same GXWGFifo fix but remain open - real logic 100% correct in both, GXSetScissorBoxOffset's own remaining gap is the previously-documented `/2`-into-`rlwimi`-rotate register-role tie (see file's own comment), __GXSetMatrixIndex not further isolated this session. __GXSetViewport (54.86% fuzzy) also real-logic-100%-correct but NOT closed by the GXWGFifo fix: its 2 `342.0f` literals compile to retail's real named .sdata2 symbols `lbl_8029F8A4`/`lbl_8029F8A8` (same class as GXFrameBuf_5.c's lbl_8029F7D0) but referencing them via `extern const f32` actually REGRESSED the byte count (144->148) instead of closing the gap - tried and reverted; the remaining gap is a genuine instruction-scheduling difference in how retail interleaves the 2 named-constant loads relative to the 6 GX_XF field computations, not simply a naming issue. Not chased further this session.
            Object(Matching, "dolphin/gx/GXFifo.c"),
            Object(Matching, "dolphin/gx/GXGeometry.c"),
            Object(Matching, "dolphin/gx/GXBump.c"),
            Object(Matching, "dolphin/gx/GXAttr.c"),
            Object(NonMatching, "dolphin/gx/GXFrameBuf.c"),  # Fused 2026-09-12 from GXFrameBuf_4/_2/_5.c + this file (address-contiguous, real single pikmin2 GXFrameBuf.c TU, all 4 pieces already correctly GC/1.2.5n) - all 16 functions verified byte-identical against pre-fusion baseline. GXSetDispCopySrc/GXSetTexCopySrc/GXSetDispCopyDst/GXSetTexCopyDst/GXSetDispCopyFrame2Field/GXSetCopyClear/GXSetDispCopyGamma/GXSetCopyFilter: TRUE 100%. GXAdjustForOverscan (0x800EC648, was an unclaimed gap, real body ported from ac-decomp with 3 disasm-confirmed corrections): 94.0% fuzzy, pure instruction-scheduling order, not chased further. GXSetCopyClamp: real logic 100% correct, retail's cntlzw-based equality idiom vs this compile's subfic-based variant, not chased further. GXGetYScaleFactor/GXSetDispCopyYScale: real logic 100% correct, small -O4 scheduling/CSE-aggressiveness gaps (2nd anonymous .sdata2 int-to-double bias constant, cross-loop constant-reload difference), not chased further. GXCopyDisp: 99.89% fuzzy (real `__rlwimi` hand-fold fix applied, closed further by the project-wide GXWGFifo fix; remaining 2 raw bytes are a confirmed plateau - permuter run found nothing real, see file's own comment). GXCopyTex: 95.1% fuzzy, same __rlwimi fix + GXWGFifo improvement, remaining gap is the established __GXData-load-scheduling class. GXClearBoundingBox: real logic 100% correct, same __GXData-load-scheduling gap, permuter-confirmed plateau (9000+ iterations).
            Object(NonMatching, "dolphin/gx/GXLight.c"),  # unnamed .sdata2 pool constants; GXInitLightSpot register tie in 3 switch cases
            Object(Matching, "dolphin/gx/GXPerf.c"),
        ],
    },
    {
        "lib": "dolphin/ai",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/ai/ai.c"),
        ],
    },
    {
        "lib": "dolphin/ar",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/ar/ar.c"),
            Object(Matching, "dolphin/ar/arq.c"),
        ],
    },
    {
        "lib": "dolphin/ax",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/ax/DSPCode.c"),
        ],
    },
    {
        "lib": "dolphin/card",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/card/CARDBios.c"),
            Object(Matching, "dolphin/card/CARDUnlock.c"),
            Object(Matching, "dolphin/card/CARDRdwr.c"),
            Object(Matching, "dolphin/card/CARDBlock.c"),
            Object(Matching, "dolphin/card/CARDDir.c"),
            Object(Matching, "dolphin/card/CARDCheck.c"),
            Object(Matching, "dolphin/card/CARDMount.c"),
            Object(Matching, "dolphin/card/CARDFormat.c"),
            Object(Matching, "dolphin/card/CARDOpen.c"),
            Object(Matching, "dolphin/card/CARDCreate.c"),
            Object(Matching, "dolphin/card/CARDRead.c"),
            Object(Matching, "dolphin/card/CARDWrite.c"),
            Object(Matching, "dolphin/card/CARDDelete.c"),
            Object(Matching, "dolphin/card/CARDStat.c"),
            Object(Matching, "dolphin/card/CARDRename.c"),
            Object(Matching, "dolphin/card/CARDNet.c"),
        ],
    },
    {
        "lib": "dolphin/dsp",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/dsp/dsp.c"),
            Object(Matching, "dolphin/dsp/dsp_debug.c"),
            Object(NonMatching, "dolphin/dsp/dsp_task.c"),  # dolphin/dsp/dsp_task.c's own real Dolphin SDK cluster (pikmin2/tww dsp_task.c), landed via m2c_sweep.py + cross-reference. __DSP_debug_printf (was fn_800E1F08), __DSP_insert_task (was fn_800E26A8), DSPAddTask (was fn_800E1E98), __DSP_exec_task (was fn_800E237C), __DSP_boot_task (was fn_800E251C): all TRUE 100%, direct pikmin2/tww ports. __DSP_remove_task (was fn_800E2748, formerly landed as game/UnlinkActiveNode.c's MaybeUnlinkActiveNode with unconfirmed field names - real struct/global names now confirmed, moved here): still NonMatching, 2/37 instructions differ, the exact same pre-existing independent-instruction-scheduling tie documented at length in git log (confirmed genuinely unfixable via ~10 manual C variants + ~36000 decomp-permuter iterations back when this was MaybeUnlinkActiveNode). __DSPHandler (was fn_800E1F58, the real DSP interrupt-7 handler passed to __OSSetInterruptHandler(7, ...) from DSPInit): no C reference exists in pikmin2 or tww for this function specifically (both only declare its prototype) - transcribed from m2c + real disasm cross-check, logic believed correct but not independently source-verified against a reference; 2 of its own globals (lbl_8029C490/lbl_8029C494, an apparent "pending override task" pair) are still unconfirmed/unrenamed. See file's own per-function comments for full detail.
        ],
    },
    {
        "lib": "dolphin/odenotstub",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/odenotstub/odenotstub.c"),
        ],
    },
    {
        "lib": "game",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(NonMatching, "main.c"),  # main() is 100% (string-pool only); PollForResetOrDiscError 90.02%, remaining gap is compiler instruction-scheduling/register-reuse choices, not logic. (This file's .sbss triggers the benign "Alignment expected 8" SPLIT warning at g_resetInProgress - see file-top note.)
            Object(NonMatching, "game/sweep_data/sweep_data_80143640.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/GameStates.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/GameStates_3.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/GameStates_2.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/HubTransitionHandlers.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_80166828.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/ActorInitValueHandlers.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_80167448.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_80167448_2.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_80167448_3.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/LanguagePreviewStrings.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/MtxTranspose44.c"),
            Object(NonMatching, "game/Vec3MathUtils.c"),  # fn_80140E6C's real canonical return type is f32 (its widest real caller evidence - 4 of 5 real callers - reads its leftover r3/f1 "magnitude" value; only game/DrawAndTickChampionActorManagerFrame.c ever used the true void shape). Declaring it f32 instead of void changes this asm-block function's own emitted epilogue (19-word regression, confirmed via raw_bytes_match) even though no C-level `return` statement was added - flipped this whole file to NonMatching rather than keep a second narrower per-callsite declaration (retail's own reassembled bytes are linked either way; the other 5 functions in this file are still individually byte-identical, just no longer reported as Matching).
            Object(Matching, "game/fn_80140244.c"),
            Object(Matching, "game/MtxRowConcat.c"),
            Object(Matching, "game/TransformPoints.c"),
            Object(NonMatching, "game/TransformAndNormalizeVectors.c"),  # TransformAndNormalizeVectors (was fn_801403E8): first-time decompile, same shape as TransformPoints.c plus a per-point ps_rsqrte/Newton-Raphson re-normalize (same lbl_8029BFEC coefficient as game/Vec3NormalizeH.c). CORRECTED 2026-09-03: a landing agent's "TRUE 100%" claim was verified false (3/42 raw diffs via elfutil.py against the real retail object, cross-checked against raw DOL bytes directly) - re-flagged NonMatching, not re-investigated yet. No confirmed callers yet - part of the same small matrix-transform cluster.
            Object(Matching, "game/RotateVectors.c"),
            Object(Matching, "game/TransformPoint.c"),
            Object(Matching, "game/RotatePoint.c"),
            Object(Matching, "game/Mtx44Identity.c"),
            Object(NonMatching, "game/SinCosPoly.c"),  # SinCosPoly (was fn_801408F4) - a combined sin+cos polynomial approximation with a quantized-rounding range reduction and quadrant table lookup, real paired-single asm hand-transcribed from disasm. raw_bytes_match 5/49 - one isolated register-choice tie-break at function entry, everything else byte-identical.
            Object(Matching, "game/fn_80140B1C.c"),
            Object(Matching, "game/ComputeNormalizedXZDelta.c"),
            Object(Matching, "game/ComputeNormalizedDelta.c"),
            Object(NonMatching, "game/DrawItemListSetup.c"),  # fn_80130930 (0x80130930, size 0xB5C): per-frame draw-item render/channel/slot config, called from game/DrawEngineFlush.c's fn_8013069C whenever the active draw target changes (arg0 == &lbl_8029A810 always). Also lands fn_8013148C (0x8013148C, per-item texture-object/texGen setup) - its reflection-color math is real Gekko paired-single asm, hand-transcribed as ComputeReflectionGate/ComputeReflectionVectors (matching dolphin/gx/GXTransform.c's asm-block idiom). Both NonMatching: real gap is retail needing one fewer callee-saved register (stmw starts one register earlier in both), not yet closed. fn_801405A4's real argument register usage at its one call site remains unconfirmed.
            Object(NonMatching, "game/DrawEngineFlush.c"),  # MaybeFlushChannelState (0x8012F734, size 0xD58): the real "apply every pending GX state" pass, found while tracing SetRenderOption's pendingRenderFlags. TEV-stage/vertex-descriptor/TexCoordGen/indirect-tex-order/TevSwapModeTable sub-tables modeled as real named struct types (see kero_maybeflushchannelstate memory for the full field breakdown). fn_8013069C/fn_801305D8/fn_80130614: TRUE 100%. Real bugs fixed along the way: RenderState's +0x1040 field needs `stb` not `stw` (it's u8, an indirect-stage bitmask - same fix in game/DrawItemListSetup.c's fn_80130930 at the same offset); a repeated address expression was folding into an auto-incrementing `lwzu` retail doesn't use (compute both addresses independently off the same base register instead); fn_80130614 closed via declaring it `u16`-returning instead of `void` with no actual return statement (an ABI-level perturbation, not evidence of a real non-void signature). File stays NonMatching - MaybeFlushChannelState/fn_80130930-class gaps dominate.
            Object(NonMatching, "game/CheckRenderSlotState.c"),  # Also lands fn_800B0A2C (0x800B0A2C, size 0x44, address-contiguous right after) - previously unclaimed: walks a linked list stopping the first time a node's state isn't 2/9 or already has every requested flag bit set, else ORs the mask in and advances. 8/17-instruction residual (register-allocation tiebreak) - flipped this whole file to NonMatching for that one function; CheckRenderSlotState itself individually re-verified TRUE 0 diff, unaffected.
            Object(NonMatching, "game/DiscErrorMessage.c"),  # MaybeShowDiscErrorMessage (was fn_800AE5B4): real logic confirmed via disasm to be near-identical to PollForResetOrDiscError's own inlined disc-error-message drawing block (same -1 sentinel reload of g_maybeDvdDriverState[1], same DVD_STATE_*->msgType mapping, same 5-line draw loop against g_sysMessageStringTable) but a genuinely separate, real standalone function - own file since non-contiguous with main.c's own claimed range (see kero_dvd_recovery memory for the cyclic-link-order reason a non-contiguous same-name Object() claim isn't used here). UPDATED: found and fixed a real bug (a missing `g_frameStartRetraceCount = g_retraceCount;` statement present in PollForResetOrDiscError's own copy of this block), dropping raw_bytes_match from 119 to 91 diffs. Remaining gap is a genuine interprocedural dead-argument-elimination optimization (retail never materializes a fresh argument for its 5 `bl MaybeGetLanguage` calls, since MaybeGetLanguage ignores its parameter and retail's original single-TU compilation could prove that dead - this project's per-function-file split can't reproduce that without merging translation units) - see file's own comment. Permuter run ~23k iterations, never beat baseline, confirming this isn't a plain register tie.
            Object(Matching, "game/StartDvdDriveStatusThread.c"),
            Object(Matching, "game/GetConfigField0x44.c"),
            Object(Matching, "game/StopCardWorkerThread.c"),
            Object(NonMatching, "game/CardWorkerThread.c"),  # MaybeStartCardWorkerThread (was fn_800AE804, 0x800AE804, size 0xA0): TRUE 100% (raw_bytes_match: IDENTICAL) - inits g_cardWorkerState's 2 mutexes/cond and starts+resumes the background card-job worker thread. MaybeCardWorkerThreadMain (was fn_800AE8A4, 0x800AE8A4, size 0x3D0): the worker thread's own entry point - a real 10-opcode dispatch loop (jumptable_8024FD18) doing the actual dolphin/card.h CARD calls (CARDMount/CARDUnmount/CARDFormat/CARDFastDelete/CARDGetStatus+CARDFastOpen+CARDRead/CARDOpen+CARDRead); every one of its real callers across dozens of game/fn_8009*.c/game/sweep/*.c save-screen sub-state handlers (see game/CardWorkerJobs.c for the per-opcode wrapper argument shapes those confirm) and dolphin/card.h's own real prototypes cross-check the logic exactly. NonMatching: every opcode case lines up address-for-address with retail's own per-case boundaries except cases 5/6/7 (each 1-3 instructions short - retail keeps an early-failure branch as 2 instructions where this compiles to 1, a genuine branch-shape tie, not a logic gap); 936/976 bytes present, not chased instruction-by-instruction given the function's size (~244 instructions). File stays NonMatching for MaybeCardWorkerThreadMain's own gap.
            Object(NonMatching, "game/CardWorkerJobs.c"),  # 8 more card-worker-thread job-submission wrappers (was fn_800AEC74/fn_800AED28/fn_800AEDDC/fn_800AEE90/fn_800AEF3C/fn_800AEFDC/fn_800AF078/fn_800AF118, address-contiguous 0x800AEC74-0x800AF1C4) - see include/game/CardWorkerState.h for the full cluster writeup. MaybeSubmitCardWriteByNameJob/MaybeSubmitCardReadByNameJob/MaybeSubmitCardReadByIdJob/MaybeSubmitCardDeleteJob/MaybeSubmitCardFormatJob/MaybeSubmitCardUnmountJob/MaybeSubmitCardMountJob: all TRUE 100% (raw_bytes_match: IDENTICAL) - each needed a real callee-saved-register split (a separate `result` local reused for a DIFFERENT parameter's now-dead register than the submitted job's own `channel` parameter) to match retail's exact register allocation, not just correct logic. MaybeSubmitCardWriteJob (opcode 4, delegates to the still-unclaimed fn_800AF6EC) is the sole holdout: real logic 100% confirmed but a genuine 4-byte/1-word register-count tie (retail keeps 3 separate registers across this function; every C shape tried collapses 2 of them into 1) - see this function's own doc comment for the residual.
            Object(Matching, "game/GetCardWorkerResult.c"),
            Object(NonMatching, "game/CardFileRecordScan.c"),  # MaybeWriteCardFileByName (was fn_800AF1D4, 0x800AF1D4, size 0x518) and MaybeScanCardFileRecords (was fn_800AF6EC, 0x800AF6EC, size 0x51C) - the last 2 members of the previously-unclaimed card-worker-thread cluster (see include/game/CardWorkerState.h), filling the whole 0xA34-byte gap between game/GetCardWorkerResult.c and game/GetConfigFields0x38To0x64.c exactly. Both are real Kero-original CARD orchestration code (no pikmin2/tww/ac-decomp literal match - checked C:\Dev\pikmin2\src\Dolphin\card\CARDWrite.c/CARDCreate.c/CARDRdwr.c directly), built entirely out of already-landed real dolphin/card.h SDK calls. MaybeWriteCardFileByName (job opcode 8's callee) writes a file via a '~'-prefixed temp name then delete-and-renames it into place, so a card pull mid-write can't truncate the real file. MaybeScanCardFileRecords (job opcode 4's callee) is that scheme's OWN recovery half AND turned out to falsify opcode 4's former "actual multi-block CARD write implementation" guess entirely (see game/CardWorkerJobs.c's now-corrected comment) - it's a directory scan/rebuild of the whole g_cardWorkerState.records cache, matching against DVDGetCurrentDiskID(), that also finishes or cleans up any leftover '~' temp file an interrupted MaybeWriteCardFileByName left behind. Both build a shared icon-animation frame table (BuildIconFrameTable, a real retail-duplicated helper per kero_branch_duplication_pattern - kept duplicated here too rather than factored into a real shared call) from CARDGetIconSpeed()/CARDGetIconFormat()/CARDGetIconAnim(), including the CARD_STAT_ANIM_BOUNCE mirrored-frame extension. See CardFileRecord's own top comment for the real 0x5B40-stride per-file record layout (CARDStat embedded at a confirmed real offset, verified field-by-field against dolphin/card.h). NonMatching - real logic and every CARD call/struct offset independently confirmed via m2c-fed reading of the retail disasm, not yet chased for byte-level residual given the size/complexity of this pair.
            Object(Matching, "game/GetConfigFields0x38To0x64.c"),
            Object(NonMatching, "game/fn_800AFC50.c"),  # fn_800AFC50 (0x800AFC50-0x800AFFB4, size 0x364): ground-probe single-node/single-shape test called by game/fn_8001267C.c per track node. Transforms a world query point into the CollisionNode's own local space (BuildNodeWorldToLocalMtx/TransformPoint when flags&COLLISION_NODE_FLAG_ROTATED, else a plain translate by node->pos), rejects outside the node's local XZ footprint (extentMin/Max X/Z only, no Y - a vertical probe), then walks the node's own shapeIndex-selected mesh shape (g_actorManager->shapeTable[shapeIndex*8]'s +8-pointed-to shape data: embedded vertex-position/per-face-plane-normal/variable-length-face-index-list sub-arrays starting at shapeData+0x30) testing the point against each face's polygon footprint via a per-edge cross product, solving the local ground height via that face's own plane equation on a pass, and transforming the resulting point back to world space to classify the hit as 1 (at/below the query Y, written to buf+0x24) or 2 (above, buf+0x1c). NonMatching first pass - real shape/struct usage (CollisionNode, g_actorManager->shapeTable) and every field offset/branch confirmed via ground-truth disasm; the per-face vertex scratch array is declared at a generous fixed size since the real per-shape max vertex count isn't independently confirmed, capping this pass's achievable byte match. See file's own top comment and include/game/fn_800AFC50.h for the full opaque-buffer field writeup.
            Object(NonMatching, "game/fn_8003E3D4.c"),  # previously fully-unclaimed, first-time decompile. ~16 real call sites - searches ctx's own intrusive child list (game/PoolNodeList.h's own +4/+8 shape) for a type-12 Actor. See file's own top comment.
            Object(NonMatching, "game/fn_8003E43C.c"),  # previously fully-unclaimed, first-time decompile. ~16 real call sites - subtype dispatch table (67 slots) recovered from ground-truth disasm. See file's own top comment.
            Object(NonMatching, "game/fn_8006E3DC.c"),  # previously fully-unclaimed, first-time decompile. ~16 real call sites - shop/inventory per-item quantity + reservation-slot counter. See file's own top comment.
            Object(NonMatching, "game/fn_8012F588.c"),  # previously fully-unclaimed, first-time decompile. ~13 real call sites - IndexedElementArray struct family constructor. See file's own top comment.
            Object(NonMatching, "game/fn_800AFFB4.c"),  # fn_800AFFB4 (0x800AFFB4, size 0x3D0): real signature `s32 fn_800AFFB4(void *out, s32 x)` - only `out` is read (incoming `x`/r4 is overwritten with g_actorManager before ever being read, confirmed via this function's own disasm); every caller's own extern arg-count mismatch (2 vs 3 args) is a benign K&R situation, not touched here. Walks a real `CollisionNode *` list rooted at the newly-retyped `g_actorManager->field0x14` (see include/game/ActorManager.h's own updated comment - every node field matches the already-confirmed CollisionNode shape exactly), testing each node's local-space XZ footprint AABB then, on a hit, each of the node's own convex faces via the SAME per-edge cross-product half-plane test as game/TestPointInsideConvexFaceRegion.c (same entry/arrBase/plane-normal-array/polygon-index-list layout), tracking the nearest vertex as a height-interpolation anchor. Returns immediately on the FIRST (node, face) match found across the whole list (confirmed via the unconditional branch right after storing the hit node), classifying its computed height as floor (`out+0x24`) or ceiling (`out+0x1c`) against the caller's own input Y (`out+8`) - so a caller's own "band==3" switch case is unreachable dead code from this callee's side (both fields can never be populated by one real call), not something to fix in those caller files. `out+0x34/0x38/0x3c` are confirmed to receive the matching face's own plane-normal Vec3 VERBATIM (not a hit position - a likely-dead field no current landed caller reads, reproduced exactly anyway). 66.75% fuzzy: control flow/field offsets/struct reuse cross-checked against full ground-truth disasm (a full objdiff-cli instruction diff shows nearly every branch/call in the SAME order as retail); the initial local-delta subtract and final world-space reconstruct paired-single islands are hand-transcribed asm (matching this cluster's usual idiom), but the per-edge cross-product/distance test and the plane-height calc are re-expressed as plain scalar C fed by a register-level asm extraction rather than a full instruction-for-instruction transcription - "right shape first" per this pass's own priority. The dynamic-realignment prologue's frame size now matches retail exactly (-0x250, same technique as game/TestPointInsideConvexFaceRegion.c's own alignment fix; kMaxFaceVerts=29 reverse-derived from it) - remaining residual is mostly register choice plus one real structural gap (retail keeps the interpolated height alive in a 3rd callee-saved FPR across a call, this version round-trips it through memory instead - see file's own doc comment for the likely next lever).
            Object(NonMatching, "game/fn_800B0384.c"),  # fn_800B0384 (0x800B0384-0x800B0888, size 0x504): surfaced as a local-extern dependency of game/fn_80011BA8.c. Ground/ceiling classification search walking BOTH of g_actorManager's own secondary CollisionNode lists (field0x18 then field0x14 - field0x14 retyped from a stale s32 to void* while landing this function, now a confirmed 2nd real reader alongside field0x18). Per candidate node: same vtxTable/planeTable/faceStream shape-data layout as the already-landed game/fn_800AFC50.c (reused directly, including its plane-fit formula and per-face closest-vertex tracking), classifying each hit into one of several running trackers via 2 still-unnamed node->flags bits (0x800/0x400) plus a default case. NonMatching first pass, scalar C vs retail's real paired-single math (same class of gap as TestSegmentVsFaceNode.c/fn_800B6FE0.c/fn_800AFC50.c in this cluster) - control flow, every field offset, and the plane-fit formula cross-checked against ground-truth disasm AND an independent m2c pass; caught and fixed a real bug during this cross-check (an early draft used the untransformed input point instead of the node-local point in the per-face math, and mis-derived the plane normal from a vertex instead of the real per-face planeTable). Documents a real bug found in this function's only known caller, game/fn_80011BA8.c (its own `sp24` scratch never initializes the query-point field this function reads) - not fixed here since that would change fn_80011BA8.c's own already-baselined compiled bytes. See file's own doc comment for the full writeup Also lands fn_800B0888 (0x800B0888, size 0x60, address-contiguous right after) - previously unclaimed: looks up ctx own +0x14 shapeIndex field into g_actorManager->shapeTable[shapeIndex+1] to find a list head, walks up to N variable-stride elements for the index-th one, returns its own +0xe field - 63.33% fuzzy.
            Object(Matching, "game/StreamBuffer.c"),
            Object(Matching, "game/ServiceLargeStreamBuffer.c"),
            Object(NonMatching, "game/OpenAndReadDvdAudioStream.c"),  # fn_8012E70C: first-time decompile. Opens a new DVD audio stream into one of 4 fixed StreamBuffer slots and reads it entirely via fn_8012E88C.c. CORRECTED 2026-09-03: a landing agent's "TRUE 100%" claim was verified false (72/107 raw diffs). RE-INVESTIGATED 2026-09-10: real bug was a hand-written if/else compile-time-bitmask chain instead of retail's real runtime `for` loop over the free-slot bitmask, plus a premature address materialization and 2 un-merged `return NULL` tails - fixed, closed 86->28 real diffs (see file's own comment). Real logic 100% confirmed, small register/scheduling residual remains.
            Object(Matching, "game/CloseStreamBufferSlot.c"),
            Object(Matching, "game/SeekStreamBufferSlot.c"),
            Object(NonMatching, "game/OpenDvdAudioStream.c"),  # fn_8012EBD4: first-time decompile. Opens a DVD audio stream slot (same logic as fn_8012E70C.c's own opening half, a real separate duplicate in retail) without reading it - presumably the "streamed" counterpart. CORRECTED 2026-09-03: a landing agent's "TRUE 100%" claim was verified false (75/91 raw diffs). RE-INVESTIGATED 2026-09-10: same real if/else-vs-loop bug as fn_8012E70C.c plus a real r30/r31 register-choice swap fixed by reordering 2 local declarations - closed 75/91->34/60 real diffs (see file's own comment). Real logic 100% confirmed, small frame-size/scheduling residual remains.
            Object(Matching, "game/MaybeFormatLangSuffixedFilename.c"),
            Object(Matching, "game/UpdateCardBootLoad.c"),
            Object(NonMatching, "game/GameBoot.c"),    # MaybeRunBootSequence (was fn_800059C0): the game's real boot/loading state machine, called once from MainLoop before its own per-frame loop. Real logic 100% derived via m2c (zero decompilation errors after upstreaming the fcmpo/cror symbolic-mnemonic fix, matt-kempster/m2c#361) plus direct disasm for the two ambiguous out-param call sites (MaybeDrawBootSplashBackground - was fn_800237E8, see game/DrawBootSplashBackground.c; MaybeDrawLanguageSelectMenu - was fn_80023504, see game/LanguageSelectMenuDraw.c). Real bugs fixed along the way: fn_80023928/FlushTextRingSegment1/FlushTextRingSegment2 zero-arg call sites, a swapped SetCopyClearParams argument order, g_frameUpdateSuspended vs lbl_8029C068 global conflation, the +0xD s8 sentinel, and a missing (s32) cast before elapsedSeconds' (f32) cast. Moving `tableOffset`'s own declaration to the top of the locals list took fuzzy match 97.58% -> 97.88% - a declaration-order sensitivity not covered by scratch-only testing. A later genetic-mode permuter run (2026-09-13) found a 2nd real fix - moving `done`'s declaration up next to `saveBlob` plus swapping the initial `tableOffset`/`g_resetInProgress` zeroing statement order - taking fuzzy match to 98.86% (raw_bytes_match 55 -> 22 real differences), confirmed via a real report.json rebuild. Remaining gap is a thoroughly-chased register-allocation/scheduling residual (permuter-verified across ~28k pre-genetic + ~28.7k genetic-mode iterations, never near 0) - see the function's own doc comment for the full breakdown (a register-number rotation within the correct r25-r31 set, a g_resetInProgress/g_resetHandled store-vs-reload scheduling tie inside the loop's reset-button handling, and the same anonymous-vs-named magic-constant/jump-table class of gap as game/FloatSplitUtil.c and game/RemapExtendedCharCode.c).
            Object(NonMatching, "game/LanguageSelectMenuDraw.c"),  # MaybeDrawLanguageSelectMenu (was fn_80023504): the real GX draw routine for the boot sequence's 2-way highlight-toggle menu widget, found while chasing the language-select screen's graphics logic. Named by analogy to the immediately-preceding, similarly-shaped MaybeDrawSoundOptionsMenu (real address 0x80022DEC, not yet landed itself). fn_8013069C and the exact g_hubTransitionHandlers/lbl_8029A810 sub-layouts are reconstructed from m2c's inference, not independently disasm-confirmed - see this file's own top comment. MaybeDrawFullscreenGradientQuad/MaybeBindTextRenderState (its former fn_80099D54/fn_8009A8D8 sub-calls) are now independently landed - see game/DrawGradientQuad.c and game/BindTextRenderState.c. UPDATED 2026-09-02: fn_8013069C was mis-declared as a 2-arg extern (`void*, void*`) with arity flagged unconfirmed - disasm of both the real callee (single-arg) and both real call sites (2nd register is dead noise, never a real arg) confirmed it's 1-arg; fixed signature and both call sites. raw_bytes_match improved 182->177 diffs.
            Object(NonMatching, "game/MainLoop.c"),  # Drives the top-level game-state dispatch (see include/game/GameState.h for the g_gameStates/g_gameStateIndex discovery). fuzzy 88.86% (raised from 68.12%, 2026-09-17): real bugs fixed, not just tie-breaks - a fabricated manual loopCount/remCount split of the per-frame "seconds played" tick loop (with a bogus `if (remCount==0) remCount=8` clause) replaced with the true single `while (avgTicks != 0)` loop, letting MWCC's own -O4,p auto-unroller reproduce retail's real 8x-unrolled shape; UpdateAmbientSoundChannelAndMusicStream (game/UpdateAmbientSoundChannelAndMusicStream.c) was missing a real but callee-ignored `elapsed` argument, confirmed via disasm (retail reloads it into r3 before both call paths) - widened its signature; the `elapsed > 0xA || g_frameTimeNeedsReset` block's shared `g_frameStartRetraceCount = g_retraceCount` store is branch-duplicated by retail into both if/else arms, not shared after the if. Also moved g_currentSaveSlot's 2nd alias (lbl_8029C03C) off a raw `(u8*)+0x78` cast onto SaveSlotState.h's real `SaveSlotData*`/`playSeconds` field (also fixed the same stale `void*`/`s32` mismatch in game/sweep/sweep_8009C48C.c and game/InitSoundEngineState.c - all re-verified zero regression). Remaining ~11%/1084-byte residual is scattered register-numbering/scheduling ties (18,000+ permuter iterations across 2 scaffolds found nothing further) - see the function's own doc comment for the 3 remaining clusters. g_use60HzUpdate (was lbl_8029C06C): confirmed real 30Hz-vs-60Hz update-rate flag, but where it's ever set nonzero is still unconfirmed.
            Object(Matching, "game/GameSystem.c"),
            Object(Matching, "game/ConfigurePadRepeatState.c"),
            Object(Matching, "game/GameSystem_2.c"),
            Object(Matching, "game/ResizeIndexedElementArray.c"),
            Object(Matching, "game/GetIndexedElementPtr.c"),
            Object(NonMatching, "game/GameHeap.c"),
            Object(Matching, "game/GameInit.c"),
            Object(NonMatching, "game/Message.c"),  # DrawTextLine/DrawTextLineById near-100% (cosmetic anon-const/crclr only); MaybeDrawGlyphQuads (raw GX glyph-quad emission) close but real structural gap remains; FlushTextRingSegment1/2 register-alloc-only gap in an external callee's ABI
            Object(Matching, "game/InitTextStringData.c"),
            Object(NonMatching, "game/MaybeInitTextRenderState.c"),  # First-time decompile of 2 genuinely-unclaimed, address-contiguous functions (MaybeInitTextRenderState 0x800CE8A0/0x1CC, MaybeUpdateTextScrollTimer 0x800CEA6C/0x188), landed together since they share the same real TextWindowState object (this file's own local struct, confirmed byte-exact 0x334 total size against game/MaybeCreateTextWindow.c's own already-landed `unk14[0x334-0x14]` padding with zero unexplained bytes anywhere - see this file's own struct comment for the full field derivation). Found a real cross-TU-linkage bug while tracing MaybeInitTextRenderState's own MaybeDrawGlyphQuads call: game/Message.c's own MaybeDrawGlyphQuads was wrongly `static` (fixed there) despite retail genuinely calling it from this file. Also fixed 3 already-landed real callers (game/CourseSelectStateUpdate.c/HubTransitionUpdate.c/MaybeUpdateHolePreviewState.c) that had all inherited a bare no-argument `extern void MaybeInitTextRenderState(void)` stub - their own real disasm shows the exact same field reused for both the null-check AND the call argument (a real TextWindowState* cached in CourseSelectState.textWindowPtr/HubItem.textRenderPending/HolePreviewState.needsInitTextRenderState, all previously documented only as opaque "nonzero" flags), so none of them actually called with zero args in retail either. NonMatching, honest first-cut ports: real struct/field offsets, control flow, and every callee signature confirmed directly against ground-truth disasm; not yet byte-tuned.
            Object(NonMatching, "game/MessageTextureCache.c"),
            Object(Matching, "game/MessageChannelParams.c"),
            Object(NonMatching, "game/TevStageSetters.c"),
            Object(NonMatching, "game/MaybeSetSlotOption.c"),  # A generic "configure one TEV stage's slot option" dispatcher, real jump table (confirmed via disasm) on `code` (0-0x1E). First attempt via hand disasm (m2c can't decode the missing jump table data) - see the file's own top comment for the full case-by-case field breakdown and the terminator/pad0A dual-use discovery. Not yet diffed against retail.
            Object(Matching, "game/UpdateActorEventRecordsLowTable.c"),
            Object(Matching, "game/TevStagePresets.c"),
            Object(NonMatching, "game/SetChannelMtx.c"),    # SetChannelMtx (was MaybeSetChannelState): the real setter behind dirtyChannelMask; its colorPtr param is actually a full Mtx44, confirming several MaybeFlushChannelState fields real roles. NonMatching. Real fixes: replaced a memcpy() call with a fully-unrolled manual word copy (retail is a leaf function with no real calls at all); a decomp-permuter win cached wordSrc[7] ahead of the unrolled copy. A higher-scoring permuter candidate was correctly rejected: it moved the mtx[2][2]->unk1C4 store from the chan==2 branch to chan==3, confirmed via disasm to be a genuine logic bug (retail stores it only inside chan==2), not a register tie. Also lands SetChannelMtxMirrored (0x80132090, size 0x200) - same dispatch/copy logic plus a caller-controlled mirror-reflection flag; every real call site passes chan=0. 75.41% fuzzy via the same wordSrc[8]-caching permuter technique; its own higher-scoring candidate was similarly rejected (an unconditional store retail never executes there, confirmed via disasm).
            Object(Matching, "game/SetTexCacheBase.c"),
            Object(Matching, "game/SetMessageTexCacheBase.c"),
            Object(Matching, "game/SetTevSwapModeTable.c"),
            Object(Matching, "game/SetWindingFlipped.c"),
            Object(NonMatching, "game/UpdateActorEventRecords.c"),  # was fn_80134E70. THE real dispatcher for both g_actorEventOpcodeTable tables - the function include/game/ActorEventRecord.h's whole mechanism writeup was reverse-engineered from. raw_bytes_match 9/130 (down from 109/138) - real logic 100% confirmed, honest register-rotation tie-break in one branch, see file's own comment for the full fix history.
            Object(Matching, "game/ResolveRelOffsetEntry.c"),
            Object(Matching, "game/AllocCounted1068ByteArray.c"),
            Object(Matching, "game/OpClearBitFlagInRecordArray1.c"),
            Object(NonMatching, "game/RenderEngine.c"),  # RenderEngine_init (real address 0x80134584): real confirmed name/filename via an embedded OSPanic string ("render.c"/"RenderEngine_init: invalid TV format"). One-shot GX/VI video init (guarded by g_videoInitialized): allocates the GP FIFO + double-buffered framebuffers, selects a render-mode table by VIGetTvFormat(), adjusts for overscan, runs GX viewport/scissor/disp-copy setup. Also lands MaybeGetViewportRect/MaybeSetViewportRect (fn_801344C0/fn_801344FC) - both TRUE 100%, needed a raw 6x u32 struct-word copy for the RenderState-viewport copy, not a per-field f32 assignment or memcpy() (this compiler config doesn't inline a 24-byte memcpy). RenderEngine_init itself: NonMatching. 2 real bugs fixed: pixel-format selection was reading rm->field_rendering, real field is rm->aa; the clear-state guard compared against the wrong constant (0x00FEFFFF instead of 0x00FFFFFF). Remaining residual is pure register/scheduling permutation in how MWCC's allocator folds the GXRenderModeObjKero pointer through RenderState's own register at some sites but not others.
            Object(Matching, "game/WriteS16RecordFields.c"),
            Object(Matching, "game/fn_80134AE8.c"),
            Object(NonMatching, "game/RenderPipelineState.c"),
            Object(NonMatching, "game/MessageStrings.c"),  # g_sysMessageStringTable: real EN/JP/ES/FR/DE/IT localized strings extracted from build/orig_main.dol; now the real 0x25C size (wrapped in a MessageStringTable struct with a trailing u32 pad - the extra word is genuinely part of this symbol's own span, confirmed via the immediately-following lbl_8016A5F8 symbol in symbols.txt). Remaining diffs are all pooled-string relocation-name gaps (lbl_XXXXXXXX vs anonymous @N), not a size/shape issue. (This file's .data triggers the benign "Alignment expected 8" SPLIT warning - see file-top note.)
            Object(Matching, "game/sweep_data/sweep_data_8016A5F8.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_8016F3C0.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_801733B0.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_80183BB8.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_8018BB38.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_8019BA38.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_801A3A18.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_801B3810.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_801D36D0.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_801DB6D0.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_801EB5C8.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_801F35C0.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_802034E0.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_802133C0.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_8021B318.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_8022B260.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_802331D0.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_8023B1C8.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_8024B138.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_8024B138_2.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(Matching, "game/sweep_data/sweep_data_802530E8.c", extra_cflags=["-sdata 0", "-sdata2 0"]),
            Object(NonMatching, "game/OpSpawnActorFromDirectionVector.c"),  # Entry 501 of g_actorEventOpcodeTable: null-checks list[-2]/list[-1], else builds+rotates a direction vector and spawns actor slot 2; NonMatching (register-alloc residual in ps_madds0/dir-build region).
            Object(Matching, "game/OpForwardThreeValues.c"),
            Object(Matching, "game/OpSetActorManagerVec3Field.c"),
            Object(NonMatching, "game/OpDispatchLevelDataField.c"),  # Entry 472 of g_actorEventOpcodeTable (0x80025F50) - real 33-case dispatcher decompiled (fixed a real m2c self-relative-jtbl bug to get here, see file's own top comment), not chased to byte-parity: 2 cases use ordinary scalar float math in place of retail's exact paired-single instruction selection for 2 vector-angle computations whose downstream helpers aren't independently reversed yet.
            Object(Matching, "game/OpForwardVec3FromLevelData.c"),
            Object(Matching, "game/OpForwardVec3.c"),
            Object(NonMatching, "game/ActorEventHandlerCluster_80026630.c"),  # 6 functions merged from 6 address-contiguous single-handler files (0x80026630-0x80026A0C, all Entry-N-of-g_actorEventOpcodeTable or batch-mined siblings): OpReadSoundEngineField, OpGetIndirectU16ArrayField0x46, OpForwardFlagsToChain, OpOrChainElementField, OpOrChainElementFieldAlt (all TRUE 100%), OpSelectLevelTransitionCandidates (NonMatching: structurally close, register-alloc/addressing-mode gap, unchanged by the merge). Object status is NonMatching because it's governed by OpSelectLevelTransitionCandidates's residual; every function individually re-verified raw_bytes_match-identical to its pre-merge baseline.
            Object(NonMatching, "game/ActorEventHandlerCluster_80026A30.c"),    # 10 functions merged from 9 address-contiguous single-handler files (0x80026A30-0x80026D7C, Entry-N-of-g_actorEventOpcodeTable or confirmed table members): fn_80026A30, OpSetMessageTexCacheSlotField0x8 (was fn_80026A8C, real logic: table/chain-walk lookup then writes an indirect texture-cache-slot pointer's own +0x8 u16 field), OpForwardActorInitValueWithResolvedOffset, OpForwardActorInitValueWithResolvedOffsetAlt, OpForwardFourValues1, MaybeGetIndirectU16ArrayField0x94, OpOrSoundEngineField (all TRUE 100%), OpTestBottleCapUnlocked (was fn_80026C40/OpTestSoundEngineBit, identified as the real Bottle Cap collectible gallery's unlock-bit test, see its own comment; NonMatching: register-allocation residual in its bit-test/select codegen), OpClearBottleCapUnlocked, OpUnlockBottleCapAndAdvanceMilestone (was OpClearSoundEngineBit/OpMarkSoundEventFlagAndAdvanceUnlock, same Bottle Cap identification; both TRUE 100%). Object status is NonMatching because it's governed by OpTestBottleCapUnlocked's residual; every function individually re-verified to its pre-merge/pre-rename baseline. OpTrySpendClampedCounterField0x13D8's own +0x70 and OpUnlockBottleCapAndAdvanceMilestone's own +0xF8 raw offset casts against g_currentSaveSlot converted to the shared SaveSlotData struct's ->money/->bottleCapMilestoneCount fields (include/game/SaveSlotState.h).
            Object(Matching, "game/fn_80026D7C.c"),
            Object(NonMatching, "game/ActorEventHandlerCluster_80026F00.c"),  # 9 functions merged from 8 address-contiguous single-handler files (0x80026F00-0x800272E4, all Entry-N-of-g_actorEventOpcodeTable or batch-mined 0x10_N-cluster members): MaybeForwardValueToDestField0x10_17, OpPlayUISoundAndRouteLanguageIndexedSoundSource (was fn_80026F34), OpForwardValueAndRouteLanguageIndexedSoundSource (was fn_80027038), OpForwardValueAndRouteResolvedSoundSource (was fn_8002713C) (all TRUE 100%, renamed 2026-09-05), OpRecordLevelTransitionValueSlot (was fn_800271E0 - NonMatching: register-reuse residual in its reset branch, unchanged by the merge/rename), MaybeForwardValueToDestField0x10_10, MaybeForwardMessageChannelByte, MaybeShiftMessageChannelHistory, OpSetLevelTransitionByte (all TRUE 100%). Object status is NonMatching because it's governed by OpRecordLevelTransitionValueSlot's residual; every function individually re-verified raw_bytes_match-identical to its pre-merge baseline.
            Object(Matching, "game/ActorEventHandlerCluster_80027300.c"),
            Object(Matching, "game/OpAddToLevelTally.c"),
            Object(NonMatching, "game/ActorEventHandlerCluster_8002772C.c"),    # 15 functions merged from 11 address-contiguous files (0x8002772C-0x80028054, g_actorEventOpcodeTable members). MaybeForwardExtraDataField0x4WithFallback/MaybeForwardTwoValuesResult1/MaybeForwardThreeValues1/MaybeForwardThreeValuesAndResolvedOffset1/OpAllocTaskAndApplySpawnTemplateInline1/OpAddStatePositionOffsetToTarget/OpSetIndexedChannelFloatField0x4C: TRUE 100% (the latter 2 were inherited as a false TRUE-100% claim from before the merge, then genuinely closed 2026-09-18 - a real int-to-float-vs-bit-reinterpret bug, see each function's own comment). OpSetChannelFloatField0x58/0x40/0x6C/0x60/0x4C + OpSetChannelFourFloatField0xF0 (the channels family), OpClearChannelFlagAndResetFloat0x48, OpClearChannelBitField0x18/OpSetChannelBitField0x18: NonMatching, same channels-family register-scheduling plateau (OpSetChannelFourFloatField0xF0 also had the same int-to-float bug, now fixed - see its own comment for the remaining plateau). OpAllocTaskAndApplySpawnTemplateInlineQuantized1: NonMatching, register-alloc residual in its GQR2 dequantize blocks. The 3 pre-merge files each independently defined an identical ChannelPair typedef - consolidated to one shared definition now that they are in one TU.
            Object(NonMatching, "game/ActorEventHandlerCluster_80028138.c"),  # OpForwardActorSixFloatArray1 register alloc, OpScaleActorField0x160IntoField0x164 scheduling
            Object(Matching, "game/ActorEventHandlerCluster_800285D0.c"),
            Object(NonMatching, "game/ActorEventHandlerCluster_8002866C.c"),  # 5 functions merged from 5 address-contiguous single-handler files (0x8002866C-0x80028AC0, all g_actorEventOpcodeTable members or batch-mined siblings): MaybeSetVec3FieldViaIndirectPtr0x30, OpStoreQuantizedColorByFlag (3-way GQR2 color-quantize-and-store, hand-transcribed asm islands), OpForwardPtrTwoValues1, MaybeForwardIndirectFieldTwoValuesAndFloat1 (all TRUE 100%); OpBuildQuantizedColorEntry (NonMatching: -O4 cross-block scheduling of invariant loads, unchanged by the merge - see its own doc comment). Object status is NonMatching because it's governed by OpBuildQuantizedColorEntry's residual; every function individually re-verified raw_bytes_match-identical to its pre-merge baseline.
            Object(Matching, "game/OpSetInnerRecordCallbacksAndClearField0x8.c"),
            Object(NonMatching, "game/ActorEventHandlerCluster_80029A40.c"),  # 15 functions merged from 15 address-contiguous single-handler files (0x80029A40-0x80029FD4, all g_actorEventOpcodeTable members or batch-mined siblings): OpSetVec3FieldViaIndirectPtr0x38, MaybeClearBitFlagOnIndirectPtr1, MaybeSetBitFlagOnIndirectPtr1, MaybeCopyIndirectFieldOrZero1, fn_80029ACC, fn_80029B00, fn_80029B54, MaybeCheckOwnerArrayElementFieldZero, MaybeForwardThreeValuesWithSelf, MaybeForwardClearActorFlag0xC0Field0x16/MaybeForwardSetActorFlag0x40Field0x16 (the 2-function ForwardActorFlagsField0x16 cluster), OpForwardOwnerFieldConditionalCall1 (all TRUE 100%); OpCopyArgsAndInvokeHandler (NonMatching: auto-unroller trip-count threshold difference), OpBuildCenteredResolvedArrayDisplayObject (was fn_80029D6C, NonMatching: register-allocation differences across a 6-register stmw range), OpGetMappedHeldButtonValue and OpGetMappedPressedButtonValue (were fn_80029EC4/fn_80029F14, both NonMatching: register-rotation residual, exhaustively permuter-searched, 11/0x50 bytes each). Object status is NonMatching because it's governed by those 4 pre-existing residuals; every function individually re-verified raw_bytes_match-identical to its pre-merge baseline. No cross-TU conflicts.
            Object(Matching, "game/OpRequestScorecardTransition.c"),
            Object(NonMatching, "game/OpAdvanceSoundEngineByteCountersAndNotify.c"),  # Entry 457 of g_actorEventOpcodeTable: counts+advances g_currentSaveSlot's unk6..unk23 state bytes, calls fn_80026D7C(0x2D) if count>=12. IMPROVED 2026-09-10: was 376 bytes vs retail's 308 (the old "indexed_load_store_plateau" characterization understated a real structural gap - retail hand-unrolls the 15-element loop into 5 groups of 3, not a single 15-trip loop) - now 300 bytes, remaining gap is a real cmpwi-flag-reuse codegen tie-break, see file's own comment.
            Object(Matching, "game/OpDispatchOneArgByFlag1.c"),
            Object(NonMatching, "game/ActorEventHandlerCluster_8002D488.c"),    # 23 functions merged from address-contiguous files (0x8002d488-0x8002d9b4, g_actorEventOpcodeTable members). NonMatching: 3 of 23 (OpForwardTwoLookupsScaledFloatWithResult1/OpForwardTwoLookupsScaledFloat2/OpForwardTwoLookupsScaledFloat1) carry real register/instruction-scheduling ties (not missing logic - a stale scaffolding-stub label was corrected 2026-09-05, all 3 have full bodies forwarding 2 lbl_80262AD8 table lookups plus a float to fn_80078628/fn_8007764C/fn_8007767C). Real cross-TU signature conflict found and fixed: lbl_80262AD8 had different extern signatures across the pre-merge files - demoted all conflicting declarations to function-local scope (matching each pre-merge file own original text).
            Object(NonMatching, "game/ActorEventHandlerCluster_8002D9D4.c"),  # 7 functions merged from 7 address-contiguous single-handler files (0x8002d9d4-0x8002dc04, all g_actorEventOpcodeTable members or documented siblings): OpForwardPtrFloat1, OpForwardSixLookups1, OpForwardIndexToHelper, OpForwardTwoValues14, OpForwardParams3_3, OpForwardFourLookupsWithResult1, OpForwardTwoValues33, OpDispatchActorExtraDataField0x1C, OpForwardLookupToSetCurrentActorContext. Object status is NonMatching because 4 of 7 member file(s) carry pre-existing residuals (every function individually re-verified raw_bytes_match-identical to its pre-merge baseline): OpForwardPtrFloat1/OpForwardSixLookups1/OpForwardFourLookupsWithResult1/OpForwardLookupToSetCurrentActorContext each have a real decompiled body (their earlier "not yet decompiled - scaffolding stub" attribution here was stale/false - re-verified 2026-09-05: all 4 forward lbl_80262AD8 table lookups plus argSlots to fn_800776DC/fn_800776E8/fn_800798E0/MaybeSetCurrentActorContext respectively) with pure register/scheduling residuals, not chased further.
            Object(Matching, "game/ActorEventHandlerCluster_8002E5E8.c"),
            Object(Matching, "game/OpSpawnTaskWithResolvedOffset.c"),
            Object(NonMatching, "game/ActorEventHandlerCluster_8002E934.c"),  # 24 functions merged from address-contiguous files (0x8002e934-0x8002f1a0, g_actorEventOpcodeTable members). NonMatching: 18 of 24 carry real per-function register/instruction-scheduling ties (not missing logic - a stale "stub" label on 15 of these was corrected 2026-09-05, all have real decompiled bodies). OpForwardSlotGroundPosition/OpForwardRenderSlotMotionFromSlot: retail schedules a float-constant load earlier relative to other locals; not chased further. See file's own comments for per-function detail.
            Object(Matching, "game/ActorEventHandlerCluster_80135220.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/NopCluster_8000B678.c"),
            Object(NonMatching, "game/PlaceAimTurnChildActors.c"),  # previously fully-unclaimed, first-time decompile. ~29 real call sites project-wide (champion aim/turn-state child-actor placement helper). Real logic 100% derived from ground-truth disasm; first pass is plain scalar C (not yet the real Gekko paired-single asm), not yet byte-verified. See file's own top comment.
            Object(NonMatching, "game/UpdateChampionSwingPhase.c"),  # fn_8000A10C (0x8000A10C-0x8000AB0C, size 0xA00): lbl_80164760+0x14's own state 3 - Champion mode's real "SWING" phase (renamed from "RESOLVE" per the user's own naming call). CONFIRMS the power-meter outcome-resolution theory: on first entry, the captured power value (g_levelData+0x468) is resolved via real, disasm-confirmed thresholds into one of 4 outcomes - power < 0.25 -> "tripping/weak" (sound 0x12F), power >= 0.98 (or >= 0.95 for a costume variant) AND a 2nd gate (+0x300 >= +0x304) -> "powered-up" (sound 0x130, meter clamped to 1.0), else a default/mid-power outcome (sound 0x12E). Then runs the same per-target-"kind" flight/landing-reaction 31-way dispatch (jumptable_80164908) that game/fn_80095BFC.c's own internal jump table implements for Attract Mode - a structural twin of that function, confirmed via matching case-groupings. Not chased further - see file's own top comment.
            Object(NonMatching, "game/UpdateChampionPowerPhase.c"),  # fn_8000AB0C (0x8000AB0C-0x8000AC44, size 0x138): lbl_80164760+0x14's own state 2 - Champion mode's real "POWER" phase, the state that arms the throw-power meter (a real auto-oscillating value at g_levelData+0x468, driven every frame by the already-landed fn_8000FF20's own case 3) and, on a real confirm button press or an AI auto-stop timeout, freezes it via the already-landed fn_80010130 - see include/game/GameState.h's own GAME_STATE_ATTRACT_MODE enum comment for the full power-bar mechanic writeup. First-time decompile via m2c + full ground-truth disasm cross-check. See file's own top comment.
            Object(NonMatching, "game/UpdateChampionAimPhase.c"),  # fn_8000AC44 (0x8000AC44-0x8000B678, size 0xA34): lbl_80164760+0x14's own state 1 - Champion mode's real "AIM" phase, the state that resets the throw-power meter to 0.0 (g_levelData+0x468) and fades the meter widget in via the already-landed MaybeSetSlotModeFlag before the player steers a paired-single tilt-blended aim reticle (hand-transcribed ps_madds0/ps_add/ps_sub, m2c can't decode) and presses a button to advance to state 2 (fn_8000AB0C) - see include/game/GameState.h's own GAME_STATE_ATTRACT_MODE enum comment for the full power-bar mechanic writeup. First-time decompile via m2c + full ground-truth disasm cross-check. See file's own top comment.
            Object(NonMatching, "game/ChampionLevelState.c"),
            Object(Matching, "game/SetLevelSubState.c"),
            Object(NonMatching, "game/SaveSlotSelectDraw.c"),    # MaybeDrawSaveSlotSelectScreen (was fn_8009AA44)/MaybeDrawSaveSlotBox (was fn_8009AFFC, static): the real PLAY WHICH GAME? 4-save-slot picker (confirmed via user screenshot) - reads g_saveDataBuffer 4 slot records, draws each slot localized Play-Time/Money/NEW labels. Sole caller of MaybeDrawSaveSlotSelectScreen is MaybeUpdateMovieState2 (.text:0x8009D3E4), called once per elapsed-frame batch unconditionally (see SaveSlotSelectState.h for the MaybeUpdateMovieState2/GAME_STATE_MOVIE2/MOVIE2_ALIAS relationship writeup - both states share one implementation, gated by a mode field). Added SaveSlotData.kdMagic/playSeconds as real named fields. NonMatching: 67.6%/71.1% fuzzy after inlining the opening gradient-quad block real per-call sequence by hand (retail own source has its own literal copy of DrawGradientQuad.c whole body here, not a bl - same per-TU-duplicate class as SoundOptionsMenuDraw.c/HubTransitionUpdate.c; was 40.1%/71.1% before). Remaining gap not yet chased further - a register-allocation/scheduling class, same as most other NonMatching landings this session.
            Object(Matching, "game/fn_80008A8C.c"),
            Object(NonMatching, "game/UpdateChampionDialogPhase.c"),  # fn_80008C5C (0x80008C5C-0x80008E08, size 0x1AC): lbl_80164760+0x14's own state 5 - Champion mode's per-turn UI-dialog setup/poll/teardown state, same overall shape as game/fn_80095194.c's own Attract Mode sibling. On resolve, routes the transition via ctx->85F1's own "mode" byte (modes 0/1/3 -> GAME_STATE_COURSE_SELECT, else GAME_STATE_LOADING). First-time decompile via m2c (clean output, no M2C_ERROR spots) + full ground-truth disasm cross-check fixing fn_800BC59C's real 4-arg call shape (m2c guessed a spurious 5th leftover-register arg). See file's own top comment.
            Object(NonMatching, "game/AdvanceChampionTurn.c"),  # fn_80009F24 (0x80009F24-0x8000A10C, size 0x1E8): lbl_80164760+0x14's own state 4 - Champion mode's per-turn "advance to next turn" gate. Advances only on real input (an all-pads-OR'd trg mask, or the active pad's own trg with a real assigned player), a forced-advance flag on ctx->4, or an idle-counter timeout; on advance, resolves+clears the active player's own throw-outcome "kind" byte (retail compiles a small 4-byte shift-compact loop as an 8-way-unrolled Duff's device, not hand-reproduced here - kept as a plain loop) and bumps a per-round turn counter, returning 0xB (round complete) or 0 (continue). First-time decompile via m2c (clean output, no M2C_ERROR spots) + full ground-truth disasm cross-check. See file's own top comment.
            Object(NonMatching, "game/UpdateChampionResultsTransitionPhase.c"),    # fn_800086E4 (0x800086E4-0x80008A8C, size 0x3A8): lbl_80164760+0x14's own state 10 - Champion mode's real "round/course results transition" state, a themed g_textClearColor fade-in (same 4-RGBA-constant course-index mapping as game/LevelStateAttractMode.c's own fn_800063B4 sibling) followed by a scripted keyframe move (position + 3x3 rotation submatrix scatter) of the active actor manager's own actor via fn_801397D0/fn_801421E8. First-time decompile via m2c + disasm cross-check. 4 real bugs found+fixed via elfutil.py rawdiff audit: wrong pad-field (`->trg` should be `->held`, function-specific vs the shared-idiom sibling game/fn_80009F24.c), signed division should be unsigned (`(u32)` cast reproduces retail's real mulhwu magic sequence), the kind==0x1D/0x1C dispatch should be a real `switch` (matches retail's range-check branch shape, case declaration order also matters), and the 9-word rotation-submatrix scatter should copy as `u32` not `f32` (retail has zero float-pipe instructions there). Also restructured quotient/threshold into a real adjacent stack pair, eliminating the previously-documented extra callee-saved GPR. fuzzy_match_percent 67.3% -> 82.7%, raw_bytes_match word-diffs 222 -> 167. Remaining gap is register-number tie-breaks plus a load/store-pairing scheduling difference in the matrix-scatter tail - see file's own top comment for full detail.
            Object(Matching, "game/UpdateChampionCompletionPhase.c"),
            Object(NonMatching, "game/ObjectTriggerCheck.c"),  # Also lands fn_80022934 (0x80022934, size 0x68, address-contiguous right after) - previously unclaimed: walks 4 elements, calls fn_80136918(a, a->4) when an element's own +0x68 word is nonzero. 10/27-instruction residual (register-allocation tiebreak) - flipped this whole file to NonMatching for that one function; MaybeCheckObjectTrigger itself individually re-verified TRUE 0 diff, unaffected.
            Object(NonMatching, "game/LanguageSelectMenu.c"),  # UpdateLanguageSelectMenu (was fn_800243EC) - THE REAL LANGUAGE-SELECT MENU (found from the user's own recollection that one exists right after the boot splash, before the main menu - it does NOT live in the reusable g_gameStates machine at all, since it only ever needs to run once; see game/GameBoot.c's own top comment). A real 2-way D-pad-toggle menu (with wraparound, a confirm button, and a smooth highlight-scale animation between exactly 2 choices) between the 2 packed byte codes in g_languageSelectCodes - written as plain `cursor &= 1` for the wraparound (MWCC's -O4 still emits the identical clamp-loop codegen from that simpler C, confirmed by the byte match). Re-derived from fresh disasm (67.6%) during a later session pass after an earlier `void*`/M2C_FIELD placeholder version had regressed to ~59% with no git history to pin down when/why - see the function's own comment for the 2 real structural facts recovered (local `codes` copy, dead `unused` local) and the remaining gap.
            Object(NonMatching, "game/MainMenuState.c"),    # UpdateMainMenuState (was fn_800245C4) - phase 3 of g_hubTransitionHandlers, CONFIRMED BY THE USER (screenshot) to be the real 3-item main menu ("Start a game"/"Delete a saved game"/"Options"). See game/MainMenuState.h's own declaration for the full writeup: PAD_BUTTON_X held shows a Help overlay and skips all other input that frame (the exact mechanic the user remembered from a separate "title screen" - no such separate screen/state was found anywhere else in g_gameStates, g_hubTransitionHandlers, or GameBoot.c's boot sequence, so either this main menu doubles as the title screen or the real one is still unfound); PAD_BUTTON_A confirms cursor-dependently (cursor 2/Options -> phase 4, cursor 0/1 -> phase 5 -> g_gameStates 11/21 by cursor value, with state 21/"Delete a saved game" being the sole traced entry point into the shared Memory Card Manager widget that eventually shows "Erase Ribbit King save data?"); PAD_BUTTON_B is a cursor-independent quick-start shortcut straight to phase 2. NonMatching, 45/456 bytes differ - real logic 100% confirmed, 2 real bugs found and fixed (missing xHeld=0 in the init block, an uncached struct-field read in the grow/shrink clamp loop), residual is a clean register-role swap - see this file's own comment for the full derivation.
            Object(NonMatching, "game/TitleScreenState.c"),    # UpdateTitleScreenState (was ConfirmMainMenuSelection/fn_8002478C) - phase 2 of g_hubTransitionHandlers. MaybeRunHubTransitionLoadSequence (phase 0) transitions HERE (not to phase 3) once its own loading bar completes - this is the real "press START to continue" gate shown right after boot, before the interactive 3-item main menu. Reuses UpdateMainMenuState's own MainMenuState struct/shared hub item blob - `promptScale` (offset 0x4) grows by real elapsed time every frame this phase is shown, feeding `0.05f*sin(2*promptScale)+g_menuCursorScaleMax` every frame (confirmed via the still-unported draw routine, case 2 of MaybeUpdateLoadingScreenState's jumptable_80166C30, .text:0x80024FD8-0x80025134) with no gating condition - the continuous sinusoidal "Press Start" pulse. PAD_BUTTON_START confirms (SFX 0x179) and returns phase 3 without resetting promptScale (freezing the pulse mid-animation); no input for `g_titlePromptTimeoutSeconds` (30.0f) auto-starts a new game instead (SeedNewGameRandomOrder+StartNewGameSetup, an idle/attract-mode fallback) - the SAME pair UpdateMainMenuState's PAD_BUTTON_B "quick start" shortcut also reaches via this identical phase. See this file's own comment for the full derivation. NonMatching, 5/50 instructions differ - a double-vs-single reload of g_titlePromptTimeoutSeconds around the promptScale add/compare, not a logic gap.
            Object(NonMatching, "game/HubTransitionUpdate.c"),  # MaybeUpdateLoadingScreenState: 74.32% fuzzy. Remaining gap is a systematic register-allocation shift plus DrawOptionsBackground's guard placement and DrawMenuItemIcon/Box's base+0x38 addressing (a hoisted local regresses both by un-inlining them - don't). See file's own comment for full derivation.
            Object(NonMatching, "game/LogoState.c"),  # g_gameStates entry 1 (init/update/exit). MaybeExitLogoState/MaybeInitLogoState true 100% (raw-byte verified against retail). MaybeUpdateLogoState: the prior claim here of "EXACT same opcode/branch-target sequence" was verified FALSE via a fresh diff - real structural/register differences exist, not just sda-relative immediates. Rewriting the `==7`/`<7`/`<0x25` checks as an `else if` chain (was 3 separate top-level `if`s) reproduced retail's real block order (course_select, movie, results) and raised fuzzy 71.61% -> 78.02%; the remaining gap is a redundant condition-register reuse retail has and a r0/r3 register-choice tie, not chased further. Reads as a post-splash timed router keyed on lbl_8029C070/lbl_8029C090, with no button/input logic at all - renamed from "LanguageMenuState" to "LogoState" on that basis (a logo/splash screen shown then auto-advanced, not a menu).
            Object(NonMatching, "game/SoundOptionsMenuDraw.c"),  # MaybeDrawSoundOptionsMenu: the real Options-menu DRAW routine paired with game/OptionsMenu.c's MaybeUpdateSoundOptionsMenu. Found item+0x98's texture-cache-index field, connecting this screen to MaybeHubTransitionEntry's title%s.cat load (see OptionsMenu.h). 3 real bugs fixed: scrollPhase's real load is `lhz` (u16), was wrongly s16/`lha`; the controller-icon block's offsets were modeled relative to `atlas` instead of the raw g_hubTransitionHandlers base (a real OOB-reads-past-bound bug); both DrawTextGlyphs call sites were missing a dead-but-materialized 6th "styleId" literal retail still loads. NonMatching: ~398 raw word diffs, 0x66c vs retail's 0x718 (172 bytes short) - for ~3 dozen address computations with no runtime mask, MWCC folds 2 literal adds into 1 in every isolated test tried, while retail's real, larger/higher-register-pressure function keeps them separate (same effect on the prologue: retail uses 4x individual `stw`, ours one 5-register `stmw`). An -O4 optimizer/register-allocator budget difference tied to this function's real size, not reproducible in a smaller test file - a permuter run is the natural next step.
            Object(Matching, "game/HubTransition.c"),
            Object(Matching, "game/HubTransitionForwardToConfirm.c"),
            Object(NonMatching, "game/StartBootSplashExitFade.c"),  # BOOT_STAGE_SPLASH_EXIT handler, called from game/GameBoot.c's MaybeRunBootSequence
            Object(NonMatching, "game/StartBootFinalLoadFade.c"),
            Object(NonMatching, "game/MaybeRunHubTransitionLoadSequence.c"),  # first-time decompile (0x80024858, size 0x348), previously-unclaimed real-named function - g_hubTransitionHandlers[0] (phase 0, see game/HubTransitionHandlers.c), a multi-segment loading-screen progress-bar sequencer already ruled out as the remembered language-select screen (see game/HubTransition.c's own top comment). Found and fixed a real dropped-ALL-3-arguments-and-return-value bug in its own header (was void(void); real signature is s32(HubItem*, PadSlot*, f32) matching the sibling MaybeUpdateLanguageSettingScreen). Also found a genuine new behavior this project's earlier investigation of this function missed: a real PAD_BUTTON_START "hold to skip this wait step" shortcut. Real 15-entry jump-table sub-state machine (jumptable_80166BF4, already landed as data in game/sweep_data/sweep_data_80166828.c) reconstructed via a real switch with goto-shared bodies for the sub-states retail keeps as jump-into-middle-of-another-case (same duplication-vs-sharing tradeoff as kero_branch_duplication_pattern). NonMatching - every confirmed call/branch/global matches disasm; the compiled switch's own jump table doesn't land at the real address (same accepted gap class as dolphin/dvd/dvd_2.c's own stateBusy), not chased further given the size of the 15-function batch this landed alongside.
            Object(Matching, "game/HubTransitionEntry.c"),
            Object(Matching, "game/ExitLoadingScreenState.c"),
            Object(NonMatching, "game/MaybeInitLoadingScreenState.c"),
            Object(Matching, "game/DrawBootSplashBackground.c"),
            Object(Matching, "game/SetGameLanguage.c"),
            Object(Matching, "game/GetLanguage.c"),
            Object(Matching, "game/HubTransitionAwaitSaveSlotSelectLoad.c"),
            Object(NonMatching, "game/OptionsMenu.c"),  # MaybeUpdateSoundOptionsMenu (was fn_80023A8C) - phase 4 of g_hubTransitionHandlers, the REAL interactive Options menu (Sound Stereo/Mono, BGM volume, SE volume, a 2nd on/off toggle, Controller Type A/B/C) - see game/OptionsMenu.h's own comment for the full identification writeup (confirmed via GameSettings field-shape match, not just structural guessing) and reachability (main menu back-button on "Options", or directly when resuming a paused Hole Preview). Ported from a clean m2c decompile with 2 dead-register call-arg bugs fixed (see file's own comment); not yet byte-diffed, a real logic/structure match only.
            Object(NonMatching, "game/OptionsLanguageSetting.c"),
            Object(Matching, "game/ForwardGameStateIndices.c"),
            Object(Matching, "game/SetLevelDataFloatField0x8600.c"),
            Object(Matching, "game/SetResultToUnlockMask.c"),
            Object(Matching, "game/ApplyUnlockMask.c"),
            Object(Matching, "game/ForwardLevelDataParams.c"),
            Object(Matching, "game/ForwardArraySlotField0x9C.c"),
            Object(Matching, "game/ForwardActorInitValue.c"),
            Object(Matching, "game/ForwardLevelTransitionFlagBits.c"),
            Object(Matching, "game/EnterLevelSubStateThunks.c"),
            Object(Matching, "game/ApplySpawnTemplateToTask.c"),
            Object(Matching, "game/ForwardFloatToIntCast.c"),
            Object(NonMatching, "game/SetSlotScaleFromIndex.c"),  # MaybeSetSlotScaleFromIndex (was fn_80028108): the only diff is the int-to-float magic-constant pooling gap, same accepted class as game/FloatSplitUtil.c - see file's own comment.
            Object(NonMatching, "game/ActorEventHandlerCluster_800295B8.c"),  # 19 functions merged from 19 address-contiguous single-handler files (0x800295B8-0x80029A10, all g_actorEventOpcodeTable members or batch-mined siblings): MaybeForwardActorField0x17/0x16 (the 2-function ForwardActorFields0x16And0x17 cluster), MaybeForwardConditionalCall1/2, MaybeForwardSwapActorField0x17, MaybeApplyVec3AndFixedAxisToBaseFields1, fn_8002973C, fn_80029760, MaybeGetActorExtraDataField/MaybeGetActorExtraDataField2 (the 2-function GetActorExtraDataField cluster), OpSetActorExtraDataIntFieldWithSignFlag0xC0, MaybeForwardExtraDataField0x8, OpForwardTwoValues3, OpSetActorFieldsIfType2, MaybeForwardActorField0x1ABits, fn_80029964, MaybeForwardPoolFieldToReleaseNode, MaybeForwardAllocActor (all TRUE 100%); MaybeRotateAndNormalizeBaseVectorsAndSetFlag1 (NonMatching: same lbl_8029CFAC-vs-lbl_80166450 scheduler tie-break as OpSetActorExtraDataRotationMatrix3x3Fields, 6/0x88 bytes), fn_80029818 and fn_80029868 (both NonMatching: `li r0,-1` vs float-constant-load scheduler tie-break, 2/0x50 bytes each). Object status is NonMatching because it's governed by those 3 pre-existing residuals; every function individually re-verified raw_bytes_match-identical to its pre-merge baseline. No cross-TU conflicts (dedup verified block-aware after the previous merge's typedef-collision bug).
            Object(Matching, "game/SetIndirectFloatField0x40.c"),
            Object(Matching, "game/SetIndirectFloatField0x3C.c"),
            Object(Matching, "game/SetIndirectFloatField0x38.c"),
            Object(Matching, "game/ActorEventHandlerCluster_8002AC68.c"),
            Object(Matching, "game/ActorEventHandlerCluster_8002B998.c"),
            Object(Matching, "game/ForwardSpawnEffectParams.c"),
            Object(Matching, "game/ActorEventHandlerCluster_8002BD84.c"),
            Object(Matching, "game/ForwardSpawnEffectParams2.c"),
            Object(NonMatching, "game/ActorEventHandlerCluster_8002C040.c"),  # 51 functions merged from address-contiguous single-handler files (0x8002c040-0x8002d420, all g_actorEventOpcodeTable members). NonMatching: 10 of 51 carry real residuals (load-scheduling ties, 1-2 word plateaus); every function individually re-verified raw_bytes_match-identical to its pre-merge baseline. See file's own comments for per-function detail. OpForwardIntShortFieldFloatAndInt1 was TRUE 100% until MaybeAppendActorHistoryEntry.c's own shared header widened - see that file's own comment.
            Object(Matching, "game/ActorEventHandlerCluster_8002D440.c"),
            Object(Matching, "game/StoreEventStateByte.c"),
            Object(NonMatching, "game/ActorEventHandlerCluster_80029FFC.c"),  # OpForwardEndingStateByte now uses GetEndingStateByte's real canonical u8 return (game/GetEndingStateByte.h) - costs a real extra zero-extend, growing that one function by 4 bytes past its previous exact match; flipped this whole merged file from Matching (retail's own bytes still get linked via the asm override for the file as a whole).
            Object(NonMatching, "game/ActorEventHandlerCluster_8002A358.c"),    # 9 functions merged from 7 address-contiguous files (0x8002A358-0x8002A718, g_actorEventOpcodeTable members). MaybeForwardValueToDestField0x10_20/_21, MaybeForwardActorInitValue5, MaybeForwardUnlockByte0x156, MaybeForwardStartNewGameSetup/MaybeForwardStartNewGameSetupWithSeed, OpForwardTwoValues34, MaybeForwardUnlockRecordFlagCheck: all TRUE 100%. OpStartChampionOrStrokePlayPreset (first-time decompile): starts Champion/Stroke-Play via a special preset, routed through the Logo-state router g_levelTransitionParams initializer - 69/0xA1 word-level diffs, logic fully correct and byte-identical through the memset call and all 11 switch cases, remaining gap is 2 accepted residual classes (anonymous-vs-named switch jump table, a wholesale register-color swap through the shared tail). MaybeForwardUnlockRecordFlagCheck own +0xB6 raw offset cast converted to the shared SaveSlotData struct ->bgmVolume field.
            Object(Matching, "game/ActorEventHandlerCluster_8002A730.c"),
            Object(Matching, "game/RequestVsSetupTransition.c"),
            Object(NonMatching, "game/ActorEventHandlerCluster_8002AE94.c"),    # 25 functions merged from address-contiguous files (0x8002AE94-0x8002B5E8, g_actorEventOpcodeTable members). NonMatching, governed by 3 real residuals: OpAccumulateLinkedVec3ChainAndInvokeMarkerCallbackA1/A2 (pure register-allocation/scheduling ties), OpSetActorManagerPositionFromRotatedOffset (99.41% fuzzy, 4/51 real instructions differ, improved via 3 permuter passes). OpSpawnActorWithColor1 (was MaybeSpawnActorWithColor) closed to TRUE 100%: the float argSlot belongs as fn_800CBF34's 3rd parameter, not its 5th - same position as the confirmed call shape in OpSpawnActorWithColor2, not a pure scheduling tie. Real cross-TU signature conflicts found and fixed: 4 symbols (Nop_800CBA50/fn_800CC04C/fn_800CBF34/fn_800CC190) each had 2 different extern signatures across the pre-merge files (different arg counts/types, reflecting different call sites real argument shapes) - demoted all 8 conflicting declarations from file-scope to function-local scope (matching each pre-merge file own original text, just re-scoped).
            Object(Matching, "game/ForwardVoidCallToFn800CD028.c"),
            Object(NonMatching, "game/ActorEventHandlerCluster_8002B608.c"),  # 18 functions merged from 18 address-contiguous single-handler files (0x8002b608-0x8002b98c, all g_actorEventOpcodeTable members or documented siblings): MaybeForwardTwoValuesResult2, OpForwardOneValue1, MaybeForwardTwoValuesAndArrayPtr, OpForwardIntThreeFloats1, MaybeForwardOneValue2, fn_8002B6F4, MaybeForwardIntTwoFloats1, MaybeForwardActorInitValue13, MaybeForwardActorInitValue14, MaybeForwardSpawnParams5, MaybeForwardPoolFieldToReleaseNodeChain, MaybeForwardSpawnParams6, MaybeForwardSpawnParams3, MaybeForwardSpawnParams2, OpForwardScaledAngleParams1, MaybeForwardActorInitValue15, MaybeForwardActorInitValue16, MaybeForwardSpawnParams1. Object status is NonMatching because 1 of 18 member file(s) carry pre-existing residuals (every function individually re-verified raw_bytes_match-identical to its pre-merge baseline): OpForwardScaledAngleParams1: OpForwardScaledAngleParams1 (was fn_8002B8C8): real logic 100% correct - forwards 1 argSlots value plus 2 float argSlots values (last one degrees-to-radians converted via kDegToRad) to fn_8004C27C. 2 bytes differ: a prologue LR-save-vs-constant-load scheduling tie, confirmed resistant to ~20 manual rewrites and 2 decomp-permuter runs (~30k+ combined iterations, zero improvement over base score 60) - a genuine MWCC scheduling tie with no earlier statement to reorder against, not chased further. Batch-mined from g_actorEventOpcodeTable.
            Object(Matching, "game/NopCluster_8002B98C.c"),
            Object(Matching, "game/CopyActorSubStateField0x14.c"),
            Object(Matching, "game/ActorEventHandlerCluster_8002BCB4.c"),
            Object(Matching, "game/ForwardSpawnParams.c"),
            Object(Matching, "game/ActorCounterByte0x1D_1.c"),
            Object(Matching, "game/SetActorSubStateAnglesAt0x58.c"),
            Object(NonMatching, "game/SetActorSubStateDirAndAngleAt0x48.c"),  # 5/32 real word diffs, pure instruction-scheduling tie - see file's own doc comment for what was tried.
            Object(Matching, "game/fn_80037204.c"),
            Object(Matching, "game/ActorCounterByte0x32.c"),
            Object(Matching, "game/SetMessageBlendState.c"),
            Object(Matching, "game/CalcProjectileRange.c"),
            Object(Matching, "game/SetActorSubStateAnglesAt0x44.c"),
            Object(Matching, "game/fn_80041C40.c"),
            Object(Matching, "game/ActorCounterByte0x1D_2.c"),
            Object(Matching, "game/ActorCounterByte0x1E_1.c"),
            Object(NonMatching, "game/GetGlobalStateField.c"),
            Object(Matching, "game/ActorCounterByte0x1D_3.c"),
            Object(Matching, "game/fn_8004C2B4.c"),
            Object(NonMatching, "game/DispatchChampionBallMarker.c"),  # fn_8004C3F4: first-time decompile. Champion mode ball/marker sub-state dispatcher (9-phase spline/homing-marker sequence toward the active player), 2 phases compute a 3-component position delta via a hand-transcribed paired-single ps_sub m2c can't decode, feeding fn_8004281C/fn_80140E6C/ComputeDistance3D/ComputeXZDistance. NonMatching first pass, not chased to byte parity - see file's own comment for known call-arity gaps on still-undecompiled callees (fn_8004281C/fn_80041A14) and for the g_motionTrailBuffer struct conversion + 2 real stride bugs it fixed against MaybeAppendActorHistoryEntry (formerly fn_8002F544).
            Object(Matching, "game/ResetLevelExitGlobalsGroupB.c"),
            Object(Matching, "game/ActorCounterByte0x1D_4.c"),
            Object(NonMatching, "game/DrawChampionTrailMarkerDecal.c"),    # fn_8004E574 (0x8004E574-0x8004EA90, size 0x51C): the 2nd of the 2 final deferred paired-single-math callees of LevelStateUpdate.c UpdateLevelState (see sibling fn_8003E8FC.c). Champion mode per-frame trail marker decal draw helper: builds an orthonormal decal-projection basis from a/b/c args (a right axis via Gram-Schmidt orthogonalization against c, an up axis via cross(c,right) - the same real cross-product idiom as ComputeTriangleNormal.c/fn_8003E8FC.c), packs {-right,-up,right,up,-c,c} into a local 24-float struct and forwards it plus g_actorManager->0x1C and widget to the still-undecompiled fn_800C98C0 (real 4-argument call confirmed via disasm). If widget->8 (a point count) is >0, walks widget->0x14 variable-length record list (kind 3/4 = GX_TRIANGLES/GX_QUADS, no default case, matches retail), emitting each vertex position+uvw plus a decal UV projected onto the right/up basis. m2c fails outright on this function own dynamic stack-realignment prologue (same class as fn_80088198.c/fn_8003E8FC.c) - confirmed via full ground-truth disasm instead. every field/global/call/asm-block instruction verified correct via disasm; remaining gap is register/stack-slot allocation, expected given the size and register pressure (13+ live paired-single values), not chased further.
            Object(Matching, "game/BindTextureFromNestedActorExtraDataField0x32.c"),
            Object(Matching, "game/fn_8004F478.c"),
            Object(Matching, "game/fn_8004F6A4.c"),
            Object(NonMatching, "game/fn_8004F7E4.c"),  # fn_8004F7E4 (0x8004F7E4-0x8004F858, size 0x74): first-time decompile, only caller game/UpdateCorridorGroundNormalMovementState.c. Same g_levelData->0x2A0->0x70 "maybe absent" sub-object idiom as the fn_8004F6A4/fn_8004F858/fn_8004F884 cluster, extended with 3 extra pooled-float field stores (+0x4C/+0x68/+0x70) fn_8004F6A4 doesn't have. Every field offset/global cross-checked against build/GKREB2/asm/auto_01_8004F73C_text.s. Sits between 2 already-landed siblings; the still-unclaimed fn_8004F73C (0x8004F73C-0x8004F7E4, out of this pass's scope) remains its own auto-numbered gap. See file's own comment for the exact residual.
            Object(Matching, "game/fn_8004F858.c"),
            Object(NonMatching, "game/fn_8004FA08.c"),  # fn_8004FA08 (0x8004FA08, size 0x58): if g_levelData->0x2A0 is NULL, returns 0. Otherwise copies actor's own +0x38/+0x3c/+0x40 into its own +0x6c sub-object's +0x88/+0x8c/+0x90, stores 2 pooled float constants, clears a flag bit, returns 1. Was previously unclaimed, confirmed 1 real call site (game/SwingAndYAxisMovementStates.c).
            Object(NonMatching, "game/fn_8004F8B4.c"),  # fn_8004F8B4 (0x8004F8B4-0x8004F950, size 0x9C): first-time decompile, only caller game/UpdateCorridorGroundNormalMovementState.c. Same g_levelData->0x2A0->0x70 sub-object as fn_8004F7E4.c, but takes a separate `pos` vec3 pointer instead of reading it off `actor`, and `actor` itself is optional (NULL-checked): the null-actor branch stores different pooled float constants into +0x50/+0xA0 (the latter as a raw float, not a pointer) and adjusts +0x8C in place. Every field offset/global/branch cross-checked against build/GKREB2/asm/auto_01_8004F8B4_text.s. See file's own comment for the exact residual.
            Object(NonMatching, "game/fn_8004FE78.c"),  # fn_8004FE78 (0x8004FE78, size 0x40): if a's own +0x44 float field is > lbl_8029D858 (same sub-object family as game/fn_8004FA08.c), subtracts b, clamps+flags if the result drops <= that constant, always returns 1. Was previously unclaimed, no real caller found via static analysis.
            Object(Matching, "game/fn_80050F5C.c"),  # fn_80050F5C (0x80050F5C, size 0x34): accumulates a 2D delta from a's own +0x38/+0x40 against b's own +0x0/+0x8 into out's own +0x0/+0x8. Was previously unclaimed - TRUE 0 diff confirmed, 6 real call sites (0x80089300 and 5 siblings) all themselves still fully unclaimed.
            Object(Matching, "game/fn_80050F90.c"),
            Object(NonMatching, "game/sweep_data/fn_80052798.c"),  # fn_80052798 (0x80052798, size 0x3C): if b's own +0x74 substruct's own +0 byte equals 1, forwards to fn_800527D4 (still fully unclaimed) with a, b, that substruct, and a's own +4 float field, always returns 0. Was previously unclaimed; not directly called anywhere - only stored as a function-pointer table entry (game/GameStates_2.c's own lbl_801665A8).
            Object(Matching, "game/ActorCounterByte0x1E_2.c"),
            Object(Matching, "game/SetActorField0x17AndExtraDataShortField0x56.c"),
            Object(Matching, "game/RenderSlotMotion.c"),
            Object(NonMatching, "game/fn_80055CF8.c"),  # fn_80055CF8 (0x80055CF8, size 0x40): copies a's own +0x1c..+0x30 fields (6 words) into a->0's own +0x20..+0x34 fields (a fixed +4 shift), always returns 0. Was previously unclaimed, no real caller found via static analysis.
            Object(NonMatching, "game/DrawWeightBlendedRenderSlot.c"),  # fn_8005435C: real address 0x8005435C, size 0xCB4. Same ctx+0x74 render-slot pattern as game/RenderSlotMotion.c. Binds a texture (via slot->4/slot->8 or widget->0xE), then - if an optional ctx+0x78 callback allows it - draws a weight-blended vertex batch (triangles then quads) straight to the WGPIPE, using either a fixed 0x14-byte vertex stride (when widget->0xC bit 0x80 is set) or a computed `weightCount*4+0x14` stride otherwise; each vertex writes `weightCount` (widget->0x2D) extra matrix-index attributes via GXSetArray-registered arrays. NonMatching, first cut - every field offset/call argument confirmed against disasm (including 2 corrected m2c dead-register artifacts: SetChannelMtx's real signature is 2-arg, and the mid-branch BindTextTexture call forwards the just-compared `slot->8` value, not a literal no-arg call); the many spill/reload round-trips through the many inlined vertex-attribute writes are not expected to land register-exact on a first pass.
            Object(Matching, "game/RenderSlotLink.c"),
            Object(NonMatching, "game/BuildAndFlushRenderSlotChildren.c"),  # fn_8005731C: real address 0x8005731C, size 0xBD4. Real caller of game/RenderSlotItems.c's MaybeFlushRenderSlotItems/MaybeFlushRenderSlotItemsStatic (see that file's own comment). Builds 3 child render-slot nodes' local-to-world matrices (BuildNodeLocalToWorldMtx), optionally re-parents through an optional held matrix (fn_801402A8), computes an AABB and a paired-single (p1+p2)*0.5 midpoint (hand-transcribed asm, same shape as game/RenderSlotItems.c's own identical block), then dispatches one of the 2 flush helpers per node depending on fn_8012C874's 2-way result - real per-branch duplicated logic (disasm-confirmed). NonMatching, first cut - every field offset and call argument confirmed against build/GKREB2/asm/auto_01_80057210_text.s, fixing several m2c dead-register-argument artifacts (BuildNodeLocalToWorldMtx is really 2-arg, fn_8012C874 really 3-arg, TransformPoint really 3-arg); the large local-matrix stack frame is not expected to land register/layout-exact on a first pass. Sibling fn_80057210 (0x80057210-0x8005731C, size 0x10C, immediately before this claim) intentionally left unclaimed - out of this claim's own scope.
            Object(NonMatching, "game/RenderSlotItems.c"),  # MaybeFlushRenderSlotItems (0x80057EF0, size 0x228): sets the slot's position matrix via SetChannelMtxMirrored, walks a variable-length item array computing a running bounding box and dispatching each item's draw call. Real evaluation-order bug fixed: `flags` must be read AFTER the fn_8002F2F0 call (retail's disasm: `lhz` follows the `bl`), not before. Remaining gap (556 vs retail's 552 bytes): `ctx+0xD0`/`ctx+0x110` get CSE'd/loop-invariant-hoisted into long-lived registers by our compile, while retail recomputes the same `addi` fresh at every use site - confirmed not source-controllable (struct-typed access, volatile, sub-expression splitting all tried, no effect). Also lands MaybeFlushRenderSlotItemsStatic (0x80058118, size 0x1E8) - fn_8005731C's other dispatch branch, same logic minus the reposition step; same fix applied, same CSE-class residual remains.
            Object(Matching, "game/SetActorSubStateAnglesAt0x80.c"),
            Object(NonMatching, "game/fn_80058320.c"),  # 69.7% fuzzy, register/scheduling residual - see file's own top comment.
            Object(NonMatching, "game/SetPositionVelocityRotateCallbackField.c"),  # fn_800583C0 (0x800583C0, size 0x1C): first-time decompile of a previously fully-unclaimed gap. Stores &fn_800583DC into a table entry's own +0x14 callback field. NonMatching - real logic 100% confirmed, remaining gap is a pure add+lwz vs addi+lwzx addressing-mode tie-break (same instruction count) - see file's own top comment.
            Object(NonMatching, "game/RotatePositionVelocityByFixedAngle.c"),  # fn_800583DC (0x800583DC, size 0x64): first-time decompile of a previously fully-unclaimed gap. Rotates a position+velocity pair by a shared fixed angle. See file's own top comment.
            Object(Matching, "game/ActorCounterByte0x1D_5.c"),
            Object(NonMatching, "game/PicwickState.c"),
            Object(Matching, "game/sweep/sweep_800603A8.c"),  # fn_800603FC: FOUND A REAL LOGIC BUG (not a tiebreak) - the counter-threshold state assignment was inverted (was `>=4 -> 8, else 9`; retail is really `>=4 -> 9, else 8`, i.e. `< 4 -> 8, else 9`). Fixing the comparison direction (not just swapping the assigned values) closed the residual to rawdiff IDENTICAL.
            Object(NonMatching, "game/ActorEventHandlerCluster_8002E2AC.c"),    # 9 functions merged from 9 address-contiguous single-handler files (0x8002e2ac-0x8002e5c8, g_actorEventOpcodeTable members/documented siblings): OpForwardTwoValues25, MaybeForwardParams3_2, OpForwardTableLookupThreeVectors, OpForwardFloatTwoValues2, OpForwardThreeValuesOneFloat1, MaybeForwardTableLookupWithResult1, OpForwardTableLookupScaledFloat5/6/7/8. NonMatching because 5 of 9 carry pre-existing residuals: MaybeForwardTableLookupWithResult1 has a real decompiled body (`record->result = fn_8005AC24(lbl_80262AD8[args[-1]-1])`) with a pure register/scheduling residual. OpForwardTableLookupScaledFloat5/6/7/8 (were fn_8002E448/4A8/508/568) are all byte-identical in shape to OpForwardTableLookupScaledFloat1 (see that file), forwarding to fn_8005ACE4/AD1C/AD54/AD8C respectively.
            Object(NonMatching, "game/ActorEventHandlerCluster_8002F1E8.c"),  # OpForwardValueToDestField0x10_6 now uses MaybeGetActorExtraDataShortField0x20's real canonical u16 return (game/GetActorExtraDataShortField0x20.h) - costs a real zero-extend, growing that one function by 4 bytes past its previous exact match; flipped this whole file from Matching.
            Object(Matching, "game/OpForwardTwoValues36.c"),
            Object(Matching, "game/SetSubFieldsAndClampGap.c"),
            Object(NonMatching, "game/AppendTimedEventCluster_80060DE8.c"),  # fn_80060DE8/E20/E58/E90 (0x80060DE8-0x80060EC8): first-time decompile of a previously fully-unclaimed gap. 4-slot "append value, running sum" timed-event log in lbl_80263C74, genuine branch duplication (shared macro, not a shared function). NonMatching: pure register-allocation tie (base-vs-entry register choice) - see file's own top comment.
            Object(Matching, "game/fn_80060EC8.c"),
            Object(Matching, "game/fn_80060EFC.c"),
            Object(NonMatching, "game/fn_80062300.c"),  # fn_80062300 (0x80062300, size 0x50): calls SetChannelMtx(6, lbl_80263D50), marks bit 0 of the shared render-state global's own unk6EB pending-copy bitmask, calls SetTexCoordGenValue(0, 0x1e), always returns 1. Was previously unclaimed - TRUE 0 diff confirmed, no real caller found via static analysis. NOT contiguous with game/fn_80062460.c. Also lands fn_80062350 (0x80062350, size 0x110, address-contiguous right after) - previously unclaimed, called from game/CompareAndTriggerHeight.c and game/fn_8003E43C.c (both fixed from a stale void(void) header to the real void*-arg s32-returning signature): a real, complex actor "height trigger" state-transition function involving g_levelData->0x77b, g_actorManager->eventRecords/fn_80134D70 dispatch, and PlaySfxAtPositionB. 17/69-instruction, 4-byte-size residual - flipped this whole file to NonMatching for that one function; fn_80062300 itself individually re-verified TRUE 0 diff, unaffected.
            Object(Matching, "game/fn_80062460.c"),
            Object(Matching, "game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.c"),
            Object(Matching, "game/SetActorExtraDataByteField0x25.c"),
            Object(Matching, "game/FreeType3ActorExtraDataResources.c"),
            Object(NonMatching, "game/Mtx44Mtx33Convert.c"),  # Mtx44ToMtx33 (was fn_80069B20) + Mtx33ToMtx44Alt (was fn_80069B6C): a real address-contiguous inverse pair (0x80069B20-0x80069BDC) found while chasing game/ShopMenuGrid.c's own undecompiled callees. Mtx44ToMtx33 extracts a rotation-only 3x3 submatrix from a row-major Mtx44 (drops each row's w column + the whole 4th row); Mtx33ToMtx44Alt does the inverse, padding with the standard affine identity row/columns ([0,0,0,1], confirmed via direct .sdata2 byte read at lbl_8029DE80/lbl_8029DE84). "Alt" because game/Mtx33ToMtx44.c already owns the plain `Mtx33ToMtx44` name for a genuinely different real function at 0x80042724 (same logical operation, different address/constants - a real link-error-caught name collision, not a duplicate). Both confirmed via direct disasm to be plain lwz/stw word copies (no float instructions), reproduced here via M2C_FIELD u32 casts to match. NonMatching first-cut (logic/field-offsets confirmed, exact -O4 instruction scheduling not yet chased).
            Object(NonMatching, "game/ShopStateUpdate.c"),    # MaybeUpdateShopState: the Shop screen's (game state 5) real `update` entry point (`g_gameStates[GAME_STATE_SHOP].update`). Forwards its arg unchanged to MaybeUpdateShopMenuGrid(lbl_8029C0D0, arg) - confirms that file's own guessed caller signature. When g_frameUpdateSuspended is zero, also does the Shop screen's real per-frame draw. 4 real bugs fixed: fn_800A4DDC's call site was missing an 8th int corner arg (retail disasm has 8 `fctiwz` conversions, not 7); sinRaw/cosRaw are scaled IN PLACE (matches retail's real stack-slot reuse, also closed the whole-function stack-frame-size gap); the 2 MaybeForwardSimpleEvent1 calls don't share one cached `tableEntry` local (retail redundantly reloads lbl_8029BD20 per call site); lbl_802624E0 is really `u8[0x40]` (its real symbols.txt size, not a lone byte - the undersized declaration made MWCC wrongly pick SDA addressing). NonMatching, 26/632 real word-diffs remain - 3 documented compiler tie-breaks (indexed-vs-immediate-offset addressing selection at 3 call sites, 1 f0/f2 register swap), permuter territory, not further hand-chased.
            Object(NonMatching, "game/ShopMenuGrid.c"),  # MaybeUpdateShopMenuGrid: Shop screen's (game state 5) real per-frame update core, called from MaybeUpdateShopState as MaybeUpdateShopMenuGrid(lbl_8029C0D0, arg). Real 2D cursor-grid nav + a 9-state shop-panel animation sequence; the only confirmed GAME_STATE_PICWICK entry point (PAD_BUTTON_X in mode 0). Remaining gap is prologue-level stack-frame/register-allocation divergence plus a jumptable_8016BBCC symbol-identity difference, both documented in file's own comment.
            Object(NonMatching, "game/ShopState.c"),
            Object(Matching, "game/DrawLevelTickQuad.c"),
            Object(NonMatching, "game/AccumulateLevelTickAndCStickDelta.c"),    # called once per frame from UpdateLevelState as fn_80066D40(0, 1, g_levelData) whenever no message is pending; first arg is dead (real retail overwrites r3 immediately without reading it). Always accumulates its 2nd arg into lbl_80263D90's own +0xC running tick (same field fn_80066AFC reads bits 3-4 of). Looks up the active player's pad-slot index (((PlayerRecord*)ctx)[ctx[0xE]].field0x91, same expression UpdateLevelState uses) - with no active slot, only bumps lbl_80263D90's +4 field by a fixed 0x49 when g_gameStateIndex==0x10; with an active slot, fetches its real PadSlot* (ctx+0x2BC array) and, only when lbl_80263D90's offset-0 flag is set, accumulates the frame-to-frame absolute delta of PadSlot::prevSubstickX/Y into that same +4 field (a running "total C-stick movement" counter) - always stores the current prevSubstickX/Y into lbl_80263D90's own +2/+3 bytes for the next frame's delta regardless of the flag. Retail re-reads the g_levelData GLOBAL (not the ctx param, though both hold the same value at the one confirmed call site) for the +0x2BC PadSlot* lookup specifically. 89.07% fuzzy after caching lbl_80263D90's address into one local pointer (same fix as fn_80066AFC) and widening the activeSlot local from s8 to s32 (avoids a redundant re-sign-extension). Remaining gap is retail's own indexed-vs-immediate-offset addressing-mode choice for 2 array lookups (PlayerRecord's +0x91 field, the +0x2BC PadSlot* array) - same documented compiler tie-break class as game/ShopState.c.
            Object(Matching, "game/fn_80066E18.c"),
            Object(NonMatching, "game/fn_80065680.c"),    # fn_80065680 - the Shop screen's second per-frame draw helper, called from MaybeUpdateShopState (game/ShopStateUpdate.c) right after the fullscreen gradient overlay. Was a completely unclaimed 0xC9C-byte gap before this pass, found via disasm + m2c. Left unnamed on purpose - it bundles several distinct-looking pieces (a scrolling 10x6 background quad grid, 2 highlight-glow UI panels keyed to ctx->0xE4..0xEE via a new `ShopHighlightGlowColor` helper - the same "per-item cursor-highlight easing" field family game/ShopMenuGrid.c's own comment documents, and 2 numeric HUD readouts - a money/price display of ctx->unk4 and a second, unconfirmed 3x2-digit readout from g_currentSaveSlot[0x1E..0x20]) with no single confident name covering all of them; see the file's own top comment for the full per-piece writeup. Also lands 2 small callees: DrawQuadAtCorners (game/DrawQuadAtCorners.c, was fn_800A4FA8) and DrawColoredQuadAtCorners (game/DrawColoredQuadAtCorners.c, was fn_800A4CAC) - both real siblings of game/DrawOffsetQuad.c's own quad-drawing family (same TexturedRect vertex shape) but drawing an EXPLICIT screen-space box from 4 corner arguments instead of offsetting the rect's own position. NonMatching, honest first-cut: control flow/field-offsets/call-args cross-checked against disasm/m2c; retail's stack-spill "magic double" int-to-float conversions reproduced as plain `(f32)` casts (semantically equivalent, not proven byte-identical), same accepted class as game/ShopMenuGrid.c's own inline blend.
            Object(NonMatching, "game/ShopGridBadgeDraw.c"),  # MaybeDrawShopGridBadges (was fn_8006631C) - the Shop screen's third per-frame draw helper, called from MaybeUpdateShopState right after fn_80065680. Was a completely unclaimed 0x1CC-byte gap before this pass. Draws a "current tab" indicator quad (lbl_8016B75C[ctx->0xA4+0x23]) plus 2 flag-gated badge-marker loops (3 tab badges from g_currentSaveSlot[0x1E..0x20], 5 grid-item badges from g_currentSaveSlot[0x19..0x1D] - the SAME 3 bytes game/fn_80065680.c reads as a 2-digit HUD number, here used as plain boolean gates instead, real per-value meaning of the 5-item range unconfirmed beyond "selects an icon variant"). NonMatching, honest first-cut, same conventions as game/fn_80065680.c's own comment.
            Object(Matching, "game/SetConfigStateWord.c"),
            Object(Matching, "game/CompareConfigStateWords.c"),
            Object(Matching, "game/GetConfigStateWord0x4.c"),
            Object(Matching, "game/fn_80066EA8.c"),
            Object(Matching, "game/fn_80066F10.c"),
            Object(Matching, "game/CompareAndTriggerHeight.c"),
            Object(NonMatching, "game/fn_80069084.c"),  # fn_80069084 (0x80069084, size 0x3C): if g_levelData->0x2A4 is NULL, returns 0. Otherwise copies a's own +0/+4/+8 into its own +0x68 sub-object's +0x88/+0x8c/+0x90, stores a pooled float constant, returns 0. Was previously unclaimed, sole real caller (0x80010948) itself still fully unclaimed.
            Object(Matching, "game/SetFiveFloatGlobalFields.c"),
            Object(Matching, "game/SetCurrentActorContext.c"),
            Object(Matching, "game/ResetSpawnParamRecordCluster.c"),
            Object(NonMatching, "game/AppendSquaredValueCluster_800748C0.c"),  # fn_800748C0/fn_800748F0/fn_80074920 (0x800748C0-0x8007494C): first-time decompile of a previously fully-unclaimed gap. fn_800748C0 appends into a 2-array record (lbl_80263DC8); fn_800748F0/fn_80074920 are 2 alternate "append b^2" categories in lbl_80263DEC, selected by a caller-side mode switch. fn_80074920 TRUE 100%; fn_800748C0/fn_800748F0 NonMatching, both pure register/addressing-mode ties - see file's own top comment.
            Object(NonMatching, "game/MaybeUpdateGashaponState.c"),  # MaybeUpdateGashaponState (0x80071B94, size 0x304): previously-unclaimed gap, already real-named via symbols.txt. GAME_STATE_GASHAPON (8)'s real `update` handler (game/GameStates.c's own dispatch table). Forwards (state, arg) to the still-unclaimed fn_80071E98 (likely the screen's own substate machine), then - when g_frameUpdateSuspended is 0 - draws the render-slot portrait texture, a 10x6 scrolling tiled background, and (via 2 switches on state->0x10, a "purchase result" code) a "Need more C's"/"inventory full" message box. 2 real m2c call-site misattributions found and fixed by hand (Thunk_800A52D8 bogus 2-arg, DrawQuadOffsetXY bogus 2 trailing float args - both already-documented classes project-wide). See file's own top comment.
            Object(NonMatching, "game/MaybeExitGashaponState.c"),  # MaybeReleasePoolNode's real canonical signature is 3-arg (game/PoolNodeList.h) - the 3rd (dead) argument this function now passes triggers a small unrelated register-allocation tiebreak; flipped from Matching rather than chase it.
            Object(NonMatching, "game/MaybeInitGashaponState.c"),
            Object(NonMatching, "game/RingBufferEntryHelpers.c"),  # Fused from AppendS32RingBufferEntry.c/StoreIndexedRingEntryAndField.c (address-contiguous 0x80074144-0x80074188, 2 small independent-caller helpers). Re-verified byte-identical pre/post fusion (both keep their own pre-existing register-tiebreak residual, see each function's own doc comment) - a neutral file-count consolidation, not a match-quality fix. Also lands fn_80074188 (0x80074188, size 0x60) - previously unclaimed: appends a Vec3 + a scalar into 2 parallel rings on the same a->0x74 substruct, sharing the same +0x39 running counter. Also lands fn_800741E8 (0x800741E8, size 0x60, address-contiguous right after) - previously unclaimed: same shape, separate ring pair (+0x48/+0x1B0, own +0x38 counter). Same file-wide register-tiebreak residual class throughout.
            Object(NonMatching, "game/ScorecardStateUpdate.c"),  # MaybeUpdateScorecardState (game state 9 GAME_STATE_SCORECARD's `update`): per-frame scorecard grid draw, plus the ONE real player-vs-player score/time comparison found anywhere in this whole investigation (g_levelTransitionParams[0x10]==g_levelTransitionParams[0x34], player 0 vs player 1's own field0x7C, gated on a hole/round counter reaching 4) - a tie-detector, not a full ranking computation. See file's own comment and include/game/GameState.h's enum writeup. 2026-09-06: 44.9% -> 78.3% fuzzy - fixed a real over-eager-draw bug (the render-slot portrait+grid draw was running unconditionally instead of being duplicated per tab branch like retail's real code) found via ground-truth disasm cross-check.
            Object(Matching, "game/ScorecardState.c"),
            Object(NonMatching, "game/ScorecardStateInit.c"),
            Object(Matching, "game/SetActorExtraDataFlag0x2At0x21.c"),
            Object(Matching, "game/ReceiveQueueMessage.c"),
            Object(Matching, "game/fn_80079D40.c"),  # fn_80079D40 (0x80079D40, size 0x30): if a's own +0x1b08 word is nonzero, resumes the OSThread embedded at a's own +0x1b10 via OSResumeThread. Was previously unclaimed - TRUE 0 diff confirmed, sole real caller (0x8007bd28) itself still fully unclaimed.
            Object(NonMatching, "game/SendQueueMessage.c"),  # MaybeSendQueueMessage (was fn_80079AE4): 2/10 words differ (instruction-scheduling plateau, see file's own comment) - OSSendMessage to the queue at ctx+0x2E2C with flags 0; real disasm never sets up a msg value (uninitialized local reproduces it). 3 bl callers found, none yet identified.
            Object(Matching, "game/ReceiveQueueMessage2.c"),
            Object(Matching, "game/fn_8007A370.c"),  # fn_8007A370 (0x8007A370, size 0x30): if a's own +0x2e84 word is nonzero, resumes the OSThread embedded at a's own +0x2e88 via OSResumeThread. Same shape as game/fn_80079D40.c. Was previously unclaimed - TRUE 0 diff confirmed, sole real caller (0x8007bd14) itself still fully unclaimed.
            Object(NonMatching, "game/SendQueueMessage2.c"),  # MaybeSendQueueMessage2 (was fn_80079E50): identical shape to MaybeSendQueueMessage at a different queue offset (ctx+0x41A4), same accepted instruction-scheduling gap. 2 bl callers found, neither yet identified.
            Object(NonMatching, "game/SendBlockingQueueMessage.c"),  # MaybeSendBlockingQueueMessage (was fn_8007A444): same shape/gap as MaybeSendQueueMessage but flags=OS_MESSAGE_BLOCK, queue at ctx+0x1A70. 1 bl caller found, not yet identified.
            Object(Matching, "game/ResetLevelExitGlobalsGroupA.c"),
            Object(Matching, "game/MaybeInitActorCollisionShapeAndLevelExitCallback.c"),
            Object(NonMatching, "game/fn_800869F8.c"),  # Also lands fn_8008699C (0x8008699C, size 0x5C, address-contiguous right before) - previously unclaimed: calls InitCtxSubtypeAndAllocExtraData(ctx, 0x35), sets extraData->0x20=3, appends ctx into the SAME lbl_802641C0 registry this file's own fn_800869F8 resets. Exact size match, 8/0x5c instructions differ (register tiebreak) - flipped this whole file to NonMatching for that one function; fn_800869F8 itself individually re-verified TRUE 0 diff, unaffected.
            Object(Matching, "game/fn_80088680.c"),
            Object(Matching, "game/fn_80088B04.c"),
            Object(Matching, "game/fn_80088ED8.c"),
            Object(Matching, "game/fn_80089390.c"),
            Object(Matching, "game/fn_80089840.c"),
            Object(Matching, "game/fn_80089CF4.c"),
            Object(Matching, "game/fn_8008A130.c"),
            Object(Matching, "game/fn_8008A4CC.c"),
            Object(NonMatching, "game/DispatchPlayerSubObjectsByKind.c"),  # fn_8008A620 (0x8008A620-0x8008A758, size 0x138): previously an unclaimed auto-blob gap. Called from LevelStateUpdate.c as fn_8008A620(ctx, g_actorManager) - ctx confirmed genuinely unused (never read in the disasm). For each of 4 slots in g_levelData's own +0x2A8 per-player pointer array, skips a NULL/`+0x10 bit 0x40`-set player, then for each of that player's 4 sub-object pointers (+0x68/+0x6C/+0x70/+0x74) that's non-NULL, reads a u16 +0xC "kind" field and indirectly calls lbl_8024FC50[kind](actorManager->0xC, player) - the SAME dispatch table game/sweep_data/sweep_data_8024B138.c's own comment already reverse-engineered from this exact call site. Confirmed via m2c + full ground-truth disasm cross-check. NonMatching match - each of the 4 identical dispatch blocks has the same small register-tiebreak (see file's own comment for the 2 restructurings tried, neither helped), not chased further Also lands fn_8008A5BC (0x8008A5BC, size 0x64, address-contiguous right before) - previously unclaimed: releases up to 4 pool nodes cached in the SAME g_levelData+0x2A8 per-player array this file reads, via MaybeReleasePoolNode.
            Object(NonMatching, "game/CallPerEligiblePlayerSlot.c"),  # fn_8008A758 (0x8008A758-0x8008A7D0, size 0x78): previously an unclaimed auto-blob gap, sibling of fn_8008A620 (same g_levelData+0x2A8 4-slot loop shape). ctx confirmed genuinely unused. For each of 4 player slots, if non-NULL and that player's own +0x10 bit 0x20000000 is CLEAR, calls the still-undecompiled fn_8002299C(actorManager) (a real 1-arg call - the only existing extern for it elsewhere, game/sweep_data/sweep_data_80164714.c, is a bare 0-arg jump-table placeholder, unrelated to this call shape). Confirmed via m2c + full ground-truth disasm cross-check. NonMatching match (up from 99.5%) - return-type perturbation (void->s32, no real return statement) plus block-scoping `player` to the loop body shrank the residual from 3 diff words to 2; a dedicated foreground permuter run (~140k iterations/~20min, genetic, -j 18) plateaued there (best score 10 vs base 15) - retail still splits the g_levelData base pointer (r3) from the loaded slot pointer (r4), ours reuses one register for both, not chased further.
            Object(Matching, "game/fn_8008A7D0.c"),
            Object(Matching, "game/InterpolateEasedValue.c"),
            Object(Matching, "game/TestFlagBit1.c"),
            Object(Matching, "game/SetSoundSourceFieldSetters.c"),
            Object(Matching, "game/SetSoundSourceParams.c", extra_cflags=["-schedule off"]),
            Object(Matching, "game/SetSoundSourceEnableState.c"),
            Object(Matching, "game/ConditionalHeapFree.c"),
            Object(Matching, "game/AllocAndInitHeapRecordBlock.c"),
            Object(Matching, "game/BottleCapState_2.c"),
            Object(NonMatching, "game/MaybeUpdateBottleCapGallery.c"),  # MaybeUpdateBottleCapGallery (was fn_8008BA30): first-time decompile of the Bottle Cap gallery screen's per-frame update+draw orchestrator - 74.4% fuzzy, register-allocation/stack-frame residuals only - see file's own comment.
            Object(NonMatching, "game/MaybeDrawBottleCapGalleryPanel.c"),  # MaybeDrawBottleCapGalleryPanel (was fn_8008BEFC): first-time decompile of the gallery's background/chrome draw pass - 71.9% fuzzy, register-allocation residuals only - see file's own comment.
            Object(Matching, "game/BottleCapState.c"),
            Object(Matching, "game/ActivateActorManagerWidget.c"),
            Object(Matching, "game/fn_80134C74.c"),
            Object(Matching, "game/fn_80134D70.c"),
            Object(NonMatching, "game/MaybeInitBottleCapState.c"),  # MaybeInitBottleCapState (0x8008C3C0, size 0x294): previously-unclaimed gap, already real-named via symbols.txt but with an unimplemented header. GAME_STATE_BOCAP (15)'s real init handler - allocates+zeros a 0x1F90-byte state blob, builds the real 50-entry 0xA0-stride gallery slot array (state+0x50, same "0xA0-byte grid slot record" game/MaybeDrawBottleCapGalleryPanel.c/game/MaybeUpdateBottleCapGallery.c's own comments already document) by testing each id against g_currentSaveSlot's own confirmed 50-bit Bottle Cap unlock bitmask, then the shared overlay-setup tail this project's other MaybeInit*State siblings use. NonMatching, 49/170 real instruction diffs (elfutil.py diff_symbol) - tail is byte-exact, remaining gap is loop register-allocation tie-break. Found+fixed 4 real bugs during landing (missing 16-byte alignment attribute causing a wrong prologue shape, 10 anonymous-vs-named pooled float constants, 2 missing field writes, fn_800ABF8C wrongly inlined instead of called). See file's own comment.
            Object(Matching, "game/sweep/sweep_8008C654.c"),
            Object(NonMatching, "game/fn_8008CAB0.c"),  # Also lands fn_8008CA48 (0x8008CA48, size 0x68, address-contiguous right before) - previously unclaimed: appends a per-slot record into a's extraData substruct at a running u8-counter index, with a conditional byte adjustment when the index is nonzero, 90.38% fuzzy. fn_8008CAB0 (m2c_sweep gap scan): calls fn_8003E6B8(arg0, 0x40), ORs 0x20000040 into arg0's +0x10 flags, merges 2 into arg0's own +0x1B byte's low 6 bits, calls fn_8002F628(arg0, 2), caches its result into arg0's own +0x74 substruct's +0x84 field, returns arg0. m2c's own first-cut had dropped a leading arg from BOTH calls (fn_8003E6B8's real header already takes 2 args; this fn_8002F628 call site's own r3/r4 setup also shows 2 args, contradicting a single-arg header confirmed at a DIFFERENT call site elsewhere - fn_8002F628 itself is still undecompiled, real full signature unconfirmed, see file's own comment). NonMatching, 24/30 instructions identical - residual is a stubborn rlwimi-vs-constant-fold codegen difference plus a small instruction-scheduling swap, not resolved by any rephrasing tried.
            Object(NonMatching, "game/AppendToFieldArray.c"),  # fn_8008DD40 (0x8008DD40, size 0x20): first-time decompile of a previously fully-unclaimed gap. Appends b to a small array hanging off a->0x74. NonMatching - real logic 100% confirmed, same add+stw vs addi+stwx addressing-mode tie-break as game/fn_800583C0.c - see file's own top comment.
            Object(Matching, "game/SetSlotVec3Field.c"),
            Object(NonMatching, "game/fn_8008E9C0.c"),  # fn_8008E9C0 (0x8008E9C0, size 0x44): clears bit 0x8 of a's own extraData substruct's +0x62 flags field, stores b into its own +0x7c float field, then plays sound 0x160 at a's own +0x38 position via PlaySfxAtPositionB. Was previously unclaimed - TRUE 0 diff confirmed, confirmed 1 real call site (game/ActorEventHandlerCluster_8002C040.c). Also lands fn_8008EA04 (0x8008EA04, size 0x68, address-contiguous right after) - previously unclaimed: blends a's extraData +0x70/+0x78 paired floats with a's own +0x38/+0x40 fields scaled by c, storing into b's own extraData, plus a running-counter word/halfword append into a's own extraData. Hand-transcribed the paired-single blend as a real asm island (closing 26 mismatches down to 8) - 89.54% fuzzy. Flipped this whole file to NonMatching for that one function; fn_8008E9C0 itself individually re-verified TRUE 0 diff, unaffected.
            Object(Matching, "game/BindStateTexture.c"),
            Object(NonMatching, "game/fn_8008F928.c"),  # fn_8008F928 (0x8008F928, size 0x34): byte-identical twin of game/fn_80050F5C.c - accumulates a 2D delta from a's own +0x38/+0x40 against b's own +0x0/+0x8 into out's own +0x0/+0x8. Was previously unclaimed - TRUE 0 diff confirmed, 4 real call sites (0x800885f0 and 3 siblings) all themselves still fully unclaimed. Also lands fn_8008F95C (0x8008F95C, size 0x38, address-contiguous right after) - previously unclaimed: fills a's own +0x40/+0x44/+0x48/+0x4c with 4 distinct pooled float constants and +0x50/+0x54/+0x58/+0x5c with the same pooled constant repeated 4x. 13/15-instruction residual (MWCC's own independent-scalar-load scheduling tiebreak, doesn't respect source order) - flipped this whole file to NonMatching for that one function; fn_8008F928 itself individually re-verified TRUE 0 diff, unaffected.
            Object(NonMatching, "game/fn_8008F338.c"),  # fn_8008F338 (0x8008F338, size 0x38): appends `pos` into a 0xc-byte-stride circular buffer inside a's own +0x74 extra-data substruct (same class as the already-landed MaybeAppendActorHistoryEntry.c, different sub-struct/counter). Was previously unclaimed, confirmed 1 real call site (game/ActorEventHandlerCluster_8002C040.c).
            Object(Matching, "game/fn_8008F994.c"),
            Object(Matching, "game/InitTargetLockState.c"),  # Re-flipped to Matching: widening the local `result` to `s32` (matching GetActorManagerTextureId's real canonical s32 return, avoiding a spurious s16-truncation) recovered the exact match.
            Object(Matching, "game/TryClaimFlaggedSlot.c"),
            Object(NonMatching, "game/fn_80092000.c"),  # fn_80092000 (0x80092000-0x80092EF0, size 0xEF0): lbl_8016E4BC[1] - StrokePlay's per-"kind" claim/aim/resolve dispatch entry, structural sibling of Attract Mode's own fn_800966BC (lbl_8016E77C[1]). First-time decompile via ground-truth disasm (build/GKREB2/asm/auto_01_800901FC_text.s), including hand-transcribed paired-single asm blocks for ComputeDistance3D deltas and the D-pad tilt-blend ps_madds0 math m2c can't decode. NonMatching first pass - ctx/player/rec struct shapes kept as raw offset casts like its sibling, not chased to byte parity given size - see file's own comment.
            Object(NonMatching, "game/StrokePlayLevelState.c"),  # Fused from LevelStateUpdateStrokePlay.c + LevelStateExitStrokePlay.c + LevelStateStrokePlay.c: address-contiguous (0x80093D60-0x80094AD0), the real update/exit/init lifecycle for GAME_STATE_STROKE_PLAY (0x11), matching this project's established Champion/Attract Mode LevelState triads. Also contains 2 small `#pragma dont_inline`-wrapped helpers (fn_800062DC/fn_8000623C) that were LevelStateUpdateStrokePlay.c's own internal helpers. Fixed a real bug the fuse tool's own directive-hoisting introduced: the closing `#pragma dont_inline reset` got hoisted to the very top of the file with the includes, which would have left the inliner disabled for the rest of the file (all 3 real functions) - moved back to its correct position immediately after fn_8000623C. All functions still NonMatching individually - see each function's own doc comment for its real residual.
            Object(Matching, "game/StateByte8029C142Cluster.c"),
            Object(Matching, "game/TryClaimFlaggedSlot2.c"),
            Object(NonMatching, "game/fn_80095534.c"),  # fn_80095534 (0x80095534-0x80095B94, size 0x660): Attract Mode aim/turn subsystem's "aim/power refine + throw-direction resolve" delegate, called from game/fn_800966BC.c's own tail. First-time decompile via m2c + full ground-truth disasm cross-check, including 5 hand-transcribed paired-single blocks m2c can't decode. CORRECTED 2026-09-10: an earlier pass mischaracterized this as a "hold the stick to charge power" mechanic and connected it to the "unmotivated random shots" investigation (include/game/GameState.h's own GAME_STATE_ATTRACT_MODE enum comment) - the user, who has played retail Ribbit King, corrected this: real shot power comes from a bar that auto-moves and is stopped by a button press, not stick-holding. The real bar/stop-button mechanic is NOT yet located in the code; this file's own real field semantics are flagged open again - see file's own top comment. NonMatching first pass, not chased to byte parity given size - see file's own comment.
            Object(NonMatching, "game/UpdateAttractModeRetryPhase.c"),  # fn_80095B94 (0x80095B94-0x80095BFC, size 0x68): lbl_8016E77C[4] - Attract Mode's own "re-attempt/give-up" dispatch-table slot, re-invokes StartNewGameSetup from inside the already-running state and either bails to GAME_STATE_LOADING (on failure) or sets a ctx->4 flag bit (on success). First-time decompile via ground-truth disasm - small, straight-line, no paired-single/jump-table content. See file's own top comment.
            Object(NonMatching, "game/DispatchAttractModeAimReaction.c"),  # fn_80095BFC (0x80095BFC-0x80096540, size 0x944): lbl_8016E77C[3] - by far the largest of this table's remaining slots, hosting its OWN internal 31-entry jump table dispatching on the currently-thrown target's own animation-state byte - the real per-target-"kind" aim/flight-reaction resolve step (not the power-bar mechanism; no auto-moving-bar/stop-button logic found here either). Confirmed via m2c (run with the jump table's own object to resolve a cross-object bctr reference) + full ground-truth disasm cross-check of every M2C_ERROR spot (a cror >= combine, a fabsf gate, 2 paired-single ComputeDistance3D-style delta islands, a real 3D dot-product fold, and a real 3D cross-product axis computation feeding AxisAngleToMtx44/RotatePoint) and 11 real call-argument fixes m2c guessed wrong. Not chased to byte parity given size - see file's own top comment.
            Object(NonMatching, "game/fn_80094F40.c"),  # fn_80094F40 (0x80094F40-0x80095194, size 0x254): lbl_8016E77C[6] - Attract Mode's own dispatch-table slot 6, a small sub-state machine: state 0 releases the active player's own held-child render flags, computes+blends a normalized direction into a new render object via a hand-transcribed ps_madds0 block, then advances; state 1 waits for the active actor's own link-chain to reach a specific value; states 2/3 accumulate elapsed time; state 4+ no-op (fixed a real switch-default logic bug in m2c's own raw rendering, which wrongly applied the time-accumulation to state 4+ too). First-time decompile via m2c + full ground-truth disasm cross-check. See file's own top comment.
            Object(NonMatching, "game/UpdateAttractModeDialogPhase.c"),  # fn_80095194 (0x80095194-0x80095334, size 0x1A0): lbl_8016E77C[5] - Attract Mode's own dispatch-table slot 5, a real 2-widget UI dialog setup/poll/teardown state (allocates via AllocWidgetRecord/fn_800BC6D0, registers per-language table content via fn_800BC53C, polls fn_800BC10C for dismissal, bails to GAME_STATE_LOADING on a specific dismiss result). First-time decompile via m2c + full ground-truth disasm cross-check - every callee already has an independently-confirmed real header elsewhere in this project except fn_800BC6D0, whose real arg count at THIS call site (0, not either of its 2 existing conflicting extern declarations) is confirmed via disasm. See file's own top comment.
            Object(NonMatching, "game/fn_80096540.c"),  # fn_80096540 (0x80096540-0x800966BC, size 0x17C): lbl_8016E77C[2] - Attract Mode's own dispatch-table slot 2. First-time decompile via m2c (clean output, no M2C_ERROR spots) + disasm cross-check fixing 2 real call-argument bugs (fn_8001013C's real confirmed 2-arg signature, not m2c's 3-arg guess; MaybeFreeIndexedElementArray's real 1-arg call, m2c dropped the already-live register). See file's own top comment.
            Object(NonMatching, "game/SetupAimTurnState.c"),  # fn_800966BC: first-time decompile. Level-state per-turn setup helper, sibling of game/fn_8000BAFC.c/game/fn_8000AC44.c (same aim/turn subsystem shape) - sets up the targeting reticle/aim trail render state, handles pad-input events, applies a D-pad power-tilt via hand-transcribed paired-single ps_madds0 blends m2c can't decode, then delegates to fn_80095534. NonMatching first pass, not chased to byte parity - see file's own comment.
            Object(NonMatching, "game/SetupBallisticPowerTurnState.c"),  # fn_80096EE4 - level-state per-turn setup helper, sibling of game/fn_8000BAFC.c/game/fn_800966BC.c (same aim/turn subsystem shape) - looks up an optional per-slot config record overriding position/velocity/power fields, computes ballistic power via CalcProjectileRange/ComputeXZDistance/SinCosPoly plus the same hand-transcribed 3-iteration paired-single rsqrt refine as its siblings, then clamps and forwards a D-pad tilt to fn_80010F90. NonMatching first pass, not chased to byte parity - see file's own comment for the shared lbl_80262718 extern-type bug this file shares with several siblings.
            Object(NonMatching, "game/NewGameSetup.c", extra_cflags=["-sdata 12", "-sdata2 12"]),  # StartNewGameSetup: fixed 2 real bugs - `g_levelTransitionParams+0x96` is a u16=1 store (not byte), the `[4,0x94)` zero-fill is a real memset call (not a hand-written loop) - plus restructured the tick!=0/tick==0 branch order (retail's real fall-through is tick!=0) and fixed `lbl_8029C15C`'s element type to u16 (was wrongly s16). 67/135 raw mismatches (was 181/205), 488 vs retail's 492 bytes - remaining gap is register-allocation ties in the tick==0 setup block. SeedNewGameRandomOrder: fixed 3 real bugs - `(seed%5)*8` is loop-invariant but was recomputed every iteration (hoisted to `worldOffset`), the `discard` bit-extraction is a genuine 64-bit rotate-left-by-0x1B of `time` (`(time<<27)|(time>>37)`, was a wrong hand-derived expression), the `used[0x28]` zero-init is a real memset; also `seed % 5` needed to be unsigned (retail's mulhwu reciprocal-divide is unsigned). Needed `-sdata 12 -sdata2 12` (matching game/OSInternalStateGap1a.c's own override) for `lbl_8029C15C`'s real sda21-relative addressing. Remaining residual in both is real register-allocation tie-breaking, not chased further. Called from ConfirmMainMenuSelection (game/HubTransition.c) once the user confirms the main menu's first item; uses MTRandom (game/MTRandom.c).
            Object(Matching, "game/sweep/sweep_8009888C.c"),
            Object(Matching, "game/fn_800988C4.c"),
            Object(Matching, "game/GetLevelStateByte.c"),
            Object(Matching, "game/sweep/sweep_8009B50C.c"),
            Object(Matching, "game/sweep/sweep_8009B8AC.c"),
            Object(Matching, "game/fn_8009D238.c"),
            Object(NonMatching, "game/fn_8009D334.c"),  # 32/44 real word diffs, MWCC -O4 branchless peephole on the final constant-return comparison - see file's own doc comment for what was tried.
            Object(NonMatching, "game/SaveSlotSelectState.c"),
            Object(Matching, "game/ForwardActorResultFromGameStateSaveScreen.c"),
            Object(NonMatching, "game/DrawSaveScreenTextCrawl.c"),  # fn_8009DBB0 (0x8009DBB0, size 0x2C4): Save-screen state's own per-frame UI/text-crawl draw helper, called directly (not through g_saveScreenStateHandlers) from MaybeUpdateSaveScreenState as fn_8009DBB0(state). Sets up the same Tev-stage text render prep game/BindTextRenderState.c's own MaybeBindTextRenderState uses, draws a fixed sequence of quads from lbl_80172BFC (2 built from a local TexturedRect copy with x1 shifted +0x1D0/+0x1E0), then draws a 2-line lbl_8016A028[g_gameSettings.language] text pair with the draw scale swapped per state->unk3 (likely a "selected line draws larger" confirm/cancel prompt effect). m2c's raw guess mis-attributed MaybeBindTextRenderState's call as taking a &g_gameSettings arg (real signature is 0-arg) and modeled 2 DrawQuad calls as 6 scalar args instead of 1 TexturedRect* (DrawQuad's real 2-arg signature) - both re-derived from ground-truth disasm. NonMatching: real logic 100% confirmed; remaining 44/183 real word diffs are ALL one single confirmed register tie (lwzx vs materialize+lwz for a per-language table lookup) repeated twice, same class already documented in game/fn_8009E96C.c/game/fn_8009E0C4.c - not chased further. See file's own top comment.
            Object(Matching, "game/fn_8009DE74.c"),
            Object(Matching, "game/fn_8009DF78.c"),
            Object(Matching, "game/fn_8009E03C.c"),
            Object(Matching, "game/fn_8009E0C4.c"),
            Object(Matching, "game/fn_8009E2E8.c"),
            Object(NonMatching, "game/BuildOrRepairSaveRecord.c"),  # fn_8009E46C (0x8009E46C, size 0x25C): Save-screen state's own sub-state handler, entry 11 of g_saveScreenStateHandlers (game/MaybeUpdateSaveScreenState.c). A real "build/repair a save record" routine: writes kRibbitKingSaveMagic into a fresh state->unk4A0 record, copies g_gameSettings.language into g_saveDataBuffer's own +0x10 header byte (pins down include/game/SaveSlotState.h's documented-but-unconfirmed "active language" field offset), stores a fresh fn_800A1200 checksum into g_saveDataBuffer's leading field, then bulk-copies a per-language lbl_801696EC[6] block, the big lbl_8016F3C0 sweep_data template, and a full g_saveDataBuffer snapshot into state->unk2E3220 - the EXACT same backing memory game/fn_8009E96C.c's own checksum logic reads back later, confirming this is that verification's real "write" half. m2c's raw guess badly mis-attributed several bulk-copy call args (bogus fn_800A1200 args, bogus memcpy 4th arg, nested memset as MaybeGetLanguage's argument) - all re-derived from ground-truth disasm. NonMatching: real logic 100% confirmed instruction-for-instruction; remaining gap is retail recomputing 2 repeated pointer subexpressions fresh at each use site (cheap 2-instruction addis+subi/addi) where ours caches each into an extra non-volatile register (frame -0x10 -> -0x20) - a real -O4 register-allocation cost-model tie, not chased further. See file's own top comment.
            Object(Matching, "game/fn_8009E868.c"),
            Object(NonMatching, "game/ValidateSaveRecordMagicChecksum.c"),  # fn_8009E96C (0x8009E96C, size 0x248): Save-screen state's own sub-state handler, entry 7 of g_saveScreenStateHandlers (game/MaybeUpdateSaveScreenState.c). One-time init scans up to state->unk6B records (stride 0x5B40) for one whose +0x5F64 string equals the game's own real title string, kRibbitKingSaveMagic ("RibbitKing\0", was lbl_8014C8D8) - a save-record validation magic. Case 0 of the usual MaybeGetConfigField0x30()-driven sub-dispatch does real extra work here (unlike its siblings): a state->unk74/MaybeGetConfigField0x44() match gates a checksum check (fn_800A1200) plus a 3-field cross-check against g_saveDataBuffer's own +4/+8/+0xC shared-header fields; the non-match arm reproduces retail's exact branchless `neg|or,srawi,+9` bit-trick verbatim. NonMatching: real logic 100% confirmed. The matched-record +0x5F60 field read's add+lwz-vs-addi+lwzx tie (12->9 diffs) closed the same way as game/fn_8009E0C4.c's phase 2 - splitting `rec`'s pointer-arithmetic assignment into two sequential statements instead of one. Remaining 9/584 real word diffs are a single confirmed register-swap tie (r0/r4 vs r3/r5) in the g_saveDataBuffer+8/+0xC XOR-then-OR block - a genuine permuter-confirmed plateau (2 separate genetic runs, ~4,450 combined candidates/~100 minutes, best score never beat 70) - not chased further.
            Object(Matching, "game/UpdateSaveCardWritePhase.c"),
            Object(Matching, "game/UpdateSaveCardMountPhase.c"),
            Object(Matching, "game/fn_8009ED88.c"),
            Object(Matching, "game/InitConfigDependentState.c"),
            Object(NonMatching, "game/WaitAndFadeSaveScreenTransition.c"),
            Object(NonMatching, "game/UpdateSaveScreenActorState.c"),  # fn_8009F0EC (0x8009F0EC, size 0x240): Save-screen state's own per-frame update helper, real caller MaybeUpdateSaveScreenState (game/MaybeUpdateSaveScreenState.c), called alongside fn_8009EF48. Real 21-entry internal switch on actor->unk44->unk14, several cases play a UI sound via MaybePlayUISound; case 20 increments a real g_currentSaveSlot+0x84 counter. First-time decompile via ground-truth disasm (m2c hit the cross-object jump-table limitation, hand-extracted the real 21-entry table directly from the DOL instead). NonMatching, real logic 100% confirmed (50/147 real words IDENTICAL, remainder is same-shape register renumbering) - see file's own top comment.
            Object(NonMatching, "game/MaybeUpdateSaveScreenState.c"),  # MaybeUpdateSaveScreenState (0x8009F32C, size 0x2A0): GAME_STATE_SAVE_SCREEN's real per-frame update handler - real signature (s32 elapsedFrames), fixed the stale 0-arg header. Near-byte-identical "elapsed-frame catch-up loop" shape to game/SaveSlotSelectState.c's own MaybeUpdateSaveSlotSelectState (same widget/+0x10, frameCopyPendingPtr/+0x54, prevMessageKind/+0x6D, messageKind/+0x72 field offsets, same shared g_screenFadeOverlay/g_fadeState/lbl_80169B4C globals and tail housekeeping sequence - a shared "hub state" update idiom also seen in CharacterSelectState/CourseSelectStateUpdate/HubTransitionUpdate/LevelStateUpdate). Dispatches through the newly-renamed 15-entry g_saveScreenStateHandlers table (was lbl_80172BC0) that fn_8009EF48.c/fn_8009F0EC.c already hook into. First-time decompile via ground-truth disasm cross-check (all 3 shared sda2 float-pool constants hand-mapped via a direct DOL byte dump: the int-to-float magic double, 1/30 fixed tick, 37.699112f/12*pi phase-wrap threshold). NonMatching, real logic 100% confirmed (every one of 27 distinct call/global targets matched 1:1, no missing/extra calls) after fixing one real structural gap (caching g_actorManager/computing handlers right before the loop, not at function entry) - remaining 142 real word diffs are plain register-allocation/scheduling, not chased further. All 14 distinct entries of g_saveScreenStateHandlers are now landed - see file's own top comment.
            Object(Matching, "game/MaybeExitSaveScreenState.c"),
            Object(NonMatching, "game/MaybeInitSaveScreenState.c"),
            Object(NonMatching, "game/MaybeUpdateEndingState.c"),  # first-time decompile (0x8009F950, size 0x2BC), previously-unclaimed real-named function - GAME_STATE_ENDING (18)'s own Update handler. Found and fixed a dropped-argument bug in its own header (was void(void), real signature is s32(s32 elapsedFrames)). Forwards to still-unclaimed fn_8009FC0C (the ending's own sub-state advance logic), draws up to 3 scrolling name-banner quads via DrawQuadAtCorners/DrawColoredQuadAtCorners gated on the blob's own float fields, and the shared g_screenFadeOverlay/g_fadeState fade overlays. NonMatching, first pass - the per-banner uvRect/position table record layout and render-slot lookup chain's own full field semantics aren't independently understood, real diff count not chased to a tight residual given the size of the 15-function batch this landed alongside.
            Object(NonMatching, "game/EndingState.c"),
            Object(Matching, "game/GetEndingStateByte.c"),
            Object(NonMatching, "game/TeardownChampionMessageTextureCache.c"),  # fn_800A075C (0x800A075C-0x800A0870, size 0x114): lbl_80164760+0x14's own state 9 - Champion mode's per-turn "message texture cache teardown" state, allocating+flushing a cache entry then waiting for a worker thread to stop before freeing everything. First-time decompile via m2c (clean output, no M2C_ERROR spots) + disasm cross-check confirming MaybeFlushMessageTextureCacheEntry's true 4-arg call shape (matches game/HubTransitionEntry.c's own already-documented header caveat for this exact function). See file's own top comment.
            Object(NonMatching, "game/MaybeDrawScrollingNameBannerPair.c"),    # fn_800A0318 (0x800A0318-0x800A075C, size 0x444): draws an animated, per-language scrolling name banner for 2 on-screen entities at once, called from LevelStateUpdate.c ctx[0]==8 draw case - consistent with a Champion-mode vs/tournament-bracket display (see file own top comment for the full per-phase breakdown). 3 real bugs fixed vs m2c first-cut: a dropped 4th float arg on the first fn_801397D0 call, a wrong skip-vs-draw-unblended control-flow collapse in the Hermite-blend early-out, a wrong pointer/value mixed into fn_8009A59C 1st arg. Another real bug fixed: rank2 was read too early (function entry, before the null check) vs retail real read point (after 2 initial texture-bind/quad blocks) - fuzzy 63.9% -> 65.3%. NonMatching, large function - remaining gap is a bigger un-diagnosed structural difference (retail real stack frame is 0xB0 bytes vs this compiles 0x80, 7 live registers vs 5), not chased further. The magic-double int-to-float idiom is reproduced as a plain cast rather than hand-transcribed asm (same already-exhausted gap class as FloatSplitUtil.c).
            Object(NonMatching, "game/UpdateChampionResultsBannerSequencer.c"),  # fn_800A0870 (0x800A0870-0x800A0B44, size 0x2D4): lbl_80164760+0x14's own state 8 - Champion mode's real "results banner" sequencer, dispatched via its own internal 8-entry jump table (jumptable_80173390, already a landed data object). Builds a 0x68-byte scratch record from 4 flushed message-texture-cache regions, then runs 3 spring-decay "settle" gates plus a course-handle rebuild/poll pair before a worker-thread teardown identical in shape to game/fn_800A075C.c's own state 1. Ground-truth disasm only (m2c can't process the function - its own jump table isn't representable as a raw unclaimed-blob reference since it's already a landed C array). See file's own top comment.
            Object(Matching, "game/WorkerThread.c"),
            Object(NonMatching, "game/LoadDvdAssetEntry.c"),  # LoadDvdAssetEntry (was fn_800A1044) - a real, previously-unexamined gap (only ever referenced as a bare extern in 3 callers, no Object() of its own). Loads a DVD asset-table entry via fn_8012E70C, and if the raw buffer is tagged with an "LZ" magic (bytes 0-1 = 'L'/'Z', decompressed size as a little-endian u32 at bytes 2-5 - NOT big-endian, unusual for this project), decompresses it via InflateBuffer (a real zlib 1.1.3 `inflate` wrapper - see game/InflateBuffer.c/game/zlib.h) into a freshly GameHeapAlloc'd buffer, freeing the raw buffer either way. All 3 known callers (game/LevelState.c, game/HubTransitionEntry.c, game/AllocRenderSlotFromKey.c) use the shared game/LoadDvdAssetEntry.h. Sole residual is a raw/sizeOut register-role swap (r30/r31), see file's own comment.
            Object(Matching, "game/MaybeReleaseObjectPoolNodes.c"),
            Object(NonMatching, "game/ResolveCourseHandle.c"),  # fn_800A150C (0x800A150C, size 0x36C): first-time decompile of a previously fully-unclaimed gap - the real per-course/state "resolve the raw DVD blob into g_resolvedCourseHandle, then build every actorManager-side table derived from it" step, sole caller game/fn_800AD458.c. Real 2-arg signature (actorManager, tableEntry), NOT the previous 0-arg placeholder - both a real dropped-argument-forwarding bug in fn_800AD458.c's own call site (arg1 was wrongly documented as dead) and a genuine dead-arg-forwarding read (actorManager arrives "for free" in r3). Also newly named 15 ResolvedCourseHandle fields (see that header's own top comment) previously all unconfirmed `pad0`/`pad64`. See file's own top comment for the full breakdown.
            Object(NonMatching, "game/fn_800A1BE0.c"),
            Object(Matching, "game/IsScaleRecordFinished.c"),
            Object(Matching, "game/AccumulateOptionalFloat.c"),
            Object(Matching, "game/fn_800A20D8.c"),
            Object(NonMatching, "game/fn_800A2114.c"),    # fn_800A2114 (0x299C bytes): dispatched from jumptable_8024F954 (26-entry switch, its own switch table not an external caller). THE first confirmed code consumer of the "SweepCurveSample" 44-byte curve/range record family (see sweep_data_8017BC5C.c) - 687 distinct addresses computed as `lbl_8017E218 + <large literal offset>` (a genuine MWCC shared-base-register optimization reaching dozens of other, much-later SweepCurveSample blobs roughly every 0x10000 bytes, NOT real indexing inside lbl_8017E218's own 0x134-byte object), each handed to fn_800A20D8 (still undecompiled, called 687 times here - strong next candidate). Also confirmed lbl_8014C9A0's real shape: f32[12], 6 (x,y) pairs indexed by MaybeGetLanguage() (retyped from an opaque char[48]). explicitly modeling 14 `row0..row13` locals (one per real ground-truth `addis`) instead of m2c's raw per-call literal offsets let MWCC rediscover retail's shared-base-register addressing (jumped match from ~16% to ~96.6%). Remaining gap is almost entirely a register-allocator ordering tie (our row locals land r30..r17 descending vs retail's r17..r30 ascending) plus one FPR-vs-stack round-trip for the lbl_8014C9A0 copy.
            Object(Matching, "game/SetTevPresetA.c"),
            Object(NonMatching, "game/DrawColoredQuadAtCorners.c"),  # DrawColoredQuadAtCorners (was fn_800A4CAC) - found while chasing game/fn_80065680.c's own undecompiled callees (was a completely unclaimed gap inside the auto blob between game/AllocScaleRecord.c and game/SetTevPresetA.c). The colored counterpart of game/DrawQuadAtCorners.c's own DrawQuadAtCorners - see that file's own comment for the shared "explicit corner box, atlas UVs only" idea. Remaining gap is 2 whole-block register-rotation residuals, same class as game/DrawGradientQuad.c, see file's own comment.
            Object(NonMatching, "game/DrawQuadAtCorners.c"),  # DrawQuadAtCorners (was fn_800A4FA8) - found while chasing game/fn_80065680.c's own undecompiled callees (was a completely unclaimed gap inside the same auto blob as game/DrawColoredQuadAtCorners.c). A real sibling of game/DrawOffsetQuad.c's own DrawQuadOffsetXY family (same TexturedRect vertex shape) but REPLACES the rect's own x0/y0/x1/y1 with 4 explicit corner arguments instead of offsetting them, while still using the rect's own u0/v0/u1/v1 - confirmed via direct disasm. Remaining gap is the GXBegin vertex-write block's whole-scale register rotation, same class as game/DrawGradientQuad.c, permuter-confirmed not a real fix (see file's own comment).
            Object(NonMatching, "game/DrawFloatUvRectQuad.c"),  # previously fully-unclaimed, first-time decompile. ~44 real call sites project-wide (widget/UI system's core screen-space quad draw primitive). See file's own top comment.
            Object(NonMatching, "game/DrawQuad.c"),  # Fused from the address-contiguous DrawOffsetQuad.c (6 functions, NonMatching - real "DrawQuad but shift x/y/u by extra args" siblings, each with its own accepted FIFO-write register-numbering tie-break residual) + DrawQuad.c (DrawQuad/DrawColoredQuad, Matching, TRUE 100% - the fundamental, heavily-reused 2D textured-quad primitives every offset variant here is built on top of). Kept "DrawQuad.c" as the merged name since it's the more foundational/widely-known identity of the pair. Per-function match status unaffected - verified via raw_bytes_match/report.json before and after; dropped a stale top-of-file comment claiming TexturedRect was still locally redeclared here (it's been consolidated into game/DrawQuad.h for a while, this file already only used the shared header).
            Object(Matching, "game/DvdDriveStatusThread.c"),
            Object(Matching, "game/NopCluster_800AE5AC.c"),
            Object(Matching, "game/sweep/sweep_800B7C14.c"),
            Object(Matching, "game/ReturnThirdArg.c"),
            Object(Matching, "game/ReturnThirdArg2.c"),
            Object(Matching, "game/ReturnThirdArg3.c"),
            Object(Matching, "game/ReturnThirdArg4.c"),
            Object(Matching, "game/ReturnThirdArg5.c"),
            Object(Matching, "game/DrawTripledQuadStream.c"),
            Object(Matching, "game/ReturnThirdArg6.c"),
            Object(Matching, "game/ReturnThirdArg7.c"),
            Object(Matching, "game/ReturnThirdArg8.c"),
            Object(Matching, "game/ReturnThirdArg9.c"),
            Object(Matching, "game/ReturnThirdArg10.c"),
            Object(Matching, "game/DrawTripledTriStream.c"),
            Object(Matching, "game/ReturnThirdArg11.c"),
            Object(Matching, "game/ReturnThirdArg12.c"),
            Object(Matching, "game/ReturnThirdArg13.c"),
            Object(Matching, "game/ReturnThirdArg14.c"),
            Object(Matching, "game/ReturnThirdArg15.c"),
            Object(Matching, "game/DrawAscendingQuadStream.c"),
            Object(Matching, "game/ReturnThirdArg16.c"),
            Object(Matching, "game/ReturnThirdArg17.c"),
            Object(Matching, "game/ReturnThirdArg18.c"),
            Object(Matching, "game/ReturnThirdArg19.c"),
            Object(Matching, "game/ReturnThirdArg20.c"),
            Object(Matching, "game/DrawAscendingTriStream.c"),
            Object(Matching, "game/ReturnThirdArg21.c"),
            Object(Matching, "game/ReturnThirdArg22.c"),
            Object(Matching, "game/ReturnThirdArg23.c"),
            Object(Matching, "game/ReturnThirdArg24.c"),
            Object(Matching, "game/ReturnThirdArg25.c"),
            Object(Matching, "game/SextupledQuadStream.c"),
            Object(Matching, "game/QuintupledQuadStream.c"),
            Object(Matching, "game/QuadrupledQuadStream.c"),
            Object(Matching, "game/TripledSmallQuadStream.c"),
            Object(Matching, "game/ReturnThirdArg26.c"),
            Object(Matching, "game/ReturnThirdArg27.c"),
            Object(Matching, "game/ReturnThirdArg28.c"),
            Object(Matching, "game/ReturnThirdArg29.c"),
            Object(Matching, "game/ReturnThirdArg30.c"),
            Object(Matching, "game/SextupledTriStream.c"),
            Object(Matching, "game/QuintupledTriStream.c"),
            Object(Matching, "game/QuadrupledTriStream.c"),
            Object(Matching, "game/DrawUnrolledTripledSmallTriStream.c"),
            Object(Matching, "game/ReturnThirdArg31.c"),
            Object(Matching, "game/ReturnThirdArg32.c"),
            Object(Matching, "game/ReturnThirdArg33.c"),
            Object(Matching, "game/ReturnThirdArg34.c"),
            Object(Matching, "game/ReturnThirdArg35.c"),
            Object(Matching, "game/QuintupledQuadStream2.c"),
            Object(Matching, "game/QuadrupledQuadStream2.c"),
            Object(Matching, "game/TripledSmallQuadStream2.c"),
            Object(Matching, "game/DrawUnrolledDoubledQuadStream.c"),
            Object(Matching, "game/ReturnThirdArg36.c"),
            Object(Matching, "game/ReturnThirdArg37.c"),
            Object(Matching, "game/ReturnThirdArg38.c"),
            Object(Matching, "game/ReturnThirdArg39.c"),
            Object(Matching, "game/ReturnThirdArg40.c"),
            Object(Matching, "game/QuintupledTriStream2.c"),
            Object(Matching, "game/NopCluster_800B9C20.c"),
            Object(NonMatching, "game/DrawWidgetGlyphGrid.c"),  # was fn_800B9C2C (0x800B9C2C, size 0x37C), genuinely unclaimed - first-time decompile. Real entry 0 of the 4-entry lbl_8024FFF0 glyph-draw dispatch table (see game/DrawActiveWidgetRecords.c's own top comment) - the per-cell glyph-quad draw step for one widget/text-box record's whole typewriter grid, called right after that function's own DrawWidgetBoxMesh call. Computes a real TEV_COLOR2 blend color (self's own +0x38 packed RGBA8 base color, optionally tinted by self's own +0x50 Vec4 via a real Gekko GQR2 dequantize/MulVec4InPlace/requantize island - see file's own top comment and kero_ps_math_asm_blocks memory), sets up TEV stage 0/1, then walks self's own +0x24 row-major glyph-pointer grid, decoding each non-NULL entry's real packed {advance:8, v:12, u:12} bitfield and calling DrawWidgetGlyphQuad(atlas, cursor, u, v) once (twice, offset by 1px, if self's own +0x20 flags bit 0x1 is set - a real disasm-confirmed shadow double-draw). See file's own top comment for the full field-by-field writeup; confirmed a pure register-pressure/stack-frame tie-break (retail uses 1 more non-volatile GPR), not a logic gap.
            Object(NonMatching, "game/DrawWidgetGlyphQuad.c"),  # was fn_800B9FA8 (0x800B9FA8, size 0x1BC), genuinely unclaimed - first-time decompile. The real per-glyph single-quad GX emission primitive called from game/DrawWidgetGlyphGrid.c's own per-cell loop - see file's own top comment for the full TL/TR/BR/BL vertex-emission writeup (a near-twin of game/DrawTextGlyphs.c's own DrawGlyphQuadsForAtlas, same FontAtlasContext.atlasCellWidth/unk2A UV-scale fields). confirmed a pure register-allocation tie-break (retail picks r6/r7 for 2 scratch temps, this compile picks r4/r3), not a logic gap; see file's own top comment for the fix attempts.
            Object(NonMatching, "game/DrawWidgetBoxMesh.c"),  # was fn_800BA164 (0x800BA164, size 0x604), genuinely unclaimed - first-time decompile. The shared widget/text-box resource-load-record manager's per-record 9-slice tiled background-panel MESH draw step, called as DrawWidgetBoxMesh(record+0x10) from game/DrawActiveWidgetRecords.c's own draw loop right after its BindTextTexture call. Sets up TEV stage 0, then streams a full 9-slice quad grid (real GXBegin(GX_QUADS,...) vertex-count formula confirmed via disasm) directly to the GX FIFO via GXPosition3f32/GXTexCoord2s16, using the real lbl_80250000 3x3 atlas-cell-origin table. Real 1-arg void signature confirmed via ground-truth disasm; see file's own top comment for the full algorithm writeup and honest match-residual note (large hand-derived function - m2c could read its structure but not produce portable C).
            Object(Matching, "game/sweep/sweep_800BA768.c"),
            Object(Matching, "game/HistoryRingBuffer.c"),
            Object(Matching, "game/DrawableQuadSetters.c"),
            Object(NonMatching, "game/ToggleRecordFlagAndTeardown.c"),  # was unclaimed. Toggles a record's 0x20-flag-bit-0x20 state, freeing/setting +0x24/+0x60/+0x64/+0x70 fields and firing MaybePlayUISound on the "not yet set" path. raw_bytes_match 4/45 (2 relocation-order diffs, real logic 100% correct) - honest FPU-vs-GPR instruction-scheduling tie-break, see file's own comment for the fix attempts. MaybePlayUISound is a param-discarding thunk (see file's own comment) - this call site's own 2-arg extern is independent of MainMenuState.c's 1-arg one, not a real conflict.
            Object(Matching, "game/FreeRecordHeapBuffers.c"),
            Object(NonMatching, "game/AllocWidgetRecord.c"),  # GameHeapAlloc's real canonical header (game/GameHeap.h, u32 not unsigned int - same type, just spelled differently) triggered an unrelated register-allocation tiebreak elsewhere in this function (same size, 8 words differ) - flipped from Matching rather than chase a pure codegen tiebreak.
            Object(NonMatching, "game/FreeAllWidgetRecords.c"),  # previously fully-unclaimed (0x800BB260, size 0xCC). Tears down every active record in the shared lbl_8029C188 resource-record manager (same 0-based record-walk/field offsets as ResetResourceRecordManager.c's own release loop, same per-record teardown as FreeRecordHeapBuffers.c) without freeing the manager itself, then resets its cached resource slot via ResetResourceSlotToUnloaded. Real 0-arg signature confirmed via ground-truth disasm, matching every real caller (game/CharacterSelectState.c, game/LevelStateExit.c, game/SaveSlotSelectState.c, and several other state init/exit handlers). 98.63% fuzzy - real logic 100% confirmed, remaining gap is a pure r30/r31 mgr-vs-record register-allocation swap (see file's own doc comment for the fix attempts, including a 7400+-iteration permuter run).
            Object(NonMatching, "game/DrawActiveWidgetRecords.c"),  # previously fully-unclaimed (0x800BB32C, size 0x268), first-time decompile - see file's own top comment. Per-frame DRAW step (SetChannelMtx/BindTextTexture/a glyph-draw dispatch) for every active record in the shared lbl_8029C188 resource-load-record manager, called once per frame from many *StateUpdate.c handlers always AFTER that same state's own fn_800BB594() call - the render-side sibling of that tick function (shares its own +0x70 phase field). Real 0-arg signature confirmed via ground-truth disasm, matching the pre-existing header/every real caller.
            Object(NonMatching, "game/fn_800BB594.c"),  # fn_800BB594 (0x800BB594, size 0x1F4): previously fully-unclaimed, first-time decompile - see file's own top comment. Real 2-arg (s32 flags, f32 dt) per-frame driver for every active record in the shared lbl_8029C188 resource-load-record manager - real signature confirmed matches the pre-existing header/every real caller (game/CharacterSelectState.c, game/CourseSelectStateUpdate.c) via ground-truth disasm; also fixed a stale wrong 1-arg extern/call in game/MaybeUpdateSlideshowState.c that was passing `&g_padStatus->trg` and dropping `dt` entirely (confirmed via direct retail disasm at that call site: real bytes pass `g_padStatus->trg` by value plus a fixed 1/30 dt, same convention as every other caller). See file's own top comment for the per-record phase/countdown state machine.
            Object(NonMatching, "game/ResetResourceRecordManager.c"),  # releases/reallocates the lbl_8029C188 resource-record manager, 85.39% fuzzy (up from 80.9% - fixed a real +0x10 record-offset bug in the release loop found while landing game/fn_800BB594.c) - see this file's own top comment
            Object(Matching, "game/AccessBitfieldFlagRecord.c"),
            Object(Matching, "game/sweep/sweep_800BC148.c"),
            Object(Matching, "game/SetWidgetEntryFlags.c"),
            Object(Matching, "game/AppendWidgetEntry.c"),
            Object(NonMatching, "game/fn_800BC168.c"),  # fn_800BC168 (0x800BC168, size 0x2E8): previously fully-unclaimed, first-time decompile - see file's own top comment. Per-record update step for the shared pad-trigger/popup-handle manager blob at lbl_8029C190 (game/OSInternalStateGap1a.c), called once per active record by game/fn_800BC998.c. Real 0..1 grow/shrink animation plus a small cursor-navigation sub-machine over an array of up to 8 selectable sub-items; struct/field semantics only partially confirmed (offsets cross-checked against game/fn_800BC618.c and the already-landed game/fn_800BC10C.c, which read/write several of the same offsets) - left as raw offset casts. NonMatching - real compiled size 0x2E0, 8 bytes short of retail's 0x2E8: every branch target/callee/global is confirmed correct via direct objdump-vs-retail-disasm comparison (verify against `build/GKREB2/src/game/fn_800BC168.o`, NOT `build/GKREB2/obj/...` - the latter is dtk's own retail-bytes extraction and will always look "correct" regardless of source content, a mistake made and caught during this session), remaining gap is a register-allocation/instruction-count tie-break in the +0x20 grow/shrink clamp block (retail keeps both float constants preloaded across the fmadds/fnmsubs and reuses one register across the reload+compare; several equivalent-logic rewrites tried, none closed it) - not chased further.
            Object(Matching, "game/PadTriggerPopupRecord.c"),
            Object(NonMatching, "game/AllocPadTriggerPopupRecord.c"),  # previously fully-unclaimed, first-time decompile. ~25 real call sites - real 0-arg allocator for the shared pad-trigger/popup-handle manager (lbl_8029C190). See file's own top comment.
            Object(Matching, "game/ReleaseAllPadTriggerPopupRecords.c"),
            Object(NonMatching, "game/UpdateActivePadTriggerPopupRecords.c"),  # fn_800BC998 (0x800BC998, size 0xA0): previously fully-unclaimed, first-time decompile - see file's own top comment. Real per-frame driver for every active record in the shared manager blob at lbl_8029C190 - calls fn_800BC168 on each active record and retires it (clears its slot bit) once fn_800BC168 reports "fully closed" (record's own +0x28 flags bit 0x10). NonMatching - real compiled size is byte-exact 0xA0, and the ONLY diff against retail (verified via `build/GKREB2/src/game/fn_800BC998.o`) is a pure 4-register swap tie-break (base/cursor/mask/notBit each land in a different one of r26/r28/r29/r30 than retail) - every instruction/operand/branch-target otherwise identical. Logic TRUE, byte-match blocked purely on register allocation.
            Object(NonMatching, "game/ResetPadTriggerRecordManager.c"),  # releases/reallocates the lbl_8029C190 pad-trigger/popup-handle record manager, 97.5% fuzzy (pure register-swap residual) - see this file's own top comment
            Object(Matching, "game/MaybeInitActorVec6AndAngleFields.c"),
            Object(Matching, "game/fn_800BCBF8.c"),
            Object(NonMatching, "game/fn_800BD6A8.c"),  # fn_800BD6A8 (0x800BD6A8, size 0x94): ballistic-style trajectory computation, X/Z use velDir*speedFactor+base, Y folds in -0.5*gravity*speedFactor^2. Was previously unclaimed; real caller confirmed. 2/37-instruction residual (pure register-allocation tiebreak on the final position-copy store order).
            Object(Matching, "game/AimTrailMarkerSetup.c"),
            Object(Matching, "game/sweep/sweep_800BEC50.c"),
            Object(Matching, "game/sweep/sweep_800BEC88.c"),
            Object(Matching, "game/MaybeAdvanceViewportTextScrollStatus.c"),
            Object(Matching, "game/ReleaseGameHeapResourceEntry.c"),
            Object(Matching, "game/MarkSlotType2.c"),
            Object(Matching, "game/AllocViewportState.c"),
            Object(Matching, "game/fn_800BF0A8.c"),
            Object(NonMatching, "game/DrawScoreboardMessageText.c"),  # fn_800BF0FC: first-time decompile (zero M2C_ERROR spots, no paired-single content). Message/scoreboard text-and-quad draw helper, dispatches on a "screen kind" selector to pick per-kind caption text/glyph tables and draw each player-name entry via DrawTextGlyphs, plus a highlight-quad row gated by a save-slot bitmask. NonMatching first pass, not chased to byte parity - see file's own comment.
            Object(NonMatching, "game/SetupHubTransitionHintWidget.c"),  # fn_800BFC14: allocates a hub-transition hint/message-box widget (fn_800BC6D0) and configures it per `flags` (0-16) via a real jump table (jumptable_80250268) - screen position, box-style byte, line count, and a per-language or fixed hint-line table fed to fn_800BC53C one line at a time; 2 cases gate a bit from g_currentSaveSlot's own 64-bit +0xB8/+0xBC field, another 4 cases loop over its set bits directly. Called from game/HubTransitionUpdate.c's `fn_800BFC14(mask, -1, growAmount)`. Logic/callees/tables confirmed correct via full disasm cross-check; NonMatching residual is register-allocation/scheduling in the sound-mask bit-test expressions and the per-case inline loops, not yet closed - see file's own comment. UPDATED 2026-09: all 8 raw offset casts against g_currentSaveSlot's own +0xB8/+0xBC fields converted to the shared SaveSlotData struct's ->hintSeenHi/->hintSeenLo fields (include/game/SaveSlotState.h) - re-verified raw_bytes_match-identical to pre-conversion baseline (no effect on the pre-existing residual).
            Object(NonMatching, "game/VsArenaStateCluster.c"),  # Fused from MaybeUpdateVsArenaState.c + UpdateVsArenaSetupState.c: address-contiguous (0x800C07FC-0x800C2E80), GAME_STATE_VS_ARENA (20)'s real update/setup-wizard pair - MaybeUpdateVsArenaState forwards (state, catchUpFrames) directly into UpdateVsArenaSetupState every call, unconditionally (see MaybeUpdateVsArenaState's own doc comment). No cross-file extern/global conflicts found (each file's own externs already agreed where they overlapped, e.g. g_padStatus). Both functions still NonMatching individually, unaffected by the merge - see each function's own doc comment for its real residual.
            Object(Matching, "game/GetNextPadSlot.c"),
            Object(NonMatching, "game/DrawVsArenaItemShop.c"),  # fn_800C3E7C (real address 0x800C3E7C, size 0xA94) - VS Arena GET READY item-shop draw routine, operates on the same VsArenaSetupState struct as UpdateVsArenaSetupState.c/MaybeInitVsArenaState.c. Was 61.6% fuzzy. UPDATED 2026-09-10: extracted the repeated icon-table lookup (10 call sites) into a static array-indexed helper (GetRenderSlotIcon) that matches retail's real addressing mode instead of compiling to a computed-index lwzx - 498->464 real mismatches. UPDATED 2026-09-11: retyping g_activeStockedItemTable as a real StockedItemEntry* and indexing it with `[id].desc` instead of a raw `*(void**)(base+id*8+4)` cast closed 17 more (464->447) - see [[kero_exploded_struct_to_array_pattern]]. UPDATED 2026-09-19: replaced every raw `lbl_802502B0 + N` byte-pointer cast reaching past that symbol's own 0x50-byte bound with real array indices into the actual neighboring .data objects (lbl_80250300/lbl_80250358/lbl_802506E8/lbl_802509C8) - closed 31 more mismatches (65.22%->66.19% fuzzy). Remaining gap is a pre-existing documented color-computation scheduling tie-break plus some base-pointer-caching choices not fully chased - see file's own comment.
            Object(NonMatching, "game/MaybeExitVsArenaState.c"),  # MaybeExitVsArenaState (0x800C4CA4, size 0x1A4): previously-unclaimed gap, already real-named via symbols.txt but with an unimplemented header. GAME_STATE_VS_ARENA (20)'s real exit handler. If VsArenaSetupState's own +0x42 byte is nonzero, a real 4-hole loop copies per-hole play-state fields into g_levelTransitionParams' own per-player record array (the inverse direction of game/MaybeExitVsSetupState.c, which reads that array) and, duplicating the same "last iteration wins" pattern, into g_currentSaveSlot's own real "recently used key cache"/"Shop item-collection counters" fields. Then the same GameHeapFree teardown as the other 5 state-exit handlers landed this session (clears ALL pad slots here, mask 0x1f, not just slot 1). NonMatching, honest first-cut only, 94/116 real word diffs - not close, real interleaving/register-reuse order differs substantially from retail despite every field/value being confirmed correctly sourced. See file's own top comment.
            Object(NonMatching, "game/MaybeInitVsArenaState.c"),  # MaybeInitVsArenaState (real address 0x800C4E48, size 0xBE4) - real init for GAME_STATE_VS_ARENA, allocates the VsArenaSetupState struct UpdateVsArenaSetupState.c/fn_800C3E7C.c read. Remaining gap is retail saving one more callee-saved GPR (r24-r31 vs our r25-r31), not yet root-caused, see file's own comment for the 3 real bugs already fixed.
            Object(NonMatching, "game/SoundTestStateCluster.c"),
            Object(Matching, "game/fn_8004EA90.c"),  # fn_8004EA90 (0x8004EA90, size 0x58): initializes the fixed global record lbl_80263AF0 (not a passed pointer) with pooled float constants and the function's own 5 s32 + 2 float args. Was previously unclaimed - TRUE 0 diff confirmed, no real caller independently confirmed.
            Object(NonMatching, "game/MaybeSpawnMarkerDecalSlot.c"),  # fn_800C6F68 (0x800C6F68, size 0x1B4): 4th fn landed from the same previously-unclaimed gap as game/ClipPolygonAgainstPlane.c (see that file's own comment) - but, unlike the other 3 (a box/mesh clip+ray-query subsystem), this one is its own thing: appends a new marker-decal slot to a fixed 0x40-capacity array, lazily allocating a vertex-record list via fn_8012F588 (real 3-arg signature, already confirmed via game/MaybeFlushActorMarkerQueue.c's identical call), computing 5 corner-delta values via a real paired-single dot-product asm island (hand-transcribed, not hand-derived as scalar C, to avoid silently miscomputing), then handing them to fn_800C98C0 (real 4-arg signature already confirmed via game/fn_8004E574.c/game/MaybeDrawActorMarkerGeometry.c's own landed calls - m2c guessed a bogus 14-argument call here from live-but-unused registers, a real instance of the over-guessing bug class this project's playbook warns about). Only commits the new slot if fn_800C98C0 produced any vertex-record words. NonMatching - control flow/fields/callees confirmed correct via disasm.
            Object(NonMatching, "game/MaybeQueryOctreeNodeForRayHits.c"),  # fn_800C711C (0x800C711C, size 0x3AC): 3rd fn landed from the same previously-unclaimed gap as game/ClipPolygonAgainstPlane.c (see that file's own comment). A recursive fixed 8-ary octree walk (real `OctreeNode` struct: children[8] array when not a leaf, AABB extentMin/Max, isLeaf flag @0x46 - a DIFFERENT, unrelated struct/cluster from game/CollisionNode.h's own sibling-linked BSP octree). Leaf nodes defer to still-undecompiled fn_800C74C8 (a large Moller-Trumbore-style ray-vs-mesh barycentric intersection test, left as an opaque extern - too complex for this pass); non-leaf nodes test each of 8 children's AABB against the query's center+/-radius (hand-derived from 6 fcmpo+cror `>=`/`<=` pairs m2c can't decode) before recursing. Retail manually unrolls this exact test 4 levels deep before using real recursion for anything past that (confirmed via full disasm cross-check - all 4 levels are byte-identical duplicated blocks); written here as plain single-level real recursion instead (behaviorally identical, not a byte-exact port attempt). game/fn_800C7A3C.c (still undecompiled, one of this cluster's remaining unclaimed functions) is a confirmed caller, but its own real 4th-argument shape is ambiguous without decompiling ITS OWN caller (fn_800BE478, out of scope) - not attempted this pass. NonMatching - control flow/fields confirmed correct via disasm.
            Object(NonMatching, "game/MaybeAppendVisibleMeshFaces.c"),  # fn_800C91EC (0x800C91EC, size 0x488): 2nd fn landed from the same previously-unclaimed gap as game/ClipPolygonAgainstPlane.c (see that file's own comment). For each triangle/quad face of a mesh (node->0x48/0x4c triangle list, node->0x4a/0x50 quad list, vertex pool at node->0x2d4), clips the face against `planeCount` planes via ClipPolygonAgainstPlane (ping-ponging 2 scratch ClipVertex buffers), using the clip result purely as a boolean visibility test - confirmed via disasm that on success it appends the face's ORIGINAL unclipped vertices to outCtx's vertex-record list (same "kind word + 0x14-byte vertex records" shape as game/MaybeDrawActorMarkerGeometry.c's own vertexBuf), not the clipped geometry. A planeCount==6 special case skips a full clip in favor of a cheap backface-normal-dot cull against planes[5]; otherwise a simpler normal.y>0 facing test gates the clip. Fixed a real m2c bug: this function is void, not f32 - m2c's return-type guess came from a leftover f1-adjacent value at one exit, but the real prologue never touches f1 as a parameter, and all 9 real call sites (inside still-undecompiled fn_800C7AFC) discard r3/f1 after the `bl`. NonMatching - control flow/fields/callees confirmed correct via disasm; paired-single dot-product/cror-combined comparisons hand-derived as plain C, not reproduced instruction-for-instruction.
            Object(NonMatching, "game/ClipPolygonAgainstPlane.c"),  # fn_800C9674 (0x800C9674, size 0x154): first-time decompile of a previously fully-unclaimed 0x2860-byte gap (0x800C6F68-0x800C97C8) sitting right between game/SoundTestState.c and this file. Sutherland-Hodgman polygon clip against a single plane (5-float ClipVertex, real Plane type reused from game/PlaneOutcode.h) - real caller shape (game/fn_800C91EC.c, still undecompiled) ping-pongs 2 scratch vertex buffers across a plane list, the classic multi-plane clip loop. Confirms this whole gap is a box/mesh-vs-planes clip+draw subsystem (matches game/ComputePointPlaneOutcode.c's own doc comment identifying this cluster's orchestrator as fn_800C7AFC), NOT related to the neighboring sound-test menu cluster it happens to sit next to in address space - that hypothesis is REFUTED. m2c can't decode the paired-single dot/lerp math (ps_mul/ps_madd/ps_sum0/ps_madds0); hand-derived from disasm instead. NonMatching - control flow and every field/global confirmed correct via disasm, exact paired-single register shape not reproduced, not chased further.
            Object(Matching, "game/ClassifyBoxVsPlanes.c"),
            Object(Matching, "game/sweep/sweep_800C98C0.c"),
            Object(Matching, "game/fn_800C98EC.c"),
            Object(NonMatching, "game/fn_800C99F0.c"),  # per-node plane/triangle distance calc fn_800C98EC's own candidate-list walk calls; previously fully-unclaimed gap (0x800C99F0-0x800C9F34).
            Object(NonMatching, "game/fn_800C9F34.c"),  # GroundProbeTreeNode 8-ary AABB tree walk feeding fn_800CA24C's own result list; previously fully-unclaimed gap (0x800C9F34-0x800CA1DC).
            Object(Matching, "game/CheckAabbOverlap.c"),
            Object(NonMatching, "game/fn_800CA310.c"),  # (0x800CA310, size 0xBD0): previously fully-unclaimed. Real ray/segment-vs-plane search fn_800CAEE0.c's own candidate-list walk calls; walks the same 2 GroundProbePlaneRecord arrays as game/fn_800C99F0.c/game/fn_800CB3FC.c (same struct/offsets) but with a genuinely different algorithm again: solves for the segment parameter `t` where the ptA->ptB segment crosses each record's own plane, rejecting near-parallel/backfacing/out-of-range hits before testing the resulting hit point against the record's shape. The quad array's own search additionally retries via 2 ad-hoc sub-triangles (ComputeTriangleNormal-derived, same diagonal split as fn_800CB3FC.c's own GROUND_PROBE_QUAD_HEIGHT) when its main 4-edge quad test fails, gated on the newly-confirmed GroundProbePlaneRecord::quadFallbackFlags bit 0. Real `outHit` param is `Vec *` (a genuine ray/segment hit point), not the originally-guessed `f32 *` - fixed at game/fn_800CAEE0.c's own call site and game/fn_80011BA8.c's own (undersized-stack-buffer) call site too, both confirmed via disasm. NonMatching first pass - real struct/algorithm/control-flow confirmed via full ground-truth disasm cross-check; 4 hand-transcribed paired-single asm blocks (2 macro pairs, GroundProbeAsm.h) each reserve several FPRs across the whole function per kero_asm_block_register_reservation_leak, so a large register/stack-slot-numbering residual is expected. See file's own comment.
            Object(Matching, "game/fn_800CAEE0.c"),
            Object(NonMatching, "game/FindNearestOctreeNode.c"),  # (0x800CAFAC, size 0x448): previously fully-unclaimed, was fn_800CAFAC. Recursive fixed 8-ary octree nearest-node search reusing the same OctreeNode layout (game/OctreeNode.h) as the unrelated game/MaybeQueryOctreeNodeForRayHits.c cluster, but a separate octree instance serving this file's own already-landed callers (game/FindNearestNodeAndCacheResult.c/game/FindNearestNodeAndStoreResult.c). Leaf nodes defer to now-landed fn_800CB3FC (real 3-arg signature confirmed via disasm at all 5 real call sites); non-leaf nodes test each of 8 children's XZ extent against `point` before recursing, picking whichever child search lands closest to `point`'s Y (real out-of-line `fabsf`, not the `__fabsf` intrinsic - see file's own top comment). Retail manually unrolls this exact test 4 levels deep before using real recursion for anything past that (confirmed via full disasm cross-check, all 4 levels byte-identical) - written here as plain single-level real recursion instead, same choice as game/MaybeQueryOctreeNodeForRayHits.c's own sibling walk. NonMatching by construction - control flow/fields/callees confirmed correct via disasm, not a byte-exact port attempt. See file's own comment.
            Object(Matching, "game/fabsf.c"),
            Object(NonMatching, "game/fn_800CB3FC.c"),  # (0x800CB3FC, size 0x354): previously fully-unclaimed. Real leaf point-vs-node test game/FindNearestOctreeNode.c's own leaf case tail-defers to; walks the same 2 GroundProbePlaneRecord arrays as game/fn_800C99F0.c (same struct/offsets, confirmed via disasm) but with a genuinely simpler, DIFFERENT algorithm: gates each record on normal.y>0, tests point-in-shape via a fixed-XZ-axis (not dominant-normal-axis) cross-product test, and on a match solves the plane equation for the ground HEIGHT at the query point's XZ (not a plane-distance magnitude). The quad array's height re-derives a true flat sub-triangle normal via game/ComputeTriangleNormal.c (0x80140B4C, confirmed real signature/args at this call site including its m2c-dropped 4th "v3" arg) rather than trusting the quad's own averaged normal field. 2 hand-transcribed asm blocks (GROUND_PROBE_TRI_HEIGHT/GROUND_PROBE_QUAD_HEIGHT) reproduce retail's exact paired-single register program; the portable-C point-in-triangle/quad tests share the same known asm-block-register-reservation residual as game/fn_800C99F0.c's own doc comment describes, plus the resulting bigger callee-saved FPR footprint (f23-f31 vs retail's f29-f31) shifts most stack-relative offsets even where the underlying logic is byte-for-byte identical. See file's own comment.
            Object(Matching, "game/fn_800CB750.c"),
            Object(NonMatching, "game/FindNearestNodeAndCacheResult.c"),  # fn_800CB860: 93.3% fuzzy - runs FindNearestOctreeNode's own node search against a point, pre-loading its out-record's distance field with the lbl_8029F13C sentinel; on success copies the found node's leading 4 floats into the shared lbl_80269940 cache and its kind byte into arg0+0x370. Sole residual is a 1-instruction sda21-load scheduling tie-break (hoisted 3 instructions earlier in retail), not chased further - see file's own comment.
            Object(NonMatching, "game/FindNearestNodeAndStoreResult.c"),  # first-time decompile of a previously fully-unclaimed gap; a sibling of game/fn_800CB860.c writing results into ctx+0x360 instead of the shared lbl_80269940 cache. Real 3-arg signature confirmed via ground-truth disasm (several existing K&R-style callers pass 4-5 args, matching this project's established K&R-call convention). NonMatching, 7/38 word-diffs, same length as retail - same sda21-load scheduling tie fn_800CB860.c's own comment documents, see file's own comment.
            Object(Matching, "game/ForwardTwoValuesHandlerCluster_800CB970.c"),
            Object(Matching, "game/AmbientSoundChannel.c"),
            Object(Matching, "game/LoadSongBank.c"),
            Object(NonMatching, "game/AmbientSoundChannel_2.c"),  # MaybePlayAmbientTrack (was fn_800CC690): loads and starts an ambient/music track on a given channel slot - found while chasing the language-select screen's sound-effects path (called twice from GameBoot.c right after the language-select confirm). RESOLVED 2026-09-04: g_ambientSoundChannelState is really an 8-entry array (0x40/8), not the single-slot struct this file's own comment used to assume - now reconciled into one shared AmbientSoundChannelState type (include/game/AmbientSoundChannelState.h) used by both this file and game/AmbientSoundChannel.c. 12/57 raw diffs: fixed a real m2c misread (dedup check/cache used track[1] instead of track[0], see the function's own comment) that closed a field-offset mismatch; the remaining gap is a plain lwzu-addressing-mode register tie-break. Several sub-calls not landed themselves.
            Object(NonMatching, "game/LoadAndPlayAmbientTrackFromDvd.c"),  # fn_800CC770 (0x800CC770, size 0x94): first-time decompile of a previously fully-unclaimed gap, address-contiguous sibling of MaybePlayAmbientTrack above. Loads/starts a track via LoadDvdAssetEntry instead of that sibling's own streaming-decode path. See file's own top comment.
            Object(NonMatching, "game/StopAmbientTrack.c"),  # 85.21% - was falsely flagged Matching/"TRUE 100%" (found via periodic audit; a prior agent's own re-verification claim was also wrong - see file's own doc comment for the real 6-diff residual).
            Object(NonMatching, "game/ActorInitValueSecondHopTargets.c"),  # 3 of 4 functions still byte-exact; ForwardOffsetToThunk800CD5B4 now calls its real canonical 0-arg ForwardToSndRemoveEmitter (game/sweep_800CD5B4.h) instead of a fake 1-arg local extern, dropping a genuine dead computation retail's own bytes still perform - flipped this whole file to NonMatching (retail's own bytes still get linked via the asm override, zero DOL risk) rather than keep a second signature or a volatile hack to force byte-parity.
            Object(NonMatching, "game/SpawnActorMarker.c"),  # fn_800CC190: allocates a type-0xD actor and spawns a marker on it - `arg1` is a real but unused ABI parameter forwarded straight through as AllocActor's own initData argument. Marker position is the actor's own position optionally summed with a linked node's (actor->next) same fields. Sole residual is a whole-function f0-vs-f4 scalar-float register-class tie-break, not chased further - see file's own comment.
            Object(Matching, "game/InvokeMarkerCallbackA.c"),
            Object(Matching, "game/LevelExitDebugFlagAndSoundThunks.c"),
            Object(Matching, "game/InvokeMarkerCallbackD.c"),  # PlaySfxPanned's real canonical params are (s32,s32), not (u16,u8) - the narrower types cost spurious masks at both this file's own ForwardToSndFXStartEx call AND its sole external caller (OpForwardTwoValues6). rawdiff IDENTICAL.
            Object(NonMatching, "game/InvokeMarkerCallbackE.c"),  # same reason as InvokeMarkerCallbackD.c above.
            Object(Matching, "game/ForwardToInvokeSoundFnWithCriticalSectionCategory0x40.c"),  # same fix as InvokeMarkerCallbackD.c above: real canonical params are (s32,s32). rawdiff IDENTICAL.
            Object(Matching, "game/ForwardVoidCallToGetSoundModeByte.c"),
            Object(Matching, "game/fn_800CD028.c"),
            Object(Matching, "game/fn_800CD290.c"),
            Object(Matching, "game/InvokeMarker.c"),
            Object(Matching, "game/SetTextWindowBuffer.c"),
            Object(Matching, "game/HeapFreeThunk.c"),
            Object(Matching, "game/CreateTextWindow.c"),
            Object(Matching, "game/MaybeSetUnlockFlag.c"),
            Object(Matching, "game/PersistentGameState.c"),
            Object(Matching, "game/DolphinRuntimeState.c"),
            Object(Matching, "game/OSInternalStateGap1a.c", extra_cflags=["-sdata 12", "-sdata2 12"]),
            Object(Matching, "game/OSInternalStateGap1c.c"),
            Object(Matching, "game/OSInternalStateGap6a.c"),
            Object(Matching, "game/OSInternalStateGap6b.c"),
            Object(Matching, "game/sweep/sweep_800FE98C.c"),
            Object(Matching, "MSL/cosf.c"),
            Object(Matching, "OdemuExi2/DebuggerDriver.c", mw_version="GC/1.2.5n", extra_cflags=DEFERRED_INLINE_CFLAGS),
            Object(Matching, "game/fn_8012C5C4.c"),
            Object(Matching, "game/BuildAabbCorners.c"),
            Object(NonMatching, "game/fn_8012C874.c"),  # 14/32 real word diffs, register-allocation tie - see file's own doc comment for what was tried.
            Object(Matching, "game/BuildNodeWorldAabbCorners.c"),
            Object(Matching, "game/ReleasePoolNode.c"),
            Object(Matching, "game/DvdReadMode.c"),
            Object(Matching, "game/NopCluster_80135218.c"),
            Object(NonMatching, "game/fn_80142950.c"),  # fn_80142950 (0x80142950, size 0x7C): given a 4-component vector a, scales a[0..2] by -1/sumSquares and a[3] by +1/sumSquares (a real sign asymmetry, no sqrt - normalizes by squared magnitude not magnitude). Was previously unclaimed, 2 real call sites confirmed (0x80138c28 and a sibling) both themselves still fully unclaimed.
            Object(NonMatching, "game/BuildRotationMatrices.c"),  # fn_80141FA0/fn_80142080/fn_801420F8/fn_80142170: TRUE 100%. fn_801421E8/fn_80142330 (3-angle combined-rotation builders, twin functions with different sign/rotation-order convention): declaring locals cos-before-sin (retail's real SinCosPoly stack-slot layout is cos-then-sin per angle even though the call passes sin first) closed 56->49/55->48 diffs; remaining gap is a mult/load scheduling tie in the 9-cell fill. AxisAngleToMtx44 (was fn_80142474): builds a 4x4 pure-rotation matrix from axis+angle via Rodrigues' formula and SinCosPoly - NOT the SDK's PSMTXRotAxisRad (checked pikmin2's mtx.c, materially different - normalizes the axis internally). Called from game/DrawItemListSetup.c (found+fixed 2 real bugs there: a missing 3rd argument, a Mtx44-vs-f32[4] stack-buffer-overflow in the caller output local). Merged with the former game/AxisAngleToMtx44.c/game/MtxInverseAffine.c: both real address ranges are exactly contiguous and share the identical kMtxOne/kMtxZero sda21 literal-pool addresses, strong evidence they were one retail TU (2026-09-10 fuse; that split's own configure.py Object() line was a stale duplicate referencing a filename that no longer exists on disk - removed 2026-09-17, no functional change). 2026-09-17: caching kMtxOne/kMtxZero into locals instead of reloading at each of the 6 zero/one field stores, plus reordering the 9-cell fill to match retail's real value-computation/store sequence (defers the dst[1][1] diagonal term until after dst[2][1], matches retail's real reload-from-src pattern for y/z), closed the 24-byte size gap entirely (56->50/72 raw diffs) - remaining gap is a pure register-allocation/scheduling tie, permuter dispatched. fn_8014257C: TRUE 100%, 123/123 instructions - inverts an affine row-vector transform matrix (cofactor/determinant + -(t.R^-1) translation row), NOT the SDK's PSMTXInverse (different algorithm/convention). The shared one/zero sda21-constant register allocation and row-3 translation computation needed a decomp-permuter assist to find (a hand-written logically-equivalent version plateaued at 24/123 mismatches).
            Object(NonMatching, "game/QuatSlerp.c"),  # QuatSlerp (was fn_80142A94) - the 2nd of MaybeEvaluateAnimChannel's own 2 previously-unclaimed helpers (see that file's own comment). Real spherical linear interpolation between two 4-component quaternions, confirmed via direct disasm of its own body (a real dot-product-of-4/acos/sin/lerp-fallback/shorter-arc-flip sequence, textbook slerp) AND the real call site in game/MaybeEvaluateAnimChannel.c (a genuine 4-float quaternion pointer on each side, not the earlier pass's guessed 3-float "rot"). Calls fn_801405CC directly (a local extern, not that function's own `(void)` header - see this file's own top comment for why) for arccos, and fn_80140A30 (existing header) for sin. NonMatching first pass - the acos/sin polynomials aren't independently byte-matched, only their real call-site behavior.
            Object(NonMatching, "game/QuatToMtx44.c"),  # QuatToMtx44 (was fn_8014323C) - converts a unit quaternion into a 4x4 pure-rotation matrix via the standard formula; confirmed via direct disasm (straight-line paired-scalar arithmetic, no branches/calls). Called from game/MaybeEvaluateAnimChannel.c with either QuatSlerp's own output or a raw un-interpolated keyframe quaternion. Also lands fn_80143340 (0x80143340, size 0x74, address-contiguous right after) - previously unclaimed: builds a quaternion from an axis-angle Vec4 via the standard `xyz*sin(angle/2), cos(angle/2)` formula, depending on the still fully-unclaimed fn_801408F4 (a real sincos-style helper, kept as an opaque extern) - 68.28% fuzzy.
            Object(Matching, "game/HermiteBasis.c"),
            Object(Matching, "amcstubs/AmcExi2Stubs.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/NopGameStateSentinel.c"),
            Object(NonMatching, "game/fn_800063B4.c"),  # Also lands fn_80006360 (0x80006360, size 0x54, address-contiguous right before) - previously unclaimed: fades g_screenFadeOverlay from lbl_80164850 to lbl_80164860 (Champion mode's fade colors), kind 2, then sets easing type 2. 6/24-instruction residual (independent-instruction scheduling tie) - flipped this whole file to NonMatching for that one function; fn_800063B4 itself individually re-verified TRUE 0 diff, unaffected.
            Object(NonMatching, "game/SetCurrentSlotFlag0x92.c"),  # MaybeSetCurrentSlotFlag0x92 (was fn_800063F8): real logic 100% correct, but unusually retail ITSELF uses indexed stbx here (opposite direction of the usual indexed_load_store_plateau) - not fixable via the struct-array-subscript technique that fixed its siblings, not chased. No incoming args - reads current player index at g_levelData+0xE, sets that player record's +0x92 flag (stride 0xA0).
            Object(Matching, "game/fn_80006414.c"),
            Object(Matching, "game/IncrementStickyErrorCounter.c"),
            Object(Matching, "game/AddPlayerSlotFloatDelta.c"),
            Object(NonMatching, "game/fn_80006AA4.c"),
            Object(Matching, "game/fn_8000716C.c"),
            Object(Matching, "game/RecordPlayerTurn.c"),
            Object(Matching, "game/fn_80007700.c"),
            Object(NonMatching, "game/DrawDebugHighlightRect.c"),    # part of UpdateLevelState's camera-relative UI billboard rect draw group (MaybeGetViewportRect/fn_80131F4C/fn_8014257C/TransformPoint/fn_80007774/fn_80128568/MaybeSetViewportRect). actorObj/f/g are dead. Builds a camera-relative channel matrix (fn_80131F4C x2, fn_8014257C affine-invert x2 with a Z-column negate on the camera inverse, fn_801402A8 concat), converts a rect6 {x,y,w,h} + 4 screen corners (a=left,b=top,c=right,d=bottom) into 4 3D points via a computed scale+rounded-center-pixel, transforms them (TransformPoints - real 4-arg signature, m2c wrongly kept 6 leftover-FPU-register trailing floats as extra args, same bug class documented elsewhere in this project), then draws them as a triangle-strip quad with a fixed red/yellow/green/cyan per-corner color gradient (a debug/selection-highlight rect). Real logic/every field+global reference confirmed via disasm. 80.39% fuzzy match - the 5 Mtx44 locals needed `__attribute__((aligned(16)))` to reproduce retail's real dynamic-stack-alignment prologue (clrlwi/subfic/stwux instead of a plain stwu), which alone closed the bulk of the gap (240->96 real word diffs). Remaining gap is retail's own local stack-slot ORDERING among the 5 Mtx44 buffers (same logical operations, different absolute stack offsets) - 2 declaration-order permutations tried and both regressed slightly, reverted. Also carries the same accepted MWCC-anonymous-vs-named-pooled-double-constant gap documented for game/FloatSplitUtil.c's `(s32)` cast magic constant.
            Object(Matching, "game/LevelState.c"),  # InitLevelState: statement order fix (g_screenFadeOverlay.flags |= 1 before g_textClearColor = 0, matching retail's real address-computation-first scheduling) closed the last 7/144-instruction residual. rawdiff IDENTICAL.
            Object(NonMatching, "game/DrawFormattedLevelMessage.c"),  # called once per frame from UpdateLevelState as fn_8000D988(ctx[0x861B], (s8) ctx[0x861A]); no-op unless b>=0. Formats a message via sprintf using the current language's format string (lbl_8016A0A0[lang*3+0], a real 6-language x 3-field table - game/sweep_data/sweep_data_801696EC.c) and lbl_8029BCC0[b], draws it, then draws that language's fixed line-1/line-2 text (lbl_8016A0A0[lang*3+1]/[lang*3+2]) - line-2 skipped when its string is empty. DrawText's real 2nd arg (0xF2F264FF, a packed color) is confirmed via disasm to be a plain s32 GPR value, not a float - m2c's own guess conflated it with the float scale/position args. 85.18% fuzzy match. 2 real fixes: the sprintf buffer is exactly 0x100 bytes (m2c's own frame-size guess was 8 bytes too big); testing `b<0` compiles to a plain `mr.` in retail (no separate sign-extend) since it trusts the s8 param arrives pre-extended - matched by testing the raw param directly. Remaining gap: retail computes lbl_8029BCC0's address via a full lis+addi instead of the single-instruction `@sda21` form our fresh compile picks for this same 8-byte .sdata array (every OTHER .sdata2 scalar in this file matches via sda21 fine) - a data-classification-threshold quirk for this one array, not chased further (forcing it through an indirect pointer didn't change it either).
            Object(Matching, "game/DrawIndexedLevelBox.c"),
            Object(NonMatching, "game/LevelStateUpdateAttractMode.c"),  # MaybeUpdateLevelStateAttractMode (real address 0x800977A8, size 0x664) - game state 0x10 (GAME_STATE_ATTRACT_MODE)'s update. Real sibling of game/LevelStateUpdate.c's own MaybeUpdateLevelState (same g_levelData blob/actor-manager-tick/trail-quantization structure) but structurally simpler - no message-pending branch, its OWN separate 10-entry per-state dispatch table (lbl_8016E77C, simpler 3-arg (ctx,pad,dt) call shape, confirmed via disasm - NOT champion's lbl_80164760+0x14 4-arg table), and a universal "any of A/B/X/Y/START/Z/R/L on ANY of the 4 pads instantly transitions to GAME_STATE_LOADING" check run every elapsed frame independent of the dispatch table's own return value (confirmed via 4x identical `andi. ,0x1f70` disasm blocks) - the strongest evidence found that this state is NOT real competitive "Attract Mode" gameplay; see include/game/GameState.h's own enum comment and game/HubTransition.c's own top comment for the full writeup. Several still-unnamed fn_ callees remain, and the message/caption-quad draw block's own render-slot record struct is kept as raw offset casts (real shape unconfirmed).
            Object(NonMatching, "game/LevelStateExitAttractMode.c"),  # MaybeExitLevelStateAttractMode (real address 0x80097E0C, size 0x20C) - game state 0x10's exit. Near-verbatim sibling of game/LevelStateExit.c's own MaybeExitLevelState (same per-player g_levelTransitionParams copy-out, same teardown sequence), with 3 confirmed real differences: no exit-reason-7 special case (always takes champion's "finisher list + fallback loop" shape), no conditional free at g_levelData+0x5F0 (Attract Mode's own init never allocates a DVD-asset handle there), and the final ambient-sound-channel sweep only resets channels 7-4 (not 7-2) plus clears g_textClearColor (which champion's own exit never touches). Residuals are register-number swaps, a redundant `remaining` GPR shadow-copy (same unclosed class as LevelStateExitStrokePlay.c), and one unchased structural gap in the finisher-loop's field access (see file's own comment - field0x17/field0x7C may belong to a real embedded sub-struct at PlayerRecord+0x14).
            Object(NonMatching, "game/LevelStateAttractMode.c"),    # MaybeInitLevelStateAttractMode (0x80098018, size 0x5B4) - game state 0x10's init. First-time decompile via m2c + disasm cross-check: real sibling of game/LevelState.c's own MaybeInitLevelState (same 0x86B0-byte g_levelData alloc, same course/mode byte copy from g_levelTransitionParams), but with no DVD-asset-streaming state machine at all - instead calls the SAME shared "populate scene from template list" helper (fn_800AD458) game/PicwickState.c/game/ShopState.c's own UI-screen inits use, passed the same per-course g_levelAssetTable entry (lbl_80167448[courseIndex]) champion's own DVD table references but used directly/synchronously. Also picks g_textClearColor from a small fixed palette keyed by the SAME "0x1D/0x1C special-case, else (courseIndex-8)/4" mapping champion's own DVD-table indexing uses (fn_800063B4, real 0-arg signature - reads g_levelData+0x85F0 itself), and does real per-player character/costume claiming (fn_8016E728 lookup + fn_800CC770/fn_800CCDE4) not present in champion's own init. fn_80134D70's real call args here were confirmed via ground-truth disasm (m2c's own guess dropped an argument); AllocScaleRecord is called with its real confirmed 0 args, unlike game/LevelState.c's own still-unfixed 2-bogus-arg call to the same address under its pre-rename name (fn_800A4AD8 - a latent argument-count bug there, out of scope here). Not yet raw_bytes_match-verified byte-exact; the per-entity scene-population loop's own template/spawn-record struct shapes are kept as raw offset casts (real layout not independently confirmed), and several callees remain unnamed fn_ placeholders.
            Object(NonMatching, "game/fn_8000E3A4.c"),    # fn_8000E3A4 (0x8000E3A4, size 0x1B5C): Champion-mode per-frame HUD/overlay draw pass, called from LevelStateUpdate.c/LevelStateUpdateStrokePlay.c/LevelStateUpdateAttractMode.c as fn_8000E3A4(ctx) (confirmed calling convention, not guessed). A long sequence of independently-gated HUD widget draws followed by a champion-mode sub-state switch on ctx+0x778 (the same field LevelStateUpdate.c tracks) dispatched via jumptable_80166420 (game/sweep_data/sweep_data_80164714.c - this function own internal switch, not a separate table). 2 real m2c bugs fixed: both cror eq,gt,eq sites (m2c guess was a plain ==, real disasm shows >=), and fn_800A5E64/fn_800A5D30 call sites extra float arguments trimmed to their real confirmed shapes (classic extra-live-register m2c artifact). NonMatching - our compile is smaller than retail real 7004 bytes (retail keeps ONE small reusable local widget-rect struct refilled at every draw call; ours allocates a distinct stack slot per call site, a real stack-allocation/scope difference, not a logic error) - every call/global reference and branch is still in the correct relative order. Several still-unnamed callees remain raw-asm fn_ placeholders - all their signatures confirmed via direct disasm at these exact call sites, not guessed.
            Object(Matching, "game/SetSlotModeFlag.c"),
            Object(NonMatching, "game/UpdateSlotModeIntegrator.c"),  # called once per frame from UpdateLevelState as fn_8000FF20(ctx+0x460, lbl_8029C9A0). Runs a small state machine on ctx's own +0x1D byte (the SAME field MaybeSetSlotModeFlag above sets to 1/2, confirming its real values) - states 1/2/3 each integrate a different ctx field toward a clamped target, state 3 additionally scaling its rate via fn_80139C24 or a fixed constant depending on g_levelData's pending-event-id (+0x29C, same expression as game/ActorEventHandlerCluster_80027300.c). Independently integrates a +0x18 per-player animation timer that resets whenever the active player index (g_levelData's own +0xE field) changes. Real logic/every field+global reference confirmed via disasm; every m2c M2C_ERROR (fcmpo+cror(eq,gt/lt,eq), an unrecognized combined->=/<= float-clamp idiom) resolved to a plain >=/<= comparison. Needed 2 real fixes beyond m2c's own output: the switch needed an explicit `case 4: case 0:` (not a bare default) to match retail's real dispatch shape, and the +0x18 timer's `rate*(rate*dt) + oldValue` needed writing with the multiply-chain as the first addend (not `oldValue + ...`) so MWCC's `-fp_contract` fuses it into one `fmadds` like retail instead of 3 separate float ops. 86.78% fuzzy match; the remaining gap is a systematic f0/f1 register-number swap across all 4 float clamp comparisons (identical instruction shapes/order, just the 2 operands' physical FP registers swapped throughout) - a pure allocator tiebreak, not a logic difference, not chased further.
            Object(Matching, "game/sweep/sweep_80010130.c"),
            Object(NonMatching, "game/InitAspectRatioStructAndPlaySound.c"),  # fn_8001013C: initializes an aspect-ratio-derived struct from a 2-float src, then plays UI sound 0x178. 16/46 raw diffs, all in the opening float-register scheduling - see file's own comment.
            Object(Matching, "game/fn_800101E4.c"),
            Object(Matching, "game/fn_80010690.c"),
            Object(Matching, "game/SetActorExtraDataFields0x114And0x7E.c"),
            Object(Matching, "game/fn_80011418.c"),  # fn_80011418 (0x80011418, size 0x84): a is dead. If b's own +0x118 pointer is non-NULL, looks up a texture cache slot via GetTextureCacheSlot(lbl_8029A810->0x1168, texId) (same helper game/ActorEventHandlerCluster_80026A30.c uses) and conditionally writes into slot->0x20->0x8. Was previously unclaimed - TRUE 0 diff confirmed, no real caller found via static analysis, the pre-existing header's real 2-arg signature already correct.
            Object(Matching, "game/SetActorReactionKindAndSwitchAnim.c"),
            Object(Matching, "game/fn_8001149C.c"),
            Object(NonMatching, "game/fn_80011598.c"),  # fn_80011598 (0x80011598, size 0x8C): clamps a track's own +0x7C index against its +0x80 count, looks up the record via MaybeGetIndexedElementPtr, copies 12 bytes to dest, returns whether it had to clamp. Was previously unclaimed; no real caller found via static analysis. 10/36-instruction residual (pure register-allocation tiebreak, exact instruction count match).
            Object(NonMatching, "game/fn_80011BA8.c"),  # fn_80011BA8 (0x80011BA8-0x80011DD0, size 0x228): ground/ledge-probe classifier called from game/UpdateCorridorFallbackSearchMovementState.c/game/UpdateCorridorGroundNormalMovementState.c/game/UpdateHoleCompletionMovementState.c. Tries a handful of search helpers (fn_800CA24C/fn_800C98EC still unclaimed, fn_800CAEE0/fn_800CB750 now landed TRUE 100%) against g_actorManager->field0x1C's collision context, walks the CollisionNode result list from fn_800B6FE0 for the highest-Y steppable node via TestVerticalProbeVsCollisionNode, runs one more search (fn_800B0384) whose 3-bit result mask can return 1 immediately or feed 2 more best-so-far updates, then only actually returns its classification code if actor's own Y sits within [best, best+lbl_8029CAF0). See file's own top comment for the full writeup.
            Object(NonMatching, "game/fn_8001267C.c"),  # fn_8001267C (0x8001267C-0x800128F8, size 0x27C): ground/ledge-probe search helper called from game/DispatchActorMovementState.c/game/UpdateCorridorFallbackSearchMovementState.c. Two early-out paths (out-of-track-bounds, or node index reaching obj->0x94's count) each fetch a track-node Vec via MaybeGetIndexedElementPtr and copy it to *pos, returning code 3. Otherwise builds a per-node local-to-world transform for a track-follow basis blend (BuildNodeLocalToWorldMtx/RotatePoint) then loops obj->0x94 track nodes calling fn_800AFC50's own shape test per node, dispatching on its return (1/3) plus 2 Y-delta threshold checks against `kind` to pick among 4 classification codes (0/1/2/3), writing *pos (a real Vec3 out-param, not the header's placeholder s32*) and optionally *hitOut on a hit.
            Object(Matching, "game/fn_800128F8.c"),
            Object(Matching, "game/fn_80012E04.c"),
            Object(NonMatching, "game/DispatchActorMovementState.c"),  # fn_80013024 (0x80013024-0x80013E44, size 0xE20): top-level per-state dispatcher for the actor movement/collision cluster filling this whole 0x800114F4-0x80021000 span - switches on obj->0x7A (via jumptable_80166498) to one of ~30 movement-state handlers, including the already-landed siblings fn_80020134/fn_80020874/fn_8001AF10/fn_8001B718/fn_8001A7B8/fn_800191D4/fn_80013E44/fn_80016ADC. Entry block forwards to fn_800071FC and, if the course isn't flagged done, writes 2 chained cross-product axes into the level's own course-state block, then returns before reaching the switch. See file's own top comment for the full writeup.
            Object(NonMatching, "game/UpdateGroundProbeMovementState.c"),  # fn_80013E44 (0x80013E44-0x80014928, size 0xAE4): sibling of fn_80020134/fn_80020874/fn_8001A7B8 (same actor movement/collision cluster) sharing their exact collision-dispatch tail verbatim. Scales obj->0x2C (a velocity vec3) by lbl_8029CAD0*dt into a scratch, probes ground/ceiling twice via fn_800C7A3C, sweeps the collision tree for the closest ground node (fn_800CB860/QueryCollisionTreeRange/AccumulateSweepAgainstFaceRecordList), and on a qualifying hit projects a purely-vertical reference vector onto the ground plane (obj->0x6C/0x70/0x74) via the same "missing X term" ps_sum0 idiom as fn_8001A7B8.c's own tail. See file's own top comment for the full writeup.
            Object(NonMatching, "game/UpdateHoleCompletionMovementState.c"),    # fn_80016ADC (0x80016ADC-0x80018320, size 0x1844): sibling of fn_80020134/fn_80020874/fn_8001A7B8/fn_80013E44/fn_800191D4 (same actor movement/collision cluster) sharing their exact collision-dispatch tail verbatim. On entry, resets slide/velocity fields and (course-select mode) fires a UI-camera pan effect; if bit 0x80000000 is set (final-hole state) adopts the ground node's normal and dispatches on the duration bucket to fire a hazard marker callback or fn_800128F8; otherwise advances the corridor cursor, spawns a splash/impact hit-reaction node on cursor completion, and classifies the shot via fn_80011BA8 (sunk/still-short). See file's own top comment for the full writeup. 64.12% -> 67.50% fuzzy from 3 real fixes: g_levelData->0's dispatch byte was s32 where retail's own lbz/cmpwi confirm s8; the "no impact partner" delta fallback was wrongly zeroed instead of a real lbl_8029CAD0-scaled blend (and the non-null branch was missing a 2nd pass of that blend plus a lbl_8029CADC bias on fn_800BDC50's 3rd arg); and the g_levelData==3 "final hole" branch had an entirely unimplemented 0x30-byte (Mtx44-sized) stat copy from g_actorManager->0xC into fn_800ABF8C(g_actorManager,0)'s return, previously left empty. Remaining gap is the file's own pre-existing, still-accurate ADOPT_HIT_AXES documented approximation (self+0x44-vs-self instead of the real live hit-node pointer, at ~6 call sites) - not chased further, real future work.
            Object(NonMatching, "game/fn_80018320.c"),  # fn_80018320 (0x80018320-0x8001884C, size 0x52C): previously-unclaimed gap, already real-named via symbols.txt but with no owning file. Sibling of fn_80016ADC/fn_800191D4/fn_8001A7B8 (same actor movement/collision cluster) - shared "commit a hit reaction, maybe spawn a swing-trail marker or hand off to UpdateSwingRotationMovementState" helper, called from game/UpdateGroundLedgeProbeMovementState.c/game/UpdateHoleCompletionMovementState.c/game/UpdateSwingCorridorMovementState.c. Runs fn_800AFFB4 (still undecompiled) to classify self's position; if bit 0x2 isn't set, returns 0 immediately. Otherwise re-derives self's own cached tangent vector (self->0x5c/0x60/0x64) via 1-3 chained GROUND_PROBE_TANGENT_ROTATE (game/GroundProbeAsm.h) calls against a fixed lbl_80166450 row, gated on the self-to-obj heading's own fn_80140E6C magnitude and an obj->0x7a==0x17/obj->0 bit-0x10 negate case. Then, if the fn_800AFFB4-found hit node has its own 0x1000 flag set and obj->0x118's own node doesn't already have flag 0x2 set, either bumps a "no-progress" shot counter (obj->0x7e) toward a give-up bailout or spawns a splash/impact hit-reaction node into obj->0x110 (fn_80041A14/fn_80040FEC/fn_8003ED64/InitRumbleChannelPattern, same shared shape as game/UpdateGroundProbeMovementState.c's own sibling block), returning 2; otherwise fires event 0x13 and hands off to UpdateSwingRotationMovementState, returning 1. Real signature confirmed via disasm: `s32 fn_80018320(void *actor, void *obj, f32 farg0)`. NonMatching first pass - control flow/field offsets/call arguments cross-checked against ground-truth disasm, all Gekko paired-single math hand-transcribed as inline asm. Along the way, found (but did not change, out of scope) that fn_800AFFB4's own real body never reads its incoming r4 at all (confirmed via that function's own ground-truth disasm) and that MaybeInvokeMarkerCallbackA/B's real, currently-landed body is still the plain 2-arg `(s32 flags16, void *pos)` forwarder with a hardcoded flags8=0x7F (NOT a 3-arg float-taking form) - both correcting stale claims from an earlier investigation pass that were never actually verified against ground-truth disasm.
            Object(NonMatching, "game/SwingAndYAxisMovementStates.c"),  # Fused from UpdateSwingCorridorMovementState.c + UpdateSwingRotationMovementState.c + UpdateYWindowMovementState.c + UpdateYBlendMovementState.c: address-contiguous (0x800191D4-0x8001C3B8), explicit siblings in the same actor movement/collision cluster (each function's own doc comment already cross-references the others by name, sharing the exact collision-dispatch tail). Surfaced 2 real cross-TU call-site-arity disagreements (fn_800AFFB4/fn_8001C3B8, each called with a different real argument count by different functions in this cluster) - resolved by scoping each to a function-local extern rather than a shared file-scope one. UpdateYWindowMovementState/UpdateYBlendMovementState's own real match quality measurably IMPROVED from being fused into this TU, moving closer to retail's real (larger) byte length - a real, understood register-pressure/scheduling-context effect from the fusion itself, not a bug (see each function's own doc comment for the numbers). All 4 functions still NonMatching individually.
            Object(NonMatching, "game/GroundProbeAndHitReactionMovementStates.c"),  # Fused from UpdateGroundLedgeProbeMovementState.c + UpdateCorridorGroundNormalMovementState.c + UpdateCorridorFallbackSearchMovementState.c + UpdateHitReactionMovementState.c: address-contiguous (0x8001C7C8-0x8001FA6C), the rest of the actor movement/collision cluster (same family as game/SwingAndYAxisMovementStates.c/game/UpdateCorridorFollowMovementStates.c - each function's own doc comment already cross-references the others by name). Surfaced 2 real cross-TU signature disagreements the fuse tool's own conflict detector did NOT catch (both against a #included shared HEADER's own declaration, not another merged source file's raw extern text): fn_800CA24C (Vec* per its real header vs a genuinely different void*-typed call site in UpdateCorridorFallbackSearchMovementState) and MaybeGetIndexedElementPtr (u32 per its real header vs a deliberately-kept-local s32 in UpdateHitReactionMovementState, itself already documented pre-fusion as a real codegen-regression workaround) - both resolved by scoping the conflicting declaration function-local. All 4 functions still NonMatching individually.
            Object(NonMatching, "game/UpdateCorridorFollowMovementStates.c"),  # Fused from UpdateCorridorFollowMovementState.c + UpdateCorridorFollowVariantMovementState.c: address-contiguous (0x80020134-0x80020F78), explicit siblings in the same "follow a corridor of waypoint nodes" MovementState cluster filling the whole 0x800114F4-0x80021000 span - each function's own doc comment already names the other as its sibling and both share the exact collision-dispatch tail verbatim. Both still NonMatching individually - see each function's own doc comment for its real residual.
            Object(NonMatching, "game/fn_80021620.c"),  # fn_80021620 (0x80021620-0x80021A18, size 0x3F8): called from game/UpdateCorridorGroundNormalMovementState.c as `fn_80021620(arg0, arg1, *(u16 *)(obj + 0x114))`. See file's own top comment for the full writeup.
            Object(Matching, "game/SetActorStateAndForward.c"),
            Object(NonMatching, "game/fn_800224DC.c"),  # fn_800224DC (0x800224DC-0x80022718, size 0x23C): the movement-state cluster's shared "fire event b on actor a" dispatcher, reached from 70+ already-landed call sites project-wide. See file's own top comment for the full writeup.
            Object(Matching, "game/ForwardExtraDataStateByte0x7A.c"),
            Object(Matching, "game/ActorEventHandlerCluster_80026E2C.c"),
            Object(Matching, "game/ForwardLevelTransitionFields0x94.c"),
            Object(Matching, "game/SetLevelDataFlagByte.c"),
            Object(Matching, "game/ForwardVoidCallToRecordPlayerTurn.c"),
            Object(Matching, "game/SetGameContextByte0x2F0.c"),
            Object(Matching, "game/SetIndirectFloatField0x2C.c"),
            Object(Matching, "game/ConfigureRenderSlotFromCtx.c"),
            Object(Matching, "game/ForwardExtraDataClearFlags0x6.c"),
            Object(Matching, "game/ActorEventHandlerCluster_80028B24.c"),
            Object(NonMatching, "game/ActorEventHandlerCluster_80029198.c"),    # 8 functions merged from 8 address-contiguous single-handler files (0x80029198-0x800294A0, g_actorEventOpcodeTable members / batch-mined siblings): OpSetActorExtraDataVec3Field0x18, MaybeForwardExtraDataField0x0, OpSetActorExtraDataShortTriple0x10, OpRelinkActorPoolNode, MaybeSetActorExtraDataOrientationVectorFields (all TRUE 100%; the last closed via decomp-permuter, 99.73%->100% - the final 2 stores (v5 to inner+0xc, then the zero constant to inner+0x8) needed that order with the zero constant inlined directly at the store instead of routed through a named local); MaybeRotateAndSetActorExtraDataOrientationFields (NonMatching: hdr+0x44 CSE difference), OpInitActorExtraDataPositionFields (NonMatching: register-allocation tie between the extra-data pointer and the actor pointer), MaybeSetActorExtraDataScaledPositionFields0x10 (NonMatching: f0/f1/f2 register tie-break). Object status is NonMatching because of those 3 residuals; every function individually re-verified to its pre-merge baseline. Two anonymous `typedef struct {...}` blocks (Pair8, Vec3Table) opened with the identical literal line - the merge tool's dedup logic initially collapsed them incorrectly (dropping Vec3Table's own opening brace), caught via manual read and fixed by making the merge tool dedupe whole brace-matched blocks instead of individual lines.
            Object(Matching, "game/SetActorSubStateWord0x0.c"),
            Object(Matching, "game/AllocRenderSlotEntry.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/ForwardOwnerPtrToFn80134AE8.c"),
            Object(Matching, "game/RequestBottleCapTransition.c"),
            Object(Matching, "game/RequestScorecardTransition.c"),
            Object(Matching, "game/SetUnlockRecordFlag3.c"),
            Object(NonMatching, "game/ActorEventHandlerCluster_8002A9B4.c"),  # 3 functions merged from 3 address-contiguous single-handler files (0x8002A9B4-0x8002AB8C, all g_actorEventOpcodeTable members or batch-mined siblings): fn_8002AAF4, OpGetSlotByteField0x84 (both TRUE 100%); OpRecordPlayerItemSlotOrIncrementSoundCategoryCounter (was fn_8002A9B4, renamed 2026-09-05) decompiled via m2c against retail disasm (no unknown instructions) - real logic confirmed using the established PlayerRecord array + g_currentSaveSlot+0x1D..0x22 counter mechanism (see each header's own comment). 85.54% fuzzy (was 78.58%) - duplicating OpIncrementSoundCategoryCounter's own body inline at both the NULL branch and the field0x17==0 fallback (matching retail's real redundant itemId-check/state-reload), and expressing the field0x17/field0x85 accesses via a shared `player+0x14` intermediate pointer, closed most of the gap. Remaining: the item-count loop over g_currentSaveSlot+0x1E..0x22 is a real MWCC auto-unroller trip-count-heuristic plateau (retail keeps a real mtctr/bdnz loop; every for/do-while phrasing tried here either fully unrolls or uses a plain compare-branch loop instead of mtctr) - same documented class as OpCopyArgsAndInvokeHandler's own residual elsewhere in this table, not chased further. Logic/values believed correct.
            Object(Matching, "game/ForwardArraySlotField0x94.c"),
            Object(Matching, "game/ActorEventHandlerCluster_8002ABA8.c"),
            Object(Matching, "game/AlsoForwardToMaybeSetDebugFlagByte0x4.c"),
            Object(Matching, "game/RequestGashaponTransition.c"),
            Object(Matching, "game/RequestSoundTestTransition.c"),
            Object(Matching, "game/ActorEventHandlerCluster_8002AD5C.c"),
            Object(Matching, "game/RequestShopTransition.c"),
            Object(Matching, "game/RequestPicwickTransition.c"),
            Object(Matching, "game/ActorEventHandlerCluster_8002BE8C.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/ForwardVoidCallToFn800869F8.c"),
            Object(Matching, "game/SetGameContextByte0x38D.c"),
            Object(Matching, "game/ForwardVoidCallToResetTimedEventLog.c"),
            Object(Matching, "game/ForwardVoidCallToResetSpawnParamRecordCluster.c"),
            Object(NonMatching, "game/ActorEventHandlerCluster_8002DC24.c"),  # 17 functions merged from address-contiguous files (0x8002dc24-0x8002e28c, g_actorEventOpcodeTable members). NonMatching: 10 of 17 carry real register/list-scheduling ties (not missing logic - a stale "scaffolding stub" label on 6 of these was corrected 2026-09-05, all have real decompiled bodies forwarding to fn_800748F0/fn_800675CC/fn_80068DA4/fn_80068DC0/fn_80060B64/fn_80060BEC). OpForwardTableLookupScaledFloat1 and its 3 byte-identical-shape siblings (2/3/4): a pure list-scheduling tie (array-base/scale-constant load timing). See file's own comments for per-function detail.
            Object(Matching, "game/ForwardVoidCallToFn80060EFC.c"),
            Object(Matching, "game/ForwardVoidCallToFn8005ADB8.c"),
            Object(Matching, "game/Nop_8002E668.c"),
            Object(Matching, "game/OpFindNthActorByTypeField0x16.c"),
            Object(Matching, "game/fn_8002E8FC.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/ActorEventForwarders2.c"),
            Object(Matching, "game/ReleasePoolNodeFromActorManager.c"),
            Object(NonMatching, "game/fn_8002F4D0.c"),  # 14/26 real word diffs, register-allocation tie on the +0x74 re-fetch - see file's own doc comment for what was tried.
            Object(Matching, "game/SetActorExtraDataShortField0x28.c"),
            Object(NonMatching, "game/MaybeAppendActorHistoryEntry.c"),  # fn_8002F544 (0x8002F544, size 0x44): first-time decompile of a previously fully-unclaimed gap. Real argument order (void *actor, a, b, f32 c) confirmed via m2c/disasm - declared with wider caller-side types (u16 a, s32 b, not the callee's own narrower s16/s8 storage) since every confirmed call site's real disasm has no sign-extension instruction; see include/game/MaybeAppendActorHistoryEntry.h's own comment for why the narrower types regressed a caller from TRUE 100%. Writes a 3-parallel-array circular log entry into actor+0x74's own +0x10 sub-block. NonMatching, 6/17 real word diffs - a confirmed register/instruction-selection tie on the 2 writes sharing a re-read counter field, same class this project's own MaybeShowSaveScreenMessage.c documents. All 4 call sites (game/fn_8004C3F4.c, game/fn_80035650.c, game/ActorEventHandlerCluster_8002C040.c) re-audited against this real signature and fixed - see include/game/MaybeAppendActorHistoryEntry.h.
            Object(Matching, "game/ReleaseActorPoolNode.c"),
            Object(NonMatching, "game/AllocChildActorWithShapeRecordBuffer.c"),  # First-time decompile of a previously fully-unclaimed gap (size 0x2B0). AllocActor(8, ctx, -1)-based child-actor factory; see file's own doc comment for the confirmed single-argument signature (r4 is a genuine dead trailing arg some callers pass, never read).
            Object(NonMatching, "game/fn_80032148.c"),  # fn_80032148 (0x80032148, size 0x68): no-op if a->0 (CollisionNode*) is NULL, else stores b/c into extraData->0x10/0x14, clears extraData->0x18-0x1e, and dispatches on g_actorManager->shapeTable[node->shapeIndex+1]->0xd (0/1 vs other) to set or clear extraData->0x20. Was previously unclaimed, confirmed 1 real call site (game/ActorEventHandlerCluster_80028B24.c).
            Object(NonMatching, "game/sweep/sweep_80032930.c"),  # fn_80032930: generic event-callback registrar (obj, slotId, callback-fn-ptr) - confirms the calling convention guessed from its two callers. Not yet byte-exact.
            Object(Matching, "game/ConfigureActorSubStateEffect.c"),
            Object(Matching, "game/SetActorFlag0x20000000AndClearExtraDataByte0x12.c"),
            Object(Matching, "game/fn_80032AC0.c"),
            Object(Matching, "game/SetActorExtraDataAngle0x14FromDegrees.c"),
            Object(Matching, "game/sweep/sweep_80032C34.c"),
            Object(NonMatching, "game/fn_80032C58.c"),  # fn_80032C58 (0x80032C58, size 0x48): first-time decompile of a previously fully-unclaimed gap. Sibling of MaybeSetRenderSlotFlags2. NonMatching: pointer-arithmetic/addressing-mode tie - see file's own top comment.
            Object(NonMatching, "game/fn_80032CA0.c"),  # fn_80032CA0 (0x80032CA0, size 0xA0): first-time decompile of a previously fully-unclaimed gap, sibling of game/fn_80032AC0.c's own opcode-dispatch case-body family. Keyframe-duration accumulator/index advance - see file's own top comment.
            Object(Matching, "game/fn_80032D40.c"),
            Object(Matching, "game/ResetActorSubStateAt0x10.c"),
            Object(Matching, "game/fn_80032DE4.c"),
            Object(NonMatching, "game/fn_80032EF8.c"),  # fn_80032EF8: naked ASM, ceiling - one relocation-vs-literal residual MWCC inline asm can't express
            Object(Matching, "game/sweep/sweep_80033378.c"),
            Object(NonMatching, "game/fn_80033380.c", extra_cflags=["-use_lmw_stmw off"]),  # fn_80033380 (0x80033380-0x800343F0, size 0x1070): first-time decompile via m2c (real control flow/field offsets confirmed against disasm, including the repeated clamp/lerp helper occurring ~12x and the raw GX-FIFO vertex writes at 0xCC008000) - see file's own comment for the full structural writeup. `-use_lmw_stmw off` gets retail's real `_savegpr_27`/`_restgpr_27` runtime-helper prologue/epilogue convention instead of inline stmw/lmw, but our compile still needs 5 callee-saved GPRs (r27-r31) where retail needs only 4 (r28-r31, individual stw/lwz, no helper call at all) - a single extra persistent register that cascades into a near-total instruction/register rotation through the whole body (not chased further given the function's size; real logic/structure is confirmed, this is a pure -O4 register-allocation tie).
            Object(Matching, "game/sweep/sweep_800343F0.c"),
            Object(NonMatching, "game/fn_800343F8.c", extra_cflags=["-use_lmw_stmw off"]),  # fn_800343F8 (0x800343F8-0x800353CC, size 0xFD4): first-time decompile via m2c, immediately-following sibling of fn_80033380 (same widget-parsing/2-path/GX-FIFO-write shell, same repeated-per-vertex-kernel shape) but a different math kernel: a radial "dimple" falloff (dx/dz distance from a fixed center, clamped to a square, `extraData0x60 * (2.3-dx)*(2.3-dz)` subtracted from the vertex's own base Y) instead of fn_80033380's divide-based interpolation - see file's own comment. Same residual class as fn_80033380: our compile needs 5 callee-saved GPRs (`_savegpr_27`) where retail needs only 4 (individual stw/lwz, no helper call), cascading into a near-total register/instruction rotation - not chased further.
            Object(Matching, "game/SetActorExtraDataFloatField0x78.c"),
            Object(NonMatching, "game/fn_800353D8.c"),  # first-time decompile of a previously fully-unclaimed gap; a sibling of game/SetActorSubStateDirAndAngleAt0x48.c using the same kRsqrtNRCoeffs 3x refinement, isolated into a small RsqrtNR3 asm helper (the surrounding code is plain scalar C, not asm). NonMatching, 25/39 word-diffs, same length as retail - pure register-number swaps, final stores already byte-identical, see file's own comment.
            Object(Matching, "game/fn_80035474.c"),
            Object(NonMatching, "game/fn_80036E50.c"),  # Also lands fn_80036DFC (0x80036DFC, size 0x54, address-contiguous right before) - previously unclaimed sibling: same +0xc8/+0xcc/+0x10 pattern but sets sub->0x1c=0 (not 7), merges 2 into a's own +0x1b low 6 bits, copies sub->0x88 (not 0x8c). 18/22-instruction residual (register-allocation + a rlwimi-vs-2-instruction bit-merge tiebreak) - flipped this whole file to NonMatching for that one function; fn_80036E50 itself individually re-verified TRUE 0 diff, unaffected.
            Object(NonMatching, "game/fn_80035650.c", extra_cflags=["-use_lmw_stmw off"]),  # fn_80035650 (0x80035650-0x800363A8, size 0xD58): first-time decompile via m2c - a ~20-case actor sub-state chase/attack update dispatched off jumptable_80167DC8 (game/sweep_data/sweep_data_80167448.c). 3 proximity checks use a real 3-iteration Newton-Raphson-refined inverse-sqrt (RefineSqrt3, same kRsqrtNRCoeffs idiom as game/ComputeDistanceHelpers.c but run 3x for extra precision) - hand-transcribed as inline asm, m2c can't decode paired-single SIMD. Found and fixed real m2c call-argument bugs (bogus extra args to fn_80022108/MaybeInvokeMarkerCallbackB from stale live registers, cross-checked against disasm; 2026-09-10, same class caught at all 3 real MTRandom() call sites via tools/scan_scattered_externs.py) and confirmed fn_80022108's real 4-arg shape conflicts with game/fn_8004ADBC.c's own larger guess for the same still-undecompiled callee (documented cross-file ambiguity, same class as that file's own fn_800CB8D8 note). See file's own comment for the full writeup, including the real 0-21 switch-case bounds (3 case values share the default's own no-op target). 83.6% fuzzy. Same accepted register-allocation-tie class as fn_80033380/fn_800343F8 (5 vs 4 callee-saved GPRs), plus our compile necessarily emits its own fresh switch jump table rather than reusing jumptable_80167DC8's real address (separately-claimed data symbol) - not chased further.
            Object(Matching, "game/fn_80037138.c"),
            Object(Matching, "game/sweep/sweep_80039CD0.c"),
            Object(NonMatching, "game/MaybeSpawnMeshParticleBurstActor.c"),  # MaybeSpawnMeshParticleBurstActor (was fn_80039F0C): allocates a type-3 actor and fills a per-vertex particle-burst array from a mesh template with random jitter; called from game/ActorEventHandlerCluster_8002BCB4.c's MaybeForwardSpawnParams4 (real (s32,f32,f32,f32,f32) signature confirmed from that caller before this function was decompiled). NonMatching (up from ~69.75%): fixed a real u16/s16 double-cast bug, a struct-copy shape mismatch, and 4 anonymous-vs-named pooled float constants this session - see file's own comment for details and the remaining register-pressure gap (2 extra GPRs, 1 extra FPR cascading through the whole 5872-byte body, not a logic gap). UPDATED 2026-09-10: fixed a real bug in the main per-shape-entry loop - an m2c-reconstructed upfront `if (count != 0)` zero-check that retail's disasm doesn't have (unconditional entry into the loop body on the first iteration, safe since count is already known nonzero from an earlier bail-out check); rewritten as a real do-while. 76.68% -> 76.92% fuzzy.
            Object(Matching, "game/fn_8003B5FC.c"),
            Object(Matching, "game/InitCtxSubtypeAndAllocExtraData.c"),
            Object(NonMatching, "game/DrawChampionAimRibbon.c"),  # fn_8003E8FC (0x8003E8FC-0x8003ED64, size 0x468): previously an unclaimed auto-blob gap. Champion mode's shot-AIMING preview ribbon draw helper (user-confirmed: visible only while actively aiming, gone after the shot launches) - one of the 2 final "deferred, has real Gekko paired-single math" callees of game/LevelStateUpdate.c's own UpdateLevelState (see that file's own top comment). Draws a GX_TRIANGLESTRIP ribbon of count*2 vertices walking a point-history array backward, sampling a gradient color per point (still-unnamed fn_80141740), quantizing+fading it to RGBA bytes (same g_colorQuantizeScale255/GQR2 idiom as game/ActorEventHandlerCluster_8002866C.c's OpStoreQuantizedColorByFlag), and computing a per-point perpendicular-to-travel offset via cross(YAxis, delta) - the SAME real Gekko paired-single cross-product shuffle idiom as game/ComputeTriangleNormal.c (ps_merge10/ps_msub/ps_merge11/ps_merge01/ps_neg), hand-transcribed directly from disasm (m2c fails outright on this function's own dynamic stack-realignment prologue, same class as game/fn_80088198.c). See file's own top comment for the full derivation. NonMatching match (objdiff-cli) - every field/global/asm block verified correct via ground-truth disasm; remaining gap is register/stack-slot allocation around the GXPosition3f32/GXColor4u8 FIFO-write tails, not chased further given the size.
            Object(Matching, "game/sweep/sweep_8003F12C.c"),
            Object(NonMatching, "game/ResetLevelExitGlobals.c"),  # Also lands fn_80042794 (0x80042794, size 0x88, address-contiguous right after Mtx33ToMtx44) - previously unclaimed: copies 3 Vec3s from src into dst (source has a 4-byte pad after each Vec3), then normalizes each in place via fn_80140E6C. 10/35-instruction residual (pure register-naming tiebreak) - flipped this whole file to NonMatching for that one function; fn_80042700/Mtx33ToMtx44 themselves individually re-verified TRUE 0 diff, unaffected.
            Object(Matching, "game/AllocActorWithBytes.c"),
            Object(Matching, "game/ResetActorCounterByte0x1D.c"),
            Object(Matching, "game/sweep/sweep_800451CC.c"),
            Object(NonMatching, "game/MaybeUpdateCourseSelectSelection.c"),  # was fn_800451D4 (real address 0x800451D4, size 0x6B8) - GAME_STATE_COURSE_SELECT (3)'s real substep-7 handler (lbl_8016850C[3+7]): one-time phase-entry setup (opens a cursor widget, looks up + stores the current world's localized name via MaybeGetLanguage()->lbl_8016977C[lang][idx]->MaybeStoreDualSlotValue - the exact chain game/sweep_data/sweep_data_80143640.c's own "COURSE-SELECT" writeup had already traced here), THE REAL 3D CAROUSEL ROTATION (rebuilds the shared render slot lbl_80262AD8[2]'s own Y-axis rotation submatrix every frame during a world-switch transition, blending between 2 of lbl_80168548's 5 real 72-degree-apart carousel-slot angles via GetHermiteWeight01 - see include/game/CourseSelectState.h's own struct-level writeup for the full evidence), and pad-driven course-cursor/world-switch navigation. First-time decompile via ground-truth disasm; real control flow/field offsets/pad-bit masks confirmed, the paired-single matrix rebuild reproduced as equivalent plain scalar C (not proven byte-identical) - honest first-cut landing, same bar as game/UpdateVsArenaSetupState.c.
            Object(NonMatching, "game/MaybeUpdateCourseSelectPlanetTilt.c"),  # was fn_800459BC (real address 0x800459BC, size 0x3E0) - GAME_STATE_COURSE_SELECT (3)'s substep-5 AND substep-6 handler (lbl_8016850C[3+5] and [3+6] both point here): a real confirm ("5")/cancel ("6") planet-tilt animation driven by a new `orientationBlend` field (+0x5C) and 4 quaternion scratch buffers, blended via GetHermiteWeight01+QuatSlerp and applied to both an ambient (g_actorManager+0x70+0xC) and the planet render-slot (lbl_80262AD8[2]+0x44) rotation. First-time decompile via ground-truth disasm. Honest first-cut landing, same bar as game/UpdateVsArenaSetupState.c.
            Object(Matching, "game/RequestCourseSelectTransitionOut.c"),
            Object(NonMatching, "game/MaybeUpdateCourseSelectTransitionOut.c"),  # was fn_80045E18 (real address 0x80045E18, size 0x138) - GAME_STATE_COURSE_SELECT (3)'s substep-4 handler (lbl_8016850C[3+4]): the real transition-out step this screen's own hint-menu family (substeps 1-3) funnels into - fades the shared lbl_802624E0 widget then jumps to a real GAME_STATE (LOGO/MOVIE2/MOVIE/LOADING/BOTTLE_CAP) keyed by state->pendingTransitionKind via the standard g_nextGameStateIndex/g_gameStateFlags|=0x1000 mechanism. Sole residual is the fn_8013F718 call's ctx/mode setup loading last in retail vs earlier here, see file's own comment.
            Object(NonMatching, "game/MaybeUpdateCourseSelectHintCategoryBrowser.c"),  # was fn_80046140 (real address 0x80046140, size 0x170) - GAME_STATE_COURSE_SELECT (3)'s substep-3 handler (lbl_8016850C[3+3]): the deepest tier of this screen's hint-menu family, its own internal 0/1/2 sub-state machine opening a "category" widget (fn_800BFC14 kind 9) then a per-category "detail" widget (kinds 10-13, real game/fn_800BFC14.c savedata-hint-scan displays). Sole residual is a 2-word register tie-break (r4 vs r0) on case 2's detail-widget poll result, see file's own comment.
            Object(Matching, "game/MaybeUpdateCourseSelectHintSubmenu.c"),
            Object(NonMatching, "game/MaybeUpdateCourseSelectHintMenu.c"),  # was fn_800463D4 (real address 0x800463D4, size 0x114) - GAME_STATE_COURSE_SELECT (3)'s substep-1 handler (lbl_8016850C[3+1]): the top-level 4-line hint/tutorial menu (fn_800BFC14 kind 7) for this screen's own hint-menu family (routes to substeps 0/2/3). See game/MaybeUpdateCourseSelectHintSubmenu.c for the shared lbl_80262718 extern-type bug this file shares with several siblings.
            Object(NonMatching, "game/MaybeUpdateCourseSelectIdle.c"),  # was fn_800464E8 (82.0% fuzzy) + static helper UpdateCourseSelectPickerHighlight, was fn_800467F4 (80.5% fuzzy) - real address 0x800464E8, size 0x5A4 - GAME_STATE_COURSE_SELECT (3)'s substep-0 handler (lbl_8016850C[3]), the "idle/browse" phase: a stick-driven picker-highlight pulse animation, a separate blink-clip pulse on field0x1EC's own actor, and a real Gekko paired-single "which planet is the stick pointing at" hit test (static TestPlanetPickerHit, hand-transcribed asm after confirming plain C compiles to scalar code instead - see that function's own comment) gated on PAD_BUTTON_A. First-time decompile via ground-truth disasm + m2c skeleton. Honest first-cut landing, same bar as game/UpdateVsArenaSetupState.c.
            Object(NonMatching, "game/CourseSelectStateUpdate.c"),  # MaybeUpdateCourseSelectState (real address 0x80046A8C, size 0x4B0) - GAME_STATE_COURSE_SELECT (3)'s real per-frame update, a close structural sibling of game/CharacterSelectState.c's own MaybeUpdateCharacterSelectState. First-time decompile via ground-truth disasm; see include/game/CourseSelectState.h for the full struct writeup. Honest first-cut landing, same bar as game/UpdateVsArenaSetupState.c.
            Object(Matching, "game/CourseSelectStateExit.c"),
            Object(NonMatching, "game/CourseSelectStateInit.c"),  # MaybeInitCourseSelectState (real address 0x80047010, size 0x688) - GAME_STATE_COURSE_SELECT (3)'s real init: spawns the carousel's planet actors (one per game/fn_800AD458.c's own already-documented lbl_80262718+0x180 per-course template array) and builds each one's own REAL Y-axis rotation submatrix via game/BuildRotationMatrices.c's own fn_801420F8 (Mtx44Identity + SinCosPoly) - the concrete evidence this screen's rotating carousel is a genuine 3D Mtx transform, not a 2D sprite/color effect (see include/game/CourseSelectState.h's own struct-level writeup for the full evidence trail). First-time decompile via ground-truth disasm; several sub-object fields and the savedata-unlock scan's own array identity kept as flagged raw offset casts. Honest first-cut landing, same bar as game/UpdateVsArenaSetupState.c.
            Object(NonMatching, "game/fn_80047A00.c"),  # fn_80047A00 (0x80047A00, size 0x30): if b's own +0x7a byte is 0, calls fn_80047A30() (still fully unclaimed, real 0-arg call). Was previously unclaimed, sole real caller (0x80022c4c) itself still fully unclaimed.
            Object(Matching, "game/Nop_80047698.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(NonMatching, "game/AppendActorExtraDataFields.c"),  # Also lands fn_80049DC0 (0x80049DC0, size 0x88, address-contiguous right after) - previously unclaimed: appends b into a 0xc-stride Vec3 array and c into a 4-stride float array (accumulate-or-set based on a flag byte), then increments the shared counter. 7/34-instruction residual (D-form-vs-indexed-addressing tiebreak) - flipped this whole file to NonMatching for that one function; the other 2 functions individually re-verified TRUE 0 diff, unaffected.
            Object(Matching, "game/GetActorExtraDataIntField0x24.c"),
            Object(Matching, "game/CheckAndMarkSlotFlag.c"),
            Object(NonMatching, "game/fn_8004ADBC.c"),  # fn_8004ADBC: first-time decompile. Real 18-state sub-state dispatcher (jumptable_80168840, game/sweep_data/sweep_data_80167448.c) - 3 states (3/4/9) use a hand-transcribed 3-iteration paired-single rsqrt idiom m2c can't decode. NonMatching first pass, not chased to byte parity given size - see file's own comment for the full behavior writeup and known residuals (fn_800CB8D8's real signature/arity is unconfirmed, still an auto blob itself).
            Object(Matching, "game/SetActorExtraDataVec3Field0x54.c"),
            Object(NonMatching, "game/fn_8004D4B8.c"),  # MaybeReleasePoolNode's real canonical signature is 3-arg (game/PoolNodeList.h) - the 3rd (dead) argument this function now passes triggers a small unrelated register-allocation tiebreak (2 words); flipped from Matching rather than chase it.
            Object(NonMatching, "game/FinishHitReaction.c"),  # MaybeReleasePoolNode's real canonical signature is 3-arg (game/PoolNodeList.h) - the 3rd (dead) argument this function now passes triggers a small unrelated register-allocation tiebreak; flipped from Matching rather than chase it.
            Object(Matching, "game/IsChainedFieldClear.c"),
            Object(Matching, "game/fn_800511C8.c"),
            Object(Matching, "game/SetActorExtraDataFloatField0x68.c"),
            Object(Matching, "game/fn_8005128C.c"),
            Object(NonMatching, "game/SetLevelSlotStateByteAndFlag.c"),  # fn_800512A8 (0x800512A8, size 0x28): first-time decompile of a previously fully-unclaimed gap. Same ctx/g_levelData substruct shape as MaybeCheckAndMarkSlotFlag - sets a level-slot state byte to 7 and a ctx flag byte. NonMatching: pure -O4 register-allocation tie (ctxSub in r6 vs retail's r3) - see file's own top comment.
            Object(Matching, "game/fn_80052ED0.c"),
            Object(Matching, "game/ResetActorCounterByte0x1E_2.c"),
            Object(Matching, "game/MaybeUpdateWobbleSpring.c"),
            Object(Matching, "game/Nop_80059F54.c"),
            Object(NonMatching, "game/InvokeOptionalFieldCallback.c"),  # fn_8005A32C: invokes b+0x10's own +0x24 function pointer (if set) with *a. 12/56 raw diffs, all one MWCC constant-offset-folding artifact - see file's own comment.
            Object(Matching, "game/fn_8005A364.c"),
            Object(Matching, "game/GetActorManagerTextureId.c"),
            Object(NonMatching, "game/fn_8005A3CC.c"),  # fn_8005A3CC (0x8005A3CC-0x8005A46C, size 0xA0): first-time decompile of a previously unclaimed function; no static caller found (likely indirect). See file's own comment.
            Object(Matching, "game/SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50.c"),
            Object(NonMatching, "game/InitActorExtraDataDefaults.c"),  # MaybeInitActorExtraDataDefaults (was fn_8005AC24): 187/192 bytes identical (raw_bytes_match) - dispatches fn_8003E6B8(ctx,0x1E), then initializes ctx's extra-data sub-struct (ctx+0x74) with a mix of computed values (fn_8002F628 result, a parent back-pointer, position copied from ctx+0x38/0x3C/0x40) and fixed defaults, including the same +0x38/+0x3A/+0x50 fields game/SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50.c sets from parameters (this one's own immediate neighbor, ending exactly where this starts). Remaining gap is a pure instruction-scheduling tie-break in the 3-field position copy, same class as game/UnlinkActiveNode.c - see file's own comment.
            Object(NonMatching, "game/AppendTimedEventCluster_8005ACE4.c"),  # fn_8005ACE4/AD1C/AD54/AD8C (0x8005ACE4-0x8005ADB8): first-time decompile of a previously fully-unclaimed gap. Parallel "channel" to game/AppendTimedEventCluster_80060DE8.c's own 4-slot timed-event log, in lbl_80263B64. NonMatching: same documented register-allocation tie as that file - see its own top comment.
            Object(Matching, "game/fn_8005ADB8.c"),
            Object(Matching, "game/fn_8005ADF4.c"),
            Object(Matching, "game/SetActorExtraDataByteAsTevColor0.c"),
            Object(NonMatching, "game/ClearActorExtraDataFlag0x2At0x22.c"),  # Also lands fn_8005B354 (0x8005B354, size 0x68, address-contiguous right after) - previously unclaimed: resets a's own extraData substruct (scale cache restore, timer reset, 2 flags clears including an optional linked object). 14/34-instruction residual (register-allocation + scheduling tiebreak) - flipped this whole file to NonMatching for that one function; MaybeClearActorExtraDataFlag0x2At0x22 itself individually re-verified TRUE 0 diff, unaffected.
            Object(Matching, "game/PicwickState_2.c"),
            Object(NonMatching, "game/UpdatePicwickScreenFrame.c"),    # fn_8005B4A8 (0x8005B4A8-0x8005B898, size 0x3F0): the Picwick screen's real outer per-catch-up-frame loop, called once per frame from game/PicwickState_2.c's UpdatePicwickState (was completely unclaimed despite being cited by name in 2 other files' own comments). NOT a "thin orchestrator" as those comments guessed: refreshes the 4 cached PadSlot pointers (player 0 reuses g_padStatus on the first iteration only, same idiom a dozen sibling per-frame update functions establish), calls MaybeUpdatePicwickMenuGrid, ticks all 113 approach-integrator widgets from state+0xCC (fn_800699A8, the same struct game/UpdateVsArenaSetupState.c already confirmed), ticks the 3 tab-panel crossfade accumulators (state+0x1C/+0x24/+0x2C) whose derived bytes (+0x20/+0x28/+0x30) are exactly the gates game/fn_8005DD34.c's own draw dispatcher reads, ticks the tab-bar-icon highlight (state+0x34/+0x3C/+0x44) and the OPTIONS tab's own per-row highlight indicators (cross-checked row-for-row against game/OptionsMenu.c's own MaybeUpdateSoundOptionsMenu), ticks a row-change highlight-flash state machine, and unconditionally ticks the shared screen-fade overlay via MaybeAdvanceGrowState. Found via ground-truth disasm + m2c (which recognized UpdatePadSystem/MaybeAdvanceGrowState automatically from already-landed sibling headers). Landed fn_800C5A2C (game/fn_800C5A74.c, its address-contiguous "fade DOWN" mirror) alongside it. NonMatching, honest first cut for a function this size - see file's own top comment for the full per-step writeup and its documented scope limits.
            Object(NonMatching, "game/PicwickMenuGrid.c"),  # MaybeUpdatePicwickMenuGrid (0x8005B898, size 0x249C): Picwick screen's (game state 4) real per-catch-up-frame state machine, dispatches on state+0x7DF via the same jumptable_8016B37C sweep_data_8016A5F8.c already named. mode 0=idle, 1=tab bar, 2/3=ITEMS browse/pick (saveSlot+0x19/+0x1A/+0x1E), 4/5=FROGS equivalent, 6=OPTIONS (cross-checked against OptionsMenu.c's MaybeUpdateSoundOptionsMenu, same saveSlot+0x3E/+0xB6/+0xB7/+0xC8 fields, edited directly not through OptionsMenuState). real remaining gap is a register-NUMBERING residual (r30/r31 vs retail r29/r30, already root-caused down from a register-COUNT bug across 3 prior passes); no new angle found in the latest audit.
            Object(NonMatching, "game/DrawPicwickScreenFrame.c"),  # fn_8005DD34 (0x8005DD34-0x8005E0DC, size 0x3A8): Picwick's own real top-level per-frame draw dispatcher, called once per frame from game/PicwickState_2.c's UpdatePicwickState - cited by name as "still undecompiled" in both game/PicwickMenuGrid.c's own top comment and game/MaybeDrawPicwickFrogsTab.c's own top comment (was completely unclaimed - no splits.txt/configure.py entry). Resets text/render state, paints a fullscreen overlay, draws the tab bar unconditionally (still-unclaimed fn_8005E0DC), draws each of the 3 tab panels while its own crossfade byte (state+0x20/+0x28/+0x30, driven by game/fn_8005B4A8.c's own per-frame tick) is nonzero - FROGS via the already-landed MaybeDrawPicwickFrogsTab, ITEMS/OPTIONS via the still-unclaimed fn_8005E240/fn_8005EA24 - draws several highlight-glow badge loops keyed off g_currentSaveSlot fields already documented elsewhere in this cluster, and 2 more unrelated flag-gated calls (fn_8013FD1C/fn_8013F0F0, both still unclaimed). Found + confirmed via m2c (build/GKREB2/asm/auto_01_8005DD34_text.s, which recognized MaybeResetTextWindows/MaybeSetTextRenderState/MaybeDrawFullscreenGradientQuad/MaybeRestoreRenderState/MaybeFinishFrameCopy automatically from already-landed sibling headers) + ground-truth disasm for everything else. NonMatching, honest first cut - the 4 still-unclaimed sibling draw/flag helpers are left as well-evidenced externs rather than chased transitively, see file's own top comment for the full writeup and scope.
            Object(NonMatching, "game/MaybeDrawPicwickFrogsTab.c"),  # MaybeDrawPicwickFrogsTab (was fn_8005E73C, 0x8005E73C-0x8005EA24, size 0x2E8): Picwick's FROGS-tab draw half, found via tools/elfutil.py's find_sda_refs against lbl_8029BD50's own real address while chasing whether the 15-frog name/bio table (game/fn_8006B074.c's own extern comment) has a real "player picks a frog, sees its name+bio" screen consumer beyond that file's own minor secondary use. Called from fn_8005DD34 (game/PicwickMenuGrid.c's own sibling draw dispatcher, still undecompiled) only while state+0x20's own crossfade byte is nonzero. Draws 2 translucent backdrop quads, a per-frog owned-highlight-glow quad for each of the 13 FROGS-list slots, then (mode 4/5 only) the cursor's own selected frog's name+bio text via lbl_8029BD50 - see the file's own top comment for the full writeup. NonMatching, first cut: real control flow/field offsets/call shapes all confirmed via m2c + ground-truth disasm cross-check (build/GKREB2/asm/auto_01_8005DD34_text.s), not guessed.
            Object(Matching, "game/MaybeTickFadeOutCountdown.c"),
            Object(Matching, "game/CreateFadeTask.c"),
            Object(Matching, "game/fn_80069974.c"),
            Object(Matching, "game/TickApproachIntegratorWidget.c"),
            Object(NonMatching, "game/MaybeReleasePoolNodeChain.c"),  # MaybeReleasePoolNode's real canonical signature is 3-arg (game/PoolNodeList.h) - the 3rd (dead) argument this recursive function now passes grows it 36 bytes past its previous exact match; flipped from Matching.
            Object(Matching, "game/Nop_80069BDC.c"),
            Object(NonMatching, "game/MaybeUpdateSuddenDeathThrowResult.c"),    # MaybeUpdateSuddenDeathThrowResult (was fn_80069BE0, 0x80069BE0-0x8006B074, size 0x1494): Attract Mode's slot-7 per-"kind" sub-state handler (game/sweep_data/sweep_data_8016A5F8.c's own lbl_8016E77C table), by far the largest of the 10 entries - the "per-throw score/combo result + caption/SFX popup" function this cluster was originally targeting. The +0x71 per-throw outcome code (4-17, read from the active player's own throw-record array, NOT a character selector) collapses to only 4 shared SFX ids via 2 ground-truth-disassembled internal jump tables (jumptable_8016C2D8/jumptable_8016C310); the actual on-screen caption TEXT is composed once at level-init time into 1 of 14 pre-existing render-slot Actors this function's own fn_80006AA4 callee just re-points a live overlay at (lbl_80262AD8[code+0x12A]) - the literal strings could not be recovered from static analysis alone (see fn_80006AA4.c's own comment). NonMatching, real partial progress: the pooled-float-constant caching fix from sibling fn_8006D15C.c/fn_8006CE34.c applied and verified on 5 of this function's blocks (case 0 B-button if/else, case 1 B-button if/else, case 2 B-button reset); case 1's kind-switch sub-blocks and case 2's up/down blocks still need the same treatment - not chased to byte-exact given the size of this function.
            Object(NonMatching, "game/DrawAttractModeThrowMarkerBoard.c"),  # fn_8006B074 (0x8006B074-0x8006BC50): Attract Mode's own per-frame "throw marker board" draw helper, called only while the active player's sub-state is 7 (the throw-result caption fn_80069BE0 drives is on screen) - see file's own comment. Confirmed via m2c (same auto blob as fn_80069BE0). INVESTIGATED 2026-09-06: 7 real structural gaps fixed (missing MessageChannelParams.h include causing K&R-implicit crclr loss, u16-vs-s16 magic-double bias, un-hoisted atlas base pointer, un-cached fn_800B9B10 results, wrong 4-byte-stride table read, un-refreshed player record + un-cached g_levelData global in the 2nd outcome loop, SetFontAtlas(0) call-order in both switch cases) - 77.1% -> ~90.1% fuzzy match. NonMatching, remaining residual is a systemic lbzx-vs-direct-lbz register tie-break across several small table reads, not closed by pointer materialization here (unlike its analog in fn_8006D15C) - see file's own comment.
            Object(Matching, "game/sweep_data/fn_8006C4F0.c"),
            Object(Matching, "game/sweep_data/fn_8006C68C.c"),  # fn_8006C68C (0x8006C68C, size 0x90): byte-shape twin of fn_8006C4F0, draws lbl_8016BF88[0]/[1] via DrawQuadAtCorners/DrawQuadOffsetXY with slightly different corner offsets. Was previously unclaimed; header stub's void(void) signature was stale, fixed to its real 2-arg shape.  # fn_8006C4F0 (0x8006C4F0, size 0x90): a (dead) - MaybeSetTevPresetB(1), draws lbl_8016C008[0] via DrawQuadAtCorners with corner offsets, then lbl_8016C008[1] via DrawQuadOffsetXY. Was previously unclaimed; header stub's void(void) signature was stale, fixed to its real 2-arg shape.
            Object(Matching, "game/sweep_data/fn_8006CA88.c"),  # fn_8006CA88 (0x8006CA88, size 0x6C): a (dead) - calls MaybeSetTevPresetB(1), draws lbl_8016BEA8 via DrawQuadOffsetXY(&lbl_8016BEA8, 1, (s32)b[0], (s32)b[4]). Was previously unclaimed - TRUE 0 diff confirmed, the pre-existing header stub's void(void) signature was stale/wrong, fixed to its real 2-arg shape; no other file needed updating.
            Object(Matching, "game/sweep_data/fn_8006CAF4.c"),  # fn_8006CAF4 (0x8006CAF4, size 0x88): sibling, draws both rects of lbl_8016BE88 (2-elem array) via DrawQuadOffsetXY. Was previously unclaimed; header stub's void(void) signature was stale, fixed to its real 2-arg shape.
            Object(NonMatching, "game/DrawAlphaBlendedOffsetQuad.c"),  # fn_8006BC50 (m2c_sweep gap scan, address-contiguous with game/fn_8006B074.c): draws a fixed alpha-blended white quad offset by 2 positions when arg0's own +0x93C alpha field is nonzero. Real args confirmed via disasm - m2c's own first-cut guess had wrongly added a bogus 6th `255.0f` argument to DrawColoredQuadOffset (real header only takes 5, no float register is ever loaded for this call). NonMatching residual: retail's `byte | 0xFFFF0000 | 0xFF00` color merge compiles to 3 instructions (clrlwi+oris+ori) but MWCC optimizes every source variation tried here into a shorter 2-instruction rlwimi merge instead - an accepted codegen-optimization tiebreak, see file's own comment.
            Object(Matching, "game/TickChannelApproachValues.c"),
            Object(NonMatching, "game/ResetThrowResultLayoutPhases.c"),  # Fused from ResetThrowResultLayoutPhase2.c + ResetThrowResultLayoutPhase1.c: address-contiguous (0x8006CE34-0x8006D49C), explicit siblings - each function's own doc comment already names the other as the sibling "reset visual layout" helper for Attract Mode throw-result sub-states 1/2, dispatched from the same fn_80069BE0 switch on the same working record. Both still NonMatching individually - see each function's own doc comment for its real residual.
            Object(Matching, "game/ResetActorExtraDataGroup0x38.c"),
            Object(NonMatching, "game/fn_8006DE18.c"),  # Also lands fn_8006DD84 (0x8006DD84, size 0x94, address-contiguous right before) - previously unclaimed: conditional state-reset, copies g_levelData's per-player record byte, forwards a self-indexed halfword to fn_80066EA8. 3/37-instruction residual (D-form-vs-indexed-addressing tiebreak) - flipped this whole file to NonMatching for that one function; fn_8006DE18 itself individually re-verified TRUE 0 diff, unaffected.
            Object(Matching, "game/fn_8006DE64.c"),
            Object(Matching, "game/fn_8006DEA4.c"),
            Object(NonMatching, "game/fn_8006E1CC.c"),  # fn_8006E1CC (0x8006E1CC-0x8006E288, size 0xBC): previously an unclaimed auto-blob gap. Called as fn_8006E1CC(0, 1, ctx) right after fn_80066D40(0, 1, ctx) from all 3 mode updates - first arg is always literal 0 and confirmed genuinely unused (never read in the disasm). Adds `b` into lbl_80263DA8's own +0x4 accumulator, then latches (lbl_80263DA8[2], never reset here) a +0x8 snapshot from either a per-player byte scaled by a real `/100` (MWCC's standard signed-divide-by-100 magic-multiply idiom, not a guessed reproduction) or from the accumulator itself depending on the active player's own +0x91 byte sign and a bit test on g_levelData's own +0x2BC per-player pointer array (same array LevelStateUpdateStrokePlay.c's own `*(PadSlot **)(ctx+0x2BC) = g_padStatus` writes). Confirmed via m2c + full ground-truth disasm cross-check, every field offset/branch polarity/the divide idiom verified instruction-by-instruction. NonMatching match after 3 real fixes (see file's own comment: signed-vs-unsigned /100 division, pointer materialization scheduling, split early-returns) - remaining gap is a register tie-break (r6/r7 swap) plus one addressing-mode residual (lwzx vs separate add+immediate-offset lwz), not yet chased further.
            Object(Matching, "game/fn_8006E288.c"),
            Object(Matching, "game/fn_8006E2F4.c"),
            Object(Matching, "game/fn_8006E37C.c"),
            Object(Matching, "game/fn_8006E3AC.c"),
            Object(Matching, "game/StoreFontAtlasFieldGlobal.c"),
            Object(NonMatching, "game/fn_8006F5A4.c"),  # Also lands fn_8006F550 (0x8006F550, size 0x54, address-contiguous right before) - previously unclaimed: conditionally sets 2 bytes and clears a flag bit on a WidgetRecord* found via lbl_8029C0D8+0xc, then calls the still-unclaimed fn_800BA818. fn_8006F5A4 itself: 2 real bugs fixed (sda21-vs-far addressing + pointer-arithmetic scaling, see file's own comment), 1 accepted residual - retail's arg1==3 dispatch keeps 2 extra branch instructions for its empty arg1>3/arg1<3 arms that MWCC's dead-code elimination won't reproduce from equivalent empty C. No caller found yet.
            Object(Matching, "game/fn_8006F650.c"),
            Object(Matching, "game/fn_8006F690.c", extra_cflags=["-use_lmw_stmw on"]),
            Object(Matching, "game/ForwardActorResultFromGameStateResults.c"),
            Object(Matching, "game/ConfigureSoundSource.c"),
            Object(Matching, "game/ShiftAndStoreHistoryByte.c"),
            Object(Matching, "game/sweep/sweep_80070E3C.c"),
            Object(NonMatching, "game/SpawnCharacterActor.c"),  # fn_80070E44: first-time decompile of a previously fully-unclaimed 0x1DC-byte gap. Spawns the up-to-3-part costume/trophy actor group for a rank/costume-kind index (lbl_8016C48C part-id rows -> lbl_80167648 template rows -> fn_800ABFE0), registers each part into the results context blob's (lbl_8029C0D8) own growing per-slot record array, and returns the group's first part. 98.91% - one real register-allocation tie left on the loop-top part-id load. See file's own comment.
            Object(NonMatching, "game/sweep/sweep_8006FFB4.c"),  # fn_8006FFB4: slot 8 of the lbl_8016C46C results-screen substate dispatch table (see game/ResultsStateCluster.c) - real logic (progress-accumulator advance + clamp-or-lerp a counter field), fixed m2c's unhandled `cror eq,gt,eq` (>= idiom). 2 real diffs remain (kFloatTwo genuinely regresses scheduling when referenced by name, and a compiler-synthesized magic double not expressible as a source literal) - see file's own comment for the full history.
            Object(NonMatching, "game/ResultsStateCluster.c"),  # Fused from ResultsStateUpdate.c + ResultsStateExit.c + ResultsState.c: address-contiguous (0x800710A4-0x80071B94), the real update/exit/init lifecycle for GAME_STATE_RESULTS (7) - each function's own doc comment already cross-references the others (MaybeUpdateResultsState/MaybeExitResultsState/MaybeInitResultsState all read or write the same lbl_8029C0D8 context blob MaybeInitResultsState allocates). A 4th contiguous file, MaybeUpdateGashaponState.c, was deliberately excluded - confirmed a different subsystem, not part of this lifecycle. All 3 functions still NonMatching individually - see each function's own doc comment for its real residual.
            Object(Matching, "game/SetActorExtraDataByteField0x27.c"),
            Object(Matching, "game/sweep/sweep_80076B48.c"),
            Object(NonMatching, "game/AppendPairedTimedEventCluster_8007764C.c"),  # fn_8007764C/fn_8007767C (0x8007764C-0x800776AC): first-time decompile of a previously fully-unclaimed gap. 2-slot paired-value ((a,b,c) not just (a,b)) timed-event log in lbl_80263E18, s16 (not u16) counter. NonMatching: pure register/addressing-mode ties - see file's own top comment.
            Object(Matching, "game/ResetTimedEventLog.c"),
            Object(Matching, "game/sweep/sweep_800776DC.c"),
            Object(Matching, "game/ClassifySlotHeight.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/RefreshDrawItemListField0x18.c"),
            Object(Matching, "game/SetActorExtraDataIntField0x74.c"),
            Object(Matching, "game/ReceiveBlockingQueueMessage.c"),
            Object(NonMatching, "game/SendBlockingQueueMessage3.c"),  # MaybeSendBlockingQueueMessage3 (was fn_8007A49C): 2/10 words differ (instruction-scheduling plateau, see file's own comment) - OSSendMessage to the queue at ctx+0x1A30 with flags OS_MESSAGE_BLOCK. No bl caller found yet.
            Object(Matching, "game/fn_8007A644.c"),  # fn_8007A644 (0x8007A644, size 0x30): if a's own +0x710 word is nonzero, resumes the OSThread embedded at a's own +0x718 via OSResumeThread. Same shape as game/fn_80079D40.c/game/fn_8007A370.c. Was previously unclaimed - TRUE 0 diff confirmed, sole real caller (0x8007bd3c) itself still fully unclaimed.
            Object(Matching, "game/ReceiveBlockingQueueMessage2.c"),
            Object(Matching, "game/TevSlotPresets.c"),
            Object(Matching, "game/DrainMessageQueue.c"),
            Object(Matching, "game/TryEnterState2AndResetFields.c"),
            Object(NonMatching, "game/SendBlockingQueueMessage0x6C0.c"),  # MaybeSendBlockingQueueMessage0x6C0 (was fn_8007BDC0): 2/10 words differ (instruction-scheduling plateau, see file's own comment) - OSSendMessage to the queue at ctx+0x6C0 with flags OS_MESSAGE_BLOCK. 7 bl callers found, none yet identified.
            Object(NonMatching, "game/fn_8007CB70.c"),  # fn_8007CB70 (0x8007CB70, size 0x80): if value (an Actor*) is non-NULL, restores its own rotation matrix/position from a 12-word cached snapshot in its own extraData substruct, resets a timer float and a state byte. Was previously unclaimed, sole real caller (game/ActorEventHandlerCluster_8002D488.c) already used the pre-existing header's real signature.
            Object(Matching, "game/fn_8007C320.c"),  # fn_8007C320 (0x8007C320, size 0x6C): if a is non-NULL, disables locked cache/interrupts, unregisters a's own +0x1A4 AI DMA callback if set, restores interrupts, frees a, clears lbl_8029C0F8. Was previously unclaimed - TRUE 0 diff confirmed, sole real caller (0x800bf01c) itself still fully unclaimed.
            Object(Matching, "game/fn_8007C0A4.c"),
            Object(NonMatching, "game/GetActorExtraDataFloatField0x2C.c"),  # Also lands fn_8007D2A0 (0x8007D2A0, size 0x54, address-contiguous right before) - previously unclaimed: if a/b both non-NULL, copies+swaps 3 float fields from a->0x74's extraData into b (with c added to one), via a real float-to-int-bitpattern stack roundtrip (destination fields are s32-typed, not f32). Close but not exact (4/21 instructions, stack-slot-allocation tiebreak) - flipped this whole file to NonMatching for that one function; MaybeGetActorExtraDataFloatField0x2C itself individually re-verified TRUE 0 diff, unaffected.
            Object(NonMatching, "game/SetActorExtraDataByteField0x23AndMaybeSubState.c"),  # fn_8007D300 (0x8007D300, size 0x24): first-time decompile of a previously fully-unclaimed gap. Stores value into actor+0x74's own extra-data substruct +0x23 field; only when value==1, also merges constant 13 into actor+0x1B's own low 6 bits (same 6-bit-subtype idiom game/fn_8008CAB0.c already uses for the same byte). No caller found yet. NonMatching, 2/9 real word diffs - the exact same confirmed constant-fold tie game/fn_8008CAB0.c's own comment documents for this identical bitfield-merge idiom, not fixable by source rephrasing. See file's own top comment.
            Object(Matching, "game/GetActorSubStateFlagByte.c"),
            Object(Matching, "game/LookupAndStoreFieldPair.c"),
            Object(Matching, "game/WeightedRollTable.c"),
            Object(Matching, "game/VsSetupState.c"),
            Object(NonMatching, "game/MaybeDrawVsSetupWizard.c"),  # MaybeDrawVsSetupWizard (was fn_8007D718): 59.3% fuzzy - honest NonMatching landing for a large (0x1234-byte) GX-drawing-heavy function - the CONFIRMED drawing half of the VS SETUP wizard (was only a hypothesis before this session), see file's own comment and game/VsSetupState.c's own top comment. UPDATED 2026-09-10: the "not a logic gap" claim was never rawdiff-verified - found and fixed a real inverted-comparison bug repeated at all 9 per-panel fade gates (`value > 640.0f && value < -640.0f`, an impossible/dead condition; real retail condition is `value < 640.0f && value > -640.0f`, a normal bounds check). Confirmed via fresh rawdiff that all 9 gates' branch direction now matches retail exactly. 59.30% -> 59.38% fuzzy (barely moves the byte-diff count, which is dominated by a large, separate, genuine register-allocation/stack-frame-size gap - retail keeps far more registers, f23-f31/r19-r31, resident across panels - the same accepted register-tiebreak-playbook class), but a real, independently-confirmed logic fix, not just a tie-break.
            Object(NonMatching, "game/DrawVsSetupWizardItemTrackPanel.c"),  # fn_8007E94C: real address 0x8007E94C, size 0xBF8. Real sibling of game/MaybeDrawVsSetupWizard.c's own MaybeDrawVsSetupWizard (called there as `fn_8007E94C(a)`, same wizard record). Draws a 9-quad transition-progress panel gated on `w+0xB1B`, then a 3-way per-case-duplicated (real disasm duplication, not refactored) item-track draw loop over `w+0x34`/`w+0x35`/`w+0xAC4`/`w+0x3C`, switched on `w+0x34`'s own value (0/1/2/other pick a different `lbl_8029E4xx` tuning-constant set). NonMatching, first cut - every field offset/array index (each `&lbl_8016D150 + N` byte offset converted to its real TexturedRect array index) and call argument (DrawQuadAtCorners real 6-arg / DrawQuadOffsetXY real 4-arg signatures) confirmed against disasm, fixing several m2c leftover-register-as-argument artifacts (same class as MaybeDrawVsSetupWizard.c's own comment).
            Object(NonMatching, "game/MaybeUpdateVsSetupWizard.c"),    # MaybeUpdateVsSetupWizard (0x8007F544, size 0x1BAC): the confirmed update half of the VS SETUP wizard (see MaybeUpdateVsSetupWizard.h for the full 6-sub-state writeup, MaybeDrawVsSetupWizard.c for the matching draw half). real control flow/state transitions/callee signatures confirmed, including the top-level dispatch real 7-entry jumptable_8016D660 (needed an explicit case 0: break to get MWCC to emit a real jump table instead of a compare chain). Several real bugs fixed: a u8-vs-float miscast comparison at 11 call sites, a u16-vs-float miscast table read at 6 call sites, 4 loops needing a real for/break shape to get retail mtctr/bdnz, 2 undersized widget-global extern declarations that were defeating small-data-addressing analysis. Remaining gap is dominated by a pervasive M2C_FIELD addressing-mode tie-break (indexed load/store vs computed-pointer-then-displacement) - a good permuter target. Leaves 4 still-unclaimed neighbor functions as real-signature externs.
            Object(NonMatching, "game/VsSetupStateCluster.c"),  # Fused from UpdateVsWizardCursorWidgetPos.c + MaybeExitVsSetupState.c + MaybeInitVsSetupState.c: address-contiguous (0x80081414-0x80081D48), the real init/exit/widget-update cluster for GAME_STATE_VS_SETUP (13). Surfaced a real cross-TU type mismatch on the shared global lbl_8029C100 (s32 in MaybeInitVsSetupState/VsSetupState.c vs void* in MaybeExitVsSetupState) - MWCC hard-errors on a block-scope redeclaration with a different type, so neither declaration is kept at file scope; each function now carries its own function-local extern. All 3 functions still NonMatching individually - see each function's own doc comment for its real residual. Also lands fn_80081D48 (0x80081D48, size 0x4C, address-contiguous right after) - previously unclaimed: per-player 17-entry 0.0f/1.0f flag-to-float conversion loop into a sub-array, 73.89% fuzzy.
            Object(NonMatching, "game/MaybeUpdateSlideshowState.c"),  # first-time decompile (0x80082AB4, size 0x1F8), previously-unclaimed real-named function - GAME_STATE_SLIDESHOW (12)'s own Update handler. Found and fixed a dropped-argument bug in its own header (was void(void), real signature is s32(s32 elapsedFrames)). Advances the blob's own +0xc timer once (real 1/30 rate, ~12*pi wrap threshold, both confirmed via direct DOL float read), then loops elapsedFrames times advancing a wraparound counter, dispatching through a real 6-entry function-pointer table (lbl_8016D680, indexed by the blob's own +0 sub-state byte) with g_padStatus, and advancing the shared g_screenFadeOverlay/g_fadeState fade timers via the already-landed MaybeAdvanceGrowState/MaybeUpdateFadeState. NonMatching - every confirmed-named callee/global/branch matches disasm; several still-opaque helper functions (fn_800BB594/fn_800BC998/fn_800BEC88/fn_80081D94/fn_800BB32C/fn_800BC8B8/Thunk_800BEC64) and the sub-state table's own callees not chased further.
            Object(Matching, "game/MaybeExitSlideshowState.c"),
            Object(NonMatching, "game/MaybeInitSlideshowState.c"),
            Object(NonMatching, "game/SetSharedBlobFieldTriple.c"),  # fn_800830A8 (0x800830A8, size 0x24): first-time decompile of a previously fully-unclaimed gap. Copies 3 fields into the shared lbl_8016D8C8 blob (same blob game/SetSharedFloatField0x8.c's own setters touch). real logic 100% confirmed, a genuine register-allocation tie on which of 2 hoisted loads gets which register - see file's own top comment.
            Object(Matching, "game/fn_800830CC.c"),
            Object(Matching, "game/SetSharedFloatField0x8.c"),  # Also lands fn_8008319C (0x8008319C, size 0x34, address-contiguous right after) - previously unclaimed: calls fn_8012CEC0(a, a, &scratch, lbl_80166450+0xc); its own b/c/v1/v2 params are genuinely never read. TRUE 0 diff confirmed.
            Object(Matching, "game/Nop_80083CBC.c"),
            Object(NonMatching, "game/fn_80083E58.c"),  # fn_80083E58 (0x80083E58, size 0x3C): initializes a widget's own fields (+0x35c/+0x350-8/+0x364-70), copying a Vec3 from g_actorManager->primaryWidget. Was previously unclaimed, confirmed 1 real call site (game/ActorEventHandlerCluster_8002D488.c).
            Object(NonMatching, "game/CharacterSelectState.c"),    # MaybeCharacterSelectConfirmPhase/MaybeCharacterSelectPickPhase/MaybeUpdateCharacterSelectState/MaybeExitCharacterSelectState/MaybeInitCharacterSelectState (0x80084260/0x80084370/0x80084990/0x80084DB4/0x80084E30, contiguous) - GAME_STATE_CHARACTER_SELECT (14)'s real init/update/exit plus both of lbl_8029BD58's phase handlers, first-time decompile via m2c + disasm cross-check. Confirmed via real code to be Champion mode's own single-player character-selection screen, a SEPARATE implementation from VS Mode's own "SELECT A CHARACTER AND FROG" (game/UpdateVsArenaSetupState.c) - different struct shape/size and a different state-machine mechanism (a real 2-entry function-pointer phase table, lbl_8029BD58, dispatching to MaybeCharacterSelectPickPhase/MaybeCharacterSelectConfirmPhase, vs VS's own inline cursor/exclusion-bitmask switch). Decompiling the phase handlers also confirmed the exact GAME_STATE_LOGO transition site (include/game/MaybeUpdateVsSetupWizard.h's own top comment) is MaybeCharacterSelectConfirmPhase, and revealed "selectedIndex" doubles as a course-group selector (0-4) matching game/ResultsStateExit.c's own 5-group course layout - this screen picks both a character AND (implicitly) which course group to play. See include/game/CharacterSelectState.h for the full struct writeup. Real logic/call-shape/field-offsets cross-checked against disasm; NOT yet byte-tuned against retail (honest first-cut landing, same bar as game/UpdateVsArenaSetupState.c).
            Object(NonMatching, "game/fn_80085054.c"),  # 14/31 real word diffs, add-then-displacement vs offset-then-indexed register-tiebreak - see file's own doc comment for what was tried.
            Object(NonMatching, "game/fn_800851B8.c"),  # fn_800851B8 (0x800851B8, size 0x28): reads a's own +0x14 halfword id to index an 8-byte-stride array at g_actorManager->0x4c, dereferences that entry's own +0x8 pointer, returns the float at b*0x18+0x54. Was previously unclaimed, both real call sites (fn_800530D8/fn_80053310) themselves still fully unclaimed.
            Object(Matching, "game/CompareLevelTransitionParamRecords.c"),
            Object(NonMatching, "game/CreateActorRingShapeRecord.c"),  # fn_800854B0 (0x800854B0, size 0x4D0), 79.54% fuzzy: first-time decompile of a previously fully-unclaimed gap. Builds a 0x45C-byte "shape" record (fixed AABB-ish box, texId/scale, a 32-vertex 4-ring/8-point circular fan with radial UV, 2 trailing index tables) and appends it to g_actorManager->shapeTable via game/AppendTableEntry8.c - see file's own top comment for the full writeup.
            Object(Matching, "game/GetActorExtraDataShortField0x2E.c"),
            Object(Matching, "game/fn_8008645C.c"),
            Object(Matching, "game/SetActorExtraDataFloats0x1C0x200x24.c"),
            Object(Matching, "game/MaybeInitActorSubStateType3.c"),
            Object(Matching, "game/fn_8008787C.c"),
            Object(Matching, "game/fn_80087910.c"),
            Object(Matching, "game/fn_80087968.c"),
            Object(NonMatching, "game/fn_80088198.c"),  # Also lands fn_80088300 (0x80088300, size 0x88, address-contiguous right after) - previously unclaimed: looks up lbl_8016D9A8[b], calls AllocTask(c,d,tick,userData,0x70), stores e into task->0, invokes entry->callback() if set. 3/35-instruction residual (pure register-allocation tiebreak) - flipped this whole file to NonMatching for that one function; fn_80088198 itself individually re-verified TRUE 0 diff, unaffected.
            Object(Matching, "game/Nop_8009916C.c"),
            Object(Matching, "game/SetActorExtraDataIntField0x28.c"),
            Object(Matching, "game/RenderSlotFlags.c"),
            Object(NonMatching, "game/DrawTiledScrollBackground.c"),  # Fused from the address-contiguous DrawTiledScrollBackground.c (Matching, TRUE 100%) + DrawGradientQuad.c (see MaybeDrawFullscreenGradientQuad's own doc comment for the residual register-rotation gap). Both are general-purpose GX draw primitives from the 0x80099CA0-0x80099F2C range; kept as one file per this project's SDK/TU-boundary fusion pass since address-contiguity plus 2 real, already-named/understood functions is enough signal, even without a themed shared name. Per-function match status unaffected by the merge - verified via raw_bytes_match/report.json before and after.
            Object(NonMatching, "game/DrawText.c"),  # DrawText (was fn_8009A1F4) - real single-line text renderer confirmed via full disasm (measures via LayoutTextLine, centers horizontally, emits one GX_QUADS quad per glyph with POS3f32+COLOR3u8+TEXCOORD2s16). UPDATED: 32.4% -> 41.8% fuzzy, verified via tools/elfutil.py diff_symbol/raw_bytes_match. 3 real logic fixes landed: missing MaybeFlushChannelState() call added, uRight texcoord formula corrected (real retail always uses params.unk8, never `scale`), and the real scale!=1.0f per-vertex scale-about-pivot position transform implemented via a hand-transcribed ps_sub/ps_madds0 asm block (previously not implemented at all). See the file's own top comment for the remaining register-allocation/scheduling-class residuals (none are logic gaps).
            Object(Matching, "game/BindTextRenderState.c"),
            Object(NonMatching, "game/InitSoundEngineState.c"),  # MaybeInitSoundEngineState (was fn_8009A9A8) - zeroes and sets up the persistent g_saveDataBuffer save-slot buffer (RENAMED 2026-09 from lbl_80264280/"sound-engine state block" - confirmed to be the real 4-slot Memory Card save-data buffer, see include/game/SaveSlotState.h), seeds its flags/mix-setting fields from g_gameSettings and OSGetSoundMode(). raw_bytes_match 34/37 words (was undiffed) - fixed a real GameSettings.soundModeOffset s16-vs-u16 type bug (retail's read is a zero-extending lhz); residual 3-word diff is retail scheduling that same read after the lbl_8029C03C=0 store where our compile schedules it before, confirmed source-order-independent (4 reorderings tried, same result) - see the file's own comment. UPDATED: this function's own 4 confirmed sub-struct fields (+0x3E/+0xB6/+0xB7/+0xC8) converted from raw offset casts to a local SaveSlotInitFields struct (this file only - g_currentSaveSlot itself stays void* project-wide, see include/game/SaveSlotState.h) - re-verified byte-for-byte identical via raw_bytes_match after the retype, same 3-word residual as before.  # MaybeBindTextRenderState (was fn_8009A8D8): true 100% - text-specific render-state prep called right before DrawText in MaybeDrawLanguageSelectMenu: invalidates a cache slot via GetMessageTexCacheSlot, configures 3 Tev stages (matching game/Message.c's own text-setup values), re-binds the active text texture, sets channel params.
            Object(Matching, "game/sweep/sweep_8009AA3C.c"),
            Object(Matching, "game/sweep/sweep_8009B51C.c"),
            Object(Matching, "game/sweep/sweep_8009B638.c"),
            Object(NonMatching, "game/sweep/sweep_8009B8C4.c"),  # 13-entry table entry 4 (0-based): twin of sweep_8009BC80's config+completion-poll shape, plus a search+registration substate - see the file's own comment.
            Object(Matching, "game/sweep/sweep_8009BC80.c"),
            Object(Matching, "game/sweep/sweep_8009BF64.c"),
            Object(NonMatching, "game/sweep/sweep_8009C1A4.c"),  # 13-entry table entry 10 (0-based): sibling of entry 11, larger residual prologue register-allocation gap - see the file's own comment.
            Object(NonMatching, "game/MaybeShowSaveScreenMessage.c"),  # GetLanguage's real canonical signature is s32(s32 unused) (game/GetLanguage.h) - costs a real widening at this call site, growing this function by 4 bytes past its previous exact match; flipped from Matching.
            Object(Matching, "game/sweep/sweep_8009C48C.c"),
            Object(NonMatching, "game/sweep/sweep_8009C960.c"),  # 13-entry table entry 2 (0-based): scans candidate save-file records for "RibbitKing", validates via CRC32, checks save-slot "KD" magic words - see the file's own comment.
            Object(Matching, "game/sweep/sweep_8009CCE8.c"),
            Object(Matching, "game/sweep/sweep_8009CDCC.c"),
            Object(Matching, "game/GetScaleRecordType.c"),
            Object(Matching, "game/ConditionalHeapFree2.c"),
            Object(Matching, "game/ForwardSimpleEvent1.c"),
            Object(NonMatching, "game/CopyArrayElementField0x48.c"),  # Also lands fn_800A60C0 (0x800A60C0, size 0x58, address-contiguous right after) - previously unclaimed: initializes a spawn-record element (same stride-0x60/base-0xC layout as MaybeCopyArrayElementField0x48 above), including a real GQR2 quantized paired-single fixed-point pack, hand-transcribed as asm. Some residual differs (15/0x58 instructions) - flipped this whole file to NonMatching for that one function; MaybeCopyArrayElementField0x48 itself individually re-verified TRUE 0 diff, unaffected.
            Object(Matching, "game/SetActorSpawnRecordFlagBit0x8000.c"),
            Object(Matching, "game/GetBoundsCheckedTableEntry.c"),
            Object(Matching, "game/AllocNextZeroedTableEntry.c"),
            Object(Matching, "game/ZeroSubObjectField4.c"),
            Object(Matching, "game/AllocCountedArray.c"),
            Object(NonMatching, "game/DrawWeightBlendedColorAttributes.c"),  # fn_800A63DC: real address 0x800A63DC, size 0xB2C. Registers `weightCount` weight-index arrays (GX_ARRAY 9/0xA/0xB) over ctx->0x2D4's own sub-arrays, then draws a triangle batch (ctx[node]->0x54 count, ctx[node*4]->0x94 records) then a quad batch (ctx[node]->0x194 count, ctx[node*4]->0x1D4 records) of per-vertex u8 color attributes straight to the WGPIPE - same real render-slot weight-blend family as game/fn_8005435C.c, but u8 color fields instead of u16 matrix indices, and a 2-vs-3-fixed-copy real branch-duplicated code path selected by `extraColor` (arg3). NonMatching, first cut - every field offset/loop shape confirmed against build/GKREB2/asm/auto_01_800A63DC_text.s.
            Object(NonMatching, "game/CollectLeafNodesRecursive.c"),  # fn_800A6F08: real address 0x800A6F08, size 0x7F4. Real self-recursive 8-child tree-node walk, manually unrolled 2 levels deep (recursion only kicks in from the 3rd level onward - real disasm structure, not a refactor target): links any leaf child (node->0x44 != 0) onto *listHead, else recurses into that child's own 8 grandchildren. Returns a real 8-byte struct-by-value (r3:r4) - only the 2nd word (an OR-accumulated "found" flag, node->0x3C for a direct leaf) is ever consumed by any real caller. Every field offset/struct-return shape confirmed against build/GKREB2/asm/auto_01_800A63DC_text.s. UPDATED 2026-09-10: fixed 2 real bugs - the struct-by-value return type was forcing a stack-spilled temp at all 64 recursive call sites (remodeled as s64 with an s32 accumulator), and the top-level leaf-node shortcut path was missing the "link node onto *listHead" step its own child-level siblings already did correctly. Closed the entire 640-byte size gap to byte-exact (2036==2036); 397->193 mismatches, remainder a genuine register-rotation tie-break.
            Object(NonMatching, "game/PrecomputeWeightBlendSlots.c"),  # fn_800A8390: real address 0x800A8390, size 0xAD4. Real setup/precompute pass for the SAME render-slot weight-blend struct game/fn_800A63DC.c draws from - builds a 64-bit "which weight slots are used" bitmask by walking the triangle/quad source records, compacts a per-vertex use-count array into a dense slot index, computes an AABB over used vertices, then for each of the 64 possible weight slots allocates+fills its own triangle/quad weight records. Fixed a real __shl2i (64-bit variable-shift helper) dead-argument m2c artifact (real call is just `1ULL << weightIndex`, not 4 arguments). NonMatching, first cut - every field offset/loop shape matches m2c's own clean (zero-M2C_ERROR) translation; calls out to 2 not-yet-decompiled siblings (fn_8012F47C, fn_800A8E64) as real-signature externs.
            Object(Matching, "game/fn_800AA430.c"),
            Object(Matching, "game/FreeRenderSlotWeightBlendData.c"),
            Object(Matching, "game/AllocAndInitAabbObject.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/Nop_800AA830.c"),
            Object(Matching, "game/Nop_800AAB18.c"),
            Object(Matching, "game/Nop_800AB218.c"),
            Object(Matching, "game/SetActorTexturedBlendState.c"),
            Object(NonMatching, "game/GetActorManagerVec3Field.c"),  # fn_800ABDD4 (0x800ABDD4, size 0x38): first-time decompile of a previously fully-unclaimed gap. Getter counterpart to game/OpSetActorManagerVec3Field.c's own setter. See file's own top comment.
            Object(NonMatching, "game/ScanMaxActorHeight.c"),  # fn_800ABE0C (0x800ABE0C, size 0x4C): first-time decompile of a previously fully-unclaimed gap. Max-height scan over g_actorManager's own actor list plus its collision-tree root. See file's own top comment.
            Object(Matching, "game/CopyActorManagerSlotWidget.c"),
            Object(NonMatching, "game/fn_800ABF1C.c"),  # fn_800ABF1C (0x800ABF1C, size 0x70): same pool-record indexing as game/fn_800ABF8C.c; extracts a 10-bit rotate+mask field from b->0x1a, dispatches to fn_800CBD38 or the still-unclaimed fn_800BEB8C. Was previously unclaimed, confirmed 1 real call site (game/ActorEventHandlerCluster_8002C040.c).
            Object(Matching, "game/fn_800ABFE0.c"),
            Object(NonMatching, "game/DispatchNodeListByKind.c"),  # walks a linked list, dispatches each node's +0x16 kind byte via a real jump table (jumptable_8024FCB8). Only residual is the accepted anonymous-vs-named jump-table symbol gap (2/101 raw diffs) - see file's own comment.
            Object(NonMatching, "game/DrawAndTickChampionActorManagerFrame.c"),  # Fused from DrawChampionActorManagerFrame.c + TickChampionActorManagerFrame.c: address-contiguous (0x800ACD78-0x800AD1C4), a real draw/tick sibling pair both already cross-referencing each other and both called back-to-back from LevelStateUpdate.c's own per-frame update. DrawChampionActorManagerFrame still NonMatching (paired-single centroid block, see file); TickChampionActorManagerFrame has one confirmed-plateau 2-word register-tiebreak residual (see file).
            Object(NonMatching, "game/fn_800AD458.c"),  # fn_800AD458: first-time decompile (m2c + hand-disasm) - sole confirmed caller MaybeInitPicwickState (game/PicwickState.c). Fixed 4 real m2c argument-count/data-flow bugs by hand (fn_8012D48C's spurious 4th pointer arg, fn_8013AFCC's 1st arg should stay a raw pointer not a cast scalar, fn_8013B0A4's missing real 1st arg, and the node-walk's first-time fn_800A9E1C call using entirely wrong args) - see file's own top comment for the full derivation. Every step from the node-walk onward is now register-for-register identical; remaining 120-word gap is an unchased LICM-shape difference confined to the record-copy loop setup (652 vs 644 bytes).
            Object(NonMatching, "game/MaybeResetActorManager.c"),    # MaybeResetActorManager (was fn_800AD6DC): first-time decompile - previously an unclaimed 0x21C-byte gap right after DispatchNodeListByKind.c. Called `(g_actorManager)` from every top-level game state's own exit routine (LevelStateExit.c/LevelState.c/PicwickState.c/ShopState.c/ScorecardState.c/BottleCapState.c/EndingState.c/HolePreviewState.c/SoundTestState.c) - a shared teardown-then-reinit step for the actor manager. 2 real bugs found+fixed: (1) locally-initialized `zero[3]`/`up[3]` arrays were declared at function-top instead of at their real use point, causing MWCC to materialize them right after the entry guard instead of right before the one call that uses them - re-scoped to a block at that call; (2) those arrays should have been the real shared global constants `lbl_8014C9D0`/`lbl_8014C9DC` (a Vec struct pair) passed BY VALUE, not locally-constructed zero/up literals - fixed via `extern Vec lbl_8014C9D0/lbl_8014C9DC` and updating fn_8012CEC0's own extern signature to take Vec by value for its 3rd/4th args. Remaining 71-diff gap is a register-choice/instruction-order residual in the same memset/reset block (r7 vs r3 for a shared zero constant, some reordered lwz/stw pairs). Most of the ~15 raw-cast callees have unconfirmed real signatures, each individually derived from this function's own call sites - see file's own comment for the full breakdown.
            Object(NonMatching, "game/InitActorManager.c"),  # InitActorManager (was fn_800AD8F8): the actor manager's own constructor, sole caller game/MainLoop.c. Every sub-allocation is the exact allocating counterpart of one of MaybeResetActorManager's releasing fields (see file's own top comment for the full table). NonMatching, 49/174 instructions differ. Fixed: declaring `sub` before `am` closed a register-allocation swap (85->49/174). Remaining gap is a genuine -O4 cross-call instruction-scheduling hoist (retail moves the fn_8012CEC0 Vec-by-value argument setup earlier without moving the call itself) - confirmed not source-fixable (2 manual variants, a ~23,700-iteration permuter run where every candidate actually relocated the call itself, a confirmed-wrong change). Same accepted residual class as MaybeResetActorManager.c's own tail-section gap.
            Object(Matching, "game/MaybeDrawActorMarkerGeometry.c"),
            Object(NonMatching, "game/MaybeFlushActorMarkerQueue.c"),    # MaybeFlushActorMarkerQueue (was fn_800ADFC4): operates on g_actorManager->0x64 (confirmed via field cross-reference against MaybeResetIndexedArraySlot's own reset of the same object's +8/+0x50 fields). Lazily allocates an IndexedElementArray at +0x4C (fn_8012F588(4,0x200,0x100), same allocator LevelStateUpdate.c's `trail` local uses), ensures message-texture resource slot 7 is loaded, resets an embedded render-pipeline sub-struct at +0x28 via fn_8013069C, walks the up-to-0x40-entry node queue at +0x58 (populated by MaybeQueueActorMarkerNode, drained but not shrunk - count at +0x50 isn't reset, matching retail) computing a per-node `scale` via a real switch on `kind` (reproduces retail's own dead-but-compiled `>=4` mask compare via `goto`), forwards `(arg0->0x4C, node, scale)` to MaybeDrawActorMarkerGeometry. NonMatching: 92.3% fuzzy, 75 real diffs - control flow/callees/field offsets confirmed correct; remaining gap is 2 accepted register-choice ties (queue's cached base/walk pointer in r29 vs retail's r30, and the "max of 3 deltas" asm island's dx/dw pair in opposite f-registers from retail), several declaration-order permutations tried with no improvement.
            Object(Matching, "game/QueueActorMarkerNode.c"),
            Object(Matching, "game/ZeroField0x50AndReturn.c"),
            Object(Matching, "game/ResetIndexedArraySlot.c"),
            Object(Matching, "game/AllocActor.c"),
            Object(NonMatching, "game/SnapActorToGroundHeight.c"),  # First-time decompile of a previously fully-unclaimed gap. SnapActorToGroundHeight (was fn_800B1B38) - called by 4 real callers (game/CourseSelectStateInit.c, game/LevelStateAttractMode.c, game/LevelStateStrokePlay.c, game/SpawnCharacterActor.c) right after a freshly spawned actor's position/scale is zeroed; see file's own comment.
            Object(NonMatching, "game/PoolNodeReleaseHook.c"),  # First-time decompile of a previously fully-unclaimed gap. Real signature is void(u8 *node), not the stale void(void) placeholder header - it's the shared pool-node release hook registered by game/InitActorManager.c via SetPoolNodeReleaseHook and invoked from game/ReleasePoolNode.c's MaybeReleasePoolNode; per-actor-type (+0x16) teardown dispatch via jumptable_8024FD6C, same proven switch pattern as game/AllocActor.c's own jumptable_8024FD40. See file's own comment.
            Object(Matching, "game/InitRenderSlotFromTemplate.c"),
            Object(NonMatching, "game/LookupRenderSlotKeyRecordSlow.c"),  # fn_8013B410: first-time decompile. String-keyed hash-bucket lookup (16-entry array at mgrSub+0x48) for AllocRenderSlotFromKey.c's own "slow path" record lookup. See file's own comment for the hash formula (also corrects `key`'s real type to `const char *`, not the `s32` every caller currently guesses). CORRECTED 2026-09-03: a landing agent's "TRUE 100%" claim was verified false (31/56 raw diffs). RE-INVESTIGATED 2026-09-10: real bug was a missing struct filler field (KeyRecordNode's `value` packed at 0x04 instead of the real 0x08) - fixed, loop body now byte-IDENTICAL. 29/56 raw diffs remain, confined to a hash-preamble register/addressing residual (see file's own comment).
            Object(NonMatching, "game/LookupRenderSlotKeyRecordFast.c"),  # fn_8013B4D0: first-time decompile. Sibling of fn_8013B410.c - same hash/chain-walk shape over a different, bigger 16-entry array at mgrSub+8 whose nodes carry 2 extra 3-word vectors. AllocRenderSlotFromKey.c's own "fast path" lookup. CORRECTED 2026-09-03: a landing agent's "TRUE 100%" claim was verified false (35/71 raw diffs). RE-INVESTIGATED 2026-09-10: same missing-filler-field bug as fn_8013B410.c's own KeyRecordNode (KeyLinkNode's `link` packed at 0x04 instead of 0x08) - fixed, node-copy body now byte-IDENTICAL. 24/71 raw diffs remain, same hash-preamble residual class (see file's own comment).
            Object(NonMatching, "game/ParseResourceBlobAndComputeBounds.c"),  # fn_8013B5C4: first-time decompile (new split - previously unclaimed retail-passthrough range with no source file at all). Sibling of fn_8013B860.c/fn_8013B968.c but a different shape: parses a whole raw resource blob into ONE combined GameHeapAlloc'd allocation (own 0x60-byte header + copied data, not a separate bump-pool node) and computes an elementwise min/max bounding box over a table of flagged records inside it. See file's own comment for the full disasm-verified 3-pass breakdown. VERIFIED via elfutil.py diff --full on a freshly rebuilt object: byte-length-EXACT (0x29C/668 bytes) but 87/170 raw instruction mismatches (raw_bytes_match confirms 86 real differences) - every mismatch is a pure register-number/addressing-mode substitution, zero control-flow/call-argument/offset differences. Permuter tried (~14000 iterations, 1600->1185 best score) and plateaued short of 0 - not chased further.
            Object(NonMatching, "game/InsertRenderSlotKeyRecordSlow.c"),  # fn_8013B860: first-time decompile. Insert counterpart of fn_8013B410.c's lookup - heap-copies the caller's data, forwards it to the still-undecompiled fn_8012A628 (a real 2-arg call m2c would drop), then links a new fixed-size bump-allocated node into the same hash table. CORRECTED 2026-09-03: a landing agent's "TRUE 100%" claim was verified false (45/76 raw diffs). RE-INVESTIGATED 2026-09-10: found 2 real bugs - 2 un-merged `return NULL` tails (fixed via `goto fail;`, closing 76->71 real instructions matching retail exactly) and a locally-cached `bucketIndex` where retail rereads `node->bucketIndex` from memory - fixed. 42/71 raw diffs remain (see file's own comment).
            Object(NonMatching, "game/InsertRenderSlotKeyRecordFast.c"),  # fn_8013B968: first-time decompile. Insert counterpart of fn_8013B4D0.c's lookup, sharing fn_8013B860.c's own bump-allocated node pool (distinguished by a `type` tag: 1 here vs 2 there). Forwards to the still-undecompiled fn_8013B5C4 (a real 4-arg call m2c would drop 2 args from). CORRECTED 2026-09-03: a landing agent's "TRUE 100%" claim was verified false (38/77 raw diffs). RE-INVESTIGATED 2026-09-10: real bug was an early `return NULL` that skipped retail's actual shape (store+reload `node->link`, guard the whole hash/link/copy tail in `if (node->link != NULL)`, one unconditional `return node->link;`) - fixed, branch structure and instruction count (74) now match retail exactly. 39/74 raw diffs remain (see file's own comment).
            Object(NonMatching, "game/ResetRenderSlotLookupTable.c"),  # fn_8013BA7C: first-time decompile of a previously fully-unclaimed gap right before game/AllocCounted48ByteArray.c (its own teardown counterpart). Sole real caller (via find_bl_callers against build/orig_main.dol): game/MaybeResetActorManager.c, on g_actorManager->renderSlotLookupTable. Resets both 16-entry bucket-head arrays of the render-slot key-record hash tables (fast at +8, slow at +0x48 - same offsets game/LookupRenderSlotKeyRecordFast.c/Slow.c and game/InsertRenderSlotKeyRecordFast.c/Slow.c already document), GameHeapFree-ing each node's own +8 sub-object (and, slow-list only, calling the just-landed ResetVariableArrayAndSecondaryBuffer on node+0x10 first), then memsets the trailing records[count] area (+0x88, count*0x30 bytes) back to 0. See file's own top comment for the full disasm-verified breakdown.
            Object(NonMatching, "game/fn_800B2058.c"),  # 8th function landed from the same unclaimed cluster - per-record state dispatch (table copy / fixed constants) plus a second pass calling still-undecompiled fn_800B21B4. Found+fixed a real inverted-NULL-check bug. IMPROVED 2026-09-06 (permuter-assisted): 96.39% -> 97.77% fuzzy via 4 verified-safe semantically-inert rephrasings; remaining residual is register-allocation noise plus one branch-duplication-pattern instance (see file's own comment).
            Object(NonMatching, "game/ClipSegmentAgainstAabbPlanes.c"),  # part of the same unclaimed cluster - 3D Liang-Barsky segment-vs-6-plane clip test, sibling of MaybeSegmentIntersect2D.c. 338/344 bytes (6 relocation-only diffs): every real op matches, MWCC's inline-asm scheduler just swaps 2 loop-invariant sda21 loads' relative order - see file's own comment.
            Object(NonMatching, "game/MergeAabbTreeRecursive.c"),  # part of the same unclaimed cluster - biggest function (0x618 bytes), a recursive AABB-merge tree walk over sibling/child chains. Manually reproduced retail's real hand-unrolled shape (2 levels deep, both call sites, 8 real `bl`s) plus a `<=` operator fix and switch-shaped dispatch: 36.07% -> 96.68% fuzzy match (build/GKREB2/report.json); remaining gap is a single recurring register-allocation pattern (extra `mr` at each recursion hand-off) - see file's own comment.
            Object(NonMatching, "game/TestSweepVsSkinnedMeshEntry.c"),  # part of the same unclaimed cluster - iterates entry's per-record array (same array-of-pointers-to-records idiom, distinct from the +0x20/+0x22/+0x24 embedded-table idiom used by fn_800B2F74.c/fn_800B3C44.c), a fn_8012B604-resolved or self+0x10-direct "dir" vector, an unusual short-circuit 6-float bounds overlap test (see file's own comment), then calls the not-independently-landed fn_800B2AEC per sub-record. No byte-match attempted (real opaque callees: fn_800B2AEC, fn_8012BDC0; fn_8012B604 is now landed - see game/fn_8012B604.c - but as a plain-scalar-C rewrite, not a byte-match).
            Object(NonMatching, "game/TestSweepVsFaceWithComputedNormal.c"),  # part of the same unclaimed cluster - fn_800B2928.c's own per-sub-record callee: dominant-axis-drop 2D point-in-polygon test against a face computed fresh from 3 vertices via the not-independently-landed ComputeTriangleNormal, same algorithm shape as game/fn_800B30A0.c/fn_800B3D4C.c.
            Object(NonMatching, "game/TestSweepVsStaticMeshEntry.c"),  # part of the same unclaimed cluster - exact structural twin of game/fn_800B2928.c but with a plain per-axis AABB overlap test instead of the corner-clipped short-circuit shape.
            Object(NonMatching, "game/AccumulateSweepAgainstFaceRecordList.c"),  # 6th function landed from the same unclaimed cluster - accumulates fn_800B30A0's per-record output over a variable-length-record range, same node/entry iteration idiom as fn_800B3C44.c.
            Object(NonMatching, "game/TestSweepVsFacePlaneAndPolygon.c"),  # fn_800B2F74's own per-record callee - segment(posA->posB)-vs-face-plane band test + dominant-axis-drop 2D point-in-polygon test against the face's vertex list, writing a "remaining sweep" output vector on success. UPDATED 2026-09-05: the real paired-single dot-product/hit/axis-select/scale-store math is now hand-transcribed as asm{} blocks (previously plain scalar C, no byte-match attempted at all) - raw_bytes_match confirms 140 real byte diffs remain (49/148 instructions), all register-allocation class (2 `register T*` scratch pointers used as an INDEXED lbzx/lfsx base force MWCC's inline-asm allocator into a non-volatile register, adding a real but retail-absent stw/lwz pair - see file's own comment for the full writeup); every branch, field offset, and paired-single op sequence confirmed correct via full instruction cross-check against ground-truth disasm.
            Object(Matching, "game/fn_800B3C44.c"),
            Object(NonMatching, "game/TestSweepVsFacePlaneAndPolygonAlt.c"),  # fn_800B3C44's own per-record callee - exact structural twin of game/fn_800B30A0.c (same segment-vs-face-plane-band + dominant-axis-drop point-in-polygon algorithm, different record field offsets: 0xb8/0xc4/0xa0 instead of 0x28/0x34/0x10). UPDATED 2026-09-05: same paired-single asm{} transcription pass as fn_800B30A0.c (previously plain scalar C, no byte-match attempted at all) - raw_bytes_match confirms 145 real byte diffs remain (49/153 instructions), same register-allocation-class residual as fn_800B30A0.c (see that file's own comment); every branch, field offset, and paired-single op sequence confirmed correct via full instruction cross-check against ground-truth disasm.
            Object(NonMatching, "game/TestVerticalProbeVsCollisionNode.c"),  # the flagged "bigger, 4-way switch" gap in the same cluster - its own independent (not fn_800B5268.c-driver-related) shape-test dispatch on node's 2-bit type field: types 0/1/3 share a local-space Y-fraction solve then diverge into an AABB-footprint or circle-footprint test, type 2 gets its own ray-vs-sphere discriminant test. Holistically rewritten (2026-09-06): real Gekko paired-single asm for every dot/magnitude computation (PS_DOT_MADD_SUM0 macro) + real physical duplication of the fraction-solve block per case (types 0/1 vs type 3), matching retail's real structure - done together since 2 earlier piecemeal attempts (asm-only, then duplication-only) each independently regressed. Also found and fixed 2 real bugs from an earlier pass's mistaken "+1.0"/"-1.0" homogeneous-w bias claims (re-traced instruction-by-instruction, no such bias actually survives the real ps_sum0 folds). fuzzy_match_percent 20.1% -> 48.2%, byte size now matches retail exactly (1368/1368) - remaining gap is the box-footprint loop's unrolled/branchless-count shape plus ordinary register/stack-slot scheduling, not logic. See file's own comment for full detail.
            Object(NonMatching, "game/FindNearestSteppableNodeY.c"),  # adjacent to the unclaimed cluster - queries game/QueryCollisionTreeRange.c's octree AABB range search around a point/radius, then finds the closest-Y-value candidate node via the same same-sign/opposite-sign idiom as fn_800B44E8.c. UPDATED 2026-09-10: now that fn_8012C5C4 is TRUE 100%, rawdiffed for the first time - fixed a real bug (result-list walk used node->next +0x4, the tree's own sibling link, instead of node->resultNext +0x1c, the distinct result-list splice link). 57/141 instruction mismatches remain, downstream of QueryCollisionTreeRange's own not-yet-byte-matched residual - see file's own comment.
            Object(NonMatching, "game/ResolveCircleOverlapXZ.c"),  # 5th function landed from the same unclaimed cluster - resolves circle-vs-circle XZ overlap by pushing `point` away from each overlapping candidate in `array`. 17/312 bytes, pure f29/f30/f31 register-numbering tie-break, logic+control-flow fully confirmed matching.
            Object(NonMatching, "game/TestSweepVsFacePlaneAndPolygonWithThreshold.c"),  # part of the same unclaimed cluster - exact structural twin of game/fn_800B3D4C.c/fn_800B30A0.c (segment-vs-face-plane band test + dominant-axis-drop point-in-polygon), same record field offsets 0xb8/0xc4/0xa0, but the plane-band threshold is a genuine 5th (float, f1) parameter instead of a record field. UPDATED: dotA/dotB's own delta+dot-product math (previously plain scalar C, no byte-match attempted) is now hand-transcribed as real Gekko paired-single asm islands (kero_ps_math_asm_blocks convention), matching this file's own confirmed retail disasm instruction-for-instruction (verified via tools/elfutil.py diff_symbol against build/GKREB2/obj/game/fn_800B4620.o - dotA's block now differs from retail only by register numbering, a pure tie-break, same class as this project's other landed asm islands). Real retail dotB is actually a redundant dual-candidate corner-offset-table macro (see file's own comment) collapsed here to the single evaluation that's always numerically identical at this call site - a genuine, larger structural difference left as a documented residual, not chased. objdiff-cli mismatch count improved 278/285 -> 264/275 (compiled size 708 -> 704 bytes) on a standalone rebuild against the real retail object; still NonMatching overall - see file's own comment for the full breakdown.
            Object(NonMatching, "game/ResolveSweepVsCapsuleNode.c"),  # part of the same unclaimed cluster - per-candidate sweep-vs-capsule collision resolve, one of the 3 shape tests fn_800B5268.c's driver dispatches into: Y-band gate, then a shape-radius gate via the now-landed game/ComputeDistanceHelpers.c's ComputeXZDistance (fixed a real bug found while landing it - an earlier pass had wrongly passed `shapeEntry` as a 2nd call arg, see this file's own updated comment), then a swept-circle-vs-point-on-axis time-of-impact solve using the already-landed fn_80140E6C (Vec3NormalizeH, exploited for its leftover-register magnitude) and ComputeDistance3D. No byte-match attempted given the inherent paired-single/scalar rewrite gap - see file's own comment.
            Object(NonMatching, "game/ResolveSweepVsQuadFootprint.c"),  # part of the same unclaimed cluster - sweep-vs-quad-footprint collision resolve, the 3rd of fn_800B5268.c's dispatched shape tests: builds a 4-corner footprint via the not-independently-landed BuildNodeWorldAabbCorners, then per-edge tests an interior-vs-corner-nearest case with real (confirmed) differing math for each - see file's own comment.
            Object(NonMatching, "game/ResolveActorSweepCollision.c"),  # part of the same unclaimed cluster - the per-actor collision-resolution driver that dispatches into fn_800B4620/fn_800B4A04/fn_800B4D38 - see file's own comment for details.
            Object(NonMatching, "game/CollectAabbNodesAlongClippedSegment.c"),  # part of the same unclaimed cluster, right after fn_800B5268.c's driver - walks a node list, builds each node's world AABB (BuildAabbCorners for rotation-aware nodes, inlined equivalent math otherwise), overlap-tests against outList's own query box, then clips a segment against it (4-pass plane clip, confirmed to only ever read back ONE fixed plane's data despite stashing 4 - see file's own comment) before prepending survivors onto outList. No byte-match attempted given the unlanded BuildNodeLocalToWorldMtx dependency and this cluster's usual scalar rewrite gap.
            Object(Matching, "game/SegmentIntersect2D.c"),
            Object(NonMatching, "game/TestPointWithinScaledRadiusOfAabb.c"),  # 2nd function landed from the same unclaimed cluster - point-to-AABB clamped squared-distance-vs-radius test.
            Object(NonMatching, "game/fn_80140C38.c"),  # 13/31 real word diffs, same stack-slot-allocation residual as game/ComputeTriangleNormal.c - see that file's own doc comment.
            Object(NonMatching, "game/ComputeTriangleNormal.c"),  # ComputeTriangleNormal (0xEC bytes, 6/59 instructions (was 10), 236/236 bytes - length exact, remaining gap is a confirmed pure stack-slot-allocation residual for the 4 cross-product spill temps, see own doc comment) - a real "face normal from 3 vertices" helper: cross-product of 2 edges (p1-p0, p2-p0), then the same homogeneous fast-inverse-sqrt normalize idiom as game/Vec3NormalizeH.c/game/ComputeNormalizedXZDelta.c (same kRsqrtNRCoeffs/lbl_8029C898/kNormalizeEpsilon/kFloatOne constants), real Gekko paired-single SIMD (ps_merge10/ps_merge11/ps_merge01 cross-product shuffle) m2c can't decode, hand-transcribed directly from disasm. Sole confirmed caller: game/TestSphereVsOrientedBoxNode.c's own face loop (`ComputeTriangleNormal(normal, pv0, pv1, pv2)` - only 3 of the quad's 4 corners are used, sufficient for a planar face's normal).
            Object(NonMatching, "game/TestSphereVsOrientedBoxNode.c"),  # sphere-vs-OBB collision test (edge test + face test), the biggest/most intricate function in the cluster, previously deferred as too complex - m2c gave the control flow, 2 paired-single chunks hand-transcribed. 190/912 bytes, 2 real bugs found+fixed, residual is pure scheduling noise.
            Object(Matching, "game/MaybeTestAabbAgainstFrustum.c"),
            Object(NonMatching, "game/TestNodeCollisionCluster.c"),  # Fused from TestSegmentVsCapsuleNode.c + TestSegmentVsFaceNode.c + TestPointVsCollisionNode.c + fn_800B6FE0.c: address-contiguous (0x800B66E0-0x800B7328), a real shared-"record"-layout collision-test cluster (each function's own doc comment already cross-references the others by name as siblings dispatching into each other - TestPointVsCollisionNode/fn_800B6FE0 both call into TestSegmentVsFaceNode/TestSegmentVsCapsuleNode with the identical (record, node[, entry]) shape). All 5 functions (including TestSegmentVsFaceNode.c's own static PsAbs helper) still NonMatching individually - see each function's own doc comment for its real residual.
            Object(NonMatching, "game/TestPointInsideConvexFaceRegion.c"),  # 7th function landed from the same unclaimed cluster - convex-region point-containment test over the same per-level variable-length-record list as fn_800B2F74.c/fn_800B3C44.c. 66/328 bytes, logic+control-flow confirmed, residual is scalar-vs-auto-vectorized codegen + missing ctr-loop.
            Object(NonMatching, "game/QueryCollisionTreeRange.c"),  # part of the same unclaimed cluster - recursive octree/spatial-node AABB range query (3 explicit unrolled levels matching m2c's own real disasm shape, then recurses into itself for deeper levels), collecting matching leaf nodes into a singly-linked output list via each node's own +0x1C field. Calls fn_8012C5C4 (now TRUE 100%, per-node AABB resolve) plus game/fn_800B7B4C.c/game/sweep/sweep_800B7B3C.c (both landed). UPDATED 2026-09-10: fixed 2 real bugs (spurious 4th `radius` arg on both fn_8012C5C4 calls; node1/node2's AABB-overlap tests restructured from a plain short-circuit `if (A&&B&&...)` chain to retail's speculative-result-register shape, same fix as game/TestCollisionNodeAabbOverlap.c) - raw_bytes_match 136/203 -> 113/203 mismatches, 776 -> 808 bytes (retail 812). NonMatching, 2 residuals remain (see file's own comment): the same minSeed/maxSeed register-swap tie-break as TestCollisionNodeAabbOverlap.c, plus one real last-condition branch-shape asymmetry not yet closed.
            Object(Matching, "game/sweep/sweep_800B7B3C.c"),
            Object(NonMatching, "game/TestCollisionNodeAabbOverlap.c"),  # adjacent to the unclaimed cluster (just past its originally-scoped end) - direct dependency of game/fn_800B7810.c, a plain AABB-overlap test around the now-landed fn_8012C5C4. UPDATED 2026-09-10: fixed 2 real bugs (spurious 4th `radius` arg on the fn_8012C5C4 call - the real disasm never sets one up; return-value shape rewritten to match retail's speculative-r3=0-before-comparisons pattern) - raw_bytes_match 41 -> 15 diffs, 204 -> 200 bytes (now retail's exact size). Sole residual: a 2-instruction register-swap + hoist-timing tie-break on the 2 seed-constant loads (see file's own comment); same class as a pre-existing ~5500-iteration permuter run that didn't close it, not chased further.
            Object(NonMatching, "game/FlushMessageTextureCacheEntry.c"),  # MaybeFlushMessageTextureCacheEntry (was fn_800B98D8) - resets a message texture-cache slot's fade-transition state; called from game/Message.c's FlushTextRingSegment1/2. raw_bytes_match 14/61 - real bugs found+fixed (fn_8012D7E0's true 3-arg signature); an unresolved caller/callee register-mapping oddity remains, see the function's own doc comment. CHECKED 2026-09-02: converting to a real RenderState* local declared at function top regressed 22->28 diffs (hoisted the address materialization ahead of a call) - moving the declaration to its first real use point restored 22/61. Kept at 22.
            Object(NonMatching, "game/UpdateMessageTextureCacheFade.c"),  # fn_800B99C4 (m2c_sweep gap scan): stores `progress` into `entry`'s +0, calls fn_8012D7E0(entry, a, b) (m2c's own first-cut had dropped the leading `entry` arg - a real 3-arg call, confirmed via disasm), then looks up a message-texture-cache slot (lbl_8029A810+0x1168 base, same shape as game/CourseSelectStateInit.c) and updates its fade-alpha/color fields using the same `(s8)(255.0f*(1.0f-alpha))` conversion as the address-contiguous game/FlushMessageTextureCacheEntry.c. Needed a genuine dead 3rd parameter (`unused`, r5 - never referenced but its register slot shifts every later parameter if omitted) to match retail's real register layout. NonMatching residual is tiny: 2 of the last 3 independent `lfs` loads (2 shared sdata2 float constants + a reloaded field) get scheduled in a different relative order than retail; not resolved by any rephrasing tried (including literally porting FlushMessageTextureCacheEntry.c's own expression shape) - see file's own comment.
            Object(Matching, "game/GetIndirectArrayField0x8.c"),
            Object(Matching, "game/fn_800B9AAC.c"),
            Object(Matching, "game/fn_800B9AEC.c"),
            Object(Matching, "game/GetStride0xCArrayElementAddress.c"),
            Object(Matching, "game/fn_800B9B20.c"),
            Object(Matching, "game/InitResourceSlotTable.c"),
            Object(Matching, "game/Nop_800BB8B4.c"),
            Object(NonMatching, "game/DrawTextGlyphs.c"),    # First-time decompile (m2c + hand-disasm) of 2 contiguous functions found while landing game/SoundOptionsMenuDraw.c's help-text draw calls. DrawTextGlyphs (was fn_800BBE74, 0x800BBE74, size 0x90): a float-coordinate sibling of the already-landed DrawTextLine (game/Message.c) - real 5-argument (color, text, x, y, scale) signature confirmed via disasm; the "styleId" 3rd argument both real call sites pass is dead (retail clobbers that register with a stack-buffer address before ever reading it), same bogus-argument class as DrawOffsetQuad.c's DrawQuadOffsetY/DrawQuadOffsetX. DrawGlyphQuadsForAtlas (was fn_800BBF04, 0x800BBF04, size 0x208): a real, explicit-atlas sibling of Message.c's own static MaybeDrawGlyphQuads - field-for-field identical per-glyph POS3f32+COLOR4u8+TEXCOORD2s16 vertex loop (glyphs->unk0/unk2/advance, params->unk8/unk4/unkA all confirmed matching), but binds its own texture via an explicit FontAtlasContext* argument and a different GX channel/slot-option setup block instead of relying on the caller. Fixed 2 real signature bugs in the already-landed game/SoundOptionsMenuDraw.c caller along the way (dropped the dead 3rd argument at both call sites). DrawTextGlyphs is now TRUE 100% - caching `g_activeFontAtlas` into a named `atlas` local before the LayoutText() call (instead of reading it inline at the DrawGlyphQuadsForAtlas call site) matches retail's real register save/reload shape, which caches it early into a saved r31 across the LayoutText call. DrawGlyphQuadsForAtlas itself remains a real structural gap (121 raw diffs), not yet chased.
            Object(Matching, "game/SetVec3.c"),
            Object(Matching, "game/SetupVec3AddPairedSingle.c"),
            Object(Matching, "game/RunTypeDispatchTableLoop.c"),
            Object(NonMatching, "game/sweep_data/fn_800BDF60.c"),  # fn_800BDF60 (0x800BDF60, size 0x60): if a's own +0x300 pointer is NULL, does nothing; else recomputes a's own +0x304 Vec3 (same add as game/SetupVec3AddPairedSingle.c's own asm block) and forwards via fn_8012CEC0(a, a, a+0x304, &lbl_80166450[1]). Was previously unclaimed - the pre-existing header stub's void(void) signature was stale/wrong, fixed to its real 1-arg shape; no real caller found via static analysis.
            Object(Matching, "game/RunPerPlayerTypeDispatchLoop.c"),
            Object(Matching, "game/Nop_800BE6B8.c"),
            Object(Matching, "game/Nop_800BEB88.c"),
            Object(NonMatching, "game/FadeUpPicwickOverlay.c"),  # fn_800C5A74: first-time decompile, caller game/PicwickState.c's MaybeInitPicwickState (3 call sites). Logic/signature fully confirmed; 7/18 instructions differ (a load-scheduling-only residual) - see file's own comment. Fused with its address-contiguous "fade DOWN" mirror fn_800C5A2C (0x800C5A2C-0x800C5A74, found while decompiling game/fn_8005B4A8.c, its main real caller) - same accepted instruction-scheduling residual class.
            Object(NonMatching, "game/HolePreviewStateCluster.c"),
            Object(Matching, "game/ForwardTwoValues35Target.c"),
            Object(Matching, "game/UpdateAmbientSoundChannelAndMusicStream.c"),
            Object(Matching, "game/PlayUISound.c"),
            Object(Matching, "game/StereoMonoModeThunk.c"),
            Object(Matching, "game/MaybeSetSeVolume.c"),
            Object(Matching, "game/MaybeSetBgmVolume.c"),
            Object(Matching, "game/GetActorType13ExtraDataSize.c"),
            Object(Matching, "game/InitMusicStreamStateThunk.c"),
            Object(Matching, "game/InitSoundBankAndAmbientChannels.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/ForwardToSndFXKeyOff.c"),
            Object(Matching, "game/LevelExitSoundCategoryThunks.c"),
            Object(Matching, "game/ForwardVoidCallToGetMarkerStateBit.c"),
            Object(Matching, "game/fn_800CD54C.c"),
            Object(NonMatching, "game/fn_800CD5D4.c"),  # fn_800CD5D4 (0x800CD5D4, size 0x2C): reads a byte counter at g_songBankState->0xC8, returns -1 if 0, else the halfword at g_songBankState + count*0x18 + 0x32C. Was previously unclaimed, 6 real call sites all themselves still fully unclaimed.
            Object(Matching, "game/sweep/sweep_800CD5B4.c"),
            Object(NonMatching, "game/AcquireSoundChannel.c"),    # MaybeAcquireSoundChannel/MaybeReleaseSoundChannel/MaybeSetSoundChannelVolume: despite the SoundChannel name, channel is really an index into the SAME SongBankEntry table (lbl_80269A00+0x464) game/SongBankTable.c already confirmed - entry->handle==-1 is the same allocation sentinel. Fixed 2 real struct-type bugs in SongBank.h: SongBankEntry.handle is really u32 not s32 (real handle==-1 checks compile via the addis+cmplwi 0xffff idiom, MWCC codegen for an unsigned compare against -1), field0/field1 are really u16 not s16 (caller loads via bare lhz, no sign-extend). MaybeAcquireSoundChannel/MaybeReleaseSoundChannel: TRUE 100%. MaybeSetSoundChannelVolume: NonMatching, 20/29 words differ - a pure register-allocation tie-break (retail evacuates pan to r8 to free r4/r3 for the table-entry address computation; this compile keeps pan in r4 and uses r6/r7 instead). MaybeAcquireSoundChannel also writes 3 still-only-partially-understood fields (offsets 0xC/0x1A/0x1C relative to the entry) into a MaybeFindAndAllocateSoundObject request block - NOT the same SoundEventExtraParams struct dsp/MaybeDispatchSoundObjectEvent.c declares for a different caller (that struct ends 2 bytes short of this calls 0xE offset).
            Object(NonMatching, "game/SongBankTable.c"),  # MaybeSetSongBankEntry (was fn_800CD860): TRUE 100% (independently re-verified via rawdiff obj-vs-src, twice). MaybeInitSongBankTable (was fn_800CD884): UPDATED 2026-09-05 - closed the previously-documented 252-vs-316-byte gap; retail's real fill loop is MWCC's own automatic "unroll a runtime-count ascending for-loop by 8 + 1-at-a-time remainder" transform (a different idiom from game/MTRandom.c's `for(count=N;--count;)` decrement-loop trick, which is for a compile-time-constant trip count). Fixed by (1) not caching the table pointer into a local across the fill loop - retail re-reads `*tablePtr` fresh before every single store, even inside the unrolled body, and (2) hoisting `count * sizeof(SongBankEntry)` into a `size` local computed unconditionally before the `*tablePtr == NULL` check, matching retail's real `mulli` position. raw_bytes_match improved from 53 diffs (wrong length) to 3 - now byte-identical length/shape, with only a residual register-order tie-break in the prologue (which register the `size` multiply lands in first) left, see the function's own doc comment for what was tried. Both first-time decompiles (m2c cross-checked) - the song-bank's own record table setter/lazy-allocator, see game/SongBank.h for the full writeup; sole known caller of both is game/MaybeLoadSongBank.c. File-level status stays NonMatching since MaybeInitSongBankTable isn't byte-exact yet (3/79 words).
            Object(NonMatching, "game/MaybeSetMusicStreamVolumeRamp.c"),  # 15/26 real word diffs, register-allocation tie - see file's own doc comment for what was tried.
            Object(Matching, "game/Nop_800CDA28.c"),
            Object(Matching, "game/RequestMusicStreamStart.c"),
            Object(Matching, "game/SetDebugFlagByte0x4.c"),
            Object(NonMatching, "game/MaybeUpdateMusicStreamState.c"),  # MaybeUpdateMusicStreamState (0x800CDA74, size 0x294): previously-unclaimed gap, already real-named via symbols.txt but with an unimplemented header. Real per-frame music-stream (background DVD audio) state machine over lbl_80269990's own dispatch-case byte (real jump table, jumptable_80251110) - DVDOpen/DVDPrepareStreamAsync/DVDCancelStreamAsync/DVDClose plus AISetStreamVolLeft/Right volume ramping. Confirms +4 (already named by game/SetDebugFlagByte0x4.c's own comment as "set to 1" by another function) is a real cancel/abort-request flag, read here as exactly that. NonMatching, 58/175 real instruction diffs (elfutil.py diff_symbol) - remaining gap is a rate-select base-address scheduling tie-break, not chased further. Found+fixed 3 real bugs during landing (missing cached base pointer, signed-vs-unsigned 16-bit field read, inverted DVDPrepareStreamAsync success check). See file's own comment.
            Object(Matching, "game/HandleDvdCancelStreamCallback.c"),
            Object(Matching, "game/fn_800CDD30.c"),
            Object(Matching, "game/fn_800CDDA4.c"),
            Object(Matching, "game/fn_800CDDE4.c"),
            Object(Matching, "game/InitMusicStreamState.c"),
            Object(NonMatching, "game/InitSoundBankState.c"),  # fn_800CDEB8 (0x800CDEB8, size 0x238) - real sound-engine init, called once from game/fn_800CCF94.c. Straight-line, no branches; initializes AR/AI/audio-DMA-queue, the sound resample engine (game/SoundResample.c), and a batch of default fade/volume constants into g_songBankState. Several sub-callees (fn_8011AFD4/fn_8010A30C/fn_8011F248/fn_8010A3F8/fn_8011F1EC) remain fully unclaimed - see file's own comment.
            Object(Matching, "game/SetLanguageStringTables.c"),
            Object(Matching, "game/SoundModeByte.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/GetCardXferred.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(NonMatching, "game/fn_801202C4.c"),  # MaybeParseSoundCommandStream (was fn_801202C4): a command-byte-stream opcode interpreter for the sound-effect/mixing subsystem, bump-allocating a 0x6BC-byte SoundCmdParseState (include/game/SoundCmdInterp.h) out of a caller-given scratch arena, then dispatching FF-sync-prefixed opcodes to the other files landed alongside this one. 40% fuzzy_match_percent - real switch-dispatch shape confirmed correct, residual is an arg-forwarding move-encoding tie-break at the tail call. See file's own doc comment.
            Object(NonMatching, "game/fn_8012054C.c"),  # MaybeParseSoundStreamHeader (opcode 0xC0, 91% fuzzy) + MaybeParseSoundChannelRouting (opcode 0xDA, 85% fuzzy), both first-time decompiles of a previously fully-unclaimed gap. See each function's own doc comment.
            # fn_801207A4 (opcode 0xDB handler, 0x3BC bytes, float-table-scaling loops, no further undecompiled callees) intentionally left unclaimed for a future pass.
            Object(NonMatching, "game/fn_80120B60.c"),  # MaybeBuildSoundCommandBlockTable (opcode 0xC4 handler): first-time decompile of a previously fully-unclaimed gap. Calls the still-undecompiled fn_80120D40/fn_80120E30/fn_80120E98 helper cluster (RLE/table-expansion routines, not reverse engineered this pass). Real size confirmed correct (both 0x1E0 bytes); low 1% fuzzy_match_percent from a cascading register-allocation/prologue-shape difference, not chased further. See file's own doc comment.
            # fn_80120D40/fn_80120E30/fn_80120E98/fn_801210A8 intentionally left unclaimed for a future pass - called only from this cluster's other functions, self-contained (no further undecompiled callees of their own).
            Object(Matching, "game/fn_80121054.c"),
            Object(NonMatching, "game/fn_801212F4.c"),  # MaybeRunSoundCommandStream: first-time decompile of a previously fully-unclaimed gap. The "finalize" call after MaybeParseSoundCommandStream's interpreter loop ends; programs GQR5/GQR6 and drives the already-landed fn_80121400/fn_80122E88/fn_80124914 paired-single mixing kernels. 80% fuzzy_match_percent. See file's own doc comment.
            Object(Matching, "game/fn_80121400.c"),
            Object(Matching, "game/fn_80122E88.c"),
            Object(Matching, "game/fn_80124914.c"),
            Object(Matching, "game/ReadSignedNibbleFromStream.c"),
            Object(Matching, "game/sweep/sweep_80127D20.c"),
            Object(Matching, "game/fn_80140120.c"),  # fn_80140120 (0x80140120, size 0x54): scales a Mtx44's own first 3 rows in place by a per-axis scale vector (row0 *= scale.x, row1 *= scale.y, row2 *= scale.z) - confirmed via ground-truth disasm and hand-transcribed as a real paired-single asm island (TRUE 0 diff). Was previously unclaimed, called from game/BuildNodeWorldToLocalMtx.c's own 3 functions. Also lands fn_80140174 (0x80140174, size 0x6C, address-contiguous right after) - scales all 4 rows/cols of a Mtx44 element-wise by a shared per-axis vector, same asm-island approach, TRUE 0 diff. Was previously unclaimed, called from game/BuildNodeWorldToLocalMtx.c and game/MaybeUpdateBottleCapGallery.c.
            Object(Matching, "game/BuildNodeWorldToLocalMtx.c"),
            Object(Matching, "game/AllocExtraBuffer.c"),
            Object(Matching, "game/PoolNodeList.c"),
            Object(Matching, "game/SetPoolNodeListHead.c"),
            Object(NonMatching, "game/MaybeLinkPoolNodeToChain.c"),  # fn_8012A4B4 (0x8012A4B4, size 0x44): first-time decompile of a previously fully-unclaimed gap. Real signature (void *base, s32 idx1, s32 idx2) returning void* - m2c's own raw translation showed no explicit return, but the sole real caller (game/ActorEventHandlerCluster_80026630.c's OpForwardFlagsToChain) genuinely dereferences the returned pointer, the same "leftover live register" idiom confirmed elsewhere in this project. Appends a node onto a singly-linked list, returns the appended node. NonMatching, 2/17 real word diffs - a confirmed register/instruction-selection tie, not fixable by the usual separate-pointer-local technique here. See file's own top comment.
            Object(Matching, "game/GetArrayElementField0xC.c"),
            Object(Matching, "game/AppendTableEntry8.c"),
            Object(Matching, "game/fn_8012A53C.c"),  # fn_8012A53C (0x8012A53C, size 0x88): releases every entry of a TableEntry8 array (GameHeapFree if entry's own +0xc bit 0x40 is set), zeroes each slot, resets header count. Was previously unclaimed; real caller confirmed (game/MaybeResetActorManager.c).
            Object(Matching, "game/AllocCountedWordArray.c"),
            Object(NonMatching, "game/AnimChannelEvaluate.c"),  # Fused from MaybeEvaluateAnimChannel.c/MaybeCacheAnimChannelOrigin.c (address-contiguous 0x8012A8F0-0x8012ABA0, both index the same channelSet/trackData keyframe-track object, already cross-referenced each other pre-merge). Per-function status unchanged by the merge (independently re-verified byte-identical pre/post via raw_symbol_bytes): MaybeEvaluateAnimChannel ~2% (deliberate scalar-C-for-paired-single-SIMD rewrite, same accepted tradeoff as game/ShopMenuGrid.c), MaybeCacheAnimChannelOrigin 91.72% (see file's own doc comment for both functions' full writeups).
            Object(Matching, "game/ResetVariableArrayAndSecondaryBuffer.c"),
            Object(Matching, "game/MaybeGetAnimChannelDuration.c"),
            Object(Matching, "game/sweep/sweep_8012B5A8.c"),
            Object(Matching, "game/GetIndirectArrayWord.c"),
            Object(NonMatching, "game/MaybeFindThresholdBucket.c"),  # fn_8012B5C0 (0x8012B5C0, size 0x44): first-time decompile of a previously fully-unclaimed gap. No caller found yet. Scans arg0+0x44's own 0x10-stride array (count at arg0+0x40) backward, returning the first entry whose own +6 u16 field is <= arg1, falling back to the array's own base entry otherwise. NonMatching, 14/17 real word diffs - retail lowers the loop into a real PowerPC counted loop (mtctr/bdnz) with pointer-decrement array walking that wasn't reproduced. See file's own top comment.
            Object(NonMatching, "game/BlendVertexSkinningWeights.c"),  # fn_8012B604 - real body now landed: a weighted multi-bone vertex-skinning blend (per-point `sum(weight * (boneMtx * localPos))` over a variable-length blend-weight stream, `boneMtx` from the not-independently-retyped `lbl_802975C0` bone-matrix table) that also folds each skinned point into a running AABB. CONFIRMS `lbl_80268D40`'s real type is `Vec[0x100]` (game/DolphinRuntimeState.c), not the opaque `u8[0xC00]` blob or "shared lookup table" game/fn_800B2928.c/game/fn_800B2DB8.c previously guessed - it's this function's own OUTPUT array. Dense Gekko paired-single SIMD (m2c can't decode ps_*/ps_sel math) reproduced as equivalent plain scalar C, same tradeoff as game/fn_800B2AEC.c - no byte-match attempted. Real algorithm/field-offsets/loop-bounds fully confirmed via full instruction cross-check against ground-truth disasm (build/GKREB2/asm/auto_01_8012B5C0_text.s). Confirmed callers: game/fn_800B2928.c, game/fn_800B2DB8.c.
            Object(NonMatching, "game/AdvanceAnimTimerAndEvaluate.c"),  # fn_8012BF64 - real body now landed: advances a keyframe-animation "anim" substruct's (ctx+0x74) running timer, handles segment-end (finish/switch/loop), evaluates the active channel via MaybeEvaluateAnimChannel, and writes the resulting frame-to-frame position delta into anim's own +0xA0/+0xA4/+0xA8 (optionally scaled by a per-ctx mirror-flag vector) - a looping, root-motion-style keyframe animation advance. See file's own doc comment for the full field-by-field writeup. Sole confirmed caller is game/ShopMenuGrid.c's MaybeUpdateShopMenuGrid.
            Object(NonMatching, "game/SeekAnimChannel.c"),  # fn_8012C180 (m2c_sweep gap scan): switches the same "anim" substruct (see game/fn_8012BF64.c) onto a new channel index and evaluates it at 2 different times in a row (once at 0, then at the caller's own `timer`) - same channel-switch shape as fn_8012BF64.c's own branch, reused here as a standalone "seek" entry point. Real logic/control-flow/offsets confirmed via disasm; NonMatching residual is a register-tiebreak (MWCC picks r3 for the local `trackData` pointer here vs retail's r4, in both of 2 identical 3-field copy blocks) not resolved by any source-level rephrasing tried - see file's own comment.
            Object(NonMatching, "game/SwitchAnimChannel.c"),  # fn_8012C2B0 (m2c_sweep gap scan, address-contiguous with game/fn_8012C180.c): the same "switch channel + evaluate at time 0" first half of fn_8012C180.c, without that file's own 2nd evaluate-at-caller-time step. Same exact unresolved register-tiebreak residual as that file (r3 vs retail's r4 for the local `trackData` pointer) - see that file's own comment for the full writeup of what was tried.
            Object(Matching, "game/SetAnimChannelNodeFlag.c"),
            Object(Matching, "game/fn_8012C3E0.c"),
            Object(Matching, "game/fn_8012C4F0.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_8012C524.c"),
            Object(NonMatching, "game/ClassifyNodeWorldAabbCorners.c"),  # first-time decompile of a previously fully-unclaimed gap; builds a CollisionNode's 8 world-space AABB corners via BuildNodeWorldAabbCorners then classifies them the same way game/fn_8012C874.c does. NonMatching, 20/38 word-diffs, 8 bytes shorter - register-allocation tie plus an MWCC branchless-peephole divergence from its sibling, see file's own comment.
            Object(Matching, "game/SetPoolNodeReleaseHook.c"),
            Object(NonMatching, "game/AllocActorSlot.c"),  # AllocActorSlot (was fn_8012CB5C) - the fixed-size actor pool's raw slot allocator (free-list or bump-allocate), inits a default identity 3x3 matrix + scale-1 vector. Improved to 2/54 (was 21/55) by fixing the bump-allocate scheduling order and the kOne/kZero register mapping - see file's own comment. Remaining gap is a pure instruction-scheduling tie (one float load hoisted one slot too early), not chased further.
            Object(Matching, "game/ReleaseAllPoolNodesInArray.c"),
            Object(Matching, "game/AllocCounted128ByteArray.c"),
            Object(Matching, "game/ComputePointPlaneOutcode.c"),
            Object(Matching, "game/SetVec3Fields.c"),
            Object(Matching, "game/fn_8012D284.c"),
            Object(NonMatching, "game/SetupActorFogCurveParams.c"),  # fn_8012D2B4: first-time decompile - caller MaybeInitPicwickState (game/PicwickState.c), passed its own actor manager's +0xC "player" sub-object. Per-actor fog/curve-parameter setup (SetRenderOption FOG_NEAR_Z/FOG_FAR_Z at the end). Fixed 2 real m2c argument-count bugs by hand (a 2nd SinCosPoly call's dropped 3rd argument, and fn_80140A30's call here over-guessed at 4 args instead of its own confirmed 2) plus a real float-to-int-conversion bug (SetRenderOption's 2nd arg is a raw word read, not a numeric cast) - logic fully confirmed; remaining gap is a register-allocation tie around one value's cross-call lifetime - see file's own comment.
            Object(Matching, "game/sweep/sweep_8012D48C.c"),
            Object(Matching, "game/fn_8012D4A0.c"),
            Object(Matching, "game/InitCounterState.c"),
            Object(Matching, "game/fn_8012D754.c"),
            Object(NonMatching, "game/fn_8012D7E0.c"),  # fn_8012D7E0 (0x8012D7E0, size 0x250): message/glyph texture-cache entry resolution - looks entry->0's texture descriptor up in the 0x40-byte-stride cache at lbl_8029A810+0x116C, copies the fields in, DCFlushRange + GXInitTexObj + GXGetTexObjLODAll, bumps insertIdx, stores the slot index (or -1) into entry->handle; a!=0 additionally builds a 0x48-byte setup buffer and forwards it to fn_8012D560. ~21 real callers. Faithful C port (control flow / field offsets / call args / the 0x40-byte slot layout all confirmed against disasm). NonMatching residual is a register-allocation + instruction-scheduling tiebreak: retail allocates src->r28/slot->r30 (mine r30/r28), uses 1x rlwimi where mine uses clrlwi for the flags &= 0xF fiddle, and interleaves the field load/stores in a different order - netting 140 vs 148 insns (0x230 vs 0x250). The 0x8 size word IS a 24-bit C bitfield (lo:24 declared first so MWCC places it at bits 0-23) - that spelling reproduces retail's `rlwimi rD,rA,8,0,0x17` exactly. Not yet byte-identical; needs permuter to close the reg-alloc/scheduling gap. Landing also promoted fn_8012D560 to a canonical 3-arg header (include/game/fn_8012D560.h) per the widest-caller rule, updating its two existing 2-arg call sites.
            Object(NonMatching, "game/fn_8012DC34.c"),  # fn_8012DC34 (0x8012DC34, size 0x74): walks a's own 0x40-byte-stride element array (count at a->4), freeing each element's own +0x14 pointer via GameHeapFree when its own +0x13 byte has bit 0x80 set, then resets a->4 to 0. Was previously unclaimed, 3 real call sites confirmed (game/MaybeResetActorManager.c and 2 doc-comment references), the header's own real 1-arg signature already correct.
            Object(Matching, "game/GetTexCacheEntryPtr.c"),
            Object(Matching, "game/AllocCounted64ByteArray.c"),
            Object(NonMatching, "game/fn_8012E018.c"),  # fn_8012E018 (0x8012E018, size 0x70): appends a new 0x18-byte record to a growable array, filling it from its own args and linking it into a sorted list via fn_8012E0F8 (still fully unclaimed, kept opaque). Was previously unclaimed, confirmed 2 real call sites (game/RenderSlotItems.c).
            Object(Matching, "game/ClearStreamBuffer.c"),
            Object(Matching, "game/AllocStreamBuffer.c"),
            Object(Matching, "game/sweep/sweep_8012E58C.c"),
            Object(Matching, "game/sweep/sweep_8012EAD8.c"),
            Object(NonMatching, "game/ActorEventLowOpCluster_80135394.c"),  # 8 functions covering address range 0x80135394-0x8013567C (previously a fully-unclaimed auto-blob gap), all real handlers of the separate 56-entry code<0x100 dispatch table at 0x8025EDD8 (NOT g_actorEventOpcodeTable): OpShiftRightArithmetic, OpShiftLeft, OpBitwiseNot, OpPushIndirect, OpPushLocal, OpPushGlobal, OpPushImmediate32, OpInitOwnerHandleClearFlagAndForwardResolvedOffset - a coherent little stack-VM instruction family operating directly on record->argSlots/argSlotIndex (this table's handlers get only `dest`, no external `list`). 5/8 TRUE 100% (OpBitwiseNot, OpPushIndirect, OpPushLocal, OpPushGlobal, OpInitOwnerHandleClearFlagAndForwardResolvedOffset). 3/8 NonMatching with honest documented register/scheduling residuals only (OpShiftRightArithmetic/OpShiftLeft: a shared address-computation scheduling tie; OpPushImmediate32: a pure r5/r6 register-tiebreak) - see each function's own doc comment for what was tried.
            Object(Matching, "game/OpSetActorEventFlag0x80.c"),
            Object(NonMatching, "game/ActorEventLowOpCluster_8013568C.c"),  # 2 functions covering address range 0x8013568C-0x80135750, both real handlers of the separate 56-entry code<0x100 dispatch table at 0x8025EDD8 (NOT g_actorEventOpcodeTable): OpStringEquals (pops 2 argSlots, resolves each through owner+8's relative-offset table, strcmp()s them, pushes 1/0 - real logic 100%, NonMatching: 4-byte load-scheduling tie between the two resolved-index reads, see file's own comment) and OpPushResult (pushes dest->result onto argSlots, TRUE 100%).
            Object(Matching, "game/CopyIndexedField0x2C.c"),
            Object(Matching, "game/ActorEventLowOpCluster_80135768.c"),
            Object(Matching, "game/OpDecrementActorEventArgSlotIndex.c"),
            Object(NonMatching, "game/ActorEventLowOpCluster_80135B2C.c"),  # 27 functions covering address range 0x80135B2C-0x8013615C, all real handlers of the separate 56-entry code<0x100 dispatch table at 0x8025EDD8 (NOT g_actorEventOpcodeTable): OpPushLocalRef, OpPushImmediateWord, OpPushImmediate16, OpJumpOrTerminate, OpCall, OpJumpRelative, OpJumpRelativeIfNonZero, OpJumpRelativeIfZero, OpJumpRelative2, OpNotEqual, OpEqual, OpCompareWiden1, OpLessThan, OpCompareWiden2, OpGreaterThan, OpXor, OpLogicalAnd, OpLogicalOr, OpSetHighBit, OpLogicalNot, OpBitwiseAnd, OpBitwiseOr, OpModulo, OpDivide, OpSubtract, OpMultiply, OpAddAlt - a real control-flow (call/jump/return) + comparison + arithmetic instruction family for this stack VM. 18/27 TRUE 100%. 9/27 NonMatching: 7 are documented pure register/scheduling ties (real logic 100% confirmed - see each function's own comment for what was tried), OpCompareWiden1/OpCompareWiden2 are honest not-independently-confirmed guesses at a mixed-signedness 64-bit-widened-subtract's real purpose (written to match the instructions read, not chased to byte-parity).
            Object(Matching, "game/Nop_8013615C.c"),
            Object(Matching, "game/SetTaskManagerSlot.c"),
            Object(NonMatching, "game/AllocTask.c"),  # AllocTask (was fn_80136270) - the scheduler's generic task allocator+registrar, scanning lbl_8029C888's slot array. UPDATED 2026-09-05: closed the structural gap - (1) const-qualified the lbl_8029FDF8 extern so MWCC hoists it once per loop instead of reloading it before every one of the fill loop's 8 unrolled stores (same automatic-unroll-by-8 MWCC transform as game/SongBankTable.c's MaybeInitSongBankTable), (2) restructured the free-slot scan + alloc into a single trailing return with the alloc work inlined into the scan loop's own `if` body, matching retail's real "no post-loop found-check" control flow. raw_bytes_match: length now byte-IDENTICAL to retail (408/408, was 452) and every instruction sits at the same address/mnemonic as retail's real disasm; 85/102 words still differ but it's a pure register-numbering permutation (same roles, swapped saved-register numbers), not a structural gap - see the function's own doc comment for what was tried.
            Object(NonMatching, "game/fn_8013689C.c"),  # fn_8013689C (0x8013689C, size 0x7C): resolves (and lazily kicks the load of, via fn_8012D7E0) a texture ID for message/glyph slot `value`, writing the result into ctx->4. Was previously unclaimed, called from 2 real sites (game/SetActorTexturedBlendState.c/game/SetMessageBlendState.c). Depends on fn_8012D7E0, itself still fully unclaimed (kept as an opaque extern per this project's established precedent).
            Object(Matching, "game/AllocTaskManager.c"),
            Object(Matching, "game/IntegrateClampedValue.c"),
            Object(Matching, "game/SeedRandomState.c"),
            Object(Matching, "game/GetGlyphTableEntry.c"),
            Object(NonMatching, "game/LayoutText.c"),  # first-time decompile (0x80137938, size 0x118), previously-unclaimed real-named function - the message-box text pipeline's own glyph-layout pass (LayoutTextLine's own richer sibling - see that file's own comment). Real logic/field-offsets 100% confirmed via disasm, including 2 real differences from LayoutTextLine: a genuine NULL check on `outParams` (confirmed present, unlike LayoutTextLine's own confirmed-absent check on `widthOut`), and a real skip-if-zero-advance glyph gate LayoutTextLine's own body doesn't have. NonMatching - not chased to byte-exact, given LayoutTextLine.c's own comment already documents this exact loop shape as having a real, only-partially-closable FontAtlasContext-pointee-completeness register-allocation sensitivity.
            Object(NonMatching, "game/ResetFontAtlas.c"),  # first-time decompile (0x80137C70, size 0x10C), previously-unclaimed real-named function - registers one font atlas's glyph texture into the message texture cache (via fn_8012DA44/fn_8012D560, both still-opaque texture-cache-cluster externs - see game/fn_8013B5C4.c's own comment on the same cluster) and recomputes its atlasCellWidth/unk2A/atlasCellHeight UV-scale fields from 2 newly-confirmed FontAtlasContext fields (textureWidth/textureHeight, see include/game/Message.h). Found and fixed 2 real dropped-return-value bugs: this function's own header (was void, real return is BOOL) and fn_8012DA44.h's (was void, real return is void* - stored into FontAtlasContext.fontTexHandle here). NonMatching: real control-flow/callees/field-offsets confirmed against disasm; the local 0x48-byte tex-object-header buffer's own field shape isn't independently understood, not chased further (same class of opaque-cluster-internal gap fn_8013B5C4.c's own comment already accepts).
            Object(NonMatching, "game/LayoutTextLine.c"),  # LayoutTextLine (was fn_80137788) - real glyph-layout pass for DrawText's plain-string text (a simpler sibling of LayoutText/game/Message.c's richer message-ID text). Real per-glyph UV-packing formula confirmed via disasm bit-for-bit (12-bit U packed at bit4, 12-bit V packed at bit8 of a wider word, each scaled by the font atlas's cell width/height). UPDATED: retyped its font-atlas global to the real, complete FontAtlasContext* (see include/game/Message.h) as part of a 3-file struct consolidation - regressed from a near-exact 2/73-word residual to 49/74 (296 vs retail's 292 bytes) in exchange for real structural correctness across game/Message.c/game/BindTextRenderState.c too. UPDATED 2026-09-06 (decomp-permuter, confirmed against target.o disasm): retail has no NULL check on `widthOut` at all - it stores unconditionally, so the local `if (widthOut != NULL)` guard was dead weight and is now removed; widened `c` from u8 to s32 (same 0-255 range from `*text++`, comparisons unaffected). fuzzy_match 83.34% -> 91.22%, object now 288 bytes vs retail's 292 (was 296) - 48 raw_bytes_match differences remain in the loop body, a register-allocation residual not fully closed. See the function's own doc comment for the full account.
            Object(Matching, "game/ComputeTextLineWidth.c"),
            Object(NonMatching, "game/fn_80137E2C.c"),  # fn_80137E2C (0x80137E2C, size 0x78): given a tagged-variant record (index/kind/array), returns a pointer to the (index-1)th element of the array with a kind-dependent stride (1->0x10, 2->0x2c, 3->0x24). Was previously unclaimed, sole real caller (0x8002f994) itself still fully unclaimed.
            Object(Matching, "game/sweep/sweep_80137D7C.c"),
            Object(NonMatching, "dsp/fn_80138024.c"),  # fn_80138024 (0x80138024-0x80138B30, size 0xB0C): first-time decompile - a 6-kind struct-repacking allocator. See file's own top comment.
            Object(NonMatching, "game/fn_8013A4D4.c"),  # TrackedObj setup function (game/fn_800AD458.c's own fn_8013A4D4(actorManager->trackedObj, ...) loop) - first-time decompile of a previously fully-unclaimed gap. See file's own top comment.
            Object(NonMatching, "dsp/GenerateDomeConeMesh.c"),  # fn_8013A8BC (0x8013A8BC-0x8013AFCC, size 0x710): first-time decompile - a procedural dome/cone mesh generator. See file's own top comment.
            Object(Matching, "game/sweep/sweep_8013AFCC.c"),
            Object(Matching, "game/fn_8013AFD4.c"),
            Object(Matching, "game/fn_8013B0A4.c"),
            Object(Matching, "game/fn_8013B24C.c"),
            Object(Matching, "game/AllocCounted48ByteArray.c"),
            Object(Matching, "game/InflateBuffer.c", extra_cflags=["-sdata2 8"]),
            Object(Matching, "zlib/zcfree.c", extra_cflags=["-DSTDC=1", "-DNO_ERRNO_H=1"]),
            Object(Matching, "zlib/zcalloc.c", extra_cflags=["-DSTDC=1", "-DNO_ERRNO_H=1"]),
            Object(NonMatching, "game/FadeState.c"),
            Object(NonMatching, "game/InitRumbleChannelPattern.c"),  # m2c_sweep gap scan: rumble-channel hardcoded-pattern init - see file's own top comment. CORRECTED 2026-09-10: the "TRUE 100%" claim was never actually rawdiff-verified and was false (18 real diffs) - same false-claim class as fn_8013F718.c, found via a report.json audit of the whole cluster.
            Object(NonMatching, "game/DriveRumbleMotor.c"),  # m2c_sweep gap scan: per-frame pad-rumble motor driver (calls PADControlMotor) - see file's own top comment. CORRECTED 2026-09-10: false "TRUE 100%" claim (40 real diffs) - see fn_8013F764.c's own comment for the audit that found this whole cluster.
            Object(Matching, "game/fn_8013F894.c"),
            Object(NonMatching, "game/ComputeVibrationWaveformEntry3.c"),  # vibration-waveform table entry 3/4, 78.3% fuzzy - see file's own top comment.
            Object(Matching, "game/fn_8013F9E8.c"),
            Object(NonMatching, "game/ComputeVibrationWaveformEntry1.c"),  # vibration-waveform table entry 1/4, 93.4% fuzzy - see file's own top comment.
            Object(Matching, "game/fn_8013FB74.c"),
            Object(Matching, "game/SetIndirectWord.c"),
            Object(Matching, "game/fn_8013FC1C.c"),
            Object(Matching, "game/InitPadRumbleChannelTable.c"),
            Object(NonMatching, "game/ScreenFadeOverlay.c"),
            Object(Matching, "game/SetScreenFadeOverlayEasingType.c"),
            Object(NonMatching, "game/SetScreenFadeOverlayThresholds.c"),
            Object(Matching, "game/GetReflectionAngle.c"),
            Object(Matching, "game/ArcSinPoly.c"),
            Object(NonMatching, "game/RandomAndFloatSplitUtils.c"),  # Fused from MTRandom.c/FloatSplitUtil.c (address-contiguous 0x8014126C-0x80141740, general math utilities). Re-verified byte-identical pre/post fusion (MTSeed still TRUE 100%; MTRandom/MTRandomSmall keep their real register-scheduling residual; the 3 FloatSplitUtil functions keep their real unfixable-magic-constant relocation residual) - a neutral file-count consolidation, not a match-quality fix.
        ],
    },
    {
        # Real, verbatim (minimally path-adapted) zlib 1.1.3 library source -
        # see include/zlib/zlib.h's own top comment for the retail-string
        # evidence this game links a real, unmodified zlib 1.1.3 for LZ
        # decompression (game/InflateBuffer.c is Kero's own thin wrapper
        # around it, and stays in game/). Ported whole-file, matching this
        # project's dolphin/*-style "compile the real SDK/library source
        # directly" convention rather than reversing from scratch - see each
        # Object()'s own comment for which specific functions have a
        # confirmed real retail address (found via direct disasm/call-graph
        # cross-reference from game/InflateBuffer.c's 3 extern callees) vs.
        # which are real source with no confirmed address (never referenced
        # by this game's own call graph, so almost certainly dead-stripped
        # from the retail binary entirely - kept for real-file completeness).
        "lib": "zlib",
        "mw_version": config.linker_version,
        # `-inline deferred` emits each file's functions in reverse definition
        # order, which is how retail lays out every zlib file.
        "cflags": cflags_base + ["-str reuse,readonly", "-inline deferred,auto", "-DSTDC=1", "-DNO_ERRNO_H=1"],
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "zlib/inftrees.c"),
            Object(Matching, "zlib/inflate.c"),
            Object(Matching, "zlib/inffast.c"),
            Object(Matching, "zlib/infcodes.c"),
            Object(Matching, "zlib/infutil.c"),
            Object(Matching, "zlib/adler32.c"),
            Object(Matching, "zlib/infblock.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_800BA7E8.c"),
            Object(Matching, "game/StoreDualSlotValue.c"),
            Object(NonMatching, "game/AdvanceMessageTypewriter.c"),  # was fn_800BA844 (0x800BA844, size 0x61C) - the resource-load-record manager's message/text-box "reveal one more character" typewriter step, called from game/fn_800BB594.c as AdvanceMessageTypewriter(record+0x10, flags, dt). First-time decompile via ground-truth disasm (m2c hit a bctr jump-table decode failure, so this was hand-transliterated block-by-block): a byte-code VM reading one control/printable byte at a time from an internal text buffer, laying resolved GetGlyphTableEntry() glyph pointers into a row/column grid, with a real embedded printf-style '%'-prefixed format-code sub-VM (jumptable_80250024, confirmed against the real pooled "%d"/"%u"/"%c"/"%.3f" format strings at lbl_8029EDCC/D0/D4/D8 read directly from the retail DOL) supporting %d/%u/%c/%f/%s (actor-name via ResolveRelOffsetEntry)/%S (raw string pointer) substitutions via a one-level buffer-swap stack. See the file's own doc comment for the full field/control-code writeup. 73.5% fuzzy - real register-allocation/instruction-selection residual, not chased further given the function's size; see the file's own doc comment.
            Object(Matching, "game/sweep/sweep_8012E55C.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_800CC44C.c"),  # fn_800CC418 (0x800CC418, size 0x34) was misidentified as reading a separate lbl_8016D930 table - it's really lbl_80167938 (the 76-track MusicTrackTable, already claimed/typed), reading each entry's own `filename` field. Fixing the table reference (not a register tiebreak) closed the gap to rawdiff IDENTICAL.
        ],
    },
    {
        "lib": "dolphin/sweep",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/sweep/sweep_80120508.c"),
        ],
    },
    {
        "lib": "MSL",
        "mw_version": "GC/1.3",
        "cflags": cflags_msl,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "MSL/buffer_io.c"),
            Object(Matching, "MSL/ctype.c"),
            Object(Matching, "MSL/abort_exit.c"),
            Object(Matching, "MSL/alloc.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "MSL/ansi_files.c"),
            Object(Matching, "MSL/ansi_fp.c"),
            Object(Matching, "MSL/copysign.c"),
            Object(Matching, "MSL/cos.c"),
            Object(Matching, "MSL/floor.c"),
            Object(Matching, "MSL/k_cos.c"),
            Object(Matching, "MSL/k_rem_pio2.c"),
            Object(Matching, "MSL/k_sin.c"),
            Object(Matching, "MSL/rem_pio2.c"),
            Object(Matching, "MSL/direct_io.c"),
            Object(Matching, "MSL/file_io.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "MSL/FILE_POS.c"),
            Object(Matching, "MSL/frexp.c"),
            Object(Matching, "MSL/ldexp.c"),
            Object(NonMatching, "MSL/mbstring.c"),  # wcstombs: reshaped to doldecomp/smstrikers-decomp's real byte-exact source, closing the old "persists across merge/reorder/type changes" plateau down to 8 raw diffs, all the same r30/r31 chars_written/result register tie-break (not further closable). wctomb's old "100%" claim here was already stale - it has 1 pre-existing pooled-relocation-name diff, same accepted class as ansi_fp.c/frexp.c/ldexp.c/k_cos.c. See file's own comment.
            Object(Matching, "MSL/mem.c"),
            Object(Matching, "MSL/mem_funcs.c"),
            Object(Matching, "MSL/misc_io.c"),
            Object(Matching, "MSL/modf.c"),
            Object(Matching, "MSL/qsort.c"),
            Object(Matching, "MSL/string.c"),
            Object(Matching, "MSL/printf.c"),
            Object(Matching, "MSL/uart_console_io.c"),
            Object(Matching, "MSL/wchar_io.c"),
        ],
    },
]


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects


# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("sdk", "SDK Code"),
    ProgressCategory("musyx", "MusyX Code"),
]
config.progress_each_module = args.verbose
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
