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
config.dtk_tag = "v1.8.3"
config.objdiff_tag = "v3.6.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.3"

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
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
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
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# MSL library flags (matches Metrowerks' own MSL build settings)
cflags_msl = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-common off",
    "-inline deferred,auto",
    "-char signed",
]

# REL flags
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
        ],
    },
    {
        "lib": "dolphin/base",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/base/PPCArch.c"),
        ],
    },
    {
        "lib": "dolphin/os",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/os/init/__start.c"),
            Object(NonMatching, "dolphin/os/OS_1.c"),  # ClearArena: persistent r0/r3/r4 register-allocation swap in BOOT_REGION load block
            Object(Matching, "dolphin/os/OS.c"),
            Object(NonMatching, "dolphin/os/OSAlarm.c"),  # 99.17%; 8/9 functions 100%, OSRegisterVersion has a minor real-vs-ours instruction-order difference (stwu/mr placement) - string content and addressing confirmed correct, cosmetic ...anon-label naming plus scheduling only
            Object(Matching, "dolphin/os/OSAlloc.c"),
            Object(Matching, "dolphin/os/OSRtc.c"),
            Object(Matching, "dolphin/os/OSArena.c"),
            Object(Matching, "dolphin/os/OSCache.c"),
            Object(NonMatching, "dolphin/os/OSCacheInit.c"),  # string @69 at 0x802577A8 needs surrounding .data sourced to land there
            Object(NonMatching, "dolphin/os/OSContext.c"),  # 99.98% overall; 13/14 functions 100%, OSLoadContext 99.8% (real uses a relocation for __RAS_OSDisableInterrupts_end, ours folds it to an absolute constant since it's declared via AT_ADDRESS - bytes are identical, only the object's relocation-vs-immediate encoding differs)
            Object(Matching, "dolphin/os/OSPanic.c"),
            Object(Matching, "dolphin/os/OSInterrupt.c"),
            Object(NonMatching, "dolphin/os/OSThread.c"),  # Extended to the full real scheduler: OSGetCurrentThread/OSInitThreadQueue/UnsetRun/__OSGetEffectivePriority/OSExitThread/OSSleepThread byte-length exact; most others close (OSSuspendThread/OSCancelThread notably bigger - explicit-case duplication vs real switch-fallthrough, not chased). Still blocked from Matching by __OSUnlockAllMutex (fn_800D4220) having no owning .c file yet.
        ],
    },
    {
        "lib": "dolphin/dvd",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/dvd/dvd_1.c"),
        ],
    },
    {
        "lib": "dolphin/vi",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(NonMatching, "dolphin/vi/vi.c"),  # 79.9% overall (up from 57.4%) after discovering Kero links the EXACT same Dolphin SDK VI build as projectPiki/pikmin2 (byte-identical __VIVersion string + timing[]/taps[] data - see kero_pikmin2_sdk_match memory, pikmin2 cloned at C:\Dev\pikmin2). getTiming/__VIInit ported verbatim from pikmin2's real source (96.7%/82.1%) - previously just extern stubs. VIInit (81.3%) rewritten using pikmin2's real VIPositionInfo (HorVer) field names/offsets throughout (was raw M2C_FIELD offsets) - confirmed the whole struct field-by-field, including that Kero embeds regs[60]+shdwRegs[60] inline (0xF0-byte prefix) where pikmin2 keeps them as separate statics. __VIRetraceHandler 80.0%: remaining gap is -O4 register-scheduling in the shdwChanged scan loop (real saves r27-r31 via one stmw and keeps a persistent __VIRegs-base register across the loop; ours saves r28-r31 individually), same class of problem as vi_4.c's VIFlush. fn_800DBB44 still unclaimed.
            Object(Matching, "dolphin/vi/vi_2.c"),
            Object(NonMatching, "dolphin/vi/vi_4.c"),  # VIFlush, confirmed via tww+ac-decomp; 75.4% fuzzy, algorithm/names confirmed correct, -O4 register scheduling not fully reproduced yet
            Object(Matching, "dolphin/vi/vi_3.c"),
            Object(Matching, "dolphin/vi/vi_1.c"),
        ],
    },
    {
        "lib": "dolphin/exi",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(NonMatching, "dolphin/exi/EXIBios.c"),  # ported verbatim from projectPiki/pikmin2 src/Dolphin/exi/EXIBios.c (exact SDK build match, see kero_pikmin2_sdk_match memory) - real EXIControl struct, real hardware register layout, real interrupt masks. 17 functions have confirmed real names in symbols.txt (SetExiInterruptMask/EXIImm/EXIImmEx/EXIDma/EXISync/EXIClearInterrupts/__EXIProbe/EXISelect/EXIDeselect/EXIIntrruptHandler/TCIntrruptHandler/EXTIntrruptHandler/EXIInit/EXILock/EXIUnlock/UnlockedHandler/EXIGetID) forming one contiguous 0x800FF470-0x80100E4C block; the other functions (CompleteTransfer/EXISetExiCallback/EXIProbe/EXIProbeEx/__EXIAttach/EXIAttach/EXIDetach/EXIGetState/EXIGetTypeString) are static/file-local helpers filling small gaps between them - not yet independently address-confirmed, landed on the strength of the exact-SDK-match + contiguous-boundary evidence, not guessed.
        ],
    },
    {
        "lib": "dolphin/gx",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(NonMatching, "dolphin/gx/GXMisc.c"),  # __GXSetVAT through GXPokeAlphaMode, 13 functions, 12 confirmed real SDK names (GXSetArray/fn_800EB818/GXFlush byte-length exact; __GXAbort/GXSetDrawSync/GXDrawDone/GXPokeAlphaMode close). fn_800EB828 (VAT component-count table) heavily simplified, not byte-matched - real bit-packing tail not re-derived. GXData struct only has fields confirmed via Kero's own disasm named (see include/dolphin/gx/GXInit.h) - much of the 0x5AC+ struct is real Dolphin SDK per tww cross-check but Kero's version is larger than tww's (extra fields somewhere between genMode@0x204 and inDispList@0x5A9, not yet identified).
        ],
    },
    {
        "lib": "game",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(NonMatching, "main.c"),  # main() is 100% (string-pool only); PollForResetOrDiscError 90.02%, remaining gap is compiler instruction-scheduling/register-reuse choices, not logic
            Object(NonMatching, "game/StreamBuffer.c"),  # ServiceStreamBuffer 86.2%: real calls to fn_800D84E0/fn_800D85D0 skip r6 (args land in r3,r4,r5,r7[,r8]) for a reason not resolved - likely an unmodeled 4th param, not our bug
            Object(Matching, "game/GameSystem.c"),
            Object(NonMatching, "game/GameInit.c"),  # 100% fuzzy but references lbl_802A3DB8, an unregistered/unsplit data symbol; can't link yet
            Object(NonMatching, "game/Message.c", extra_cflags=["-use_lmw_stmw on"]),  # DrawMessageLine/MaybeDrawMessageLineById near-100% (cosmetic anon-const/crclr only); MaybeDrawGlyphQuads (raw GX glyph-quad emission) close but real structural gap remains; fn_800CE738/770 register-alloc-only gap in an external callee's ABI
            Object(NonMatching, "game/UIMessageUpdate.c", extra_cflags=["-use_lmw_stmw on"]),  # MaybeSetMessageBoxTarget 100%; MaybeRestoreMessageBoxRenderState/MaybeUpdateMessageBoxDisplay size-exact; MaybeResetMessageBoxWindows/MaybeDrawMessageBoxBackground/MaybeAdvanceMessageBoxFrame structurally correct (big shared MessageBoxState struct, several offsets modeled via raw pointer casts) but not byte-tuned. MaybeSetRenderOption (hand-decompiled from a big irregular multi-tier switch, ~30 render-state fields with a dirty-bitmask-on-write pattern) verified 99%+ instruction-identical once the known upstream .text auto-blob boundary drift is accounted for (see kero_dtk_writeback_incident memory) - remaining diffs are g_messageBoxState's own address and 3 callee branch targets, all address-drift artifacts from the same systemic issue under investigation, not logic errors
            Object(NonMatching, "game/MessageStrings.c"),  # g_sysMessageStringTable: real EN/JP/ES/FR/DE/IT localized strings extracted from build/orig_main.dol; 4 bytes short of real 0x25C size (unexplained trailing pad word, see kero_undecompiled_leads memory)
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_800FC360.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_8000B678.c"),
            Object(Matching, "game/sweep/sweep_80022848.c"),
            Object(Matching, "game/sweep/sweep_80022DA0.c"),
            Object(Matching, "game/sweep/sweep_8002391C.c"),
            Object(Matching, "game/sweep/sweep_80025D70.c"),
            Object(Matching, "game/sweep/sweep_80025E70.c"),
            Object(Matching, "game/sweep/sweep_80026B38.c"),
            Object(Matching, "game/sweep/sweep_80027258.c"),
            Object(Matching, "game/sweep/sweep_8002764C.c"),
            Object(Matching, "game/sweep/sweep_80028054.c"),
            Object(Matching, "game/sweep/sweep_80028138.c"),
            Object(Matching, "game/sweep/sweep_800295B8.c"),
            Object(Matching, "game/sweep/sweep_800299D0.c"),
            Object(Matching, "game/sweep/sweep_80029E80.c"),
            Object(Matching, "game/sweep/sweep_80029F64.c"),
            Object(Matching, "game/sweep/sweep_8002A1C4.c"),
            Object(Matching, "game/sweep/sweep_8002A324.c"),
            Object(Matching, "game/sweep/sweep_8002A358.c"),
            Object(Matching, "game/sweep/sweep_8002A670.c"),
            Object(Matching, "game/sweep/sweep_8002A7A8.c"),
            Object(Matching, "game/sweep/sweep_8002AFC8.c"),
            Object(Matching, "game/sweep/sweep_8002B084.c"),
            Object(Matching, "game/sweep/sweep_8002B12C.c"),
            Object(Matching, "game/sweep/sweep_8002B1C0.c"),
            Object(Matching, "game/sweep/sweep_8002B5E8.c"),
            Object(Matching, "game/sweep/sweep_8002B790.c"),
            Object(Matching, "game/sweep/sweep_8002B838.c"),
            Object(Matching, "game/sweep/sweep_8002B944.c"),
            Object(Matching, "game/sweep/sweep_8002B9E0.c"),
            Object(Matching, "game/sweep/sweep_8002BB14.c"),
            Object(Matching, "game/sweep/sweep_8002BC48.c"),
            Object(Matching, "game/sweep/sweep_8002BCB4.c"),
            Object(Matching, "game/sweep/sweep_8002BDCC.c"),
            Object(Matching, "game/sweep/sweep_8002BF50.c"),
            Object(Matching, "game/sweep/sweep_8002C274.c"),
            Object(Matching, "game/sweep/sweep_8002D530.c"),
            Object(Matching, "game/sweep/sweep_8002D68C.c"),
            Object(Matching, "game/sweep/sweep_8002D7E8.c"),
            Object(Matching, "game/sweep/sweep_80036E98.c"),
            Object(Matching, "game/sweep/sweep_80037A9C.c"),
            Object(Matching, "game/sweep/sweep_80041998.c"),
            Object(Matching, "game/sweep/sweep_80042558.c"),
            Object(Matching, "game/sweep/sweep_80043884.c"),
            Object(Matching, "game/sweep/sweep_8004C27C.c"),
            Object(Matching, "game/sweep/sweep_8004DB48.c"),
            Object(Matching, "game/sweep/sweep_8004E15C.c"),
            Object(Matching, "game/sweep/sweep_8004EFB0.c"),
            Object(Matching, "game/sweep/sweep_80051DCC.c"),
            Object(Matching, "game/sweep/sweep_80053624.c"),
            Object(Matching, "game/sweep/sweep_80059068.c"),
            Object(Matching, "game/sweep/sweep_8005F1A0.c"),
            Object(Matching, "game/sweep/sweep_800603A8.c"),
            Object(Matching, "game/sweep/sweep_8006279C.c"),
            Object(Matching, "game/sweep/sweep_80063114.c"),
            Object(Matching, "game/sweep/sweep_800664E8.c"),
            Object(Matching, "game/sweep/sweep_800747FC.c"),
            Object(Matching, "game/sweep/sweep_80075F70.c"),
            Object(Matching, "game/sweep/sweep_8007860C.c"),
            Object(Matching, "game/sweep/sweep_800798BC.c"),
            Object(Matching, "game/sweep/sweep_80086624.c"),
            Object(Matching, "game/sweep/sweep_80087868.c"),
            Object(Matching, "game/sweep/sweep_8008ADFC.c"),
            Object(Matching, "game/sweep/sweep_8008C378.c"),
            Object(Matching, "game/sweep/sweep_8008C654.c"),
            Object(Matching, "game/sweep/sweep_80094BD0.c"),
            Object(Matching, "game/sweep/sweep_8009B50C.c"),
            Object(Matching, "game/sweep/sweep_8009DB04.c"),
            Object(Matching, "game/sweep/sweep_800A0004.c"),
            Object(Matching, "game/sweep/sweep_800A20B4.c"),
            Object(Matching, "game/sweep/sweep_800A51F0.c"),
            Object(Matching, "game/sweep/sweep_800AE5AC.c"),
            Object(Matching, "game/sweep/sweep_800B7C14.c"),
            Object(Matching, "game/sweep/sweep_800B9C20.c"),
            Object(Matching, "game/sweep/sweep_800BA768.c"),
            Object(Matching, "game/sweep/sweep_800BAF1C.c"),
            Object(Matching, "game/sweep/sweep_800BC148.c"),
            Object(Matching, "game/sweep/sweep_800BEC50.c"),
            Object(Matching, "game/sweep/sweep_800C6DC0.c"),
            Object(Matching, "game/sweep/sweep_800CB970.c"),
            Object(Matching, "game/sweep/sweep_800CBD38.c"),
            Object(Matching, "game/sweep/sweep_800CC500.c"),
            Object(Matching, "game/sweep/sweep_800CD004.c"),
            Object(Matching, "game/sweep/sweep_800CEBF4.c"),
            Object(Matching, "game/sweep/sweep_800E0170.c"),
            Object(Matching, "dolphin/dsp/dsp.c"),
            Object(Matching, "game/sweep/sweep_800EAD80.c"),
            Object(Matching, "game/sweep/sweep_800ED328.c"),
            Object(Matching, "game/sweep/sweep_800ED5A8.c"),
            Object(Matching, "game/sweep/sweep_800EDEA8.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/nubevent.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/mutex_TRK.c"),
            Object(Matching, "game/sweep/sweep_800FE98C.c"),
            Object(Matching, "OdemuExi2/DebuggerDriver.c"),
            Object(Matching, "game/sweep/sweep_801091C4.c"),
            Object(Matching, "game/sweep/sweep_80109EC0.c"),
            Object(Matching, "game/sweep/sweep_8010A054.c"),
            Object(Matching, "game/sweep/sweep_8010A218.c"),
            Object(Matching, "game/sweep/sweep_8010A6E8.c"),
            Object(Matching, "game/sweep/sweep_80115824.c"),
            Object(Matching, "game/sweep/sweep_8011D2CC.c"),
            Object(Matching, "game/sweep/sweep_8011D538.c"),
            Object(Matching, "game/sweep/sweep_8011DE48.c"),
            Object(Matching, "game/sweep/sweep_8011E210.c"),
            Object(Matching, "game/sweep/sweep_8011F158.c"),
            Object(Matching, "game/sweep/sweep_8012C780.c"),
            Object(Matching, "game/sweep/sweep_8012E548.c"),
            Object(Matching, "game/sweep/sweep_80135218.c"),
            Object(Matching, "game/sweep/sweep_80141FA0.c"),
            Object(Matching, "game/sweep/sweep_80143558.c"),
            Object(Matching, "amcstubs/AmcExi2Stubs.c"),
            Object(Matching, "dolphin/odenotstub/odenotstub.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_80006238.c"),
            Object(Matching, "game/sweep/sweep_80010130.c"),
            Object(Matching, "game/sweep/sweep_80010F80.c"),
            Object(Matching, "game/sweep/sweep_80024850.c"),
            Object(Matching, "game/sweep/sweep_80025B60.c"),
            Object(Matching, "game/sweep/sweep_80026E2C.c"),
            Object(Matching, "game/sweep/sweep_80026F00.c"),
            Object(Matching, "game/sweep/sweep_80027300.c"),
            Object(Matching, "game/sweep/sweep_8002742C.c"),
            Object(Matching, "game/sweep/sweep_8002770C.c"),
            Object(Matching, "game/sweep/sweep_800277A0.c"),
            Object(Matching, "game/sweep/sweep_800283E0.c"),
            Object(Matching, "game/sweep/sweep_800285D0.c"),
            Object(Matching, "game/sweep/sweep_80028E84.c"),
            Object(Matching, "game/sweep/sweep_800291BC.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_800296C8.c"),
            Object(Matching, "game/sweep/sweep_800298B8.c"),
            Object(Matching, "game/sweep/sweep_80029950.c"),
            Object(Matching, "game/sweep/sweep_80029FD4.c"),
            Object(Matching, "game/sweep/sweep_8002A3E0.c"),
            Object(Matching, "game/sweep/sweep_8002A6FC.c"),
            Object(Matching, "game/sweep/sweep_8002ABF4.c"),
            Object(Matching, "game/sweep/sweep_8002AC68.c"),
            Object(Matching, "game/sweep/sweep_8002AD0C.c"),
            Object(Matching, "game/sweep/sweep_8002ADA8.c"),
            Object(Matching, "game/sweep/sweep_8002AE00.c"),
            Object(Matching, "game/sweep/sweep_8002AE74.c"),
            Object(Matching, "game/sweep/sweep_8002BBC8.c"),
            Object(Matching, "game/sweep/sweep_8002BE8C.c"),
            Object(Matching, "game/sweep/sweep_8002C1BC.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_8002C4B0.c"),
            Object(Matching, "game/sweep/sweep_8002C560.c"),
            Object(Matching, "game/sweep/sweep_8002CE48.c"),
            Object(Matching, "game/sweep/sweep_8002CEE4.c"),
            Object(Matching, "game/sweep/sweep_8002CF84.c"),
            Object(Matching, "game/sweep/sweep_8002D420.c"),
            Object(Matching, "game/sweep/sweep_8002D464.c"),
            Object(Matching, "game/sweep/sweep_8002D5C8.c"),
            Object(Matching, "game/sweep/sweep_8002D730.c"),
            Object(Matching, "game/sweep/sweep_8002D9B4.c"),
            Object(Matching, "game/sweep/sweep_8002DC04.c"),
            Object(Matching, "game/sweep/sweep_8002E28C.c"),
            Object(Matching, "game/sweep/sweep_8002E5C8.c"),
            Object(Matching, "game/sweep/sweep_8002E668.c"),
            Object(Matching, "game/sweep/sweep_8002EB40.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_8002F16C.c"),
            Object(Matching, "game/sweep/sweep_8002F250.c"),
            Object(Matching, "game/sweep/sweep_8002F4A4.c"),
            Object(Matching, "game/sweep/sweep_8002F538.c"),
            Object(Matching, "game/sweep/sweep_80032AA4.c"),
            Object(Matching, "game/sweep/sweep_80032C34.c"),
            Object(Matching, "game/sweep/sweep_80033378.c"),
            Object(Matching, "game/sweep/sweep_800343F0.c"),
            Object(Matching, "game/sweep/sweep_800353CC.c"),
            Object(Matching, "game/sweep/sweep_80039CD0.c"),
            Object(Matching, "game/sweep/sweep_8003F12C.c"),
            Object(Matching, "game/sweep/sweep_80042700.c"),
            Object(Matching, "game/sweep/sweep_800432D0.c"),
            Object(Matching, "game/sweep/sweep_800451CC.c"),
            Object(Matching, "game/sweep/sweep_80047698.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_8004A698.c"),
            Object(Matching, "game/sweep/sweep_8004D280.c"),
            Object(Matching, "game/sweep/sweep_8004D99C.c"),
            Object(Matching, "game/sweep/sweep_80051260.c"),
            Object(Matching, "game/sweep/sweep_80058440.c"),
            Object(Matching, "game/sweep/sweep_80059F54.c"),
            Object(Matching, "game/sweep/sweep_8005AC10.c"),
            Object(Matching, "game/sweep/sweep_8005AE28.c"),
            Object(Matching, "game/sweep/sweep_8005B340.c"),
            Object(Matching, "game/sweep/sweep_80069BDC.c"),
            Object(Matching, "game/sweep/sweep_8006F76C.c"),
            Object(Matching, "game/sweep/sweep_80070E3C.c"),
            Object(Matching, "game/sweep/sweep_8007494C.c"),
            Object(Matching, "game/sweep/sweep_80076B48.c"),
            Object(Matching, "game/sweep/sweep_800776DC.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_80078C40.c"),
            Object(Matching, "game/sweep/sweep_8007A46C.c"),
            Object(Matching, "game/sweep/sweep_8007A4C4.c"),
            Object(Matching, "game/sweep/sweep_8007D2F4.c"),
            Object(Matching, "game/sweep/sweep_8007D640.c"),
            Object(Matching, "game/sweep/sweep_80083198.c"),
            Object(Matching, "game/sweep/sweep_80083CBC.c"),
            Object(Matching, "game/sweep/sweep_800850D0.c"),
            Object(Matching, "game/sweep/sweep_80086378.c"),
            Object(Matching, "game/sweep/sweep_8008748C.c"),
            Object(Matching, "game/sweep/sweep_8009916C.c"),
            Object(Matching, "game/sweep/sweep_80099C44.c"),
            Object(Matching, "game/sweep/sweep_8009AA3C.c"),
            Object(Matching, "game/sweep/sweep_800A210C.c"),
            Object(Matching, "game/sweep/sweep_800A636C.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_800AA830.c"),
            Object(Matching, "game/sweep/sweep_800AAB18.c"),
            Object(Matching, "game/sweep/sweep_800AB218.c"),
            Object(Matching, "game/sweep/sweep_800AE1AC.c"),
            Object(Matching, "game/sweep/sweep_800B7B3C.c"),
            Object(Matching, "game/sweep/sweep_800B9B10.c"),
            Object(Matching, "game/sweep/sweep_800BB8B4.c"),
            Object(Matching, "game/sweep/sweep_800BDC50.c"),
            Object(Matching, "game/sweep/sweep_800BE6B8.c"),
            Object(Matching, "game/sweep/sweep_800BEB88.c"),
            Object(Matching, "game/sweep/sweep_800C66CC.c"),
            Object(Matching, "game/sweep/sweep_800CBC24.c"),
            Object(Matching, "game/sweep/sweep_800CC608.c"),
            Object(Matching, "game/sweep/sweep_800CC688.c"),
            Object(Matching, "game/sweep/sweep_800CCF74.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_800CD3A8.c"),
            Object(Matching, "game/sweep/sweep_800CD52C.c"),
            Object(Matching, "game/sweep/sweep_800CD5B4.c"),
            Object(Matching, "game/sweep/sweep_800CDA28.c"),
            Object(Matching, "game/sweep/sweep_800D43B4.c"),
            Object(Matching, "game/sweep/sweep_800D5BCC.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk_bba.c"),
            Object(Matching, "dolphin/db/db.c"),
            Object(Matching, "game/sweep/sweep_800D8828.c"),
            Object(Matching, "game/sweep/sweep_800DAADC.c"),
            Object(Matching, "game/sweep/sweep_800DAE88.c"),
            Object(Matching, "dolphin/ai/ai_800DF868.c"),
            Object(Matching, "dolphin/ai/ai_800DF958.c"),
            Object(Matching, "dolphin/ai/ai_800DFA40.c"),
            Object(Matching, "dolphin/ai/ai_800DFA6C.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "dolphin/ai/ai_800DFA98.c"),
            Object(Matching, "game/sweep/sweep_800E1AEC.c"),
            Object(Matching, "game/sweep/sweep_800E27DC.c"),
            Object(Matching, "game/sweep/sweep_800E36FC.c"),
            Object(Matching, "game/sweep/sweep_800E500C.c"),
            Object(Matching, "game/sweep/sweep_800E5410.c"),
            Object(Matching, "game/sweep/sweep_800E7E24.c"),
            Object(Matching, "game/sweep/sweep_800EA868.c"),
            Object(Matching, "game/sweep/sweep_800ECFE8.c"),
            Object(Matching, "game/sweep/sweep_800ED6B8.c"),
            Object(Matching, "game/sweep/sweep_800EED08.c"),
            Object(Matching, "game/sweep/sweep_800F08A0.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/nubinit.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/serpoll.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/usr_put.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_800F5F74.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk.c"),
            Object(Matching, "game/sweep/sweep_800F6EB0.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk_glue.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/targcont.c"),
            Object(Matching, "game/sweep/sweep_8010B090.c"),
            Object(Matching, "game/sweep/sweep_8010CB00.c"),
            Object(Matching, "game/sweep/sweep_8010CB9C.c"),
            Object(Matching, "game/sweep/sweep_8010CCD4.c"),
            Object(Matching, "game/sweep/sweep_8010CD9C.c"),
            Object(Matching, "game/sweep/sweep_8010CE28.c"),
            Object(Matching, "game/sweep/sweep_80112084.c"),
            Object(Matching, "game/sweep/sweep_801139CC.c"),
            Object(Matching, "game/sweep/sweep_8011467C.c"),
            Object(Matching, "game/sweep/sweep_80115588.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_8011AF9C.c"),
            Object(Matching, "game/sweep/sweep_8011D180.c"),
            Object(Matching, "game/sweep/sweep_8011D568.c"),
            Object(Matching, "game/sweep/sweep_8011DDF4.c"),
            Object(Matching, "game/sweep/sweep_8011DEF0.c"),
            Object(Matching, "game/sweep/sweep_8011E074.c"),
            Object(Matching, "game/sweep/sweep_8011E248.c"),
            Object(Matching, "game/sweep/sweep_8011E81C.c"),
            Object(Matching, "game/sweep/sweep_8011EDB4.c"),
            Object(Matching, "game/sweep/sweep_8011EEF0.c"),
            Object(Matching, "game/sweep/sweep_8011F0BC.c"),
            Object(Matching, "game/sweep/sweep_8011F248.c"),
            Object(Matching, "game/sweep/sweep_80127D20.c"),
            Object(Matching, "game/sweep/sweep_8012A4AC.c"),
            Object(Matching, "game/sweep/sweep_8012B5A8.c"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_8012C524.c"),
            Object(Matching, "game/sweep/sweep_8012CB54.c"),
            Object(Matching, "game/sweep/sweep_8012D274.c"),
            Object(Matching, "game/sweep/sweep_8012D48C.c"),
            Object(Matching, "game/sweep/sweep_8012D744.c"),
            Object(Matching, "game/sweep/sweep_8012D7D0.c"),
            Object(Matching, "game/sweep/sweep_8012E58C.c"),
            Object(Matching, "game/sweep/sweep_8012EAD8.c"),
            Object(Matching, "game/sweep/sweep_80135278.c"),
            Object(Matching, "game/sweep/sweep_8013567C.c"),
            Object(Matching, "game/sweep/sweep_80135B1C.c"),
            Object(Matching, "game/sweep/sweep_8013615C.c"),
            Object(Matching, "game/sweep/sweep_801375C0.c"),
            Object(Matching, "game/sweep/sweep_80137D7C.c"),
            Object(Matching, "game/sweep/sweep_8013AFCC.c"),
            Object(Matching, "game/sweep/sweep_8013D198.c"),
            Object(Matching, "game/sweep/sweep_8013F710.c"),
            Object(Matching, "game/sweep/sweep_8013FC14.c"),
            Object(Matching, "game/sweep/sweep_80140098.c"),
            Object(Matching, "game/sweep/sweep_801405A4.c"),
        ],
    },
    {
        "lib": "MSL",
        "mw_version": "GC/1.3",
        "cflags": cflags_msl,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "MSL/buffer_io.c"),
            Object(Matching, "MSL/abort_exit.c"),
            Object(Matching, "MSL/alloc.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "MSL/ansi_files.c"),
            Object(Matching, "MSL/direct_io.c"),
            Object(Matching, "MSL/file_io.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "MSL/FILE_POS.c"),
            Object(NonMatching, "MSL/mbstring.c"),  # wcstombs: r30/r31 swap persists across merge/reorder/type changes; wctomb itself is 100%
            Object(Matching, "MSL/mem.c"),
            Object(Matching, "MSL/mem_funcs.c"),
            Object(Matching, "MSL/misc_io.c"),
            Object(Matching, "MSL/parse_format.c"),
            Object(Matching, "MSL/string.c"),
            Object(Matching, "MSL/printf.c"),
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
