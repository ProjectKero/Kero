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

# NOTE on the 3 recurring "Alignment for X expected 8, but starts at N:0x..."
# WARN lines dtk prints on every SPLIT step (game/MessageStrings.c .data,
# TRK_MINNOW_DOLPHIN/Portable/serpoll.c .bss, main.c .sbss): investigated
# 2026-08-31, confirmed benign, not a real claim/drift bug. In all 3 cases
# the flagged address is the START of an already independently-confirmed
# real symbol (g_sysMessageStringTable / gTRKFramingState / g_resetInProgress
# per symbols.txt) sitting immediately after another real, tightly-packed
# 4-byte global with zero padding between them (e.g. gTRKInputPendingPtr
# ends exactly 4 bytes before gTRKFramingState begins) - that's genuine
# retail linker behavior (nothing requires padding a 4-byte global up to an
# 8-byte boundary), not a Kero-side misplacement. dtk's warning is a generic
# "does this file's claim start 8-aligned" heuristic, not a check against
# something retail actually guarantees. Left visible on purpose (not
# suppressed via -L) as a reminder/tripwire - if a NEW file ever triggers
# this same warning, re-verify it the same way (check symbols.txt for the
# preceding real symbol's size) rather than assuming it's automatically fine.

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

# MSL library flags (matches Metrowerks' own MSL build settings)
cflags_msl = [
    *cflags_base,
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

config.linker_version = "GC/2.7"  # TEMPORARY: GC/2.6's mwldeppc.exe hangs on certain small fragmented splits during "Optimizing" (see kero_linker_hang_bug memory) - GC/2.7 doesn't hang. Revert to "GC/2.6" once the underlying split-fragmentation issue is fixed for real.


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
            Object(NonMatching, "Runtime.PPCEABI.H/runtime.c"),  # __div2u/__mod2u/__shl2i/__shr2u true 100%. __div2i has a real, pre-existing (not introduced this session) minor register-allocation difference (2/~130 instructions - reuses r9 instead of r10 for the second clrrwi/stw pair), not chased.
            Object(Matching, "Runtime.PPCEABI.H/runtime_1.c"),  # __cvt_fp2unsigned, true 100%
            Object(NonMatching, "dolphin/Runtime/GCN_mem_alloc.c"),  # GC/1.2.5n's mwcceppc.exe doesn't support -gccinc (needed by this lib block's cflags_runtime preset) - can't apply the same compiler-version fix as the other 14 dolphin/* game/sweep misplacements without a dedicated cflags override for just this file; not attempted, left on GC/2.7. __sys_free: real logic/call sequence verbatim-matches retail (including InitDefaultHeap, pikmin2 Address: N/A/inline static, fully folded in here exactly like retail's own disasm). The 2nd OSReport's format string lands far enough from its lis base in our string pool to need an extra addi (3-instr address calc vs retail's 2-instr) - one root cause, but it cascades into a few knock-on register-allocation diffs (mr through r0 vs direct r30) in the following lines. Same not-per-function-closable string-pool-position class as other gaps in this project (see kero_sweep_cleanup_passes), not a real logic bug.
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
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/mem_TRK.c", mw_version="GC/2.6"),  # in .init, compiled with the boot-code group not TRK_MINNOW_DOLPHIN's own GC/2.6 group. TRK_memcpy true 100%. TRK_memset's real logic is correct but has a bigger stack frame than retail - in the reference decomp TRK_fill_mem is defined in the SAME translation unit (dont_inline'd but still known to the compiler), letting it use a smaller frame; here TRK_fill_mem (0x800F5094, real name/call-graph confirmed via disasm, size 0xBC vs the reference decomp's 0xB8) is only extern-declared, not ported (real structural size difference not yet investigated) - an interprocedural gap, not fixable without porting TRK_fill_mem itself.
            Object(NonMatching, "dolphin/os/OS_1.c"),  # ClearArena: 5/74 instructions differ (was 6/74), a persistent r0/r3/r4 register-allocation swap in the BOOT_REGION load block - retail keeps `start` in r3 and the `lis` base in its own r4, ours keeps `start` in r0 and reuses r3 for both the base and `end`. Re-verified this is a genuine tie, not a logic bug: same instruction count/opcodes/relocations on both sides, only register numbers and store/load interleaving differ. Chaining the assignment+global-store into one statement (`__OSSavedRegionStart = start = BOOT_REGION_START;`) closed 1 of the 6 diffs by matching retail's real evaluation order more closely; ~10 further manual variants (declaration-order swap, `register` qualifier, single vs chained assignment in both orders, dropping the locals entirely, an extra aliasing temp) and ~7300 decomp-permuter iterations found nothing better than this. A same-session test bundling `-use_lmw_stmw on` with `-str reuse,pool,readonly`/`-common off` (the full `cflags_runtime`-equivalent) regressed OSPanic/OSAlloc/OSRtc's string-pool addressing, wrongly blamed on `-use_lmw_stmw on` by proximity - CORRECTED 2026-09-02: `-use_lmw_stmw on` was since promoted to `cflags_base` project-wide after re-testing it alone (zero regressions, 921/3695 matched functions unchanged); the real culprit was one of the other two flags in that bundle, not this one - see kero_use_lmw_stmw_promoted_global memory. Doesn't help ClearArena's own tie either way (no multi-GPR save/restore in its body). Same not-source-controllable MWCC -O4 scheduling-tie class as game/UnlinkActiveNode.c; not chased further.
            Object(NonMatching, "dolphin/os/OS.c"),  # __OSGetDIConfig added (real address 0x800CF9B4, size 0x14, true 100%, appended - contiguous with this file's end) - reads __DIRegs[9]&0xFF. Needed a LOCAL `AT_ADDRESS(0xCC006000)` on the extern declaration (not just `extern vu32 __DIRegs[16];`) to get a literal immediate instead of a relocated reference, matching retail exactly - same class of literal-vs-relocation gotcha as elsewhere in this project. OSInit/OSExceptionInit added (prepended, contiguous with this file's existing exception-vector code): real logic 100% correct, confirmed via m2c (run first, per this project's standing rule) cross-checked against pikmin2's own real source almost verbatim. Remaining gap is the same well-established string-pool-position class as DVDInit/__fstLoad's OSReport format strings (a ~0x44-byte offset shift cascades through every subsequent branch target since code size differs slightly with each string's addressing) plus minor instruction-scheduling variance (mr vs addi-0 equivalents, one srwi/srwi. recording-form difference) - not chased further. __ArenaLo/__ArenaHi are real linker-provided address symbols (referenced via far lis+addi, not sda21 - confirmed via disasm, not a variable to dereference); _stack_addr is the real name for the linker's stack-base symbol (m2c found this immediately; pikmin2's own literal `_db_stack_end` name doesn't match Kero's real relocation name here). Found and fixed a real dtk-format bug along the way: dolphin/os.h's `__OSDeviceCode` extern used the AT_ADDRESS macro only in a comment, never actually invoking it, so cross-file use silently required real linkage that doesn't exist for this absolute-address variable - worked around the same way OS_1.c's InquiryCallback already does (a local `: 0x800030E6` binding per TU, not a real extern). AreWeInitialized/BI2DebugFlag/BI2DebugFlagHolder needed scope:global (were scope:local, the classic _ADDRESS-suffix footgun). DriveBlock (renamed via real-offset match, contiguous right after DriveInfo) added to symbols.txt. Caught and fixed a real regression mid-edit: moving __OSSetExceptionHandler/__OSGetExceptionHandler's function bodies earlier in the file (to get their prototypes visible before OSInit/OSExceptionInit use them) changed their own codegen (clrlwi+slwi became a fused clrlslwi) even though nothing about their own bodies changed - fixed by keeping the real definitions in their original position and only forward-declaring prototypes early, a real lesson that -O4 codegen for an unrelated function can be sensitive to pure source-order shuffling elsewhere in the same file, not just to a function's own logic. Re-checked OSInit/OSExceptionInit's gap directly (raw_bytes_match: 216/240 and 129/145 instructions differ, with real size mismatches of 24 and 60 bytes respectively) - confirmed the string-pool-position size shift is the dominant, cascading cause (not an isolated register tie like game/UnlinkActiveNode.c/dolphin/os/OS_1.c/OSSync.c), so the "mr vs addi-0"/srwi note above is a minor, downstream symptom riding on that same cascade rather than an independently-fixable tie; left as-is, same accepted class as this project's other string-pool-position gaps (DVDInit/__fstLoad).
            Object(NonMatching, "dolphin/os/OSAlarm.c"),  # 99.17%; 8/9 functions 100%, OSRegisterVersion has a minor real-vs-ours instruction-order difference (stwu/mr placement) - string content and addressing confirmed correct, cosmetic ...anon-label naming plus scheduling only
            Object(Matching, "dolphin/os/OSAlloc.c"),
            Object(Matching, "dolphin/os/OSRtc.c"),
            Object(NonMatching, "dolphin/os/OSRtc_2.c"),  # NOT verbatim pikmin2 source - both functions manually rewritten to match real disasm: retail inlines __OSLockSramEx's acquire logic directly at these two call sites (confirmed via full disasm, offsets match SramControlBlock/OSSramEx exactly) while still calling UnlockSram() for release. OSGetGbsMode is a true 100% match (found via permuter); OSSetGbsMode's remaining gap is pure register-scheduling. Isolated pair, not address-contiguous with the rest of OSRtc.c - see kero_linker_hang_bug memory.
            Object(Matching, "dolphin/os/OSArena.c"),
            Object(Matching, "dolphin/os/OSCache.c"),
            Object(NonMatching, "dolphin/os/OSCacheInit.c"),  # string @69 at 0x802577A8 needs surrounding .data sourced to land there
            Object(Matching, "dolphin/os/OSReport.c"),
            Object(NonMatching, "dolphin/os/OSError.c"),  # ported verbatim from projectPiki/pikmin2 (real source also has OSReport, but that's address-contiguous with OSPanic.c instead - see OSReport.c). 98.9% overall; OSSetErrorHandler 100%, __OSUnhandledException 98.1% - remaining gap is unpinned string-literal-table/__OSErrorTable addressing, not logic.
            Object(NonMatching, "dolphin/os/OSContext.c"),  # 99.98% overall; 13/14 functions 100%, OSLoadContext 99.8% (real uses a relocation for __RAS_OSDisableInterrupts_end, ours folds it to an absolute constant since it's declared via AT_ADDRESS - bytes are identical, only the object's relocation-vs-immediate encoding differs)
            Object(Matching, "dolphin/os/OSPanic.c"),
            Object(NonMatching, "dolphin/os/OSInterrupt.c"),  # ported verbatim from projectPiki/pikmin2; 97.4% overall, 8/11 functions truly byte-identical (ExternalInterruptHandler, __OSMaskInterrupts's callees, etc). 3 more real names found this pass via exact size match (__OSGetInterruptHandler/SetInterruptMask/__OSDispatchInterrupt). Remaining gap is InterruptHandlerTable's sda21 addend (its real .sbss slot isn't reproduced exactly) and a few branch-offset shifts that follow from it - not logic bugs. Hit a real MWCC 1.2.5n compiler crash combining `static` with the `: (addr)` AT_ADDRESS syntax; fixed by dropping `static` on the new hardware register arrays.
            Object(Matching, "dolphin/os/OSMemory.c"),
            Object(Matching, "dolphin/os/OSLink.c"),  # __OSModuleInit, true 100%
            Object(Matching, "dolphin/os/OSMutex.c"),  # OSInitMutex/OSLockMutex/OSUnlockMutex/__OSUnlockAllMutex/OSInitCond/OSWaitCond/OSSignalCond: all true 100%, direct pikmin2 port (OSMutex.c) - real addresses 0x800D4044/0x800D407C/0x800D4158/0x800D4220/0x800D4290/0x800D42B0/0x800D4384, all byte-contiguous and exact-size-matching pikmin2's own cluster, confirmed via disasm (register-field/offset match: mutex->thread@8, mutex->count@0xc, matching pikmin2's OSMutex struct exactly). Discovered while identifying GameInit's call chain: what was misnamed "InitLockObject" (game-specific guess) turned out to be the real SDK OSInitMutex, and its two companion lock/unlock functions (called from the game's own custom heap allocator, GameHeapAlloc) matched pikmin2's OSLockMutex/OSUnlockMutex byte-for-byte in structure. pikmin2's OSTryLockMutex has no corresponding Kero address in this contiguous run - genuinely absent from this SDK build/revision, not an oversight. __OSUnlockAllMutex was already known by address (fn_800D4220, referenced from OSThread.c) but had no owning file until now.
            Object(NonMatching, "dolphin/os/OSThread.c"),  # Extended to the full real scheduler: OSGetCurrentThread/OSInitThreadQueue/UnsetRun/__OSGetEffectivePriority/OSExitThread/OSSleepThread byte-length exact; most others close (OSSuspendThread/OSCancelThread notably bigger - explicit-case duplication vs real switch-fallthrough, not chased). __OSUnlockAllMutex now has its own owning file (dolphin/os/OSMutex.c below), so that particular blocker is resolved - this file's own remaining gaps are unrelated.
            Object(Matching, "dolphin/os/OSTime.c"),
            Object(Matching, "dolphin/os/OSAudioSystem.c"),
            Object(NonMatching, "dolphin/os/OSReset.c"),  # ported verbatim from projectPiki/pikmin2; 98.0% overall, 4/6 functions truly byte-identical. Calls into __PADDisableRecalibration, not independently landed yet (declared extern; already has a confirmed address). Remaining gap is bootThisDol's unpinned .sbss addend plus a VI-register immediate-splitting scheduling difference, not logic.
            Object(Matching, "dolphin/os/OSResetSW.c"),  # __OSResetSWInterruptHandler, true 100%. HoldDown is extern (not defined) since OSGetResetButtonState, not yet ported, also needs it.
            Object(NonMatching, "dolphin/os/OSSync.c"),  # __OSInitSystemCall: 11/25 instructions differ, real logic/calls confirmed correct (memcpy/DCFlushRangeNoSync/ICInvalidateRange with the right args, source verified verbatim-identical to pikmin2's own real OSSync.c). Two independent -O4 codegen ties, re-verified genuine (same instruction count/opcodes, not a logic bug): (1) retail groups the prologue's 3 `lis`+`stwu`+2 `stw` instructions differently than our compile interleaves them (same independent-instruction-scheduling class as game/UnlinkActiveNode.c/OS_1.c's ClearArena); (2) retail copies the cached `handler` pointer into r3 for each of the 3 calls via `mr r3,r31`, ours emits `addi r3,r31,0` for the same copy - tried retyping `handler` as `s32` with `(void*)` casts at each call site (no effect, identical codegen). Also tried applying this directory's real pikmin2-reference cflags (`cflags_runtime`-equivalent: `-use_lmw_stmw on`/`-str reuse,pool,readonly`/`-common off`) to the whole `dolphin/os` lib block as one bundle - reverted, that bundle broke several already-Matching files' string-pool addressing (OSPanic/OSAlloc/OSRtc). CORRECTED 2026-09-02: re-tested `-use_lmw_stmw on` in isolation (now `cflags_base` project-wide) - it was NOT the culprit (zero regressions, OSPanic/OSAlloc/OSRtc spot-checked directly unaffected); the real regression came from `-str reuse,pool,readonly` or `-common off`, untested individually - see kero_use_lmw_stmw_promoted_global memory. ~18000 decomp-permuter iterations (best score 960 vs base 1115) found nothing better on this function's own tie either way. Not chased further.
            Object(NonMatching, "dolphin/os/OSReboot.c"),  # __OSReboot ported verbatim from projectPiki/pikmin2. Every branch/logic/call/register-scheduling decision matches exactly. The only real remaining gap is a single HA/LO relocation pair for &Header (a far, non-SDA static ApploaderHeader in plain .bss - the file's OTHER statics, SaveStart/SaveEnd/Prepared, are .sbss and match exactly via @sda21): real retail's relocation targets the named "Header" symbol, while our fresh MWCC compile of the identical `static` declaration emits an anonymous section-relative ("...bss.0") relocation to the same address instead - confirmed not fixable via symbols.txt scope/align (tried scope:global, align:32) or by dropping `static` entirely (tried), none of which changed our compile's own relocation choice, since that's decided by MWCC compiling fresh C, not by symbols.txt (which only shapes the retail-side extraction/linking). Combined file with its real neighbors Run/RebootCallback (Run is the ASM tail-jump helper at 0x800D43A4, pikmin2's real "Callback" renamed RebootCallback to avoid colliding with an unrelated existing "Callback" sbss global elsewhere in this project) since they're address-contiguous - was previously the game/sweep/sweep_800D43B4.c placeholder; both Run and RebootCallback are themselves true 100%. ReadApploader/IsStreamEnabled are real pikmin2 functions with Address: N/A (confirmed inlined at their call sites via disasm, not guessed). __OSIsGcam needed declaring as pikmin2's real BOOL (signed) here specifically, not OS.c's own local u32 extern for the same global - u32 produced the wrong (signed cmpwi) instead of real's cmplwi, confirmed via rebuild+diff. DVDResume/DVDReadAbsAsyncPrio/DVDCancelStreamAsync/DVDCheckDisk/__DVDPrepareResetAsync/AISetStreamPlayState are not independently landed yet (referenced by their current symbols.txt fn_800Dxxxx placeholder names - a real-name extern here without a matching symbols.txt rename fails link since this file links from src/, confirmed the hard way - with real names/confirmed addresses noted in comments; DVDResume etc. live inside dvd.c's internal state-machine cluster, out of scope here). DVDGetCurrentDiskID landed alongside as a tiny bonus dependency, true 100% (see its own Object entry). AISetStreamVolLeft/AISetStreamVolRight also landed alongside but are themselves NonMatching (see their own entries) - referenced here regardless since __OSReboot's own logic/scheduling around the calls is already a confirmed exact match. IMPORTANT: this Object() must stay in the "dolphin/os" lib block (mw_version GC/1.2.5n) - it was originally misplaced in a "game/sweep" block (mw_version config.linker_version=GC/2.7) during the merge from the landing agent's worktree, which silently compiled it with the wrong compiler version and produced a much bigger real gap until caught via a direct `ninja -t commands`/Python-introspection check.
        ],
    },
    {
        "lib": "dolphin/dvd",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/dvd/dvd_3.c"),  # cbForStateError + stateTimeout (bonus find, not in the original worklist): both true 100%. cbForStateError's Maybe__DVDPrintFatalMessage call has no matching source in pikmin2's own dvd.c (likely a separate debug-only TU there) - confirmed by address/size/call-site only, not a byte-for-byte reference body.
            Object(NonMatching, "dolphin/dvd/dvd_4.c"),  # DVDInit: 202/204 bytes true match (raw_bytes_match). The two boot_code checks were both written against the same 0x0D15EA5E constant, which let MWCC fold the if/else-if into a single comparison and silently drop the whole JTAG branch (0xE5207C22, confirmed against tww's src/dolphin/dvd/dvd.c) - fixed by giving the JTAG check its own constant and restructuring as a real 3-way if/else-if/else, matching tww's structure exactly (the else-if body is empty - "app booted from bootrom" does nothing). Depends on __DVDInitWA (unlanded, worklist item, real address only). Remaining gap is the "load fst\n" string's pool position (not closable per-function, same class as elsewhere in this cluster - see fstload.c's own comment). Own file rather than combined with dvd.c's AlarmHandler - see kero_dvd_recovery memory for the cyclic-link-order reason.
            Object(Matching, "dolphin/dvd/dvd.c"),  # AlarmHandler, 100%. Real body diverges from pikmin2's literal source (stores stateCoverClosed_CMD through DVDLastState and calls it indirectly rather than directly - confirmed via m2c, not guessed). Own file rather than combined with dvd_4.c's DVDInit or dvd_2.c's cbForStateMotorStopped - see kero_dvd_recovery memory.
            Object(NonMatching, "dolphin/dvd/dvd_6.c"),  # CategorizeError (static, 0xB4): true 100% (raw_bytes_match). cbForStateGettingError (0x294): the DVD retry/error state-machine's main error-classification callback (was fn_800D8B20/fn_800D8BD4), identified+landed via m2c cross-checked against pikmin2's real dvd.c (exact size match on both). Real logic/field-offsets/branch-targets/callees 100% confirmed, but raw_bytes_match shows a real remaining gap: 153 word-diffs including a genuine 0x24-byte LENGTH shortfall (624 vs retail's 660) - diffs start right after the prologue (+0xc), so likely the same class of systemic early-register-allocation shift as dvd_2.c's own documented BB2-materialization gap, not purely a tail-merge artifact. Tried factoring the 3 textually-identical `__DVDStoreErrorCode(error); DVDLowStopMotor(cbForStateError);` sequences into pikmin2's own real `static void stateError(u32 error)` helper (matching real source exactly, see this file's own stateError comment) instead of hand-inlining them - zero change to the diff (153/624 both before and after), so the gap isn't from OUR OWN inlining choice being wrong; not chased further this session. stateCoverClosed/stateMotorStopped referenced by real name/address only (stateCoverClosed landed in dvd_8.c, stateMotorStopped not yet independently landed). UPDATED 2026-09-02: stateGoToRetry/cbForUnrecoveredError landed (with cbForUnrecoveredErrorRetry/cbForStateGoToRetry) in dvd_10.c, all 4 true 100% - see that file's own comment. Remaining cluster: stateCheckID2/2a/3, cbForStateCheckID1/2/2a/3, stateMotorStopped - see kero_undecompiled_leads memory.
            Object(Matching, "dolphin/dvd/dvd_10.c"),  # Fills the gap between dvd_6.c/dvd_7.c (0x800D8E68-0x800D90E8) - the rest of the cluster dvd_6.c's own comment flagged as "referenced by real name/address only, not independently landed". cbForUnrecoveredError (0x68)/cbForUnrecoveredErrorRetry (0x98)/stateGoToRetry (0x28)/cbForStateGoToRetry (0x158) all landed via fresh disasm, cross-checked field-for-field against dvd_6.c's cbForStateGettingError's own identical fatal/retry/cancel-resume shapes (same Canceling/CancelCallback/ResumeFromHere/DummyCommandBlock machinery) - all 4 TRUE 100% (raw_bytes_match) on first attempt.
            Object(NonMatching, "dolphin/dvd/dvd_7.c"),  # stateCheckID (was fn_800D90E8, 0xE0): identified+landed via m2c cross-checked against pikmin2's real dvd.c (exact size match). Real logic/field-offsets/callees 100% confirmed (DVDCompareDiskID/memcmp(referenced via its own real-but-unclaimed address fn_800F9B30, see comment in this file)/stateCheckID2a/stateCheckID3/cbForStateCheckID1 all real names, referenced by address only, not independently landed). raw_bytes_match: same byte LENGTH as retail (0xE0), but a real register/addressing-order gap - dvd_2.c's own documented BB2-cluster quirk (real retail materializes an address-of-BB2/CurrDiskID directly into its final resident register right after the prologue; our compile computes it via a scratch register + copy first) applies here too, not chased this session.
            Object(NonMatching, "dolphin/dvd/dvd_8.c"),  # stateCoverClosed_CMD (was fn_800D96E0, 0x30) + cbForStateCoverClosed (was fn_800D9710, 0x70): both true 100% (raw_bytes_match). AlarmHandler's own retry-chain entry point, identified+landed via m2c cross-checked against pikmin2's real dvd.c (exact size match on both). stateGettingError's own 1-line DVDLowRequestError(cbForStateGettingError) body is inlined here rather than called (same MWCC per-call-site inlining pattern as stateTimeout elsewhere in this cluster, see dvd_6.c's own comment) - and evidently that inlining choice, unlike cbForStateGettingError's own tail-merge gap, reproduces byte-for-byte. UPDATED 2026-09-02: claim extended backward to cover stateCoverClosed (0x800D9614, size 0xCC, exactly contiguous) - a genuinely separate, real standalone global function distinct from dvd_2.c's own `static` same-named copy (that copy independently confirmed to match retail's literal INLINED body at cbForStateMotorStopped/stateReady's own same-TU call sites via fresh disasm; this file's version is the real out-of-line body cross-TU callers like dvd_6.c's cbForStateGettingError actually `bl` into - confirmed via dvd_6.o's own real relocations, 4 genuine cross-object calls to stateCoverClosed/stateGoToRetry/stateMotorStopped(x2), which rules out a `static inline`-in-shared-header explanation: a static-linkage per-TU copy couldn't be the target of another TU's relocation). raw_bytes_match: 22 diffs, 204 vs retail's 208 bytes - real logic/callees 100% confirmed (matches dvd_2.c's own independently-verified copy of the same switch), same class of BB2-materialization register-scheduling gap already documented throughout this cluster (see dvd_2.c's own comment), not chased further here.
            Object(NonMatching, "dolphin/dvd/dvd_2.c"),  # Freshly re-verified via raw_bytes_match (not the old fuzzy %): cbForStateMotorStopped 30 raw diffs, stateReady 71 (improved from 138 - fixed a stale extern that passed a spurious argument to the real zero-arg __DVDCheckWaitingQueue, confirmed against pikmin2's own dvd.c call site), stateBusy DOWN TO 2 raw diffs (from 172! - both the same pre-existing anonymous-jumptable-name artifact documented elsewhere in this cluster, not new) after 2026-09-02's DVDLowReadDiskID/DVDLowInquiry/DVDLowAudioStream/DVDLowRequestAudioStatus/DVDLowAudioBufferConfig landing in dvdlow_4.c - switching stateBusy's own call sites from ad-hoc `fn_800Dxxxx` placeholder externs to the real dvdlow.h-declared prototypes gave MWCC accurate parameter types and closed nearly the entire gap (all real logic/field-offsets/branch-targets/callees 100% confirmed against pikmin2 via m2c). cbForStateMotorStopped/stateReady's remaining gap root cause (confirmed via direct disasm comparison): real materializes an address-of-global (BB2) directly into its final long-lived register right after the prologue's callee-saved-register save; our compile computes the same value into a scratch register earlier and copies it in via `mr`, costing one extra instruction that shifts every subsequent byte offset (explains the bulk of each function's diff count as one systemic shift, not many independent bugs). Tried and confirmed NOT source-fixable: declaration-order swap, `register`/`inline` hints, dead-code branch insertion/removal - none changed codegen. Permuter (tools/permuter_work/cbForStateMotorStopped/, ~26000 iterations) plateaued without reaching 0; its winning candidate could not be hand-ported back into this real multi-function TU (regressed when applied verbatim - MWCC -O4 here is sensitive to the exact preprocessed token stream, not just AST-equivalent source). Own file rather than combined with dvd_5.c - see kero_dvd_recovery memory for the cyclic-link-order reason.
            Object(Matching, "dolphin/dvd/dvd_5.c"),  # DVDReadDiskID: true 100%, including its own copy of issueCommand (pikmin2 Address: N/A, inline static - real address confirmed via disasm before writing). DVDReadAbsAsyncForBS (bonus find, renamed from fn_800DA4F0 via exact-size match): true 100% (raw_bytes_match confirms - objdiff-cli's branch-target display shows false mismatches on both functions here, same known display artifact as elsewhere), reuses this file's existing static issueCommand copy since it's the same TU.
            Object(NonMatching, "dolphin/dvd/fstload.c"),  # cb: true 100%. __fstLoad: real logic 100% verbatim (no structural divergence from pikmin2's literal source, unlike most of the rest of the dvd cluster) - remaining gaps are both cosmetic relocation-name-only (raw bytes differ only in which symbol name a relocation points to, not real logic): the retail passthrough's local `block` static has a dtk-assigned `$16` disambiguation suffix (another TU elsewhere has a same-named local) that MWCC's C frontend won't accept in an identifier under this project's flags, and one OSReport format string lands in a different anonymous string-pool slot (same not-closable-per-function class as DVDInit's "load fst\n"). Own file, exactly contiguous with vi.c's start. `status`/`bb2`/`idTmp` (file-static pointers/int) and `bb2Buf`/`block` (file-static byte buffers) needed scope:global in symbols.txt (were scope:local/unnamed) to avoid the classic cross-object `_ADDRESS`-suffix mismatch - MWCC then placed them at the real retail addresses on its own, no splits.txt claim needed since they're plain C statics.
            Object(Matching, "dolphin/dvd/dvd_1.c"),  # DVDReset/DVDGetCommandBlockStatus/DVDGetDriveStatus/DVDInquiryAsync/DVDSetAutoInvalidation: all true 100%. FatalErrorFlag/PausingFlag are BOOL (signed) not u32 - matters for codegen (cmpwi vs cmplwi), caught via disasm diff not assumed. FatalErrorFlag/PausingFlag/executing/DummyCommandBlock/stateReady renamed scope:global, most left extern/unclaimed. DVDSetAutoInvalidation fused in from the former game/sweep/sweep_800DAADC.c (contiguous, both Matching).
            Object(Matching, "dolphin/dvd/dvdlow_5.c"),  # AlarmHandlerForTimeout: true 100%.
            Object(NonMatching, "dolphin/dvd/dvdlow_3.c"),  # DVDLowWaitCoverClose: real logic 100% (4 assignments + return, ported verbatim). Retail computes the WaitingCoverClose=TRUE and StopAtNextInt=FALSE constants both into r0 (sequential reuse, one store between them); this compile computes them into r4/r0 (both live before either store). Confirmed pure register-scheduling tie, not a logic bug: 20 manual source variants (statement reordering, temp locals at both function/statement scope, comma-expressions, register/volatile qualifiers) and two decomp-permuter runs (~20000 iterations combined, -j 8/16, base score 80 throughout, never improved) found no source shape that reproduces retail's choice - not chased further.
            Object(Matching, "dolphin/dvd/dvdlow_4.c"),  # DVDLowStopMotor: true 100%, including SetTimeoutAlarm (pikmin2 Address: N/A, inline static, folded here matching InitMetroTRK's pattern). AlarmHandlerForTimeout renamed scope:global. Extended 2026-09-02 to cover the rest of the DVDLow* family that exactly fills the former 0x2E8-byte unclaimed gap between DVDLowStopMotor and dvdlow.c's own DVDLowReset (was fn_800D7A54/fn_800D7AE0/fn_800D7B7C/fn_800D7C14/fn_800D7CA0 - identified via m2c+disasm cross-check against pikmin2's real dvdlow.c, exact size match on all 5): DVDLowRequestError, DVDLowInquiry, DVDLowAudioStream, DVDLowRequestAudioStatus, DVDLowAudioBufferConfig - all true 100% (raw_bytes_match), same mechanical DI-register-write + SetTimeoutAlarm shape as DVDLowStopMotor. A clean whole-gap match with no leftover bytes (0x8C+0x9C+0x98+0x8C+0x9C = 0x2E8 exactly).
            Object(Matching, "dolphin/dvd/dvdlow_1.c"),  # __DVDInitWA: true 100%. Depends on __DVDLowSetWAType (unlanded, worklist item, real address only). CommandList/NextCommandNumber renamed scope:global in symbols.txt (were scope:local) but left extern/unclaimed via splits.txt - claiming their storage produced a real link-order cycle with dvdlow.c's own claimed ranges.
            Object(Matching, "dolphin/dvd/DvdRuntimeState.c"),  # Real backing storage for a 0x168-byte .bss region, previously an unclaimed auto blob - see this file's own top comment. Claims CommandList's own storage; dvdlow_1.c's own comment above documents a PRIOR link-order-cycle failure when CommandList's storage was claimed from WITHIN dvdlow.c itself - claiming it from this separate, dedicated file instead did NOT reproduce that cycle (verified: links clean, no hang).
            Object(Matching, "dolphin/dvd/dvdlow_2.c"),  # __DVDLowSetWAType: true 100%. WorkAroundType/WorkAroundSeekLocation renamed scope:global, left extern/unclaimed (same pattern as dvdlow_1.c).
            Object(Matching, "dolphin/dvd/dvdlow.c"),  # DVDLowReset: true 100% (raw_bytes_match). ResetOccurred/LastResetEnd renamed scope:global in symbols.txt (were scope:local, same _ADDRESS-suffix mismatch fix as TRK_mainError/ErrorCode2Num elsewhere).
            Object(NonMatching, "dolphin/dvd/dvdlow_6.c"),  # __DVDInterruptHandler: 89% match (20/185 mismatched, up from 28/187) - the DI_COVER_STATUS lwzu-addressing gap is now CLOSED via a `*(p += DI_COVER_STATUS)` pointer-advance idiom (see this file's own comment and kero_tevstage_setters memory for the general technique). Remaining gap is ProcessNextCommand's inlined TRUE/FALSE-flag-vs-direct-return shape, a previously-tried-and-rejected reproduction attempt (see kero_undecompiled_leads memory). Real logic/field-offsets/branch-targets/callees still 100% confirmed against pikmin2 via m2c. Own file rather than combined with dvdlow.c's DVDLowReset - one Object() spanning both real address ranges created a cyclic link-order dependency with the auto blobs between them (dtk error: "Cyclic dependency encountered while resolving link order"), same class of issue as dvd.c/dvd_2.c's own AlarmHandler/cbForStateMotorStopped split.
            Object(Matching, "dolphin/dvd/dvdfs.c"),  # __DVDFSInit, true 100%
            Object(NonMatching, "dolphin/dvd/dvdqueue.c"),  # __DVDPushWaitingQueue/__DVDPopWaitingQueue/__DVDCheckWaitingQueue all true 100%. __DVDClearWaitingQueue (12/14 instructions match) has a real relocation-naming-only gap: MWCC emits an anonymous "...bss.0" symbol instead of "WaitingQueue" for this file's very first reference to the global it itself defines - same target address, same real bytes otherwise, not chased further.
            Object(Matching, "dolphin/dvd/dvderror.c"),  # ErrorCode2Num + __DVDStoreErrorCode, both true 100%. Needed the reference decomp's #pragma dont_inline around ErrorCode2Num - without it MWCC inlined it into __DVDStoreErrorCode entirely (400 bytes vs real 124).
        ],
    },
    {
        "lib": "dolphin/vi",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(NonMatching, "dolphin/vi/vi.c"),  # 79.9% overall (up from 57.4%) after discovering Kero links the EXACT same Dolphin SDK VI build as projectPiki/pikmin2 (byte-identical __VIVersion string + timing[]/taps[] data - see kero_pikmin2_sdk_match memory, pikmin2 cloned at C:\Dev\pikmin2). getTiming/__VIInit ported verbatim from pikmin2's real source (96.7%/82.1%) - previously just extern stubs. VIInit (81.3%) rewritten using pikmin2's real VIPositionInfo (HorVer) field names/offsets throughout (was raw M2C_FIELD offsets) - confirmed the whole struct field-by-field, including that Kero embeds regs[60]+shdwRegs[60] inline (0xF0-byte prefix) where pikmin2 keeps them as separate statics. __VIRetraceHandler 80.0%: remaining gap is -O4 register-scheduling in the shdwChanged scan loop (real saves r27-r31 via one stmw and keeps a persistent __VIRegs-base register across the loop; ours saves r28-r31 individually), same class of problem as vi_4.c's VIFlush. fn_800DBB44 still unclaimed.
            Object(NonMatching, "dolphin/vi/vi_5.c"),  # setVerticalRegs, ported verbatim from pikmin2; 82.8% fuzzy (-O4 register scheduling, same class as VIFlush below). Real live callers: VISetBlack (vi_3.c) and now VIConfigure (this file). VIConfigure (was placeholder "fn_800DC7A0"): CONFIRMED beyond doubt via an OSPanic call embedding "vi.c"/"VIConfigure(): Tried to change mode from (%d) to (%d), which is forbidden\n" verbatim (byte-identical to pikmin2's own OSErrorLine message). Every HorVer field/regs[] index write cross-checked field-by-field against pikmin2's real source (including __VIInit's own copy of the same adjDispPosX/Y clamp formula in vi.c) and confirmed correct via raw_bytes_match: every real symbol (OSDisableInterrupts/OSPanic/getTiming/displayOffsetH/V/encoderType/FBSet/setFbbRegs/setVerticalRegs/OSRestoreInterrupts) appears in the right relative order, all diffs are -O4 register-scheduling/string-pool-position only. Also landed setFbbRegs (was fn_800DC32C) as real C in this same file: writes the 4 real VI_TOP_FIELD_BASE_LEFT/_RIGHT and VI_BTTM_FIELD_BASE_LEFT/_RIGHT framebuffer-base registers (hw_regs.h indices 14-21), confirmed via disasm using pikmin2-relative field offsets (its `hv` arg is `(u8*)&HorVer + 0xF0`, not this file's own Kero-absolute `VIPositionInfo`) - raw_bytes_match shows only HorVer/changed relocations at shifted offsets, same accepted -O4-scheduling-only class as everything else here. FBSet (was lbl_8029C3C8, real SDK name verbatim, `static u32 FBSet;` in pikmin2) is its guard. getTiming promoted from `static` to file-scope-global in vi.c purely as a decomp-tooling necessity (real caller VIConfigure lives in a separate split file), matching the project's established pattern for this exact class of cross-file dependency.
            Object(NonMatching, "dolphin/vi/vi_4.c"),  # VIFlush, confirmed via tww+ac-decomp; 75.4% fuzzy, algorithm/names confirmed correct, -O4 register scheduling not fully reproduced yet
            Object(Matching, "dolphin/vi/vi_3.c"),
            Object(NonMatching, "dolphin/vi/vi_6.c"),  # VIGetTvFormat, ported verbatim from pikmin2; only gap is CurrTvMode/jump-table not pinned to their real addresses yet, same as the SI files below
            Object(NonMatching, "dolphin/vi/vi_7.c"),  # __VIGetCurrentPosition, ported verbatim from pikmin2; 78.0% fuzzy (-O4 scheduling). GetCurrentDisplayPosition confirmed inlined here via disasm (not a real call in Kero's build, unlike pikmin2's own); bonus find __VIDisplayPositionToXY = 0x800DD7BC/0x21C (immediately after VIGetTvFormat), not independently implemented yet (declared extern)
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
        "lib": "dolphin/si",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/exi/EXIUart.c"),  # __OSEnableBarnacle/ProbeBarnacle: both true 100%. ProbeBarnacle confirmed static, contiguous with EXIBios.c's end (0x80100E4C) via exact-size match against the retail passthrough's fn_80100E4C; also renamed EXIAttach/EXIDetach in symbols.txt (fn_800FFF04/fn_80100010, both exact-size matches against EXIBios.c's own already-landed functions - dtk hadn't auto-renamed them since EXIBios.c is NonMatching overall). Chan/Dev/Enabled/BarnacleEnabled (previously unnamed lbl_ .sbss entries) renamed+claimed via splits.txt. Note: renaming a static-scope function in symbols.txt needed scope:global to survive dtk's own auto-rewrite of the file on the next SPLIT pass - scope:local silently reverted back to fn_ for a brand-new (not-yet-independently-confirmed-by-dtk) rename, even though scope:local works fine for already-established renames elsewhere (e.g. UnlockedHandler in this same file's neighborhood).
            Object(NonMatching, "dolphin/si/SIBios.c"),  # ported verbatim from projectPiki/pikmin2 src/Dolphin/si/SIBios.c (exact SDK build match). 100.0% fuzzy match, 22/22 functions, after fixing a fabricated SITransfer body (see kero_pikmin2_port_worklist memory) against the real source. 16 real names confirmed this pass via exact @note Size matches against pikmin2's own doc comments, several cross-checked by disasm: SIBusy/SIIsChanBusy/CompleteTransfer/SIEnablePollingInterrupt/SIRegisterPollingHandler/SIUnregisterPollingHandler/__SITransfer/SIGetStatus/SISetCommand/SITransferCommands/SIEnablePolling/SIDisablePolling/SIGetResponseRaw/SIGetResponse/AlarmHandler/SIGetTypeAsync, forming one contiguous 0x80101420-0x80102B10 block with the already-named SIInterruptHandler/SIInit/SISetXY/SITransfer/GetTypeCallback/SIGetType anchors. Remaining per-instruction diffs are just data-symbol address drift (our bss/data globals aren't pinned to retail's exact addresses yet), not logic bugs. SIClearTCInterrupt/SITransferNext/SISync/SIGetCommand/CallTypeAndStatusCallback/SIDecodeType/SIProbe/SIGetTypeString are included for source completeness but have no confirmed standalone Kero address (pikmin2's own doc comments mark them "Address: N/A" too - likely auto-inlined/unreferenced in both builds).
        ],
    },
    {
        "lib": "dolphin/si_samplingrate",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(NonMatching, "dolphin/si/SISamplingRate.c"),  # ported verbatim from projectPiki/pikmin2 src/Dolphin/si/SISamplingRate.c; SISetSamplingRate/SIRefreshSamplingRate sizes (0xE4/0x24) match Kero's already-named symbols exactly, contiguous 0x80102B10-0x80102C18 block right after SIBios.c. Only gap is XYNTSC/SamplingRate not pinned to their real addresses yet.
        ],
    },
    {
        "lib": "dolphin/db",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/db/db.c"),
        ],
    },
    {
        "lib": "dolphin/pad",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/pad/Pad_2.c"),
            Object(Matching, "dolphin/pad/Pad_3.c"),  # PADReset: true 100%, includes its own inlined DoReset (pikmin2 Address: N/A) - confirmed via m2c before writing (this project's standing rule), not hand-disasm.
            Object(NonMatching, "dolphin/pad/Pad_4.c"),  # PADInit: 333/336 bytes true match (raw_bytes_match). Fixed two real bugs: (1) CmdProbeDevice was a `(u8*)Type + 0x40` pointer-arithmetic macro re-expanded at each of the loop's 4 unrolled call sites, which stopped MWCC from caching Type's address across the loop the way retail does - now takes the Type-derived base as an explicit early-computed parameter (see the file's own macro comment); (2) `Initialized` was declared u32, producing an unsigned `cmplwi` compare where retail's real (signed) global produces `cmpwi` - now declared BOOL. Remaining gap is __ashr2i-vs-__shr2i (see PADInit's own comment - a confirmed compiler/runtime-library naming difference on an otherwise byte-identical shift expression, not a source bug). PADRead (real address 0x800DE868, size 0x300, claim expanded to include it): 98.5%, direct port of tww's real PADRead, landed while chasing the language-select screen's pad-input path - see the function's own comment for the one real Kero-specific divergence found (BarrelBits) and the remaining register-allocation-class gap.
            Object(Matching, "dolphin/pad/Pad_5.c"),  # PADSetSpec: true 100%, verbatim port confirmed via m2c (PAD_SPEC_2/3/4/5 all collapse to one default case targeting SPEC2_MakeStatus, matching pikmin2's own switch exactly - not a divergence). SPEC0_MakeStatus/SPEC1_MakeStatus/SPEC2_MakeStatus (renamed via exact-size match, 0x174/0x174/0x470) referenced by address only, not landed.
            Object(Matching, "dolphin/pad/Pad_6.c"),  # ClampStick/PADClamp/ClampRegion: landed while chasing the language-select screen's pad-input path - real names/bodies confirmed via pikmin2's own src/Dolphin/pad/Padclamp.c (exact SDK build match: ClampRegion's raw bytes byte-verified identical). ClampTrigger inlined here matching pikmin2's own `inline` declaration of it.
        ],
    },
    {
        "lib": "dolphin/mtx",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(NonMatching, "dolphin/mtx/mtx44.c"),  # C_MTXOrtho: NOT pikmin2-verbatim - real body is structurally different (confirmed via disasm: leads with a memset(m,0,0x40) clear, uses paired-single register save/restore f26-f31, real size 0x10C vs our 0x98) - functionally correct (right constants/field assignments) but a real rewrite, not a scheduling gap. Not reconstructed from disasm yet - would need a full manual rebuild of the real instruction sequence.
        ],
    },
    {
        "lib": "dolphin/gx",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/gx/GXMisc_2.c"),  # __GXPEInit, true 100%. GXTokenInterruptHandler/GXFinishInterruptHandler (0x800EC14C/0x800EC218, real names/sizes confirmed via disasm) referenced but not ported.
            Object(NonMatching, "dolphin/gx/GXTexture_2.c"),  # __GXSetTmemConfig: true 100% (pure switch of hardcoded BP register writes, no new struct fields). __GXSetSUTexRegs: true 100% (needed the reference decomp's unused `stackFiller` local for correct stack frame size - not dead code, real padding). __SetSURegs: real logic 100%, remaining gap is retail computing ONE base register (&suTs0[i]) reused via two different immediate displacements for suTs0[i]/suTs1[i], where our compile recomputes the address twice - tried a shared local pointer (36→ still 36 real diffs, closer instruction count) and raw pointer-arithmetic aliasing (worse, 37 diffs); same not-per-function-closable -O4 CSE class as __GXSetVCD/__GXFlushTextureState elsewhere, not chased further. Real address for __SetSURegs found via exact-size match against a still-unnamed fn_800EE318 (now renamed in symbols.txt). Added 9 new confirmed GXData fields (suTs0/suTs1/tref/iref/tImage0/tMode0/texmapId/tcsManEnab/tevTcEnab), all byte-identical-SDK-match offsets against pikmin2's own GXData.h.
            Object(Matching, "dolphin/gx/GXTexture.c"),  # GXInitTlutRegion + GXInitTexCacheRegion, both true 100%. GXInitTexCacheRegion's sizeEven switch has no case for GX_TEXCACHE_NONE(3) - ported verbatim (matches real Kero's own compiled fallthrough exactly), not "fixed". GXInvalidateTexAll/GXSetTexRegionCallback/GXSetTlutRegionCallback added (real addresses 0x800EE2A8/0x800EE2F0/0x800EE304, contiguous extension of this file's claim) - direct pikmin2 ports; the latter two's real return type was confirmed via disasm to be the OLD callback value, not void (GXInit.c's original extern decls were wrong, fixed alongside GXData struct gaining named texRegionCallback/tlutRegionCallback fields at 0x4C8/0x4CC).
            Object(NonMatching, "dolphin/gx/GXInit.c"),  # CORRECTED 2026-08-31 - the prior "genuinely no divergence from pikmin2" claim for GXInit was never actually checked with raw_bytes_match and was WRONG. Fresh raw_bytes_match: GXInit 412 raw diffs, __GXInitGX 457 raw diffs - NOT true 100% for either. Real logic IS 100% confirmed correct: m2c cross-check against retail disasm and a direct line-by-line comparison against pikmin2's byte-identical-SDK GXInit.c/__GXInitGX show every field write, macro expansion, call, call-order and literal argument matches verbatim (GXSetMisc's field-mapping bug already accounted for; fn_800EB828 8x call args for what positionally is GXSetTexCoordGen2 confirmed identical to pikmin2's source). The remaining gap is real but NOT source-fixable, confirmed via a custom relocation-normalized LCS disassembly diff (naive objdiff-cli/zip-based diffs are misleading here): (1) GXInit is genuinely 0x64/25 instructions LONGER in retail (0x798 vs our 0x734) from a systematic MWCC -O4 code-layout artifact - a redundant "branch-to-the-next-instruction" filler sequence emitted immediately before EVERY for-loop body in this function (5 loop sites: the tevc/teva/tref TEV loop, the suTs0/suTs1 loop, the vatA/vatB loop, and both TexCacheRegion/TlutRegion loops) that our identical source does not reproduce. (2) A harmless register-scheduling swap for how &FifoObj's address is computed. (3) __GXInitGX has the same 2 filler-branch loop sites plus ONE real codegen-STRATEGY difference for GXSetFieldMode's boolean argument (retail: cmpw/bne/li branch idiom; ours: MWCC's branchless cntlzw/subf/rlwinm idiom) - same class as the documented GXSetChanCtrl/GXSetCopyClamp boolean-idiom gaps elsewhere. (4) FIXED: GXInit.c's local statics (FifoObj, gxData, DefaultTexData, GXDefaultVATList, GXDefaultProjData, GXTexRegionAddrTable, GXResetFuncInfo) had NO .data/.bss claim in splits.txt, so dtk's retail passthrough object gave them auto address-suffixed names that our cleanly-named C statics could never match - added `.data 0x80259CE0-0x80259F1C` + `.bss 0x8026B240-0x8026B870` claims, confirmed FifoObj/GXTexRegionAddrTable/GXResetFuncInfo now resolve identically, zero regression on 9 neighboring Matching functions. Two remaining naming-only gaps confirmed NOT fixable in current scope: resetFuncRegistered's local-static MWCC mangling number (depends on the total local-static count across retail's FULL original TU, including still-unported neighbors like __GXShutdown - not reachable without porting those too), and a handful of anonymous .sdata2 float-literal-pool symbol numbers (MWCC assigns these sequentially per-TU, no source-level control). __GXInitGX's ~65 GX-API callees remain real-named-but-unimplemented dependencies (own bodies still auto-blob passthrough, only the call sequence is confirmed). GXData struct gained ~25 new confirmed fields (tevc/teva/tevKsel/suTs0/suTs1/suScis0/suScis1/tref/iref/bpMask/lpSize/cmode0/cmode1/zmode/peCtrl/cpTex/zScale/zOffset/texmapId/tcsManEnab/tevTcEnab/perfSel/TexRegions0-2/TlutRegions) - see include/dolphin/gx/GXInit.h for the full field-by-field disasm evidence.
            Object(NonMatching, "dolphin/gx/GXMisc.c"),  # __GXSetVAT through GXPokeZMode, 20 functions (GXInvalidateVtxCache renamed from fn_800EB818 this session - real SDK match, exact size 0x10), confirmed real SDK names (GXSetArray/GXInvalidateVtxCache/GXFlush byte-length exact; __GXAbort/GXSetDrawSync/GXDrawDone/GXPokeAlphaMode close). RENAMED fn_800EB828 -> GXSetTexCoordGen2 (definitively settled, not just suspected - the two registers it writes, `slot+0x1040`/`slot+0x1050`, are literally `GX_XF_REG_TEX0+id`/`GX_XF_REG_DUALTEX0+id`, the real per-texcoord-slot texgen/dual-tex-matrix control registers per pikmin2's GXEnum.h, plus the exact size/signature/call-site match already noted - see its own comment). 62.5% fuzzy - its bit-packing is a byte-verified-for-retail's-8-real-calls table reconstruction, not a re-derivation of pikmin2's real named-field (PROJTYPE/INPUTFORM/TEXGENTYPE/SRCROW) formula, so it isn't confirmed to generalize beyond those calls; worth a future pass to re-derive the real field-based formula. GXSetMisc's token 2/3 field mapping was FIXED this session (was writing inDispList/dlSaveContext, real mapping per ac-decomp's GXEnum.h is dlSaveContext/abtWaitPECopy - see GXInit.h). The function at 0x800EBAA8 (previously wrongly named "GXSetNumTevStages") was RENAMED to GXSetNumTexGens this session - the real GXSetNumTevStages is a different address, 0x800EF49C, not address-contiguous with this file, landed in its own file dolphin/gx/GXTev.c instead (see that Object() entry). GXData struct fields confirmed via Kero's own disasm named (see include/dolphin/gx/GXInit.h) - the struct is real Dolphin SDK per pikmin2's byte-identical-SDK GXData.h, and the "larger than tww's" 0x0A8-0x5A8 region flagged as unidentified in earlier sessions is now mostly filled in (landed alongside GXInit.c, see its Object() comment above). GXPokeAlphaRead/GXPokeAlphaUpdate/GXPokeBlendMode/GXPokeColorUpdate/GXPokeDstAlpha/GXPokeDither/GXPokeZMode added (real addresses 0x800EBFF8-0x800EC108, contiguous extension of this file's claim, confirmed via symbols.txt) - direct ports of pikmin2's real GXMisc.c bodies via the same __peReg[] PE-register-poke pattern GXPokeAlphaMode already used. GXSetDrawSyncCallback/GXTokenInterruptHandler/GXSetDrawDoneCallback/GXFinishInterruptHandler added (real addresses 0x800EC108-0x800EC298, contiguous extension filling the gap up to GXMisc_2.c's claim) - all 4 true 100%. Found and fixed a real bug along the way: GX_GET_PE_REG/GX_SET_PE_REG were #define'd only in GXMisc_2.c, not visible from this file - MWCC's K&R-style implicit-function-declaration fallback silently treated them as real (undefined) function calls instead of macro-expanding, producing bogus `bl GX_GET_PE_REG`/`bl GX_SET_PE_REG` relocations. Moved both macros (plus the real `extern void *__peReg;` declaration, matching GXInit.c's actual `void* __peReg = NULL;` definition) into the shared GXInit.h header; updated every existing `__peReg[N]` array-index usage in this file to `((u16 *)__peReg)[N]` since the canonical type is void* not u16* - verified byte-identical before/after for all 8 already-landed GXPoke* functions.
            Object(NonMatching, "dolphin/gx/GXTev_2.c"),  # GXSetTevColorIn/GXSetTevAlphaIn added (real addresses 0x800EEDEC/0x800EEE30, prepended - contiguous with this file's existing claim), both true 100%. GXSetTevColorOp/GXSetTevAlphaOp/GXSetTevColor/GXSetTevColorS10/GXSetTevKColor (0x800EEE74-0x800EF0B0) added too - real logic 100% correct, all hit the same __GXData-load-scheduling gap already documented below for GXSetTevKColorSel/GXSetTevKAlphaSel (retail defers the `lwz __GXData@sda21` load until after the FIFO command writes; ours loads it up front) - not re-attempted, already confirmed not simply fixable (see this file's own note about caching __GXData into a local making it worse). New types/constants added: GXColorS10 (GXInit.h), GX_BP_REG_TEVREG0LO/HI. GXSetTevSwapMode/GXSetTevSwapModeTable true 100%. GXSetTevKColorSel/GXSetTevKAlphaSel/GXSetAlphaCompare/GXSetZTexture real logic 100% but all hit the __GXData-load-scheduling gap (same class as GXClearBoundingBox/GXSetFieldMask elsewhere - now confirmed on 8 functions this session), not chased further. Contiguous cluster (0x800EF0B0-0x800EF300), direct pikmin2 ports. Own file since not contiguous with GXTev.c's GXSetNumTevStages claim.
            Object(Matching, "dolphin/gx/GXTev.c"),  # GXSetNumTevStages, true 100% - real address 0x800EF49C, size 0x28, confirmed via direct disasm (count-1 packed into genMode bits 18-21, dirtyState|=4, no XF write) matching pikmin2's real GXTev.c byte-for-byte. Own file since it isn't address-contiguous with GXMisc.c (see kero_dvd_recovery memory for the same class of split).
            Object(Matching, "dolphin/gx/GXPixel.c"),  # GXSetBlendMode/GXSetColorUpdate/GXSetAlphaUpdate/GXSetZMode/GXSetZCompLoc, all true 100% - real addresses 0x800EF80C/0x800EF860/0x800EF88C/0x800EF8B8/0x800EF8EC, confirmed via m2c/disasm matching pikmin2's real GXPixel.c exactly. GXSetColorUpdate/GXSetAlphaUpdate were referenced as fn_800EF860/fn_800EF88C in game/UIMessageUpdate.c's MaybeSetRenderOption (fixed to call these real names). Landed as GXInit.c/__GXInitGX dependencies (see that Object() entry). GXSetZCompLoc fused in from the former GXPixel_2.c once confirmed byte-contiguous with GXSetZMode (was split out under the mistaken belief it wasn't contiguous).
            Object(NonMatching, "dolphin/gx/GXPixel_3.c"),  # GXSetPixelFmt (prepended, real address 0x800EF920) real logic 100%, direct pikmin2 port - its p2f lookup table claimed at its real .data address 0x8025A338 (moved to file scope to get the real symbol name instead of MWCC's function-local-static "$N" mangling, same class of fix as GXSetTevOp's tables). 37 raw diffs remain: register-allocation swaps plus the __GXData-load-scheduling gap (now confirmed on 9 functions this session) plus one real instruction-count difference (212 our bytes vs 216 real) - not chased further. GXSetDither/GXSetDstAlpha/GXSetFieldMode true 100%; GXSetFieldMask real logic 100% but a pure register-allocation swap (6 raw byte diffs) - same not-per-function-closable -O4 class as GXSetClipMode/GXSetNumChans, see its own comment. Real addresses 0x800EF9F4-0x800EFB0C, contiguous cluster, matching pikmin2's real GXPixel.c exactly. Own file since it isn't address-contiguous with GXPixel.c/GXPixel_2.c.
            Object(NonMatching, "dolphin/gx/GXTransform.c"),  # GXSetScissor (prepended, real address 0x800EFEF4) true 100%. GXSetScissorBoxOffset real logic 100% but 14 diffs, same length - retail fuses the `/2` divide directly into the GX_SET_REG bit-insert's rotate amount (`rlwimi ...,31,...`), ours computes it as a separate srwi first; not chased further. GXSetClipMode, real address 0x800EFFAC, size 0x28, real logic 100% verbatim (confirmed via m2c/disasm). Remaining gap is __GXData load-scheduling/register-choice - CONFIRMED not source-fixable via a dedicated deep-dive session: isolated permuter target run 44,000+ iterations, ~70 hand variants tried (see file's own comment for the full list), compiler flags cross-checked against pikmin2's real cflags_runtime (no effect on this leaf function). Landed as one of GXInit.c/__GXInitGX's ~65 real-named-but-unimplemented dependencies (see that Object() entry). __GXSetMatrixIndex (real address 0x800EFFD4, size 0x84, claim expanded to swallow it) ported verbatim from pikmin2's GXTransform.c, ~80% - same __GXData-load-scheduling gap as GXSetClipMode.
            Object(Matching, "dolphin/gx/GXFifo.c"),  # 15 functions, all true 100% (5 originally-named + 10 bonus finds via exact size/call-graph match against the reference decomps). GXCPInterruptHandler (0x800EA658, immediately before this file's claimed range) confirmed same real name/size but NOT ported (structurally diverges - inlines 3 handler functions, references an address already claimed by an unrelated function under a different name).
            Object(NonMatching, "dolphin/gx/GXGeometry_2.c"),  # __GXSetDirtyState: ported verbatim from pikmin2, callees confirmed via disasm to match exactly - including __GXUpdateBPMask, a real no-op in this retail build already landed as Nop_800EED08 (its call slot's target confirmed via disasm, not a naming coincidence).
            Object(NonMatching, "dolphin/gx/GXGeometry.c"),  # GXBegin/__GXSendFlushPrim added (real addresses 0x800EC38C/0x800EC45C, prepended - contiguous with this file's existing claim). GXBegin true 100% - needed a `static` local duplicate of __GXSetDirtyState's full body (also independently landed as its own real function in GXGeometry_2.c) since retail's GXBegin inlines it whole via -inline auto (same-TU only), matching pikmin2's own real source layout where __GXSetDirtyState is defined directly in GXGeometry.c. __GXSendFlushPrim: real logic 100% correct, remaining gap is a pure register-allocation difference (retail reuses vNum's register to compute `sz`, forcing a reload for the later GX_WRITE_U16; our compile keeps vNum cached instead) - tried hoisting vNum into an explicit local, no change, not chased further. GXSetLineWidth/GXSetPointSize/GXEnableTexOffsets (real addresses 0x800EC4E4/0x800EC524/0x800EC564) + GXSetCullMode/GXSetCoPlanar (0x800EC5AC/0x800EC5F0), all true 100%. __GXSetGenMode (7/9 instructions match) - same real -O4 __GXData-load-scheduling gap as GXBump.c's __GXFlushTextureState (identical shape: FIFO cmd write, then a genMode/bpMask read, then bpSentNot write), not chased further.
            Object(NonMatching, "dolphin/gx/GXBump_2.c"),  # GXSetTevIndirect/GXSetIndTexMtx/GXSetIndTexOrder added (real addresses 0x800EE888-0x800EEC9C, prepended - contiguous with this file's existing claim). Direct ports of pikmin2's real bodies, real logic 100% correct (every bitfield/switch-case confirmed via disasm) - all hit the same __GXData-load-scheduling gap already documented in GXTev_2.c/GXBump.c (retail defers the `lwz __GXData@sda21` load relative to the FIFO command writes differently than our compile) - not re-attempted, already confirmed not simply fixable elsewhere in this project. GXSetNumIndStages, real address 0x800EEC9C, direct pikmin2 port, true 100%.
            Object(NonMatching, "dolphin/gx/GXBump.c"),  # __GXSetIndirectMask true 100%. __GXFlushTextureState (7/9 instructions match) has a real -O4 scheduling difference for when it loads __GXData relative to the FIFO command byte write - tried both a local-pointer cache and inline access, neither reproduces retail's exact interleaving; not chased further. GXSetTevOp appended (contiguous, real address 0x800EED60, direct pikmin2 port incl. its 4 static TEVCOpTable/TEVAOpTable rodata arrays claimed at their real .data address 0x8025A2C0): real logic 100%, 2 remaining diffs are a relocation-encoding-only quirk for the one table at its section's offset 0 (anonymous section symbol vs named local symbol, same resolved address) - see file comment.
            Object(NonMatching, "dolphin/gx/GXAttr.c"),  # GXSetVtxDesc (prepended, real address 0x800EAD90, size 0x26C) true 100%. GXSetVtxAttrFmt/SETVAT (appended, real address 0x800EB214, size 0x25C, extending this file's claim up to GXSetVtxAttrFmtv's start) true 100% - needed `static inline` (not just `static`) on SETVAT to get MWCC to actually fold it into GXSetVtxAttrFmt (matching pikmin2's own `static inline` declaration and retail's real inlined size), plain `static` left it as a real, unwanted `bl SETVAT` call. Many new GX_VA_*/GX_CP_VAT_GRP*/GX_DIRTY_VCD/GX_DIRTY_VAT/GX_NRM_NBT3/GX_NONE constants added locally to this file. GXClearVtxDesc (appended, real address 0x800EB1DC, contiguous with __GXCalculateVLim), true 100%. __GXSetVCD (+ __GXXfVtxSpecs, N/A/inlined per reference decomp): real logic 100%, ported verbatim as two functions matching pikmin2's source exactly. Remaining gap is __GXData pointer-reload scheduling around the volatile GXWGFifo writes - retail reloads the global pointer exactly twice at specific points that neither a shared local pointer (over-merges, 184b vs retail's 188b) nor direct global access everywhere (under-merges, 200b) reproduces; same not-per-function-closable -O4 CSE class as __GXFlushTextureState/__GXSetGenMode (see kero_sweep_cleanup_passes), not chased further. __GXCalculateVLim: real logic 100% (69/73 instructions), remaining gap is 3 function-local static tables (tbl1/tbl2/tbl3) landing at a different .sdata position than retail's real ones - same not-per-function-closable class as string-pool-position gaps (see kero_sweep_cleanup_passes rule 14/17), not a real logic bug.
        ],
    },
    {
        "lib": "game",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(NonMatching, "main.c"),  # main() is 100% (string-pool only); PollForResetOrDiscError 90.02%, remaining gap is compiler instruction-scheduling/register-reuse choices, not logic. (This file's .sbss triggers the benign "Alignment expected 8" SPLIT warning at g_resetInProgress - see file-top note.)
            Object(Matching, "game/MtxTranspose44.c"),  # fn_801401E0 (real address 0x801401E0, size 0x64) - TRUE 100%, byte-identical (25/25 instructions) on first attempt. A 4x4 paired-single transpose (ps_merge00/ps_merge11 2x2-block-transpose idiom), real Gekko SIMD m2c can't decode, hand-transcribed directly from disasm. Called from game/DrawEngineFlush.c - also fixed a real stack-buffer-overflow bug there while landing this (3 call sites declared `Mtx viewMtx`/`loopMtx` locals, 0x30 bytes, but this function writes a full 0x40-byte Mtx44 - widened to Mtx44).
            Object(Matching, "game/Vec3NormalizeH.c"),  # fn_80140E6C (real address 0x80140E6C, size 0x74) - TRUE 100% match, 29/29 instructions byte-identical. A homogeneous (x,y,z,implicit-w=1) fast-inverse-sqrt vector scale (ps_rsqrte + one Newton-Raphson step), real Gekko paired-single SIMD m2c can't decode, hand-transcribed directly from disasm including its 2-way branch (a beq for the ps_rsqrte skip path, a bnelr early-return). Called from game/DrawItemListSetup.c right after fn_801404E0. Each of the 3 sda21-relative float constants used after a branch point needed its own scoped {}-block + separate asm{} island - a single flat asm block with all 4 pointer locals declared up front caused MWCC to hoist the later two constants' address materialization across the branches into the wrong registers (matched retail exactly once split; see kero_ps_math_asm_blocks memory).
            Object(Matching, "game/MtxRowConcat.c"),  # fn_801402A8 (real address 0x801402A8, size 0xE4) - TRUE 100%, byte-identical (57/57 instructions, verified via raw_bytes_match) on first attempt. A 4x4 row*matrix multiply-accumulate, real Gekko paired-single asm (m2c can't decode it) hand-transcribed directly from disasm, matching this project's existing dolphin/gx/GXTransform.c asm-block idiom (register f32 ps_N locals, MWCC's own allocator picked f10/f11 exactly matching retail). NOT the SDK's own PSMTXConcat (checked against pikmin2's reference src/Dolphin/mtx/mtx.c - different instruction scheduling and matrix size, 4x4/0x40 bytes here vs the SDK's 3x4/0x30). Called from game/DrawEngineFlush.c and game/DrawItemListSetup.c.
            Object(Matching, "game/Mtx44Identity.c"),  # Mtx44Identity (was fn_80140570): TRUE 100%, 13/13 instructions - writes a 4x4 identity matrix, real paired-single asm hand-transcribed from disasm. NOT the SDK's own PSMTXIdentity (checked pikmin2's mtx.c - 3x4, different pattern). Called from game/AllocTask.c and 4 functions in game/sweep/sweep_80141FA0.c (a real 1-arg call at every site - all 5 confirmed unregressed after fixing their stale K&R fn_80140570() declarations).
            Object(NonMatching, "game/SinCosPoly.c"),  # SinCosPoly (was fn_801408F4) - a combined sin+cos polynomial approximation with a quantized-rounding range reduction and quadrant table lookup, real paired-single asm hand-transcribed from disasm. raw_bytes_match 5/49 - one isolated register-choice tie-break at function entry, everything else byte-identical.
            Object(NonMatching, "game/DrawItemListSetup.c"),  # fn_80130930 (real address 0x80130930, size 0xB5C) - a per-frame "configure the active draw-item list's render/channel/slot state" pass, called from game/DrawEngineFlush.c's fn_8013069C whenever the active draw target changes (real arg0 == &lbl_8029A810 at every call site, confirmed via raw disasm at the call site, kept as a real parameter since m2c's own arg0-> dereferences throughout suggest retail parameterized it). First attempt: a deliberately literal, variable-for-variable port of the m2c decompile (not yet diffed against retail) - see this file's own top comment for why (an earlier renamed/restructured attempt introduced 2 real pointer-arithmetic bugs, caught before landing). Also lands fn_8013148C (real address 0x8013148C, size 0x4B4) - the per-item texture-object/texGen setup fn_80130930 calls per draw item; its own reflection-color computation (a real Gekko paired-single/ps_* vector-math block m2c can't decode) is deliberately left as one opaque extern (fn_801317B4) rather than a fabricated formula. Claim extended to 0x80131940 (game/MessageChannelParams.c's start) to cover both functions. raw_bytes_match on landing: fn_80130930 26.4%, fn_8013148C 15.7%. UPDATED same session: hand-transcribed the real Gekko paired-single (ps_*) reflection-color math as 2 native asm functions (ComputeReflectionGate/ComputeReflectionVectors, matching this project's existing dolphin/gx/GXTransform.c asm-block idiom) instead of leaving it as an opaque extern - fn_8013148C rose to 22.4%. UPDATED again: fn_8013148C's stack-frame-strategy gap is now understood - needed `__attribute__((aligned(16)))` on its `color[16]` local (matches retail's dynamic-realignment prologue) plus retail's inline `stmw` register save (now the cflags_base default project-wide); also fixed a real bug where a texture-cache-pointer read used the `base` parameter instead of `lbl_8029A810` directly (retail's own relocation confirms the global is read directly there). fn_8013148C improved to 244/319 raw diffs (structurally much closer - prologue strategy now matches exactly); remaining gap is retail needing one fewer callee-saved register to hold `itemIndex` across a call, not yet found. fn_80130930 itself (700/727 raw diffs, unchanged net after the fix below - the register-allocation gap dominates) has its own similar "one extra register" gap (retail's stmw starts at r15, ours at r16) not yet investigated - same class of issue as fn_8013148C's, likely another direct-global-access opportunity, but not chased down this pass. fn_801405A4's real argument register usage remains the one unconfirmed detail (called with no explicit r3/r4 setup at its one real call site). UPDATED 2026-09-02: fixed the same +0x1040 u8-vs-s32 bug found via game/DrawEngineFlush.c's fn_8013069C (real field is u8, was written via `stw`) - a genuine bug fix, though it didn't move this function's own diff count since the register-allocation gap is the dominant residual.
            Object(NonMatching, "game/DrawEngineFlush.c"),  # MaybeFlushChannelState (real address 0x8012F734, size 0xD58) - the real "apply every pending GX state" pass, found while tracing what reads MaybeSetRenderOption's pendingRenderFlags (see game/UIMessageUpdate.c). Confirms real GX semantics for ~20 RenderState fields and the per-channel record layout (game/MessageChannelParams.c). First attempt via m2c + hand-disasm (the matrix-build section's real args, cross-checked against raw disasm since m2c badly misattributed several locals as parameters, plus 3 real function-signature bugs caught by the compiler itself: GXSetViewportJitter/GXSetNumTexGens/GXSetTevIndirect all needed extra args m2c dropped as dead-register K&R guesses), not yet diffed against retail - raw_bytes_match on first landing: MaybeFlushChannelState 32.1%, MaybeResetTevStage 74.2%, MaybeSetTevStageParam 24.6%, fn_8012F710 20.0%, fn_801305D8 50.0%, fn_80130614 22.0%, fn_8013069C 80.5%. UPDATED same session: modeled the TEV-stage (+0x6F4, TevStageRecord/TevIndirectRecord), vertex-descriptor (+0x50C, VtxDescRecord/VtxAttrRecord), TexCoordGen (+0xB14, TexCoordGenRecord), indirect-tex-order (+0x1140, IndTexOrderRecord), and TevSwapModeTable (+0x1150, TevSwapModeRecord) sub-tables as real named struct types instead of raw offset casts - confirms every field's real GX parameter role. Minor raw_bytes_match register-scheduling drift on MaybeResetTevStage/MaybeSetTevStageParam (74.2%->48.4%, 24.6%->21.3%) from the struct-typed access shape, accepted since this file isn't byte-matched yet anyway. Remaining raw-offset-only regions: GXSetZTexture's 3 fields (+0x6ED) and the camera/transform struct fn_801402A8/fn_801401E0/fn_8014257C read from (+0x40/+0x80, all 3 helpers still fully unidentified). Also lands MaybeResetTevStage/MaybeSetTevStageParam (its 2 direct setters, both already called from 7 other landed files) and 4 still-unnamed neighbors (fn_8012F710/fn_801305D8/fn_80130614/fn_8013069C) needed to claim the full contiguous 0x8012F710-0x801307D0 range. See kero_maybeflushchannelstate memory for the full field-by-field breakdown. UPDATED 2026-09-02: fn_8013069C is now TRUE 100% (raw_bytes_match) - its only diff was a real bug, writing RenderState's +0x1040 field (confirmed u8, an indirect-stage bitmask) via `stw` instead of retail's `stb`; same fix applied to game/DrawItemListSetup.c's fn_80130930 at the same offset.
            Object(NonMatching, "game/CheckRenderSlotState.c"),  # MaybeCheckRenderSlotState (was fn_800B09FC): 91.67% - see its own doc comment for the residual extsb gap.
            Object(NonMatching, "game/DiscErrorMessage.c"),  # MaybeShowDiscErrorMessage (was fn_800AE5B4): real logic confirmed via disasm to be near-identical to PollForResetOrDiscError's own inlined disc-error-message drawing block (same -1 sentinel reload of g_maybeDvdDriverState[1], same DVD_STATE_*->msgType mapping, same 5-line draw loop against g_sysMessageStringTable) but a genuinely separate, real standalone function - own file since non-contiguous with main.c's own claimed range (see kero_dvd_recovery memory for the cyclic-link-order reason a non-contiguous same-name Object() claim isn't used here). UPDATED: found and fixed a real bug (a missing `g_frameStartRetraceCount = g_retraceCount;` statement present in PollForResetOrDiscError's own copy of this block), dropping raw_bytes_match from 119 to 91 diffs. Remaining gap is a genuine interprocedural dead-argument-elimination optimization (retail never materializes a fresh argument for its 5 `bl MaybeGetLanguage` calls, since MaybeGetLanguage ignores its parameter and retail's original single-TU compilation could prove that dead - this project's per-function-file split can't reproduce that without merging translation units) - see file's own comment. Permuter run ~23k iterations, never beat baseline, confirming this isn't a plain register tie.
            Object(Matching, "game/GetConfigField0x44.c"),  # MaybeGetConfigField0x44 (was fn_800AE754): true 100% - pure getter (no argument used) for lbl_802689C0's own +0x44 field. Part of a small cluster of getters into the same struct (see siblings GetConfigField0x30.c/0x38.c/0x64.c).
            Object(Matching, "game/GetConfigField0x30.c"),  # MaybeGetConfigField0x30 (was fn_800AF1C4): same shape, offset +0x30.
            Object(Matching, "game/GetConfigField0x38.c"),  # MaybeGetConfigField0x38 (was fn_800AFC08): same shape, offset +0x38.
            Object(Matching, "game/GetConfigField0x64.c"),  # MaybeGetConfigField0x64 (was fn_800AFC40): same shape, offset +0x64.
            Object(NonMatching, "game/StreamBuffer.c"),  # ServiceStreamBuffer 86.2%: real calls to fn_800D84E0/fn_800D85D0 skip r6 (args land in r3,r4,r5,r7[,r8]) for a reason not resolved - likely an unmodeled 4th param, not our bug
            Object(NonMatching, "game/GameBoot.c"),  # MaybeRunBootSequence (was fn_800059C0): the game's real boot/loading state machine, called once from MainLoop before its own per-frame loop. Real logic 100% derived via m2c (zero decompilation errors after upstreaming the fcmpo/cror symbolic-mnemonic fix, matt-kempster/m2c#361) plus direct disasm for the two ambiguous out-param call sites (MaybeDrawBootSplashBackground - was fn_800237E8, now landed, see game/DrawBootSplashBackground.c; and MaybeDrawLanguageSelectMenu - was fn_80023504, now landed, see game/LanguageSelectMenuDraw.c). raw_bytes_match 71/1084 raw diffs (correct size, down from an initial 206/1092) after fixing several real bugs (see the function's own doc comment: fn_80023928/FlushTextRingSegment1/FlushTextRingSegment2 zero-arg call sites, a swapped MaybeSetTextTarget argument order, lbl_8029C048 vs lbl_8029C068 global conflation, the +0xD s8 sentinel, and a missing (s32) cast before elapsedSeconds' (f32) cast). Remaining gap is a thoroughly-chased register-allocation/scheduling residual (permuter-verified across ~28k iterations, never near 0) - see the function's own doc comment for the full 4-part breakdown (a register-number rotation within the correct r25-r31 set, a g_resetInProgress/g_resetHandled store-vs-reload scheduling tie, one lbzu-vs-lbz opcode choice, and the same anonymous-vs-named magic-constant class of gap already documented in game/FloatSplitUtil.c).
            Object(NonMatching, "game/LanguageSelectMenuDraw.c"),  # MaybeDrawLanguageSelectMenu (was fn_80023504): the real GX draw routine for the boot sequence's 2-way highlight-toggle menu widget, found while chasing the language-select screen's graphics logic. Named by analogy to the immediately-preceding, similarly-shaped MaybeDrawSoundOptionsMenu (real address 0x80022DEC, not yet landed itself). fn_8013069C and the exact g_hubTransitionHandlers/lbl_8029A810 sub-layouts are reconstructed from m2c's inference, not independently disasm-confirmed - see this file's own top comment. MaybeDrawFullscreenGradientQuad/MaybeBindTextRenderState (its former fn_80099D54/fn_8009A8D8 sub-calls) are now independently landed - see game/DrawGradientQuad.c and game/BindTextRenderState.c. UPDATED 2026-09-02: fn_8013069C was mis-declared as a 2-arg extern (`void*, void*`) with arity flagged unconfirmed - disasm of both the real callee (single-arg) and both real call sites (2nd register is dead noise, never a real arg) confirmed it's 1-arg; fixed signature and both call sites. raw_bytes_match improved 182->177 diffs.
            Object(NonMatching, "game/MainLoop.c"),  # MainLoop: the game's real per-frame loop (called once from main() after GameInit). Real logic 100% derived via m2c (zero decompilation errors) - drives the top-level game-state dispatch table (see include/game/GameState.h's own comment for the g_gameStates/g_gameStateIndex/g_gameStateFlags/g_nextGameStateIndex/g_prevGameStateIndex discovery). Now diffed against retail: raw_bytes_match improved from 1292 to 1276 bytes (retail is 1084) via 2 confirmed real bugs - (1) `loopCount` was computed as an independent `accumTicks / 480`, which m2c mis-derived as a second, separately-strength-reduced division; retail actually reuses the already-computed `avgTicks` (`loopCount = avgTicks / 8`, since 480 = 60*8), eliminating a whole second signed-division sequence and matching retail's `rlwinm`/shift exactly; (2) `lbl_8029C07E` was mistyped `u8`, so its truthiness check compiled to `cmplwi` instead of retail's `extsb.` (sign-extend-and-test) - fixed to `s8`, now byte-identical at that site. 2 residual gaps remain, both root-caused but NOT reproducible from any C source tried (many variants tested directly against mwcceppc GC/2.7): (a) the boot-time `g_gameStates[0].init(...)` call - retail computes the callee address via genuine runtime index arithmetic (`mulli r0,r6,0xc` + `lwzx`) even though the index register holds a compile-time-provable constant 0 at that point; every source shape tried (array-subscript, raw pointer-arithmetic-and-cast per kero_indexed_load_store_plateau, an extracted static helper to test shallow-inlining, s16 vs s32 index typing) has MWCC fold `0 * sizeof(GameStateEntry)` straight to an immediate-offset `lwzu` - a hard limit of this compiler's constant folder in isolation, not something achieved yet; (b) `avgTicks = accumTicks / 60` - retail emits a literal `divwu` hardware divide, ours always gets the standard constant-division-by-multiply strength reduction (`mulhwu`+shift) under `-O4,p`; confirmed via direct mwcceppc experiments that plain `-O4` (no `,p`) DOES emit `divwu` but ALSO drops the loop-unrolling retail clearly has in the same block - no flag combination found reproduces both together. A separate minor register-choice tie-break (r3-vs-r0 as the zero-source register, `lbl_8029C07E=0;`/`elapsed=1;` store order) remains too. UpdatePadSystem now landed (see game/GameSystem_2.c); fn_800CBC44/fn_800AE5B4/fn_8014126C/lbl_8029C06C's role still unconfirmed.
            Object(Matching, "game/GameSystem.c"),
            Object(NonMatching, "game/GameSystem_2.c"),  # InitPadSystem/UpdatePadSystem: both true 100%. UpdatePadSlot: 98.3%, remaining gap is a -O4 register-preference tail (kero_mwcc_typedef_register_alloc memory class). Combines raw PADStatus into the richer PadSlot state used throughout the game (button-repeat, synthesized D-pad-from-stick bits, connect/disconnect tracking) - landed while chasing the language-select screen's pad-input path (see include/game/GameSystem.h).
            Object(Matching, "game/GetIndexedElementPtr.c"),  # MaybeGetIndexedElementPtr (was fn_8012F520): true 100% - generic bounds-checked "indexed array" accessor (stride at +0, count at +8, base ptr at +0x14), 34 bl callers scattered across many unrelated address ranges, a shared utility not tied to one subsystem. Merged with its address-contiguous neighbor MaybeFreeIndexedElementArray (was fn_8012F548, formerly game/FreeIndexedElementArray.c): true 100% - destructor counterpart to MaybeGetIndexedElementPtr, frees the base ptr (+0x14) then the struct itself. 26 bl callers scattered widely, same shared utility.
            Object(NonMatching, "game/GameHeapAlloc.c"),  # GameHeapAlloc: real address 0x80128028, size 0x10C. First-fit free-list allocator confirmed via disasm, not guessed - see include/game/GameHeap.h and this file's own comment. Not yet independently landed to true 100%.
            Object(Matching, "game/GameHeap.c"),  # InitGameHeap: TRUE 100% (raw_bytes_match: IDENTICAL). Reserves a chunk of the OS memory arena (at most 24MB) for a custom free-list heap, moves OSArenaLo past it, and initializes the heap struct's sentinel/first-free-block circular list plus calls the real OSInitMutex on a shared OSMutex (g_gameHeapMutex, 0x80297590, also used by GameHeapAlloc - not independently landed). Game code, GameHeapBlock/GameHeap struct layouts confirmed via disasm of both this function and GameHeapAlloc's field accesses - not guessed, including a real firstFreeBlock pointer field at offset 0xC initially missed as padding. The last gap (one cmpw-vs-cmplw signed/unsigned compare-choice instruction) resisted 6 different C-level cast/comparison rewrites - closed via the isolated permuter (tools/permuter_work/InitGameHeap), which found that declaring `size` as `s32` instead of `u32` (despite always holding a non-negative value) is what flips MWCC's instruction choice - confirmed empirically, not derivable from first principles.
            Object(Matching, "game/GameInit.c"),  # FIXED - true 100%. Identified fn_800E3650 as real CARDInit (structural match against pikmin2's real CARDInit: diskID guard, OSRegisterVersion, DSPInit+OSInitAlarm, for(channel<2) loop calling OSInitThreadQueue+OSCreateAlarm per card slot, __CARDSetDiskID, OSRegisterResetFunction - renamed in symbols.txt). fn_800ECD68 was already GXSetCopyClear (landed earlier this session) - GameInit.c's stale extern just hadn't been updated. The real blocker was the OTHER extern: `lbl_802A3DB8` was a WRONG address from a guessed _SDA2_BASE_ - the real target (confirmed via dtk's own relocation data, not hand math) is 0x8029FDB8. fn_8012EE24/fn_8012822C/fn_80134584 confirmed as real GAME code (sit right next to named game functions like SetDvdStreamStatusCallback/ClearPadSlotFlags/MaybeSetTextTarget), not SDK - left as fn_ placeholders.
            Object(NonMatching, "game/Message.c"),  # DrawTextLine/DrawTextLineById near-100% (cosmetic anon-const/crclr only); MaybeDrawGlyphQuads (raw GX glyph-quad emission) close but real structural gap remains; FlushTextRingSegment1/2 register-alloc-only gap in an external callee's ABI
            Object(Matching, "game/MessageTextureCache.c"),  # BindTextTexture: TRUE 100%, 88/88 instructions. Texture-ID cache with a negative-ID "unbind" path resetting 11 slot options via MaybeSetSlotOption plus 2 flag bytes; calls GetMessageTexCacheSlot (landed, TRUE 100%) and fn_80130930 (already landed for real in game/DrawItemListSetup.c under this same address/name). The last 2/88 diffs (long believed an un-chaseable -O4 register-scheduling residual, permuter-investigated at length) turned out to be a real missing-argument bug: the call to fn_80130930 was missing its real 2nd argument entirely (the just-computed GetMessageTexCacheSlot result, still live in r4 at the call site) - fixing it closed the gap completely.
            Object(Matching, "game/MessageChannelParams.c"),  # MaybeSetChannelParams: true 100%. Real signature confirmed via disasm as genuine MWCC varargs (calls the real __va_arg runtime, va_list's initial gpr=2 matches the 2 named params) - see its own file comment for the derived per-channel record layout (13-byte stride array at lbl_8029A810+0x4D8, 5 packed bytes at 0-4 then 2 unaligned u32 words at 5/9, zero padding) and dirty-bitmask word (+0x6B0).
            Object(Matching, "game/TevStageSetters.c"),  # 10 real GX-mirroring TevStageRecord/TexCoordGenRecord setters (SetTexCoordGenCount/Value, DisableTexCoordGen, SetTevSwapMode, SetTevOrderChannel, SetTevOrder/AlphaIn/AlphaOp/ColorIn/ColorOp - was fn_801324AC/fn_801324D4/fn_80132510/fn_8013257C/fn_801325D4/fn_8013261C/fn_80132684/fn_801326FC/fn_80132798/fn_80132810), each mirroring a real GX SDK call's own argument shape exactly (SetTevOrderChannel is a single-field fast path, not a distinct GX API). TRUE 100% on all 10, confirmed via raw_bytes_match. Called from game/DrawGradientQuad.c, game/TevSlotPresets.c, and game/SetTexturedBlendState.c (all callers confirmed unregressed).
            Object(NonMatching, "game/MaybeSetSlotOption.c"),  # A generic "configure one TEV stage's slot option" dispatcher, real jump table (confirmed via disasm) on `code` (0-0x1E). First attempt via hand disasm (m2c can't decode the missing jump table data) - see the file's own top comment for the full case-by-case field breakdown and the terminator/pad0A dual-use discovery. Not yet diffed against retail.
            Object(Matching, "game/TevStagePresets.c"),  # MaybeApplyTevColorPreset/MaybeApplyTevAlphaPreset (were fn_8013312C/fn_80133018) - a matched pair of canned TevStageRecord preset installers, both called only from the still-unclaimed MaybeSetSlotOption (0x801328AC-0x80133018, sits in the gap right before this file's own claim - see game/sweep's undecompiled-cluster notes). TRUE 100% on both, confirmed via raw_bytes_match. Needed 2 real fixes past m2c's own naive translation: the 0/1->0xA/0xB and zero-substitution remaps must stay literal `switch`/`if` statements (matching retail's real branch chain) rather than ternaries - equivalent-looking C compiles to entirely different code under MWCC here; and the "is this table byte 0 or 1 (color) / 0 (alpha)" scratch local must be a plain s32, not a byte-sized type, or MWCC emits an extra extsb. No real callers landed yet to independently cross-check argument order against.
            Object(NonMatching, "game/SetChannelMtx.c"),  # SetChannelMtx (was MaybeSetChannelState) - the real setter behind dirtyChannelMask; its "colorPtr" param is actually a full Mtx44, confirming several MaybeFlushChannelState fields' real roles (position/normal/texture-matrix slot table). Called from game/UIMessageUpdate.c and game/DrawItemListSetup.c. raw_bytes_match improved 124/140 -> 96/140 (~31%) after 2 real fixes: replaced a memcpy() call (retail is a leaf function with no real calls at all) with a fully-unrolled manual word copy, and reduced local variable count to match retail's register reuse. Remaining gap is a register-choice tie-break; permuter ran to completion without reaching 0 (best score 3310, and that candidate contained a real semantic bug - see kero_tevstage_setters memory), plateau accepted. Also lands SetChannelMtxMirrored (was fn_80132090, real address 0x80132090, size 0x200, immediately before SetChannelMtx - claim extended to cover it) - SetChannelMtx's own dispatch/copy logic verbatim plus a caller-controlled mirror-reflection flag on the chan==0 case; every real call site passes chan=0. raw_bytes_match 80/140 (~43%), same register-scheduling plateau as SetChannelMtx. UPDATED 2026-09-02: cross-checked against include/game/UIMessageUpdate.h's newly-confirmed RenderState fields (wideScreen/mirrorReflection at +0x1A6/+0x1A7) - no behavior change, rebuilt+spot-checked, same plateau.
            Object(Matching, "game/SetMessageChannelField0x116C.c"),  # MaybeSetMessageChannelField0x116C (was fn_8013248C): true 100% - setter for lbl_8029A810's own +0x116C field, the shared message/UI GX-state blob.
            Object(Matching, "game/SetMessageChannelField0x1168.c"),  # MaybeSetMessageChannelField0x1168 (was fn_8013249C): same shape, offset +0x1168.
            Object(Matching, "game/SetTevSwapModeTable.c"),  # SetTevSwapModeTable (was fn_8013331C, real address 0x8013331C, size 0x70) - matches GXSetTevSwapModeTable(index, red, green, blue, alpha)'s own argument shape exactly, sets one TevSwapModeRecord (game/DrawEngineFlush.c's own struct, +0x1150 stride 4) and dirties pendingRenderFlags bit 0x4000000<<index only when changed. TRUE 100%, confirmed via raw_bytes_match. Called from game/TevSlotPresets.c.
            Object(NonMatching, "game/SetWindingFlipped.c"),  # SetWindingFlipped (was fn_8013338C, real address 0x8013338C, size 0x80) - sets the already-named windingFlipped field (game/UIMessageUpdate.c's own RenderState comment, +0x1164) and re-triggers MaybeSetRenderOption(0x16, cullModeValue) only when it actually changes. raw_bytes_match 6/32 (~81%) - logic/field-offsets 100% confirmed; gap is a missing bounds-check instruction in retail's compare-chain, several structural variants tried, not closed. No real callers landed yet (still inside unclaimed passthrough blobs).
            Object(Matching, "game/ResolveRelOffsetEntry.c"),  # ResolveRelOffsetEntry (was fn_80135074): TRUE 100%, 5/5 instructions - a relative-offset-table entry resolver (base->table[index]+base). Called from 10 real sites across game/ActorSpawnQueue.c/ActorSpawnQueueB.c and 8 already-Matching sweep_* files (deliberately kept s32 params to avoid regressing them) - all 10 confirmed unregressed via diff_symbol.
            Object(Matching, "game/AllocCounted1068ByteArray.c"),  # MaybeAllocCounted1068ByteArray (was fn_80135184): true 100% - same r30/r31 register tie-break as MaybeAllocCountedArray, fixed the same way (static-inline GameHeapAlloc wrapper) - allocates+zeroes a count*0x42C+0x530-byte block, stores count (s16) at offset 0x52E. 1 bl caller found, not yet identified.
            Object(Matching, "game/ClearBitFlagInRecordArray1.c"),  # MaybeClearBitFlagInRecordArray1 (was fn_801351E8): true 100% - clears bit list[-1]&7 of byte list[-1]>>3 in dest->bitFieldArray (new confirmed ActorEventRecord field), stores the result into dest->result. Batch-mined from g_actorInitValueHandlers.
            Object(NonMatching, "game/RenderEngine.c"),  # RenderEngine_init (was placeholder "InitVideo", real address 0x80134584): real confirmed name/filename - an OSPanic call inside embeds "render.c"/"RenderEngine_init: invalid TV format\n" verbatim. One-shot GX/VI video init (guarded by g_videoInitialized): allocates the GP FIFO + double-buffered framebuffers via GameHeapAlloc, selects a real render-mode table (GXNtsc480IntDf/GXPal528IntDf+efbHeight override/GXMpal480IntDf) by VIGetTvFormat(), adjusts for overscan, and runs the standard GX viewport/scissor/disp-copy setup. Real logic confirmed via m2c plus direct disasm fixing 2 m2c call-arg miscounts (VIGetTvFormat takes 0 args per the already-documented GXInit.c bug; GXSetViewport's real 6-float signature, not the 11 args m2c inferred from leftover live registers). Also lands MaybeGetViewportRect/MaybeSetViewportRect (fn_801344C0/fn_801344FC), 2 small viewport-rect accessor helpers sharing the same struct. fn_800DC7A0 is now identified as the real VIConfigure (see dolphin/vi/vi_5.c's own comment) and called by name here. UPDATED: the 3-field "copy-clear-color validation" block is now resolved as game/UIMessageUpdate.c's own RenderState.clearMode/clearColor/clearZValue (confirmed via direct offset arithmetic against that struct), resetting them to black/far-Z defaults if not already there. First attempt, not yet diffed against retail. UPDATED 2026-09-02: RenderEngine_init and MaybeGetViewportRect/MaybeSetViewportRect now take a real `RenderState*` for the confirmed region instead of raw offset casts - pure rename, rebuilt+spot-checked with no regression on any already-Matching function elsewhere.
            Object(NonMatching, "game/UIMessageUpdate.c"),  # UPDATED: named 6 more RenderState fields via direct GX-argument-shape matching (efbHeight/xfbHeight - GXGetYScaleFactor's own 2 params; curXfb/xfbList[4]/xfbCount/xfbIndex - the XFB cycling table MaybeSwapFrameBuffer walks, xfbList[] extracted from what was previously misclassified padding; texCopyBox - the BoxDims* gating MaybeUpdateTextDisplay's partial-copy path; clearMode - packed byte feeding GXCopyTex/GXCopyDisp's own "clear" GXBool arg + RenderOptionCode 0xE) and all 4 BoxDims fields (width/height/format/texturePtr, matching GXSetTexCopySrc/GXSetTexCopyDst's own argument shapes exactly). Pure renames, no behavior change - confirmed via ninja rebuild + no regression on the 12 already-Matching functions elsewhere in the project. MaybeSetTextTarget 100%; MaybeRestoreRenderState/MaybeUpdateTextDisplay size-exact; MaybeResetTextWindows/MaybeSetTextRenderState (RENAMED from MaybeDrawMessageBoxBackground - real body issues zero GX draw calls, it's pure channel/render-option/projection-matrix setup called right before the real per-line drawing in main.c)/MaybeSwapFrameBuffer (RENAMED from MaybeAdvanceMessageBoxFrame - real body is a generic per-frame VISetNextFrameBuffer+vsync-wait, not message-box specific; fn_800DD48C confirmed as the real VISetNextFrameBuffer via exact 0x6C-byte pikmin2 size match) structurally correct (big shared MessageBoxState struct, several offsets modeled via raw pointer casts) but not byte-tuned. MaybeSetRenderOption: UPDATED 2026-09-01 - rewrote the whole dispatch as an explicit if/else-if chain that mirrors retail's real cmpwi/beq/bge branch tree pivot-for-pivot (was previously a switch MWCC compiled as a jump table for the dense case clusters); also fixed a real, pre-existing struct-offset bug (RenderState.unk1A4 was u32 instead of u8, causing a systemic 3-byte field-offset drift through the entire back half of the struct) and populated most of RenderState's fields (viewport/TEV-color/TEV-KColor/cull-mode/clear-color fields, a real RenderOptionCode enum for arg0 - see include/game/UIMessageUpdate.h). Every field offset and branch pivot now matches retail exactly (verified instruction-by-instruction via elfutil.diff_symbol/raw_bytes_match, not just objdiff-cli's match_percent - that number is misleadingly 0.0% here due to a known LCS-alignment blind spot). One real gap remains: retail's prologue uses r5 as the scratch register for materializing the lbl_8029A810 base pointer (leaving r4/arg1 untouched, later spilled to its own stack slot and reloaded post-call as needed); our compile uses r4 instead, forcing an extra `mr r30,r4` + r29 save that shifts every subsequent branch target address, cascading into 770/798 raw_bytes_match diffs despite the structure being correct. Tried: matching m2c's original per-case temp-variable declaration shape (right style, no effect on this specific quirk), reordering sp8 vs base initialization (no effect), u8* vs RenderState* base typing (no effect). Same class of not-always-closable MWCC -O4 register-allocation quirk as kero_mwcc_typedef_register_alloc; a permuter run is in progress to see if it's crackable here too. UPDATED 2026-09-02: added 6 more confirmed RenderState fields from a project-wide audit of every file touching lbl_8029A810 (21 files, not just the ~5 previously known) - messageTexCacheBase/texCacheBase (+0x1168/+0x116C, two separate cache-array base pointers), cachedTextureId (renamed from unk1CE, reconciling MessageTextureCache.c's cache with this file's/DrawEngineFlush.c's invalidation writes). Also resolved the "+0x70C/+0x70D byte pair shuffled the same way in 3 files" mystery: it's TevStageRecord[0].indMaskA/indMaskB (0x6F4+0x18/0x19), already modeled in DrawEngineFlush.h - no new struct needed. Pure struct-field formalization, no behavior change, rebuilt+verified no regression.
            Object(NonMatching, "game/MessageStrings.c"),  # g_sysMessageStringTable: real EN/JP/ES/FR/DE/IT localized strings extracted from build/orig_main.dol; 4 bytes short of real 0x25C size (unexplained trailing pad word, see kero_undecompiled_leads memory). (This file's .data triggers the benign "Alignment expected 8" SPLIT warning - see file-top note.)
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
            Object(Matching, "game/ObjectTriggerCheck.c"),  # MaybeCheckObjectTrigger (was fn_80022858): true 100% - checks whether a trigger volume overlaps the current level's target object and dispatches an event once via fn_80134D70.
            Object(NonMatching, "game/LanguageSelectMenu.c"),  # UpdateLanguageSelectMenu (was fn_800243EC) - THE REAL LANGUAGE-SELECT MENU (found from the user's own recollection that one exists right after the boot splash, before the main menu - it does NOT live in the reusable g_gameStates machine at all, since it only ever needs to run once; see game/GameBoot.c's own top comment). A real 2-way D-pad-toggle menu (with wraparound, a confirm button, and a smooth highlight-scale animation between exactly 2 choices) between the 2 packed byte codes in g_languageSelectCodes - written as plain `cursor &= 1` for the wraparound (MWCC's -O4 still emits the identical clamp-loop codegen from that simpler C, confirmed by the byte match). Re-derived from fresh disasm (67.6%) during a later session pass after an earlier `void*`/M2C_FIELD placeholder version had regressed to ~59% with no git history to pin down when/why - see the function's own comment for the 2 real structural facts recovered (local `codes` copy, dead `unused` local) and the remaining gap.
            Object(NonMatching, "game/LogoState.c"),  # g_gameStates entry 1 (init/update/exit). MaybeExitLogoState/MaybeInitLogoState true 100% (raw-byte verified against retail). MaybeUpdateLogoState's real logic is verbatim-confirmed: compiled standalone (unlinked, so its 4 externs read as placeholder address 0) it produces the EXACT same opcode/branch-target sequence, instruction-for-instruction, as retail's real disasm at 0x80022CBC - the only differences dtk's report.json flags (69.6% fuzzy) are the externs' final small-data-relative immediates (e.g. real `-0x7bd0(r13)`), which necessarily differ from retail's own since this project's overall .sbss layout/ordering diverges from retail's (same already-accepted class of gap as most other NonMatching landings this session - see e.g. VIConfigure's own comment). Reads as a post-splash timed router keyed on lbl_8029C070/lbl_8029C090, with no button/input logic at all - renamed from "LanguageMenuState" to "LogoState" on that basis (a logo/splash screen shown then auto-advanced, not a menu).
            Object(Matching, "game/HubTransition.c"),  # MaybeHubTransitionIdle/MaybeHubTransitionFirstBoot (were fn_80022DB0/fn_80022DB8, both true 100% raw-byte verified) - 2 of the 10 real entries in g_hubTransitionHandlers (.data:0x80166658, found via a raw pointer scan of .data), the per-item phase dispatcher actually consumed by state 0's own MaybeUpdateLoadingScreenState (.text:0x80024D28, not this file - moved here from LogoState.c once its real consumer was found). See this file's own top comment for the full traced phase graph, including UpdateMainMenuState/ConfirmMainMenuSelection (.text:0x800245C4/0x8002478C, not yet ported) - a 3-item cursor menu CONFIRMED BY THE USER to be the game's real main menu.
            Object(NonMatching, "game/DrawBootSplashBackground.c"),  # MaybeDrawBootSplashBackground (was fn_800237E8) - boot-splash counterpart of MaybeDrawLanguageSelectMenu, draws the static background quad from lbl_80166828. Not yet diffed against retail.
            Object(Matching, "game/GetLanguage.c"),  # MaybeGetLanguage (was fn_8002391C)/MaybeResetLanguageToDefault (was fn_80023928): graduated from game/sweep/sweep_8002391C.c now that both are understood - trivial g_gameSettings.language accessor/reset-to-default pair. Both TRUE 100%, unchanged from the sweep-integrated bytes.
            Object(NonMatching, "game/OptionsLanguageSetting.c"),  # MaybeUpdateLanguageSettingScreen (was fn_8002420C) - phase 8 of g_hubTransitionHandlers, a "change language" screen (real trigger/reachability NOT confirmed - user checked the actual retail Options menu and found no path to a language picker from it, so this is NOT asserted to be Options-menu-reachable despite the name; could be region-specific or debug-only). Confirmed via disasm to embed another instance of the exact same UpdateLanguageSelectMenu widget the boot prompt uses (proving it's a real shared/reusable component), mapping its cursor through g_optionsLanguageCodes into the real active-language byte g_gameSettings.language with a confirmed fallback-to-1 sanity check, then applying via MaybeSetLanguageStringTables. Logic confirmed correct; not yet byte-tuned (one real signature inconsistency noted in the file's own comment on fn_801400A0's 8th argument).
            Object(Matching, "game/sweep/sweep_80025D70.c"),
            Object(Matching, "game/SetLevelDataFloatField0x8600.c"),  # MaybeSetLevelDataFloatField0x8600 (was fn_80025D88): true 100% - dead first arg; writes a stack-relative request block's f32 field into g_levelData's own +0x8600 field.
            Object(Matching, "game/GetSoundEngineField.c"),  # MaybeGetSoundEngineField (was fn_80025D9C): true 100% - copies lbl_8029C038's own +0x7C field into ctx+0x10, or 0 if lbl_8029C038 is NULL. No bl callers found, likely function-pointer-table referenced.
            Object(Matching, "game/ApplyUnlockMask.c"),  # MaybeApplyUnlockMask (was fn_80025DC0): true 100% - ORs a request-block mask into lbl_8029C038's own +0x7C field (same slot as MaybeGetSoundEngineField), triggering MaybeSetUnlockFlag(8)/(7) for specific bits.
            Object(Matching, "game/sweep/sweep_80025E70.c"),
            Object(Matching, "game/ForwardArraySlotField0x9C.c"),  # MaybeForwardArraySlotField0x9C (was fn_80026614): true 100% - event-forwarder into g_levelData's per-player records (stride 0xA0), sets player[index]+0x9C. Needed a struct-array-subscript cast to avoid indexed_load_store_plateau codegen. Field name unconfirmed.
            Object(Matching, "game/GetIndirectU16ArrayField0x46.c"),  # MaybeGetIndirectU16ArrayField0x46 (was fn_800266C8): true 100% - reads a global u16 table's element at list[-1]+35 (re-derived from +0x46, remainder 0) into dest->result, or 0 if the table pointer is NULL. Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/ForwardActorInitValue.c"),  # MaybeForwardActorInitValue (was fn_80026A0C): true 100% - tiny forwarding wrapper to fn_8006FC38, part of the same per-actor-type dispatch table (0x80166F3C) as MaybeForwardActorPoolValue.
            Object(Matching, "game/sweep/sweep_80026B38.c"),
            Object(Matching, "game/ForwardFourValues1.c"),  # MaybeForwardFourValues1 (was fn_80026B9C): true 100% - forwards 4 argSlots values (all int/pointer) to fn_8006F690. Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/GetIndirectU16ArrayField0x94.c"),  # MaybeGetIndirectU16ArrayField0x94 (was fn_80026BD0): true 100% - byte-identical shape to MaybeGetIndirectU16ArrayField0x46, offset +0x94 (index+74) instead.
            Object(Matching, "game/sweep/sweep_80027258.c"),
            Object(Matching, "game/ForwardLevelTransitionFlagBits.c"),  # MaybeForwardLevelTransitionFlagBits0x96 (was fn_800272E4): true 100% - event-forwarder ORing into g_levelTransitionParams+0x96 (u16 flags field).
            Object(Matching, "game/sweep/sweep_8002764C.c"),
            Object(Matching, "game/sweep/sweep_80028054.c"),
            Object(NonMatching, "game/SetSlotScaleFromIndex.c"),  # MaybeSetSlotScaleFromIndex (was fn_80028108): 99.58% - the only diff is the int-to-float magic-constant pooling gap, same accepted class as game/FloatSplitUtil.c.
            Object(Matching, "game/sweep/sweep_80028138.c"),
            Object(Matching, "game/ForwardGlobalTwoValues1.c"),  # MaybeForwardGlobalTwoValues1 (was fn_80028340): true 100% - forwards lbl_8029C074 itself plus 2 argSlots values to fn_800ABE58. Batch-mined from g_actorInitValueHandlers. Merged with its address-contiguous neighbor MaybeForwardActorPoolValue (was fn_80028370, formerly game/ForwardActorPoolValue.c): TRUE 100% match. Tiny forwarding wrapper, not called via any direct bl; referenced only through a real function-pointer table at 0x80166f3c (a per-actor-type dispatch table, several neighboring entries look like the same wrapper pattern - see file comment). Found via a fresh m2c_sweep scan (90.91% match out of the gate) - real 2nd fix: the function's real 1st param is genuinely dead (K&R-style), confirmed via disasm.
            Object(Matching, "game/sweep/sweep_800295B8.c"),
            Object(Matching, "game/ForwardConditionalCall1.c"),  # MaybeForwardConditionalCall1 (was fn_80029660): true 100% - if list[-2] non-zero, calls fn_800B0A70(list[-2], list[-1], 0).
            Object(Matching, "game/ForwardConditionalCall2.c"),  # MaybeForwardConditionalCall2 (was fn_80029694): true 100% - same shape as ConditionalCall1, calls fn_800B0D84.
            Object(Matching, "game/sweep/sweep_800299D0.c"),
            Object(Matching, "game/SetIndirectFloatField0x40.c"),  # MaybeSetIndirectFloatField0x40 (was fn_80029A10): same shape as MaybeSetIndirectFloatField0x2C, offset +0x40.
            Object(Matching, "game/SetIndirectFloatField0x3C.c"),  # MaybeSetIndirectFloatField0x3C (was fn_80029A20): same shape, offset +0x3C.
            Object(Matching, "game/SetIndirectFloatField0x38.c"),  # MaybeSetIndirectFloatField0x38 (was fn_80029A30): same shape, offset +0x38.
            Object(Matching, "game/SetVec3FieldViaIndirectPtr0x38.c"),  # MaybeSetVec3FieldViaIndirectPtr0x38 (was fn_80029A40): true 100% - K&R dead first param, re-derives its own target pointer from list[-4] (re-read fresh 3 times, not cached), writes a 3-float Vec3 to its own +0x38/+0x3C/+0x40 from list[-3]/list[-2]/list[-1]. Sibling to MaybeSetVec3FieldViaIndirectPtr0x10/0x1C/0x30 (same shape, different offsets). Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/ClearBitFlagOnIndirectPtr1.c"),  # MaybeClearBitFlagOnIndirectPtr1 (was fn_80029A68): true 100% - K&R dead first param. list[-2] is a NULL-checked pointer; clears list[-1]'s bits from its own +0x10 field. Sibling to MaybeSetBitFlagOnIndirectPtr1.c (same shape, or instead of andc).
            Object(Matching, "game/SetBitFlagOnIndirectPtr1.c"),  # MaybeSetBitFlagOnIndirectPtr1 (was fn_80029A88): true 100% - K&R dead first param. list[-2] is a NULL-checked pointer; sets list[-1]'s bits on its own +0x10 field. Sibling to MaybeClearBitFlagOnIndirectPtr1.c.
            Object(Matching, "game/CopyIndirectFieldOrZero1.c"),  # MaybeCopyIndirectFieldOrZero1 (was fn_80029AA8): true 100% - list[-1] is a pointer; copies its own +0x10 field into dest->result, or 0 if NULL.
            Object(NonMatching, "game/CheckOwnerArrayElementFieldZero.c"),  # MaybeCheckOwnerArrayElementFieldZero (was fn_80029E5C): real logic 100% correct - dest->result = 1 if (dest->ownerPtr + list[-1]*0x42C)'s own +0x530 field is zero, else 0. 4/9 words differ: retail's final read is a plain immediate lwz off the computed element pointer, ours is an indexed lwzx - a genuine MWCC -O4 heuristic difference, not a rephrasing fix (6 variants tried, m2c's own independent decompile arrives at the identical shape - see file's own comment for the full account). 0x42C matches ActorEventRecord/AllocCounted1068ByteArray's own element stride elsewhere in this project - real relationship, if any, not confirmed.
            Object(Matching, "game/sweep/sweep_80029E80.c"),
            Object(Matching, "game/sweep/sweep_80029F64.c"),
            Object(Matching, "game/ForwardOwnerFieldConditionalCall1.c"),  # MaybeForwardOwnerFieldConditionalCall1 (was fn_80029FA4): true 100% - uses dest directly: if dest->ownerPtr's own +0x4D8 field is non-NULL, calls fn_800BAE60 with it. Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/sweep/sweep_8002A1C4.c"),
            Object(Matching, "game/ForwardZeroTwoValues1.c"),  # MaybeForwardZeroTwoValues1 (was fn_8002A290): true 100% - forwards a hardcoded 0 plus 2 argSlots values to fn_800CBB44. Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/ForwardActorInitValue4.c"),  # MaybeForwardActorInitValue4 (was fn_8002A300): true 100% - same dispatch-table wrapper shape, forwards to fn_80094BF4.
            Object(Matching, "game/MaybeForwardActorInitValue6.c"),  # MaybeForwardActorInitValue6 (was fn_8002A784): true 100% - same dispatch-table wrapper shape, forwards to fn_8008786C.
            Object(Matching, "game/MaybeForwardActorInitValue7.c"),  # MaybeForwardActorInitValue7 (was fn_8002ABA8): true 100% - same dispatch-table wrapper shape, forwards to fn_800CC418.
            Object(Matching, "game/MaybeForwardActorInitValue8.c"),  # MaybeForwardActorInitValue8 (was fn_8002AC9C): true 100% - same dispatch-table wrapper shape, forwards to fn_8006E2E4.
            Object(Matching, "game/MaybeForwardActorInitValue9.c"),  # MaybeForwardActorInitValue9 (was fn_8002ACE8): true 100% - same dispatch-table wrapper shape, forwards to fn_8006E37C.
            Object(Matching, "game/MaybeForwardActorInitValue10.c"),  # MaybeForwardActorInitValue10 (was fn_8002AD5C): true 100% - same dispatch-table wrapper shape, forwards to fn_80066E18.
            Object(Matching, "game/MaybeForwardActorInitValue11.c"),  # MaybeForwardActorInitValue11 (was fn_8002ADDC): true 100% - same dispatch-table wrapper shape, forwards to fn_80066E54.
            Object(Matching, "game/MaybeForwardActorInitValue12.c"),  # MaybeForwardActorInitValue12 (was fn_8002B5A0): true 100% - same dispatch-table wrapper shape, forwards to fn_800CC5E0.
            Object(Matching, "game/MaybeForwardActorInitValue13.c"),  # MaybeForwardActorInitValue13 (was fn_8002B748): true 100% - same dispatch-table wrapper shape, forwards to fn_80051DCC.
            Object(Matching, "game/MaybeForwardActorInitValue14.c"),  # MaybeForwardActorInitValue14 (was fn_8002B76C): true 100% - same dispatch-table wrapper shape, forwards to fn_80051DE0.
            Object(Matching, "game/MaybeForwardActorInitValue15.c"),  # MaybeForwardActorInitValue15 (was fn_8002B8FC): true 100% - same dispatch-table wrapper shape, forwards to fn_8004C28C.
            Object(Matching, "game/MaybeForwardActorInitValue16.c"),  # MaybeForwardActorInitValue16 (was fn_8002B920): true 100% - same dispatch-table wrapper shape, forwards to fn_8004C2A0.
            Object(Matching, "game/MaybeForwardActorInitValue17.c"),  # MaybeForwardActorInitValue17 (was fn_8002B998): true 100% - same dispatch-table wrapper shape, forwards to fn_8004E15C.
            Object(Matching, "game/MaybeForwardActorInitValue18.c"),  # MaybeForwardActorInitValue18 (was fn_8002B9BC): true 100% - same dispatch-table wrapper shape, forwards to fn_8004E170.
            Object(Matching, "game/MaybeForwardActorInitValue19.c"),  # MaybeForwardActorInitValue19 (was fn_8002BACC): true 100% - same dispatch-table wrapper shape, forwards to fn_80043884.
            Object(Matching, "game/MaybeForwardActorInitValue20.c"),  # MaybeForwardActorInitValue20 (was fn_8002BAF0): true 100% - same dispatch-table wrapper shape, forwards to fn_80043898.
            Object(Matching, "game/MaybeForwardActorInitValue21.c"),  # MaybeForwardActorInitValue21 (was fn_8002BC00): true 100% - same dispatch-table wrapper shape, forwards to fn_80042558.
            Object(Matching, "game/MaybeForwardActorInitValue22.c"),  # MaybeForwardActorInitValue22 (was fn_8002BC24): true 100% - same dispatch-table wrapper shape, forwards to fn_8004256C.
            Object(Matching, "game/ForwardSpawnEffectParams.c"),  # MaybeForwardSpawnEffectParams (was fn_8002BD50): true 100% - forwards 5 trailing fields of a stack-relative request block to fn_80058320, same shape as MaybeForwardSpawnParams.
            Object(Matching, "game/MaybeForwardActorInitValue23.c"),  # MaybeForwardActorInitValue23 (was fn_8002BD84): true 100% - same dispatch-table wrapper shape, forwards to fn_80059068.
            Object(Matching, "game/MaybeForwardActorInitValue24.c"),  # MaybeForwardActorInitValue24 (was fn_8002BDA8): true 100% - same dispatch-table wrapper shape, forwards to fn_8005907C.
            Object(Matching, "game/MaybeForwardActorInitValue25.c"),  # MaybeForwardActorInitValue25 (was fn_8002BEC0): true 100% - same dispatch-table wrapper shape, forwards to fn_80035574.
            Object(Matching, "game/MaybeForwardActorInitValue26.c"),  # MaybeForwardActorInitValue26 (was fn_8002BEE4): true 100% - same dispatch-table wrapper shape, forwards to fn_80035498.
            Object(Matching, "game/MaybeForwardActorInitValue27.c"),  # MaybeForwardActorInitValue27 (was fn_8002BF08): true 100% - same dispatch-table wrapper shape, forwards to fn_80036E98.
            Object(Matching, "game/MaybeForwardActorInitValue28.c"),  # MaybeForwardActorInitValue28 (was fn_8002BF2C): true 100% - same dispatch-table wrapper shape, forwards to fn_80036EAC.
            Object(Matching, "game/ForwardSpawnEffectParams2.c"),  # MaybeForwardSpawnEffectParams2 (was fn_8002C00C): true 100% - byte-identical shape to MaybeForwardSpawnEffectParams, forwards to fn_80037184.
            Object(Matching, "game/MaybeForwardActorInitValue29.c"),  # MaybeForwardActorInitValue29 (was fn_8002C040): true 100% - same dispatch-table wrapper shape, forwards to fn_80037A9C.
            Object(Matching, "game/MaybeForwardActorInitValue30.c"),  # MaybeForwardActorInitValue30 (was fn_8002C064): true 100% - same dispatch-table wrapper shape, forwards to fn_80037AB0.
            Object(NonMatching, "game/SetChannelShortField0xC.c"),  # MaybeSetChannelShortField0xC (was fn_8002C110): batch-mined from g_actorInitValueHandlers. Same "channels" family as game/SetChannelFloatField.c - plain u16 store into the target's own +0xC field. Same 1-instruction broadcast-path plateau.
            Object(Matching, "game/MaybeForwardActorInitValue31.c"),  # MaybeForwardActorInitValue31 (was fn_8002D440): true 100% - same dispatch-table wrapper shape, forwards to fn_8008699C.
            Object(Matching, "game/MaybeForwardActorInitValue32.c"),  # MaybeForwardActorInitValue32 (was fn_8002D4C4): true 100% - same dispatch-table wrapper shape, forwards to fn_8007CABC.
            Object(Matching, "game/MaybeForwardActorInitValue33.c"),  # MaybeForwardActorInitValue33 (was fn_8002D4E8): true 100% - same dispatch-table wrapper shape, forwards to fn_8007CB70.
            Object(Matching, "game/MaybeForwardActorInitValue34.c"),  # MaybeForwardActorInitValue34 (was fn_8002D50C): true 100% - same dispatch-table wrapper shape, forwards to fn_8007CBF0.
            Object(Matching, "game/MaybeForwardActorInitValue35.c"),  # MaybeForwardActorInitValue35 (was fn_8002A760): true 100% - same dispatch-table wrapper shape, forwards to Nop_80087868.
            Object(Matching, "game/MaybeForwardActorInitValue36.c"),  # MaybeForwardActorInitValue36 (was fn_8002B5C4): true 100% - same dispatch-table wrapper shape, forwards to Thunk_800CBDB4.
            Object(Matching, "game/MaybeForwardActorInitValue37.c"),  # MaybeForwardActorInitValue37 (was fn_8002C198): true 100% - same dispatch-table wrapper shape, forwards to Thunk_8002F4A4.
            Object(Matching, "game/MaybeForwardActorInitValue38.c"),  # MaybeForwardActorInitValue38 (was fn_8002C250): true 100% - same dispatch-table wrapper shape, forwards to MaybeReleaseActorPoolNode.
            Object(Matching, "game/sweep/sweep_8002A324.c"),
            Object(Matching, "game/StoreEventStateByte.c"),  # MaybeStoreEventStateByte (was fn_8002A34C): true 100% - dead first arg, truncates a stack-relative request block's s32 field into lbl_8029C140. No bl callers found, likely function-pointer-table referenced.
            Object(Matching, "game/sweep/sweep_8002A358.c"),
            Object(Matching, "game/ForwardActorInitValue5.c"),  # MaybeForwardActorInitValue5 (was fn_8002A3BC): true 100% - same dispatch-table wrapper shape, forwards to fn_80094BD8.
            Object(Matching, "game/sweep/sweep_8002A670.c"),
            Object(Matching, "game/sweep/sweep_8002A7A8.c"),
            Object(Matching, "game/RequestVsSetupTransition.c"),  # MaybeRequestVsSetupTransition (was fn_8002A7E8): true 100% - fixed by statement-order swap (flags-OR before index store), see RequestBocapTransition.c. Requests a transition to game state 13 (VS mode setup).
            Object(Matching, "game/sweep/sweep_8002AFC8.c"),
            Object(NonMatching, "game/SpawnActorWithColor.c"),  # MaybeSpawnActorWithColor (was fn_8002B028): 91.3% - spawns via fn_800CBF34 and links the result; sole diff is an argument-load scheduling reorder, see its own comment.
            Object(Matching, "game/sweep/sweep_8002B084.c"),
            Object(Matching, "game/sweep/sweep_8002B12C.c"),
            Object(Matching, "game/sweep/sweep_8002B1C0.c"),
            Object(Matching, "game/sweep/sweep_8002B5E8.c"),
            Object(Matching, "game/ForwardOneValue1.c"),  # MaybeForwardOneValue1 (was fn_8002B640): true 100% - forwards 1 argSlots value to MaybeCheckAndMarkSlotFlag, the previously-unidentified 0x8002B658 caller. Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/ForwardTwoValuesAndArrayPtr.c"),  # MaybeForwardTwoValuesAndArrayPtr (was fn_8002B66C): true 100% - forwards 2 argSlots values plus a pointer to a 3rd slot to fn_800511C8.
            Object(Matching, "game/ForwardIntThreeFloats1.c"),  # MaybeForwardIntThreeFloats1 (was fn_8002B698): true 100% - forwards 4 argSlots values (1 int/pointer, 3 float) to fn_8005126C. Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/ForwardOneValue2.c"),  # MaybeForwardOneValue2 (was fn_8002B6C8): true 100% - byte-identical shape to MaybeForwardOneValue1, forwards to fn_800512A8 instead.
            Object(Matching, "game/ForwardIntTwoFloats1.c"),  # MaybeForwardIntTwoFloats1 (was fn_8002B71C): true 100% - forwards 3 argSlots values (1 int/pointer, 2 float) to fn_8005128C.
            Object(Matching, "game/ForwardSoundParams7.c"),  # MaybeForwardSoundParams7 (was fn_8002B520): true 100% - forwards 3 values to fn_800CC540 (same 0x800CCxxx region as ForwardSoundParams1-6).
            Object(Matching, "game/sweep/sweep_8002B790.c"),
            Object(Matching, "game/ForwardPoolFieldToReleaseNodeChain.c"),  # MaybeForwardPoolFieldToReleaseNodeChain (was fn_8002B7D8): true 100% - byte-identical shape to game/ForwardPoolFieldToReleaseNode.c, forwards to the not-yet-independently-landed MaybeReleasePoolNodeChain instead.
            Object(Matching, "game/ForwardSpawnParams6.c"),  # MaybeForwardSpawnParams6 (was fn_8002B804): true 100% - forwards 4 argSlots values (2 int, 2 float) to fn_80052ED0. Part of the SpawnParams family.
            Object(Matching, "game/sweep/sweep_8002B838.c"),
            Object(NonMatching, "game/ForwardScaledAngleParams1.c"),  # MaybeForwardScaledAngleParams1 (was fn_8002B8C8): real logic 100% correct - forwards 1 argSlots value plus 2 float argSlots values (last one degrees-to-radians converted via kDegToRad) to fn_8004C27C. 2 bytes differ: a prologue LR-save-vs-constant-load scheduling tie, confirmed resistant to ~20 manual rewrites and 2 decomp-permuter runs (~30k+ combined iterations, zero improvement over base score 60) - a genuine MWCC scheduling tie with no earlier statement to reorder against, not chased further. Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/sweep/sweep_8002B944.c"),
            Object(Matching, "game/sweep/sweep_8002B9E0.c"),
            Object(Matching, "game/sweep/sweep_8002BB14.c"),
            Object(Matching, "game/ForwardIntThreeFloats2.c"),  # MaybeForwardIntThreeFloats2 (was fn_8002BB6C): true 100% - byte-identical shape to MaybeForwardIntThreeFloats1, forwards to fn_80041B08 instead.
            Object(Matching, "game/ForwardIntTwoFloats2.c"),  # MaybeForwardIntTwoFloats2 (was fn_8002BB9C): true 100% - forwards 3 argSlots values (1 pointer, 2 float) directly to the already-named MaybeSetProjectileVelocity. Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/sweep/sweep_8002BC48.c"),
            Object(Matching, "game/CopyActorSubStateField0x14.c"),  # MaybeCopyActorSubStateField0x14 (was fn_8002BCA0): true 100% - copies (end-4)->0x14's u16 field into (end-8)->0x14.
            Object(Matching, "game/sweep/sweep_8002BCB4.c"),
            Object(Matching, "game/sweep/sweep_8002BDCC.c"),
            Object(Matching, "game/ForwardSpawnParams.c"),  # MaybeForwardSpawnParams (was fn_8002BE4C): true 100% - forwards an id+7-float parameter block located immediately before ctx (ctx is really the 2nd param, dead first arg) to fn_800353D8. No bl callers found, likely function-pointer-table referenced.
            Object(Matching, "game/sweep/sweep_8002BF50.c"),
            Object(Matching, "game/ForwardIntThreeFloats4.c"),  # MaybeForwardIntThreeFloats4 (was fn_8002BFDC): true 100% - byte-identical shape to MaybeForwardIntThreeFloats1, forwards to fn_80037164 instead.
            Object(Matching, "game/sweep/sweep_8002C274.c"),
            Object(Matching, "game/ForwardConditionalCall4.c"),  # MaybeForwardConditionalCall4 (was fn_8002C2D8): true 100% - if list[-1] is non-zero, calls fn_80010C58(list[-1], list[-1]+0x38). Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/ToggleGameSystemFlag0x400.c"),  # MaybeToggleGameSystemFlag0x400 (was fn_8002C308): TRUE 100%, confirmed via raw_bytes_match. Batch-mined from g_actorInitValueHandlers. Sets or clears bit 0x400 of g_levelData's own +4 flags word, based on whether list[-1] is non-zero.
            Object(Matching, "game/sweep/sweep_8002D530.c"),
            Object(Matching, "game/sweep/sweep_8002D68C.c"),
            Object(Matching, "game/ForwardThreeValues2.c"),  # MaybeForwardThreeValues2 (was fn_8002D700): true 100% - forwards 3 values to fn_8007D644, target not independently landed.
            Object(Matching, "game/sweep/sweep_8002D7E8.c"),
            Object(Matching, "game/sweep/sweep_80036E98.c"),
            Object(Matching, "game/sweep/sweep_80037A9C.c"),
            Object(Matching, "game/SetMessageBlendState.c"),  # MaybeSetMessageBlendState (was fn_80039578): true 100% - shares MaybeSetActorTexturedBlendState's opening/closing shape but branches on ctx+0xA between a plain-text-texture bind and a full textured-blend setup (2 channel-param calls, 8 slot options). 2 bl callers found, neither yet identified.
            Object(Matching, "game/CalcProjectileRange.c"),  # CalcProjectileRange (was fn_80041998): the classic projectile range formula R = v^2*sin(2*theta)/g, confirmed via lbl_8029D2C4's real value of 9.81 (Earth gravity, m/s^2) - graduated from the auto-swept placeholder, still TRUE 100%. No direct caller found anywhere in currently-decompiled code or the retail DOL's data sections; likely invoked via a computed branch not yet traced.
            Object(Matching, "game/SetProjectileVelocity.c"),  # MaybeSetProjectileVelocity (was fn_80041B28): true 100% - hypothesis, not independently confirmed - sets actor's extra-data buffer own +0x3C/+0x40 float fields (horizontal/vertical launch velocity); +0x40 scaled by lbl_8029D2C8, adjacent to CalcProjectileRange.c's own confirmed kGravity constant.
            Object(Matching, "game/sweep/sweep_80042558.c"),
            Object(Matching, "game/sweep/sweep_80043884.c"),
            Object(Matching, "game/GetGlobalStateField.c"),  # MaybeGetGlobalStateField (was fn_80043D4C): true 100% - returns lbl_8029C0A8's own +0x1C field if non-NULL, else 0. 1 bl caller found, not yet identified.
            Object(Matching, "game/sweep/sweep_8004C27C.c"),
            Object(Matching, "game/sweep/sweep_8004DB48.c"),
            Object(Matching, "game/sweep/sweep_8004E15C.c"),
            Object(Matching, "game/sweep/sweep_8004EFB0.c"),
            Object(Matching, "game/sweep/sweep_80051DCC.c"),
            Object(Matching, "game/sweep/sweep_80053624.c"),
            Object(Matching, "game/RenderSlotMotion.c"),  # MaybeInitRenderSlotMotion (was fn_8005426C): true 100% - same ctx+0x74 render-slot pattern as MaybeConfigureRenderSlot; writes 4 caller floats into the slot plus a position/motion-history shift.
            Object(Matching, "game/RenderSlotLink.c"),  # MaybeLinkRenderSlot (was fn_80057150): true 100% - links a render slot to another object and copies scale/position floats.
            Object(NonMatching, "game/RenderSlotItems.c"),  # MaybeFlushRenderSlotItems (was fn_80057EF0, real address 0x80057EF0, size 0x228) - sets the slot's position matrix via SetChannelMtxMirrored (fixed a 4th-arg m2c artifact from an undecoded `mtspr GQR6` setup), then walks a variable-length item array computing a running bounding box and dispatching each item's draw call by its own flag word; one flag-bit path computes a real (p1+p2)*0.5 midpoint (confirmed via the psq_l/ps_add/ps_mul/lbl_8029BFD8=0.5 sequence) then a direction vector via fn_801404E0. Called from fn_8005731C (a still-unported ~0xBD4-byte sibling in the same render-slot family as game/RenderSlotLink.c/RenderSlotMotion.c). Needed `-use_lmw_stmw on` (this file was missing it, unlike most other game/ files) to get retail's inline `stmw`/`lmw` prologue/epilogue instead of a `bl _savegpr_17`/`_restgpr_17` runtime-helper call - closed a 12-byte size mismatch down to 4. Also fixed a real evaluation-order bug: `flags` was read BEFORE the `fn_8002F2F0` call in the C source, forcing it into a callee-saved register to survive the call; retail reads it AFTER the call (confirmed via disasm - `lhz` follows the `bl`), letting it live in a caller-saved register instead. Size now 556 bytes vs retail's 552 (was 564/552, i.e. down from 3 extra instructions to 1) - real logic/call-order/field-offsets 100% confirmed; remaining gap is a single extra persistent register: `ctx+0xD0` (used once before the loop for SetChannelMtxMirrored and again inside it for fn_8012C780) and `ctx+0x110` (used once inside the loop) each get CSE'd/loop-invariant-hoisted into their own long-lived register by our compile, while retail's disasm shows it recomputing the same `addi` fresh at every use site instead (e.g. `addi r4,r22,0xd0` before the loop AND a separate `addi r6,r22,0xd0` again inside it, rather than reusing one cached value) - tried alternate expression forms (struct-typed access, volatile-qualified base, splitting vs sharing the sub-expression textually) with no effect on the compiler's CSE/LICM choice, same not-source-controllable class as other MWCC -O4 quirks in this project. Also lands MaybeFlushRenderSlotItemsStatic (was fn_80058118, real address 0x80058118, size 0x1E8, contiguous right after) - its near-twin for fn_8005731C's other dispatch branch, identical item-walk/bbox/draw-dispatch logic but without the reposition step, confirming fn_8012C780/fn_8012C874 are specific to the other branch's use case. Same evaluation-order fix applied; remaining gap is the same class (`ctx+0x110`, used once inside the loop, still gets hoisted out by our compile where retail recomputes it inline) plus a 1-register/1-instruction difference elsewhere in the same vein - not chased further.
            Object(Matching, "game/sweep/sweep_80059068.c"),
            Object(Matching, "game/BasketballState.c"),
            Object(Matching, "game/sweep/sweep_800603A8.c"),
            Object(Matching, "game/ForwardParams3_1.c"),  # MaybeForwardParams3_1 (was fn_8002E610): true 100% - forwards 3 argSlots values (2 int/pointer, 1 float) to MaybeLinkRenderSlot.
            Object(Matching, "game/ForwardParams3_2.c"),  # MaybeForwardParams3_2 (was fn_8002E2D4): true 100% - forwards 3 argSlots values (2 int/pointer, 1 float) to fn_80063120.
            Object(Matching, "game/ForwardFloatTwoValues2.c"),  # MaybeForwardFloatTwoValues2 (was fn_8002E3A0): true 100% - byte-identical shape to MaybeForwardFloatTwoValues1, forwards to fn_8005ADF4 instead. Batch-mined from g_actorInitValueHandlers. Merged with its address-contiguous neighbor MaybeForwardThreeValuesOneFloat1 (was fn_8002E3CC, formerly game/ForwardThreeValuesOneFloat1.c): true 100% - forwards 4 argSlots values (3 int/pointer, 1 trailing float) to fn_8005AC10. Batch-mined from g_actorInitValueHandlers.
            Object(NonMatching, "game/ForwardTableLookupScaledFloat5.c"),  # MaybeForwardTableLookupScaledFloat5 (was fn_8002E448): byte-identical shape to MaybeForwardTableLookupScaledFloat1 (see that file), forwards to fn_8005ACE4 instead.
            Object(NonMatching, "game/ForwardTableLookupScaledFloat6.c"),  # MaybeForwardTableLookupScaledFloat6 (was fn_8002E4A8): byte-identical shape to MaybeForwardTableLookupScaledFloat1, forwards to fn_8005AD1C instead.
            Object(NonMatching, "game/ForwardTableLookupScaledFloat7.c"),  # MaybeForwardTableLookupScaledFloat7 (was fn_8002E508): byte-identical shape to MaybeForwardTableLookupScaledFloat1, forwards to fn_8005AD54 instead.
            Object(NonMatching, "game/ForwardTableLookupScaledFloat8.c"),  # MaybeForwardTableLookupScaledFloat8 (was fn_8002E568): byte-identical shape to MaybeForwardTableLookupScaledFloat1, forwards to fn_8005AD8C instead.
            Object(Matching, "game/ForwardParams3_4.c"),  # MaybeForwardParams3_4 (was fn_8002D570): true 100% - forwards 3 argSlots values (2 int/pointer, 1 float) to fn_8007D2A0.
            Object(Matching, "game/ForwardParams3_5.c"),  # MaybeForwardParams3_5 (was fn_8002D850): true 100% - forwards 3 argSlots values (2 int/pointer, 1 float) to fn_80078618.
            Object(Matching, "game/ForwardParams3_6.c"),  # MaybeForwardParams3_6 (was fn_8002CDA0): true 100% - forwards 3 argSlots values (2 int/pointer, 1 float) to fn_8008EA04.
            Object(Matching, "game/ForwardConditionalCall3.c"),  # MaybeForwardConditionalCall3 (was fn_8002CE14): true 100% - if list[-1] is non-zero, calls fn_800BCBF8(lbl_8029C074's +0xC field, list[-1]). Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/ForwardTwoValues1.c"),  # MaybeForwardTwoValues1 (was fn_8002EAD0): true 100% - forwards 2 values from an event-list pointer to fn_8008DD40. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(NonMatching, "game/ForwardSlotGroundPosition.c"),  # MaybeForwardSlotGroundPosition (was fn_8002EAF8): batch-mined from g_actorInitValueHandlers. Real logic 100% confirmed. Builds a 3-float {list[-2], 0.0f (lbl_8029CFE0), list[-1]} array and forwards it to MaybeSetSlotVec3Field(list[-4], values, list[-3]) - the previously-unidentified only direct bl caller noted in that file's own comment. Remaining gap is the same register-scheduling tie as game/SetActorExtraDataFloatField0xC.c (retail schedules the 0.0f constant load right after the prologue, before either list value); not chased further.
            Object(Matching, "game/ForwardTwoValues2.c"),  # MaybeForwardTwoValues2 (was fn_8002C1F0): true 100% - forwards 2 values from an event-list pointer to fn_8002F538. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues3.c"),  # MaybeForwardTwoValues3 (was fn_800298C8): true 100% - forwards 2 values from an event-list pointer to fn_8003E6B8. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(NonMatching, "game/ForwardTableLookupScaledFloat9.c"),  # MaybeForwardTableLookupScaledFloat9 (was fn_8002EF24): byte-identical shape to MaybeForwardTableLookupScaledFloat1, forwards to fn_8004D254 instead.
            Object(Matching, "game/ForwardTwoValues5.c"),  # MaybeForwardTwoValues5 (was fn_8002B578): true 100% - forwards 2 values from an event-list pointer to MaybeInvokeMarkerCallbackC. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues6.c"),  # MaybeForwardTwoValues6 (was fn_8002B550): true 100% - forwards 2 values from an event-list pointer to fn_800CC56C. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues7.c"),  # MaybeForwardTwoValues7 (was fn_8002B4F8): true 100% - forwards 2 values from an event-list pointer to Thunk_800CBA30. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues8.c"),  # MaybeForwardTwoValues8 (was fn_8002B4D0): true 100% - forwards 2 values from an event-list pointer to Thunk_800CBA10. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues9.c"),  # MaybeForwardTwoValues9 (was fn_8002B4A8): true 100% - forwards 2 values from an event-list pointer to Thunk_800CB9F0. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues10.c"),  # MaybeForwardTwoValues10 (was fn_8002B480): true 100% - forwards 2 values from an event-list pointer to Thunk_800CB9D0. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues11.c"),  # MaybeForwardTwoValues11 (was fn_8002B458): true 100% - forwards 2 values from an event-list pointer to Thunk_800CB9B0. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues12.c"),  # MaybeForwardTwoValues12 (was fn_8002B430): true 100% - forwards 2 values from an event-list pointer to Thunk_800CB990. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues13.c"),  # MaybeForwardTwoValues13 (was fn_8002B408): true 100% - forwards 2 values from an event-list pointer to Thunk_800CB970. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues15.c"),  # MaybeForwardTwoValues15 (was fn_8002E640): true 100% - forwards 2 values from an event-list pointer to fn_80057210. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues16.c"),  # MaybeForwardTwoValues16 (was fn_8002BCF8): true 100% - forwards 2 values from an event-list pointer to fn_800583C0. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardIntThreeFloats3.c"),  # MaybeForwardIntThreeFloats3 (was fn_8002BD20): true 100% - byte-identical shape to MaybeForwardIntThreeFloats1, forwards to fn_80058300 instead.
            Object(Matching, "game/ForwardTwoValues17.c"),  # MaybeForwardTwoValues17 (was fn_8002D750): true 100% - forwards 2 values from an event-list pointer to fn_80077EBC. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardFloatTwoValues1.c"),  # MaybeForwardFloatTwoValues1 (was fn_8002DFDC): true 100% - forwards 3 argSlots values (1 float, 2 int/pointer) to fn_80060EC8. Batch-mined from g_actorInitValueHandlers. Merged with address-contiguous neighbors MaybeForwardTwoValues21 (was fn_8002E008, formerly game/ForwardTwoValues21.c): true 100% - forwards 2 values from an event-list pointer to fn_80060BAC. Part of the g_actorInitValueHandlers batch-mined cluster; and MaybeForwardIntEvent4 (was fn_8002E030, formerly game/ForwardIntEvent4.c): true 100% - same cluster.
            Object(Matching, "game/ForwardTwoValues19.c"),  # MaybeForwardTwoValues19 (was fn_8002AE34): true 100% - forwards 2 values from an event-list pointer to fn_80066EA8. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues20.c"),  # MaybeForwardTwoValues20 (was fn_8002AD80): true 100% - forwards 2 values from an event-list pointer to MaybeSetConfigStateWord. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues22.c"),  # MaybeForwardTwoValues22 (was fn_8002ACC0): true 100% - forwards 2 values from an event-list pointer to fn_8006E2F4. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues23.c"),  # MaybeForwardTwoValues23 (was fn_80027378): true 100% - forwards 2 values from an event-list pointer to fn_80045D9C. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues24.c"),  # MaybeForwardTwoValues24 (was fn_8002D5FC): true 100% - forwards 2 values from an event-list pointer to fn_8007D334. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues25.c"),  # MaybeForwardTwoValues25 (was fn_8002E2AC): true 100% - forwards 2 values from an event-list pointer to fn_80063114. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues26.c"),  # MaybeForwardTwoValues26 (was fn_8002C3C4): true 100% - forwards 2 values from an event-list pointer to fn_80099C44. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues27.c"),  # MaybeForwardTwoValues27 (was fn_8002EB74): true 100% - forwards 2 values from an event-list pointer to fn_80074144. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardIntIntFloatInt1.c"),  # MaybeForwardIntIntFloatInt1 (was fn_8002EB9C): true 100% - forwards 4 argSlots values to fn_80074164 with a float in the 3rd position. Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/ForwardTwoValues28.c"),  # MaybeForwardTwoValues28 (was fn_8002ECBC): true 100% - forwards 2 values from an event-list pointer to fn_80049D80. Part of the g_actorInitValueHandlers batch-mined cluster. Merged with its address-contiguous neighbor MaybeForwardTwoValues4 (was fn_8002ECE4, formerly game/ForwardTwoValues4.c): true 100% - forwards 2 values from an event-list pointer to fn_80049DA0. Part of the same g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues29.c"),  # MaybeForwardTwoValues29 (was fn_8002F1E8): true 100% - forwards 2 values from an event-list pointer to fn_8008647C. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues30.c"),  # MaybeForwardTwoValues30 (was fn_8002D5A0): true 100% - forwards 2 values from an event-list pointer to fn_8007D300. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues33.c"),  # MaybeForwardTwoValues33 (was fn_8002DB5C): true 100% - forwards 2 values from an event-list pointer to fn_8007494C. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues34.c"),  # MaybeForwardTwoValues34 (was fn_8002A6D4): true 100% - forwards 2 values from an event-list pointer to MaybeInitTargetLockState. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues35.c"),  # MaybeForwardTwoValues35 (was fn_8002ABCC): true 100% - forwards 2 values from an event-list pointer to Thunk_800CBC24. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues36.c"),  # MaybeForwardTwoValues36 (was fn_80025B74): true 100% - forwards 2 values from an event-list pointer to fn_800224DC. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardTwoValues37.c"),  # MaybeForwardTwoValues37 (was fn_8002D39C): true 100% - forwards 2 values from an event-list pointer to fn_800879C0. Part of the g_actorInitValueHandlers batch-mined cluster. Merged with its address-contiguous neighbor MaybeForwardTwoValues32 (was fn_8002D3C4, formerly game/ForwardTwoValues32.c): true 100% - forwards 2 values from an event-list pointer to fn_80087FC0. Part of the same g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/SetVec3State0xCC.c"),  # MaybeSetVec3State0xCC (was fn_80060B94): true 100% - writes a 3-float vector into lbl_80263C74+0xCC (opaque runtime-state blob). Only caller (fn_8002E08C) not yet decompiled.
            Object(Matching, "game/sweep/sweep_8006279C.c"),
            Object(Matching, "game/sweep/sweep_80063114.c"),
            Object(Matching, "game/AllocSpawnRangesFromTemplate.c"),  # AllocSpawnRangesFromTemplate (was fn_8006394C, then briefly "AllocSpawnTransformFromTemplate" before the interleaved read pattern was recognized as 6 zipped min/max pairs, not a transform matrix): TRUE 100%, 47/47 instructions - allocates+populates a 0x38-byte per-node SpawnRanges buffer from a template via AllocExtraBuffer. Called from game/ActorSpawnQueue.c/ActorSpawnQueueB.c (both already-Matching, confirmed unregressed after fixing the 2nd arg's real pointer type).
            Object(Matching, "game/ShopState.c"),
            Object(Matching, "game/SetConfigStateWord.c"),  # MaybeSetConfigStateWord (was fn_80066E34): true 100% - dead first arg; setter for lbl_80263D90's own +0x10 s32 field. 4 bl callers found, none yet identified. Merged with address-contiguous neighbors MaybeGetConfigStateWord (was fn_80066E44, formerly game/GetConfigStateWord.c): true 100% - pure getter pairing with MaybeSetConfigStateWord; and MaybeResetConfigStateByte (was fn_80066E54, formerly game/ResetConfigStateByte.c): true 100% - resets lbl_80263D90's own byte 0 to 0.
            Object(Matching, "game/GetConfigStateWord0x4.c"),  # MaybeGetConfigStateWord0x4 (was fn_80066E98): true 100% - pure getter for lbl_80263D90's own +4 s32 field.
            Object(Matching, "game/CompareAndTriggerHeight.c"),  # MaybeCompareAndTriggerHeight (was fn_8006766C): true 100% - compares a/b's own +0x3C float fields, calls fn_80062350() (not yet identified) and returns TRUE if a's is smaller, else FALSE.
            Object(Matching, "game/sweep/sweep_800747FC.c"),
            Object(Matching, "game/ScorecardState.c"),
            Object(Matching, "game/sweep/sweep_8007860C.c"),
            Object(Matching, "game/sweep/sweep_800798BC.c"),
            Object(Matching, "game/ReceiveQueueMessage.c"),  # MaybeReceiveQueueMessage (was fn_80079AA4): true 100% - OSReceiveMessage from the queue at ctx+0x2E4C, returning the received value on success or 0. 2 bl callers found, neither yet identified.
            Object(NonMatching, "game/SendQueueMessage.c"),  # MaybeSendQueueMessage (was fn_80079AE4): 2/10 words differ (instruction-scheduling plateau, see file's own comment) - OSSendMessage to the queue at ctx+0x2E2C with flags 0; real disasm never sets up a msg value (uninitialized local reproduces it). 3 bl callers found, none yet identified.
            Object(Matching, "game/ReceiveQueueMessage2.c"),  # MaybeReceiveQueueMessage2 (was fn_80079E10): true 100% - byte-identical shape to MaybeReceiveQueueMessage at a different queue offset (ctx+0x41C4). 4 bl callers found, none yet identified.
            Object(NonMatching, "game/SendQueueMessage2.c"),  # MaybeSendQueueMessage2 (was fn_80079E50): identical shape to MaybeSendQueueMessage at a different queue offset (ctx+0x41A4), same accepted instruction-scheduling gap. 2 bl callers found, neither yet identified.
            Object(NonMatching, "game/SendBlockingQueueMessage.c"),  # MaybeSendBlockingQueueMessage (was fn_8007A444): same shape/gap as MaybeSendQueueMessage but flags=OS_MESSAGE_BLOCK, queue at ctx+0x1A70. 1 bl caller found, not yet identified.
            Object(Matching, "game/sweep/sweep_80086624.c"),
            Object(Matching, "game/sweep/sweep_80087868.c"),
            Object(NonMatching, "game/InterpolateEasedValue.c"),  # MaybeInterpolateEasedValue (was fn_8008A840): 5/29 words differ (2 register-scheduling gaps, see file's own comment) - interpolates ctx+0x68..+0x70 using an eased ratio via fn_80140A30. No bl callers found, likely function-pointer-table referenced.
            Object(Matching, "game/sweep/sweep_8008ADFC.c"),
            Object(Matching, "game/SetSoundSourceParams.c", extra_cflags=["-schedule off"]),  # MaybeSetSoundSourceParams (was fn_8008AE7C): TRUE 100%, 5/5 instructions byte-identical. Needed -schedule off to stop MWCC's instruction scheduler from hoisting the independent subtract ahead of the first store - see file's own comment. Sound-source param setter, called from game/ConfigureSoundSource.c; sets a sound handle's own +8 field verbatim, +0xC to param1-lbl_8029E6F4.
            Object(Matching, "game/ConditionalHeapFree.c"),  # MaybeConditionalHeapFree (was fn_8008AEBC): true 100% - GameHeapFree(ptr) only if ptr is non-NULL. 2 bl callers found, neither yet identified.
            Object(Matching, "game/BocapState_2.c"),  # MaybeUpdateBocapState: true 100% - per-frame update sibling of MaybeExitBocapState, split due to non-contiguous addresses.
            Object(Matching, "game/BocapState.c"),
            Object(Matching, "game/sweep/sweep_8008C654.c"),
            Object(Matching, "game/SetSlotVec3Field.c"),  # MaybeSetSlotVec3Field (was fn_8008DD60): true 100% - copies a Vec3 into one of 2 field slots (+0x74/+0x80) of a nested struct at ctx+0x74, depending on mode. Only 1 bl caller found (0x8002EB2C, unidentified).
            Object(Matching, "game/BindStateTexture.c"),  # MaybeBindStateTexture (was fn_8008EBAC): true 100% - binds one of 2 texture IDs from a nested struct at ctx+0x74 depending on a flag byte. No bl callers found, likely function-pointer-table referenced.
            Object(Matching, "game/InitTargetLockState.c"),  # MaybeInitTargetLockState (was fn_8008FDF4): true 100% - clears ctx->0x74's +0x1E byte and sets its +0x1C field from fn_8005A3B0(target->0x14) if target given, else -1.
            Object(Matching, "game/TryClaimFlaggedSlot.c"),  # MaybeTryClaimFlaggedSlot (was fn_800901D0): true 100% - one-shot flag-claim helper (byte at +2), no direct bl callers found, likely function-pointer-table referenced.
            Object(Matching, "game/sweep/sweep_80094BD0.c"),
            Object(Matching, "game/TryClaimFlaggedSlot2.c"),  # MaybeTryClaimFlaggedSlot2 (was fn_80094F14): true 100% - byte-for-byte identical shape to MaybeTryClaimFlaggedSlot at a different address, no direct bl callers found, likely function-pointer-table referenced.
            Object(Matching, "game/NewGameSetup.c"),  # StartNewGameSetup/SeedNewGameRandomOrder (were fn_800985CC/fn_800987B8), both verbatim-confirmed via direct disasm diff against retail - true 100% (every diff is the standard SDA-relocation/unresolved-bl class, zero logic differences). The real "Start a game" confirm-action, called from ConfirmMainMenuSelection (game/HubTransition.c) once the user confirms the real main menu's first item. See HubTransition.c's own top comment for the full traced chain (main menu -> confirm delay -> this file -> state 1 router -> real gameplay). Uses MTRandom (game/MTRandom.c), the game's real Mersenne Twister PRNG.
            Object(Matching, "game/GetLevelStateByte.c"),  # MaybeGetLevelStateByte (was fn_80098A5C): true 100% - returns lbl_8029C188's own +1 byte field if non-NULL, else 0. 1 bl caller found (0x80093E80), not yet identified.
            Object(Matching, "game/sweep/sweep_8009B50C.c"),
            Object(Matching, "game/sweep/sweep_8009DB04.c"),
            Object(Matching, "game/EndingState.c"),
            Object(Matching, "game/GetEndingStateByte.c"),  # MaybeGetEndingStateByte (was fn_800A0280): true 100% - byte-identical shape to MaybeGetLevelStateByte at a different sbss slot. Sole caller at 0x8002A1F0. Merged with its address-contiguous neighbor MaybeDrawBoundTextureQuad (was fn_800A029C, formerly game/DrawBoundTextureQuad.c): true 100% - binds a texture from a nested struct field, sets up 2 Tev stages, flushes channel state, draws a fixed quad. Only 1 bl caller found, reached from a per-substate draw dispatch near MaybeInitEndingState.
            Object(Matching, "game/IsWorkerThreadRunning.c"),  # MaybeIsWorkerThreadRunning (was fn_800A0BB4): true 100% - part of a small worker-thread lifecycle cluster with MaybeResumeWorkerThread/MaybeCreateWorkerThread (all 3 contiguous, now merged into this same file). Merged with address-contiguous neighbors MaybeResumeWorkerThread (was fn_800A0BF0, formerly game/ResumeWorkerThread.c): true 100% - same worker-thread cluster; and MaybeCreateWorkerThread (was fn_800A0C2C, formerly game/CreateWorkerThread.c): true 100% - allocates the worker thread's combined stack+OSThread block and creates it running fn_800A0CBC (thread body itself not yet ported, 0x388 bytes).
            Object(Matching, "game/sweep/sweep_800A20B4.c"),
            Object(Matching, "game/SetTevPresetA.c"),  # MaybeSetTevPresetA/MaybeSetTevPresetB (were fn_800A5084/fn_800A5148): both true 100% - Tev-preset config siblings of MaybeInitTevSlotPresets. Merged with its address-contiguous neighbor MaybeSetTexturedBlendState (was fn_800A51F0, formerly game/SetTexturedBlendState.c, real address 0x800A51F0, size 0xC0) - graduated from the auto-swept placeholder, still TRUE 100%. Called from 12 real, still-unclaimed sites project-wide. Also lands Thunk_800A52B0/Thunk_800A52D8 (real, tiny wrapper duplicates, both TRUE 100%).
            Object(Matching, "game/DrawQuad.c"),  # DrawQuad/DrawColoredQuad (were fn_800A5A48/fn_800A5924), both true 100% (raw-byte verified: exactly 1 of 73/54 words differs in each, the standard unresolved-bl-to-GXBegin relocation placeholder) - the game's fundamental 2D textured-quad UI primitives (~119/~34 call sites project-wide), found tracing DrawText/LayoutTextLine's own quad-drawing technique back to its source. Real vertex layout re-derived twice: first guess (4 independent screen corners) was wrong, re-checked via full disasm - it's really a 2-corner screen rect + 2-corner UV rect, drawn TL/TR/BR/BL with POS3s16+TEXCOORD2s16 (+COLOR4u8 for the colored variant). Added GXPosition3s16 to dolphin/gx/GXVert.h (real SDK function, confirmed against ac-decomp's reference GXVert.h) and a new dolphin/gx/GXEnum.h (real GXBool/GXPrimitive/GXVtxFmt enums ported from the reference decomp, replacing a raw 0x80 literal this project had never had a proper header for) as part of this - GXBegin's signature was s32/s32 before, now uses the real GXPrimitive/GXVtxFmt types; also found and fixed a real duplicate GXBool/GX_TRUE/GX_FALSE definition already sitting in GXFifo.h (now includes GXEnum.h instead of redefining them).
            Object(Matching, "game/sweep/sweep_800AE5AC.c"),
            Object(Matching, "game/sweep/sweep_800B7C14.c"),
            Object(Matching, "game/ReturnThirdArg.c"),  # MaybeReturnThirdArg (was fn_800B7C90): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg2.c"),  # MaybeReturnThirdArg2 (was fn_800B7C98): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg3.c"),  # MaybeReturnThirdArg3 (was fn_800B7CA0): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg4.c"),  # MaybeReturnThirdArg4 (was fn_800B7CA8): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg5.c"),  # MaybeReturnThirdArg5 (was fn_800B7CB0): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/DrawTripledQuadStream.c"),  # MaybeDrawTripledQuadStream (was fn_800B7CB8): true 100% - dropping the redundant `& 0xFFFC` mask on `count * 4` fixed the GXBegin-arg-staging prologue (see file comment). Draws a GX_QUADS stream, writing each of 8 u16 fields per 0x10-byte source record to the GX FIFO 3 times before advancing. Part of the same per-type callback table as the ReturnThirdArg cluster.
            Object(Matching, "game/DrawAlternatingQuadStream.c"),  # MaybeDrawAlternatingQuadStream (was fn_800B7DDC): true 100% - same shape as MaybeDrawTripledQuadStream but writes each field an alternating 3/2 number of times; same GXBegin mask fix.
            Object(Matching, "game/DrawSparseQuadStream.c"),  # MaybeDrawSparseQuadStream (was fn_800B7EE0): true 100% - same shape but writes each field an alternating 3/1 number of times; same GXBegin mask fix.
            Object(Matching, "game/ReturnThirdArg6.c"),  # MaybeReturnThirdArg6 (was fn_800B7FC4): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg7.c"),  # MaybeReturnThirdArg7 (was fn_800B7FCC): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg8.c"),  # MaybeReturnThirdArg8 (was fn_800B7FD4): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg9.c"),  # MaybeReturnThirdArg9 (was fn_800B7FDC): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg10.c"),  # MaybeReturnThirdArg10 (was fn_800B7FE4): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/DrawTripledTriStream.c"),  # MaybeDrawTripledTriStream (was fn_800B7FEC): GX_TRIANGLES sibling of MaybeDrawTripledQuadStream, same per-type callback table.
            Object(Matching, "game/DrawAlternatingTriStream.c"),  # MaybeDrawAlternatingTriStream (was fn_800B80E0): GX_TRIANGLES sibling of MaybeDrawAlternatingQuadStream.
            Object(Matching, "game/DrawSparseTriStream.c"),  # MaybeDrawSparseTriStream (was fn_800B81BC): GX_TRIANGLES sibling of MaybeDrawSparseQuadStream.
            Object(Matching, "game/ReturnThirdArg11.c"),  # MaybeReturnThirdArg11 (was fn_800B8280): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg12.c"),  # MaybeReturnThirdArg12 (was fn_800B8288): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg13.c"),  # MaybeReturnThirdArg13 (was fn_800B8290): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg14.c"),  # MaybeReturnThirdArg14 (was fn_800B8298): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg15.c"),  # MaybeReturnThirdArg15 (was fn_800B82A0): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/DrawAscendingQuadStream.c"),  # MaybeDrawAscendingQuadStream (was fn_800B82A8): true 100% - same family as MaybeDrawTripledQuadStream, writes fields 2/3 alternating; same GXBegin mask fix.
            Object(Matching, "game/DrawDoubledQuadStream.c"),  # MaybeDrawDoubledQuadStream (was fn_800B83AC): true 100% - same family, writes each field exactly 2 times; same GXBegin mask fix.
            Object(Matching, "game/DrawDescendingQuadStream.c"),  # MaybeDrawDescendingQuadStream (was fn_800B8490): true 100% - same family, writes fields 2/1 alternating; same GXBegin mask fix.
            Object(Matching, "game/ReturnThirdArg16.c"),  # MaybeReturnThirdArg16 (was fn_800B8554): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg17.c"),  # MaybeReturnThirdArg17 (was fn_800B855C): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg18.c"),  # MaybeReturnThirdArg18 (was fn_800B8564): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg19.c"),  # MaybeReturnThirdArg19 (was fn_800B856C): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg20.c"),  # MaybeReturnThirdArg20 (was fn_800B8574): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/DrawAscendingTriStream.c"),  # MaybeDrawAscendingTriStream (was fn_800B857C): GX_TRIANGLES sibling of MaybeDrawAscendingQuadStream, writes fields 2/3 alternating.
            Object(Matching, "game/DrawDoubledTriStream.c"),  # MaybeDrawDoubledTriStream (was fn_800B8658): GX_TRIANGLES sibling of MaybeDrawDoubledQuadStream, writes each field exactly 2 times.
            Object(Matching, "game/DrawUnrolledDescendingTriStream.c"),  # MaybeDrawUnrolledDescendingTriStream (was fn_800B871C): true 100% - not manually unrolled at the source level; a plain per-record `for` loop that MWCC's own -O4 auto-unroller doubles into retail's mtctr/bdnz main+remainder loop pair. Same 2/1 "Descending" field pattern.
            Object(Matching, "game/ReturnThirdArg21.c"),  # MaybeReturnThirdArg21 (was fn_800B8878): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg22.c"),  # MaybeReturnThirdArg22 (was fn_800B8880): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg23.c"),  # MaybeReturnThirdArg23 (was fn_800B8888): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg24.c"),  # MaybeReturnThirdArg24 (was fn_800B8890): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg25.c"),  # MaybeReturnThirdArg25 (was fn_800B8898): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/SextupledQuadStream.c"),  # MaybeDrawSextupledQuadStream (was fn_800B88A0): true 100% - new 4-field/8-byte record shape, each field written 6 times; same GXBegin mask fix.
            Object(Matching, "game/QuintupledQuadStream.c"),  # MaybeDrawQuintupledQuadStream (was fn_800B89C4): true 100% - same record shape, each field written 5 times.
            Object(Matching, "game/QuadrupledQuadStream.c"),  # MaybeDrawQuadrupledQuadStream (was fn_800B8AC8): true 100% - same record shape, each field written 4 times.
            Object(Matching, "game/TripledSmallQuadStream.c"),  # MaybeDrawTripledSmallQuadStream (was fn_800B8BAC): true 100% - same record shape, each field written 3 times.
            Object(Matching, "game/ReturnThirdArg26.c"),  # MaybeReturnThirdArg26 (was fn_800B8C70): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg27.c"),  # MaybeReturnThirdArg27 (was fn_800B8C78): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg28.c"),  # MaybeReturnThirdArg28 (was fn_800B8C80): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg29.c"),  # MaybeReturnThirdArg29 (was fn_800B8C88): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg30.c"),  # MaybeReturnThirdArg30 (was fn_800B8C90): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/SextupledTriStream.c"),  # MaybeDrawSextupledTriStream (was fn_800B8C98): GX_TRIANGLES sibling of the block E small-record family, 3 fields/6-byte record each written 6 times.
            Object(Matching, "game/QuintupledTriStream.c"),  # MaybeDrawQuintupledTriStream (was fn_800B8D8C): same record shape, each field written 5 times.
            Object(Matching, "game/QuadrupledTriStream.c"),  # MaybeDrawQuadrupledTriStream (was fn_800B8E68): same record shape, each field written 4 times.
            Object(Matching, "game/DrawUnrolledTripledSmallTriStream.c"),  # MaybeDrawUnrolledTripledSmallTriStream (was fn_800B8F2C): true 100% - same fix as MaybeDrawUnrolledDescendingTriStream: plain per-record `for` loop, MWCC's own auto-unroller produces the mtctr/bdnz pair. Same record shape written 3 times.
            Object(Matching, "game/ReturnThirdArg31.c"),  # MaybeReturnThirdArg31 (was fn_800B9088): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg32.c"),  # MaybeReturnThirdArg32 (was fn_800B9090): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg33.c"),  # MaybeReturnThirdArg33 (was fn_800B9098): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg34.c"),  # MaybeReturnThirdArg34 (was fn_800B90A0): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg35.c"),  # MaybeReturnThirdArg35 (was fn_800B90A8): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/QuintupledQuadStream2.c"),  # MaybeDrawQuintupledQuadStream2 (was fn_800B90B0): true 100% - byte-identical shape to MaybeDrawQuintupledQuadStream at a different address; same GXBegin mask fix.
            Object(Matching, "game/QuadrupledQuadStream2.c"),  # MaybeDrawQuadrupledQuadStream2 (was fn_800B91B4): true 100% - byte-identical shape to MaybeDrawQuadrupledQuadStream at a different address.
            Object(Matching, "game/TripledSmallQuadStream2.c"),  # MaybeDrawTripledSmallQuadStream2 (was fn_800B9298): true 100% - byte-identical shape to MaybeDrawTripledSmallQuadStream at a different address.
            Object(Matching, "game/DrawUnrolledDoubledQuadStream.c"),  # MaybeDrawUnrolledDoubledQuadStream (was fn_800B935C): true 100% - plain per-record `for` loop (like MaybeDrawUnrolledDescendingTriStream) plus a hoisted-address perturbation that retargets MWCC's auto-unroll-factor heuristic from 8 to 2. Same 4-field/8-byte "Doubled" record.
            Object(Matching, "game/ReturnThirdArg36.c"),  # MaybeReturnThirdArg36 (was fn_800B94A0): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg37.c"),  # MaybeReturnThirdArg37 (was fn_800B94A8): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg38.c"),  # MaybeReturnThirdArg38 (was fn_800B94B0): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg39.c"),  # MaybeReturnThirdArg39 (was fn_800B94B8): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/ReturnThirdArg40.c"),  # MaybeReturnThirdArg40 (was fn_800B94C0): true 100% - trivial pass-through callback, part of the 40-instance dispatch-table-default cluster (see game/ReturnThirdArg.c).
            Object(Matching, "game/QuintupledTriStream2.c"),  # MaybeDrawQuintupledTriStream2 (was fn_800B94C8): byte-identical shape to MaybeDrawQuintupledTriStream at a different address.
            Object(Matching, "game/QuadrupledTriStream2.c"),  # MaybeDrawQuadrupledTriStream2 (was fn_800B95A4): byte-identical shape to MaybeDrawQuadrupledTriStream at a different address.
            Object(Matching, "game/DrawUnrolledTripledSmallTriStream2.c"),  # MaybeDrawUnrolledTripledSmallTriStream2 (was fn_800B9668): true 100% - byte-identical shape to MaybeDrawUnrolledTripledSmallTriStream at a different address, same fix.
            Object(Matching, "game/DrawUnrolledDoubledTriStream.c"),  # MaybeDrawUnrolledDoubledTriStream (was fn_800B97C4): true 100% - GX_TRIANGLES sibling of MaybeDrawUnrolledDoubledQuadStream, same auto-unroll-factor fix (plus an extra address-taken-loop-index perturbation this record size needed). This is the last function in the 0x800B7C90-0x800B98D8 per-type callback table region.
            Object(Matching, "game/sweep/sweep_800B9C20.c"),
            Object(Matching, "game/sweep/sweep_800BA768.c"),
            Object(Matching, "game/HistoryRingBuffer.c"),  # MaybeAdvanceHistoryRing (was fn_800BAE60): true 100% - "drop oldest, shift the rest down" ring-buffer advance.
            Object(Matching, "game/sweep/sweep_800BAF1C.c"),
            Object(Matching, "game/sweep/sweep_800BC148.c"),
            Object(Matching, "game/sweep/sweep_800BEC50.c"),
            Object(Matching, "game/MaybeMarkSlotType2.c"),  # MaybeMarkSlotType2 (was fn_800BED98): true 100%.
            Object(Matching, "game/AllocViewportState.c"),  # MaybeAllocViewportState (was fn_800BF040): true 100% - allocates+inits a 0x2C-byte block with default 640x480 dimensions and a value from fn_8007C38C(1). 5 bl callers found, none yet identified.
            Object(Matching, "game/SoundTestState.c"),
            Object(Matching, "game/fabsf.c"),  # standalone (non-inlined) fabsf, true 100% - written as asm ps_abs+blr; called from an undecompiled box/point distance-check routine (fn_800CAFAC).
            Object(Matching, "game/sweep/sweep_800CB970.c"),
            Object(Matching, "game/AmbientSoundChannel.c"),  # MaybeUpdateAmbientSoundChannel/MaybeGetAmbientSoundChannel/MaybeSetAmbientSoundChannel (real fn_800CBA54/fn_800CBB44/fn_800CBB78), true 100% (raw-byte verified - this claim was previously stale/false for the first 2 functions, now fixed: MaybeGetAmbientSoundChannel wasn't a getter at all, and MaybeUpdateAmbientSoundChannel needed the array base cached into a local pointer to match retail's r31 reuse across calls): a small acquire/fade/release state machine driving one persistent ambient sound channel through the real MaybeAcquireSoundChannel/MaybeSetSoundChannelVolume/MaybeReleaseSoundChannel, confirmed via disasm. Called by nearly every game state's exit handler (MaybeSetAmbientSoundChannel(_, 0) to stop it) and once directly from MaybeInitVsSetupState; likely also driven through a not-yet-found per-frame callback table.
            Object(NonMatching, "game/AmbientSoundChannel_2.c"),  # MaybePlayAmbientTrack (was fn_800CC690): loads and starts an ambient/music track on a given channel slot - found while chasing the language-select screen's sound-effects path (called twice from GameBoot.c right after the language-select confirm). Reveals g_ambientSoundChannelState is really an 8-entry array (0x40/8), not the single-slot struct AmbientSoundChannel.c's own comment assumes - not reconciled into one shared type yet. Real logic derived via m2c, not yet independently byte-diffed; several sub-calls not landed themselves.
            Object(Matching, "game/sweep/sweep_800CBD38.c"),
            Object(Matching, "game/InvokeMarkerCallbackA.c"),  # MaybeInvokeMarkerCallbackA (was fn_800CC28C): true 100% - transparent forwarding wrapper adding a fixed flags=0x7F 3rd arg to fn_800CD31C. 4 bl callers found. Merged with its address-contiguous neighbor MaybeInvokeMarkerCallbackB (was fn_800CC2B0, formerly game/InvokeMarkerCallbackB.c): true 100% - byte-identical to MaybeInvokeMarkerCallbackA at a different address, 130+ bl callers found across nearly the whole binary.
            Object(Matching, "game/sweep/sweep_800CC500.c"),
            Object(Matching, "game/InvokeMarkerCallbackC.c"),  # MaybeInvokeMarkerCallbackC (was fn_800CC5BC): true 100% - same shape as A/B but targets fn_800CD3C8 with flags=0x40. 2 bl callers found.
            Object(Matching, "game/sweep/sweep_800CD004.c"),
            Object(NonMatching, "game/InvokeMarker.c"),  # MaybeInvokeMarker (was fn_800CD31C): logic/relocations confirmed correct (see file's own comment for the stack-layout gap) - copies a 3-word constant and a Y-negated position onto the stack, forwards them plus flags to fn_80119B10 (itself gated behind a debug/marker-enable flag, disabled by default). 2 bl callers found (MaybeInvokeMarkerCallbackA/B).
            Object(Matching, "game/SetTextWindowBuffer.c"),
            Object(Matching, "game/HeapFreeThunk.c"),
            Object(Matching, "game/sweep/sweep_800E0170.c"),
            Object(Matching, "dolphin/dsp/dsp.c", mw_version="GC/1.2.5n"),  # DSPCheckMailToDSP/DSPCheckMailFromDSP already landed; added DSPReadMailFromDSP (was fn_800E1DA8) and DSPSendMailToDSP (was fn_800E1DC0), both TRUE 100%, direct pikmin2 ports (byte-identical-SDK match) - found while landing game/DspCommand.c's own DSPSendMailToDSP call.
            Object(NonMatching, "game/UnlinkActiveNode.c"),  # MaybeUnlinkActiveNode (was fn_800E2748): real logic 100% correct, 2/37 instructions differ - an independent-instruction scheduling tie-break. Confirmed genuinely unfixable via source this pass (~10 manual C variants including literal hardware-register asm blocks, plus ~36000 decomp-permuter iterations, best score 75/210 - see the file's own comment for the full account); not chased further. Unlinks a node from a doubly-linked list (next+0x38/prev+0x3C) headed by lbl_8029C4A0/tailed by lbl_8029C49C. 4 bl callers, clustered at 0x800E2200-0x800E2338, none yet identified.
            Object(NonMatching, "dolphin/gx/GXFrameBuf_3.c", mw_version="GC/1.2.5n"),  # GXClearBoundingBox: real logic 100%, direct pikmin2 port. Compiler-version fix applied (was game/sweep GC/2.7) - 12 diffs remain, real residual __GXData-load-scheduling gap (same class as GXSetClipMode/GXSetFieldMask, both confirmed still real after their own version checks), not chased. CONFIRMED not source-fixable: dedicated permuter target run 9,000+ iterations, zero improvement over baseline - see file's own comment. Real address 0x800ED2F0. Own file since not contiguous with GXFrameBuf.c/GXFrameBuf_2.c.
            Object(NonMatching, "dolphin/gx/GXTexture_3.c"),  # GXGetTexObjFmt/GXGetTexObjMipMap: both true 100%, direct pikmin2 ports (bar GXGetTexObjMipMap's real -O4 shape, see its own comment). GXGetTexObjLODAll (no reference source, reconstructed from disasm - 59.1% fuzzy, starting point not confirmed match) and GXLoadTexObjPreLoaded (direct pikmin2 port, real logic matches, 70.4% fuzzy - real stack-frame/register-CSE scheduling gap, see its own comment) extend this file to 0x800EE128. Real addresses 0x800EDEA8/0x800EDEB0/0x800EDEC8/0x800EDFAC. Own file since not contiguous with GXTexture.c/_2.c's claims.
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/mainloop.c", mw_version="GC/2.6"),  # TRKNubMainLoop: real logic/control-flow 100% verbatim (24/62 instrs off, all one root cause). All callees (TRKGetNextEvent/TRKGetBuffer/TRKDispatchMessage/TRKTargetInterrupt/TRKTargetSupportRequest/TRKDestructEvent/TRKGetInput/TRKTargetStopped/TRKTargetContinue) already have confirmed real addresses in symbols.txt even where their own C bodies aren't independently landed yet (same as InitMetroTRK calling InitMetroTRKCommTable by name only). Gap: gTRKInputPendingPtr is real .bss (not .sbss) in symbols.txt, but our compile still auto-places it as sda21-addressable (1-instr lwz) where retail uses far 3-instr lis+addi+lwz addressing - same small-vs-far addressing threshold class of gap as TRK_mainError/lc_base elsewhere in this project, not chased.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/nubevent.c", mw_version="GC/2.6"),  # TRKPostEvent/TRKGetNextEvent/TRKInitializeEventQueue all confirmed truly 100% via raw instruction-word comparison; objdiff-cli's branch-target display can show false-positive mismatches comparing two separately-compiled (unlinked) .o files even when bytes are identical - always verify with raw bytes, not the tool's displayed diff, when a mismatch looks like just a branch immediate
            Object(Matching, "game/SetTrkDispatchWord.c", extra_cflags=["-sdata 0", "-sdata2 0"]),  # MaybeSetTrkDispatchWord (was fn_800F4690): true 100% - trivial setter for lbl_8026D270, a real .bss word (not .sbss) right after dispatch.c's own claimed range - -sdata/-sdata2 forced to 0 so MWCC emits real far addressing instead of an sda21 relocation the linker then rejects. 2 bl callers found, neither yet identified. Merged with its address-contiguous neighbor MaybeGetTrkDispatchWord (was fn_800F469C, formerly game/GetTrkDispatchWord.c): true 100% - trivial getter for the same lbl_8026D270 word, immediately after the setter. No bl callers found.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/mutex_TRK.c", mw_version="GC/2.6"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/InitTRKTargetInfo.c", mw_version="GC/2.6"),  # MaybeInitTRKTargetInfo (was fn_800F5E70): gTRKBigEndian small-vs-far addressing gap (same documented class as TRK_mainError/lc_base/gTRKInputPendingPtr, see file's own comment) - fills a 7-byte TRK target-descriptor struct (CPU family/endian/int/double size fields). 1 bl caller found, not yet identified.
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/dispatch.c", mw_version="GC/2.6"),  # Tried the GC/1.2.5n compiler-version fix that helped elsewhere in this audit (see kero_compiler_version_regression_found memory) - made TRKDispatchMessage worse (29 diffs / length 128 vs 132, vs the previous 22-ish under GC/2.7 after the naming fixes), reverted. TRKInitializeDispatcher/TRKDispatchMessage (see file's own big comment): real dispatch is NOT pikmin2's switch statement but a 32-entry function-pointer jump table (MaybeDispatchTable, .data:0x8025A448) bounds-checked against MaybeDispatchTableSize (.bss:0x8026D268) - confirmed via disasm, not guessed. Both functions' real logic is 100% correct; both share the same MaybeDispatchTableSize small-vs-far-addressing threshold gap (same class as TRK_mainError/lc_base elsewhere; re-tried this session with `volatile` on the field and a bare-u32 instead of the 2-field struct, neither changed the addressing, consistent with it being a whole-link .sbss-aggregate threshold decision, not a per-file one), and TRKDispatchMessage additionally has one redundant clrlwi mask retail emits that MWCC optimizes away here. Freshly re-verified this session via raw_bytes_match: TRKDispatchMessage 20 raw diffs (length 132 real vs 124 ours), TRKInitializeDispatcher 5 raw diffs (length 24 real vs 16 ours) - both gaps are exactly the 2 documented classes, nothing else differs. Tried several manual C-level variants on the bounds check (reversed operand order, explicit (u32) cast, a separate cmd&0xFF local, an s32 table-size field, a volatile cmd local) - none reproduced the mask, several made things worse (operand-order/signedness changes alter the emitted compare instruction itself). Ran the permuter seriously this session (isolated single-function base.c per this project's standing rule, ~11,300 iterations, well past the prior 450-iteration attempt and in line with this project's other closed-out permuter efforts) - it found only false-lead candidates that mask MaybeDispatchTableSize (the wrong operand, a u32 that's already provably in-range) instead of cmd, which lower the crude text-diff score without producing real matching bytes; it never touched cmd itself, since cmd is providably zero-extended for every source shape tried (lbz always zero-fills the top 24 bits, so MWCC's optimizer correctly elides the mask no matter how it's spelled in C) - genuinely not reachable from source alone with this compiler, same class as several other closed-out -O4-optimizer-decision gaps in this project. 15 of 32 table slots point to distinct not-yet-independently-landed handler functions (several behaviorally identified this session, see file comment), referenced by address only.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/mpc_7xx_603e.c", mw_version="GC/2.6"),  # TRKSaveExtended1Block/TRKRestoreExtended1Block, both true 100% (pure verbatim asm). gTRKCPUState's real size (0x430) is bigger than what these two functions alone touch - other, not-yet-ported code also references it.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/targimpl_5.c", mw_version="GC/2.6"),  # TRK_flush_cache, true 100%, pure verbatim asm - own file since not contiguous with the rest of the deferred targimpl.c cluster.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/targimpl_2.c", mw_version="GC/2.6"),  # __TRK_get_MSR, true 100% - split out of targimpl.c (deferred cluster) since this one function is trivial/self-contained. Merged with its address-contiguous neighbor (formerly game/targimpl_4.c, not adjacent in this list due to the intervening non-contiguous targimpl_3.c below): TRK_ppc_memcpy/TRKInterruptHandler/TRKExceptionHandler/TRKTargetSetInputPendingPtr/TRKInterruptHandlerEnableInterrupts/TRKSwapAndGo: all true 100%, pure verbatim asm. Expanded TRKState with gpr[32]/lr/ctr/xer/dar/dsisr/inputActivated, all confirmed real offsets via disasm. Two same-file forward asm branches (`b TRKInterruptHandlerEnableInterrupts` from TRKSwapAndGo; `bne TRKExceptionHandler` from TRKInterruptHandler) each needed an explicit extern prototype before use - MWCC's asm-block label resolution doesn't see a later same-file definition without one, unlike a genuinely cross-file branch target. TRKExceptionHandler/TRKInterruptHandler use gTRKExceptionStatus/gTRKSaveState/gTRKCPUState/TRK_saved_exceptionID with raw hex offsets rather than pikmin2's struct-member asm syntax (StopInfo_PPC exceptionInfo{PC@0,exceptionID@8}+exceptionDetected@0xd; Default_PPC{GPR[32]@0,PC@0x80,LR@0x84,CR@0x88,CTR@0x8c,XER@0x90}; ProcessorState_PPC{transport_handler_saved_ra@0x42c,Extended1.exceptionID@0x2f8}, all confirmed via disasm), matching this file's existing convention. TRK_saved_exceptionID needed scope:global (was scope:local, only 2 bytes, contiguous right before gTRKState). TRK_ppc_memcpy prepended (contiguous, was previously the boundary with targimpl_2.c's own __TRK_set_MSR).
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/targimpl_3.c", mw_version="GC/2.6"),  # TRKTargetStopped/TRKTargetSetStopped, both true 100% - reuses the gTRKState/TRKState.isStopped field established by dolphin_trk_impl.c (now shared via trk.h). Own file since non-contiguous with the rest of the deferred targimpl.c cluster.
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/targimpl_8.c", mw_version="GC/2.6"),  # Tried the GC/1.2.5n compiler-version fix that helped elsewhere in this audit (see kero_compiler_version_regression_found memory) - made this file WORSE (126 diffs / length 520 vs 532, vs the previously-documented 16/131-instruction gap under GC/2.7), reverted. This file's extensively-verified GC/2.7 state (4 real bugs found+fixed, ~11000 permuter iterations) stands. TRKTargetSupportRequest: real logic 100% verbatim ported from pikmin2's real source, confirmed via m2c/disasm - 4 real bugs found and fixed along the way (gTRKCPUState.Default.GPR[3..6]/PC map to gTRKCPUState.gpr[3..6]/lr, a real global SEPARATE from gTRKState despite the similar name - see kero_dvd_recovery-style naming-collision class; the WriteFile/ReadFile branch's `length` must be passed as the raw GPR[5] pointer, not dereferenced into a local first; `ioResult` is real 1-byte storage (u8, not the 4-byte DSIOResult enum under -enum int); fn_800F4CA8's fd param is real u8, needs an explicit truncation cast pikmin2's literal C doesn't show). Needed -use_lmw_stmw on to match retail's inline stmw/lmw prologue/epilogue (not the _savegpr/_restgpr runtime-helper calls MWCC defaults to). Remaining gap (16/131 instructions, tried ~11000 permuter iterations plus several hand C-level variants, no improvement past this): `commandId` (and consequently the WriteFile/ReadFile branch's `length` pointer) lands in r27 here vs retail's r28 - a pure register-numbering swap, every actual instruction/opcode/operand otherwise identical. fn_800F495C/fn_800F483C/fn_800F46AC/fn_800F4CA8 (HandleOpenFileSupportRequest/HandleCloseFileSupportRequest/HandlePositionFileSupportRequest/TRKSuppAccessFile) not independently decompiled, referenced by address only.
            Object(Matching, "game/GetTrkCpuStateField0x80.c"),  # MaybeGetTrkCpuStateField0x80 (was fn_800F598C): true 100% - pure getter for gTRKCPUState's own +0x80 field. Likely the saved LR slot immediately after the 32-GPR array (32*4=0x80), per targimpl_8.c's own comment on gTRKCPUState's layout, but not independently confirmed.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/targimpl_7.c", mw_version="GC/2.6"),  # TRKPostInterruptEvent: true 100%. TRKTargetReadInstruction (pikmin2 Address: 0x800BF5F8, own real function there) kept as its own static function here too and correctly gets fully inlined away at this sole call site by -inline auto, matching retail exactly - confirmed via disasm before writing (calls TRKTargetAccessMemory directly with the literal MEMACCESS_UserMemory/TRUE args). TRKTargetInterrupt (prepended, exactly contiguous): true 100% (raw_bytes_match confirmed). TRKTargetEnableTrace/TRKTargetStepDone/TRKTargetDoStep/TRKTargetCheckStep (all pikmin2 Address: N/A) written as their own static functions matching pikmin2's source, fully re-inlined by -inline auto exactly like retail (DSSTEP_OverCount's real 0x10 value, not a guessed 1, confirmed via m2c). Two real divergences found and fixed via disasm, not guessed: (1) `gTRKState.isStopped = TRUE/FALSE` is set directly inline, NOT via a `TRKTargetSetStopped()` call like pikmin2's literal source - that function lives in a different translation unit (targimpl_3.c), so -inline auto can't fold a cross-TU call even though it's trivial; (2) `TRKStepStatus.type` is a real single-byte field (`lbz`, not `lwz`) despite pikmin2 declaring it as the 4-byte `DSStepOptions` enum - all `DSSTEP_*` values fit in a byte. TRKDoNotifyStopped (renamed from fn_800F4F84 via structural match - real body calls TRKGetFreeBuffer/TRKReleaseBuffer/TRKRequestSend plus TRKTargetAddStopInfo-or-TRKTargetAddExceptionInfo depending on commandID, all confirmed via m2c but NOT landed, real sizes diverge from pikmin2's listed sizes so each needs its own dedicated m2c pass) referenced by real address only.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/targimpl_9.c", mw_version="GC/2.6"),  # MaybeTrkUnimplementedTrap1-4 (were fn_800F69E0/E8/F0/F8): true 100%, 4 byte-identical `trap; blr` stubs sandwiched between TRKValidMemory32 and InitMetroTRK. Trap3 (fn_800F69F0) is called from fn_800F73F8 with r3=0xd3/r4=ptr as if it returns a DSError, but its body always traps - real semantics/name unconfirmed, likely an "unimplemented on this target" TRK protocol handler that's dead in practice since TRK message dispatch only runs with a debugger attached.
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/targimpl_6.c", mw_version="GC/2.6"),  # TRKTargetAccessMemory: true 100% (raw_bytes_match confirmed). Needed -use_lmw_stmw on to get retail's inline stmw/lmw prologue/epilogue instead of MWCC's default _savegpr_25/_restgpr_25 runtime-helper calls - every other instruction in the function was already byte-identical. Needed a real (not raw-byte-array) TRKExceptionStatus struct type, local to this file, so a genuine C struct assignment reproduces the confirmed 4-word inline copy/restore rather than risking a real memcpy() call. gTRKCPUState.Extended1.MSR is at real offset 0x1f8 - confirmed via disasm, NOT the ~0x1cc a hand-computed Default_PPC+Float_PPC+Extended1 struct-arithmetic offset would give (there's an unexplained systematic +4 discrepancy versus pikmin2's own ppc_reg.h layout, also seen in TRKInterruptHandler's Extended1.exceptionID@0x2f8 vs a hand-computed 0x2f4 - always use disasm-confirmed offsets for this struct, never hand arithmetic). TRKValidMemory32: real logic 100% correct (verified via disasm - same DS_NoError/DS_InvalidMemory outcome for every real input), documented partial, still 288/292 real bytes (was 684): m2c confirmed the real control flow has no `for` loop at all (direct gTRKMemMap[0] access, gTRKMemMap renamed from lbl_80163918, real SDK data verbatim from pikmin2's own memmap.h with exactly 1 entry here), but writing it that way self-recursively inlines under -O4 (1176 bytes - a small loopless self-recursive function reads as trivially inlinable); `#pragma dont_inline on` (already used elsewhere in this project for the same class of problem) fixes that, and unexpectedly keeping pikmin2's literal `for` loop form (combined with dont_inline) lands closer to real than the loop-free form, since the loop-free version over-eagerly constant-folds away the readable/writeable checks. Remaining ~4-byte gap is relocation-half ordering + one enum-compare instruction form, not chased further; -use_lmw_stmw on does not affect this function (no multi-GPR save/restore in its body).
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/dolphin_trk_impl.c", mw_version="GC/2.6"),  # TRKInitializeTarget: 12/20 instructions match, real logic 100% correct (gTRKState.msr/.isStopped both perfect, using real far @ha/@l addressing since the struct is too big for sda21). Only gap is lc_base (a 4-byte extern) landing in .sbss in our compile vs retail's far addressing - same class of gap as TRK_mainError in main_TRK.c, not chased. InitMetroTRK: true 100%, pure verbatim asm - real pikmin2 source is a DIFFERENT file (dolphin_trk.c) but landed here since its address is contiguous with TRKInitializeTarget's, matching this file's existing precedent of merging sources for address-contiguity reasons. TRKTargetTranslate: true 100%, appended (contiguous with this file's end) - real, CONFIRMED structural simplification versus pikmin2's literal source: retail is missing the `if (val >= 0x7E000000 && val <= 0x80000000) return val;` branch entirely, not an omission on our part.
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/main_TRK.c", mw_version="GC/2.6"),  # TRK_main: real logic/call order 100% correct (12/17 instructions match) - our compile places the 4-byte static TRK_mainError in .sbss (sda21-addressable, 1 instruction/ref) while retail's real build keeps it out of small-data (far lis+stw, 2 instructions/ref) - a real compile-flag/threshold difference, not chased further. TRKInitializeNub/TRKNubMainLoop referenced but not ported. TRKLoadContext: true 100% (raw_bytes_match confirms the 2 displayed mismatches are objdiff-cli display artifacts, not real).
            Object(Matching, "game/PersistentGameState.c"),  # Real backing storage for a 0x2E42C-byte .bss region, previously an unclaimed auto blob - see this file's own top comment. .bss content is zero-initialized so this is byte-exact by construction as long as sizes are correct.
            Object(Matching, "game/DolphinRuntimeState.c"),  # Real backing storage for a 0x7D20-byte .bss region, same rationale as game/PersistentGameState.c - see this file's own top comment.
            Object(Matching, "game/OSInternalStateGap1a.c", extra_cflags=["-sdata 12", "-sdata2 12"]),  # Real backing storage for the unclaimed .sbss sub-range 0x8029C060-0x8029C200 (between main.c and dolphin/os/OSAlarm.c's own AlarmQueue claim). This SDK-rich region is split into one file per contiguous run of not-already-owned bytes, rather than a single consolidated "OSInternalState.c" (that merge created a real cyclic link-order dependency, even fully static - each of the original 6 gaps sits between a DIFFERENT fixed pair of neighboring files, so merging gaps forces one node to be adjacent to multiple neighbor-pairs at once) or one file per original gap (3 scope:local fields inside the original gap1 - AlarmQueue/__OSArenaHi/InterruptHandlerTable - are each already real statics in their own owning file and need their storage claimed there, not here). -sdata/-sdata2 raised from the project default of 0 to 12 so lbl_8029C15C (a real 12-byte s16[6], see game/NewGameSetup.c's own extern) compiles into .sbss, matching retail's sda21-relative relocation from unclaimed passthrough code.
            Object(Matching, "game/OSInternalStateGap1b.c"),  # Real backing storage for the unclaimed .sbss sub-range 0x8029C208-0x8029C218 (between dolphin/os/OSAlarm.c's AlarmQueue claim and dolphin/os/OSArena.c's __OSArenaHi claim) - see game/OSInternalStateGap1a.c's own top comment.
            Object(Matching, "game/OSInternalStateGap1c.c"),  # Real backing storage for the unclaimed .sbss sub-range 0x8029C21C-0x8029C230 (between dolphin/os/OSArena.c's __OSArenaHi claim and dolphin/os/OSInterrupt.c's InterruptHandlerTable claim) - see game/OSInternalStateGap1a.c's own top comment.
            Object(Matching, "game/OSInternalStateGap1d.c"),  # Real backing storage for the unclaimed .sbss sub-range 0x8029C234-0x8029C248 (right after dolphin/os/OSInterrupt.c's InterruptHandlerTable claim) - see game/OSInternalStateGap1a.c's own top comment.
            Object(Matching, "game/OSInternalStateGap3a.c"),  # Real backing storage for the unclaimed .sbss sub-range 0x8029C274-0x8029C288 (between dolphin/os/OSResetSW.c and dolphin/os/OSThread.c's own RunQueueBits/RunQueueHint/Reschedule claim) - see game/OSInternalStateGap1a.c's own top comment.
            Object(Matching, "game/OSInternalStateGap3b.c"),  # Real backing storage for the unclaimed .sbss sub-range 0x8029C2A0-0x8029C2B8 (right after dolphin/os/init/__start.c's own Debug_BBA claim) - see game/OSInternalStateGap1a.c's own top comment.
            Object(Matching, "game/OSInternalStateGap4a.c"),  # Real backing storage for the unclaimed .sbss sub-range 0x8029C2C4-0x8029C3BC (between dolphin/dvd/dvdlow.c and dolphin/vi/vi.c's own CurrTvMode claim) - see game/OSInternalStateGap1a.c's own top comment.
            Object(Matching, "game/OSInternalStateGap4b.c"),  # Real backing storage for the unclaimed .sbss sub-range 0x8029C3C0-0x8029C4B0 (right after dolphin/vi/vi.c's own CurrTvMode claim, ending well before dolphin/gx/GXFifo.c's start) - see this file's own top comment for the resetFuncRegistered$70 buffer-adjacency finding.
            Object(Matching, "game/OSInternalStateGap5.c", extra_cflags=["-sdata 12", "-sdata2 12"]),  # Real backing storage for the unclaimed .sbss gap 0x8029C4F0-0x8029C510 (between dolphin/gx/GXFifo.c and Runtime.PPCEABI.H/global_destructor_chain.c) - see game/OSInternalStateGap1a.c's own top comment. -sdata/-sdata2 raised to 12 so DrawDoneQueue (a real 12-byte struct referenced via sda21 from GXMisc.c/GXMisc_2.c) compiles into .sbss instead of .bss.
            Object(Matching, "game/OSInternalStateGap6a.c"),  # Real backing storage for the unclaimed .sbss sub-range 0x8029C514-0x8029C558 (between Runtime.PPCEABI.H/global_destructor_chain.c and dolphin/exi/EXIBios.c's own IDSerialPort1 claim) - see game/OSInternalStateGap1a.c's own top comment.
            Object(Matching, "game/OSInternalStateGap6b.c"),  # Real backing storage for the unclaimed .sbss sub-range 0x8029C55C-0x8029C560 (right after dolphin/exi/EXIBios.c's own IDSerialPort1 claim) - see game/OSInternalStateGap1a.c's own top comment.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/dolphin_trk_glue_2.c", mw_version="GC/2.6"),  # TRKUARTInterruptHandler/TRK_board_display/ReserveEXI2Port/UnreserveEXI2Port: true 100%. gDBCommTable's real layout is only partially known - now shared via trk.h (initialize_func@0x0/init_interrupts_func@0x4/post_stop_func@0x14/pre_continue_func@0x18 confirmed via disasm, rest is unconfirmed padding, struct total size 0x1C confirmed via symbols.txt). TRKUARTInterruptHandler prepended - fused in from the former Os/dolphin/dolphin_trk_glue.c once confirmed byte-contiguous.
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/dolphin_trk_glue_3.c", mw_version="GC/2.6"),  # EnableEXI2Interrupts/TRKInitializeIntDrivenUART/TRKEXICallBack: all true 100% (re-verified via diffsym); InitMetroTRKCommTable alone keeps this file NonMatching now (was wrongly marked Matching - see its own updated description below). EnableEXI2Interrupts/TRKInitializeIntDrivenUART real logic diverges from pikmin2's literal source (confirmed via disasm, not guessed) - EnableEXI2Interrupts calls gDBCommTable.init_interrupts_func() unconditionally (no TRK_Use_BBA/null check, this retail build's stripped comm table has no BBA path); TRKInitializeIntDrivenUART only calls initialize_func, not pikmin2's subsequent open_func() call. InitMetroTRKCommTable (appended, exactly contiguous): 99.69% (re-verified; a prior "true 100%" claim here was wrong - the only diff is its 2 OSReport format strings resolving to this TU's own string-pool numbering instead of retail's, an inherent partial-TU-reconstruction artifact, not a logic bug), confirmed via m2c before writing - real logic has only 2 branches (hwId==1 / else), not pikmin2's literal 4-way BBA/GDEV/AMC_DDH/unknown chain, and the leading "Devkit set to" OSReport + TRK_Use_BBA=0 prologue is entirely absent. This landing fully resolves gDBCommTable's real field layout: poll_func@0x8/read_func@0xC/write_func@0x10 confirmed via this disasm (DBQueryData/DBRead/DBWrite for the TRK backend, EXI2_Poll/EXI2_ReadN/EXI2_WriteN for the EXI2 backend) - post_stop_func@0x14/pre_continue_func@0x18 keep their pikmin2-derived field names but really hold DBOpen/DBClose (TRK) or EXI2_Reserve/EXI2_Unreserve (EXI2) here. Hu_IsStub/AMC_IsStub (already-named real stubs at the very end of .text) referenced by real address only, not landed. TRKEXICallBack appended - fused in from the former Portable/dolphin_trk_glue.c once confirmed byte-contiguous.
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/msgbuf.c", mw_version="GC/2.6"),  # ported verbatim from projectPiki/pikmin2; TRKSetBufferPosition/TRKReleaseBuffer/TRKGetBuffer/TRKInitializeMessageBuffers all true 100% (raw_bytes_match confirmed - branch-target-display artifacts only on the last one). TRKSetBufferPosition prepended (bonus find, not itself a worklist entry - contiguous right before TRKResetBuffer, extended this file's start). Real Kero link order differs from pikmin2's source order (TRKSetBufferPosition/TRKResetBuffer/TRKReleaseBuffer/TRKGetBuffer/TRKGetFreeBuffer/TRKInitializeMessageBuffers), confirmed via exact size match against every gap. Found and fixed a real bug: TRKResetBuffer's memset call must resolve to TRK_memset (a real, separate-address SDK-internal copy, not libc's memset) - was calling plain memset, now fixed, only a small scheduling-only gap remains. gTRKMsgBufs (was unnamed lbl_8026B8A0) needed scope:global - fixed 3 of the above functions in one shot. usr_puts_serial still not independently landed (no confirmed Kero address). TRKGetFreeBuffer's callee-saved-register codegen gap is FIXED - needed -use_lmw_stmw on (file-level extra_cflags) to get retail's inline stmw/lmw prologue/epilogue for r27-r31 instead of MWCC's default _savegpr_27/_restgpr_27 runtime-helper calls (the file's original comment had this backwards - it's retail that inlines and OURS that defaulted to the helper calls, not the other way around; re-verified via disasm before fixing). Only 2 real differences remain in TRKGetFreeBuffer (raw_bytes_match confirmed), both the usr_puts_serial error string's relocation: our anonymous string-pool literal ("@58") vs retail's named lbl_801638F8 - pikmin2's own reference source (src/Dolphin/TRK_MINNOW_DOLPHIN/msgbuf.c) uses the identical bare string-literal call, so this is a genuine whole-project rodata link-order/pooling effect, not a per-function bug; will resolve once more of the project's string layout is filled in, same class as TRKNubWelcome's gap in nubinit.c. TRKResetBuffer's own small scheduling-only gap (byte-truncating clrlwi. vs a full-word cmpwi on the `flag` param) is unrelated to both and remains not chased further.
            Object(Matching, "game/sweep/sweep_800FE98C.c"),
            Object(NonMatching, "OdemuExi2/DebuggerDriver_7.c", mw_version="GC/1.2.5n"),  # DBRead: real logic 100% verbatim, same swapped prologue/epilogue scheduling class as elsewhere.
            Object(NonMatching, "OdemuExi2/DebuggerDriver_6.c", mw_version="GC/1.2.5n"),  # DBGRead: real logic 100%, DBGEXISelect/DBGEXIDeselect/DBGEXISync correctly inlined this time (no dont_inline mistake). Remaining gap is the same __EXIRegs AT_ADDRESS-folded-base-not-shared-across-inlined-callers class as DebuggerDriver_3.c/_4.c (kero_sweep_cleanup_passes rule 17).
            Object(NonMatching, "OdemuExi2/DebuggerDriver_5.c", mw_version="GC/1.2.5n"),  # DBQueryData + inlined CheckMailBox: real logic 100% verbatim, remaining gap is the familiar swapped prologue/epilogue register-save order (same not-chased -O4 scheduling class as elsewhere).
            Object(NonMatching, "OdemuExi2/DebuggerDriver_8.c", mw_version="GC/1.2.5n"),  # DBInitInterrupts: real logic 100% correct, confirmed via m2c before writing (this project's standing rule) and cross-checked against pikmin2's own literal source (identical, 5 statements). Documented partial: retail's real compiled body has an extra `stwu` (two separate stack-frame pushes totaling more space than our single one) and a swapped instruction order for the two independent statements (DBGCallback=MWCallback / __OSSetInterruptHandler(0x19,DBGHandler)) - looks like -O4 may be partially inlining one of __OSMaskInterrupts/__OSSetInterruptHandler/__OSUnmaskInterrupts at this call site in retail but not here; not chased further. DBGHandler/MWCallback renamed from fn_800FEE4C/fn_800FEE8C via exact-size match, referenced by real address only (not landed) - NOT the same DBGHandler/MWCallback address ambiguity noted elsewhere in this project, that was a different, still-unresolved call site. Own file despite being exactly contiguous with DebuggerDriver_5.c, out of caution after initially (incorrectly) suspecting it regressed DBQueryData's codegen - that turned out to be DBQueryData's own pre-existing documented gap, not a new regression, but kept the split anyway since it's harmless and matches this project's established fallback pattern.
            Object(NonMatching, "OdemuExi2/DebuggerDriver_3.c", mw_version="GC/1.2.5n"),  # _DBGReadStatus (real address despite pikmin2 marking it inline static): real logic 100%. Real gotcha found: pikmin2's #pragma dont_inline on/reset belongs on the DBGReadStatus WRAPPER (not implemented here), not on _DBGReadStatus itself - copying it here by mistake suppressed inlining of DBGEXISelect/DBGEXIDeselect/DBGEXISync (all real N/A/inlined helpers) entirely, a much bigger effect than the usual dont_inline-omission gap (this is the omission's mirror image - wrongly ADDING it, not wrongly dropping it). Removing it recovered correct inlining; remaining gap is __EXIRegs's AT_ADDRESS-folded base address getting recomputed per inlined-helper instead of shared across all of them (see kero_sweep_cleanup_passes rule 17 - AT_ADDRESS folding is known not closable to 100% this way).
            Object(NonMatching, "OdemuExi2/DebuggerDriver_4.c", mw_version="GC/1.2.5n"),  # DBGReadMailbox: real logic 100%, same dont_inline-placement fix + same AT_ADDRESS-folding gap as DebuggerDriver_3.c. DBGEXIImm: real logic correct but a genuinely large -O4 loop-unrolling mismatch (165/278 instructions differ) that a straightforward verbatim port doesn't reproduce - needs the permuter or a dedicated manual pass, not chased further here.
            Object(NonMatching, "OdemuExi2/DebuggerDriver_9.c", mw_version="GC/1.2.5n"),  # DBWrite: real logic 100% verbatim (see file's own comment for full derivation/verification). Remaining gap is a real MWCC GC/2.6 register-rematerialization heuristic - retail holds the EXI ch.2 CSR/CR addresses live in a persistent register pair across the whole function (8 non-volatile regs, 0x78-byte frame) where every C-source variant tried gets them rematerialized fresh per access (5 regs, 0x40-byte frame); permuter ran 8000+ iterations with no close approach (best ~14210 vs ~15135 baseline), confirming structural not scheduling. fn_800FEF74 (DBGWrite)/lbl_8029BF50 (SendCount) identified via exact size/offset match against pikmin2's contiguous DBClose/DBOpen/DBWrite/.../DBGEXIImm cluster layout, not yet independently landed/renamed.
            Object(Matching, "OdemuExi2/DebuggerDriver_2.c", mw_version="GC/1.2.5n"),  # DBInitComm: true 100% (raw_bytes_match confirmed, 0 diffs - re-verified this session, the file's previous "dead store optimized away" diagnosis no longer holds, whatever fixed it wasn't followed by flipping this Object() to Matching). Found and fixed a real gap along the way (an earlier session): include/dolphin/exi/EXIBios.h's `extern vu32 __EXIRegs[16]` was missing AT_ADDRESS (present on the real definition in EXIBios.c but not the header's extern) - every OTHER file's __EXIRegs access up to now happened to go through EXIBios.c itself or a locally-shadowing macro, so this was never caught; fixed here (verified no regression in EXIUart.c/EXIBios.c). Deliberately does NOT include DBInitInterrupts/DBGHandler/MWCallback (real, unresolved 8-byte address ambiguity found and reverted earlier in this project - see kero_pikmin2_port_worklist memory).
            Object(Matching, "OdemuExi2/DebuggerDriver.c", mw_version="GC/1.2.5n"),
            Object(Matching, "game/sweep/sweep_801091C4.c"),
            Object(Matching, "game/sweep/sweep_80109EC0.c"),
            Object(Matching, "game/sweep/sweep_8010A054.c"),
            Object(Matching, "game/sweep/sweep_8010A218.c"),
            Object(Matching, "game/sweep/sweep_8010A6E8.c"),
            Object(Matching, "game/sweep/sweep_80115824.c"),
            Object(NonMatching, "game/AdvanceAnimationTimer.c"),  # MaybeAdvanceAnimationTimer (was fn_8011586C): 4/29 words differ (instruction-scheduling plateau in the "+1" carry path, see file's own comment) - advances a 16.16 fixed-point frame timer (+0xD8/+0xDC) by a per-frame delta, skipped if a "frozen" flag (+0x8C) is set. 2 bl callers found, neither yet identified.
            Object(Matching, "game/InvokeAnimCallback.c"),  # MaybeInvokeAnimCallback (was fn_80118078): true 100% - forwards (arg1, ctx+0x18) to the global callback lbl_8029C6B8, or returns 0 if unset. 11 bl callers found, none yet identified.
            Object(Matching, "game/GetMarkerStateBit.c"),  # MaybeGetMarkerStateBit (was fn_801196F8): true 100% - returns bit 16 of ctx+0x10 if g_debugMarkerEnabled is set, else 0 - same flag gating fn_80119B10/MaybeInvokeMarker. 1 bl caller found, not yet identified.
            Object(Matching, "game/sweep/sweep_8011D2CC.c"),
            Object(Matching, "game/sweep/sweep_8011D538.c"),
            Object(Matching, "game/sweep/sweep_8011DE48.c"),
            Object(Matching, "game/sweep/sweep_8011E210.c"),
            Object(Matching, "game/CacheTwoWordsFromCtx.c"),  # MaybeCacheTwoWordsFromCtx (was fn_8011E234): TRUE 100%, 5/5 instructions byte-identical. Was a register-scheduling tie-break, closed via decomp-permuter - see file's own comment. Copies ctx's own +0/+4 s32 fields into 2 separate globals. Sole bl caller at 0x800CDF34, not yet identified.
            Object(Matching, "game/sweep/sweep_8011F158.c"),
            Object(Matching, "game/InvokeDspTaskCallback.c"),  # MaybeInvokeDspTaskCallback (was fn_8011F1C0): TRUE 100% match. Tiny forwarding wrapper, calls the function pointer at lbl_8029C6E4+4 with its own arg0 passed straight through unchanged. Address is close to game/DspCommand.c's own cluster, likely the same audio-task subsystem. Found via a fresh m2c_sweep scan (91.67% match out of the gate - m2c mis-inferred the call argument as &lbl_8029C6E4 instead of forwarding arg0, confirmed wrong via disasm of the sole caller).
            Object(Matching, "game/sweep/sweep_8012C780.c"),
            Object(Matching, "game/ReleasePoolNode.c"),  # MaybeReleasePoolNode (was fn_8012CAB0, previously named-but-unimplemented): true 100% - unlinks and frees a pool node, real 2-param signature confirmed via its own callee-side codegen (a 1-param declaration compiles 8 bytes shorter than retail). See game/CheckAndMarkSlotFlag.c for the same "always-zero trailing arg" ABI pattern found this session.
            Object(Matching, "game/DvdReadMode.c"),  # SetAsyncDvdRead/SetDvdReadMode: true 100%, each body a single trivial global store. Graduated out of game/sweep/sweep_8012E548.c.
            Object(Matching, "game/sweep/sweep_80135218.c"),
            Object(Matching, "game/SetBitFlagInRecordArray1.c"),  # MaybeSetBitFlagInRecordArray1 (was fn_80135220): true 100% - byte-identical shape to MaybeClearBitFlagInRecordArray1, SETS the bit instead of clearing it (retail uses `or` not `andc`).
            Object(Matching, "game/sweep/sweep_80141FA0.c"),
            Object(NonMatching, "game/AxisAngleToMtx44.c"),  # AxisAngleToMtx44 (was fn_80142474) - builds a 4x4 pure-rotation matrix from an axis+angle via Rodrigues' formula and SinCosPoly. NOT the SDK's PSMTXRotAxisRad (checked pikmin2's mtx.c - normalizes the axis internally, materially different). Called from game/DrawItemListSetup.c (found+fixed 2 real bugs there: a missing 3rd argument, and a Mtx44-vs-f32[4] stack-buffer-overflow in the caller's output local). raw_bytes_match 54/76 - logic/fields confirmed correct. Merged with the former game/MtxInverseAffine.c (was Object(Matching)) - both functions' real address ranges are exactly contiguous and share the identical kMtxOne/kMtxZero sda21 literal-pool addresses, strong evidence they were one retail translation unit; fn_8014257C (real address 0x8014257C, size 0x1EC) is still independently TRUE 100% match, 123/123 instructions byte-identical - inverts an affine row-vector transform matrix (cofactor/determinant of the 3x3 block + -(t.R^-1) translation row), NOT the SDK's PSMTXInverse (checked pikmin2's mtx.c - different algorithm/convention), called from game/DrawEngineFlush.c's MaybeFlushChannelState. Pure scalar FPU, no ps_* math, m2c-decodable directly - the exact register allocation for the shared "one"/"zero" sda21 constants and the row-3 translation computation needed a decomp-permuter assist (see kero_permuter_setup memory) to find; a hand-written but logically-equivalent version plateaued at 24/123 mismatches. Object status is NonMatching overall (AxisAngleToMtx44's own gap), so this doesn't affect what actually links into main.dol for either function - both link from the retail passthrough either way until AxisAngleToMtx44 itself closes.
            Object(Matching, "game/sweep/sweep_80143558.c"),
            Object(Matching, "amcstubs/AmcExi2Stubs.c"),
            Object(Matching, "dolphin/odenotstub/odenotstub.c", mw_version="GC/1.2.5n"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_80006238.c"),
            Object(NonMatching, "game/SetCurrentSlotFlag0x92.c"),  # MaybeSetCurrentSlotFlag0x92 (was fn_800063F8): real logic 100% correct, but unusually retail ITSELF uses indexed stbx here (opposite direction of the usual indexed_load_store_plateau) - not fixable via the struct-array-subscript technique that fixed its siblings, not chased. No incoming args - reads current player index at g_levelData+0xE, sets that player record's +0x92 flag (stride 0xA0).
            Object(Matching, "game/CancelPendingLevelEventId.c"),  # MaybeCancelPendingLevelEventId (was fn_80006A7C): true 100% - clears g_levelData's pending-event-id field (+0x29C) to -1 if it matches the given id. 1 bl caller found (called with id 9), not yet identified itself.
            Object(NonMatching, "game/LevelState.c"),  # MaybeInitLevelState (real address 0x8000D284, size 0x240) - game state 2 (Champion mode)'s init: generic per-level cleanup, allocates+zeroes the 0x86B0-byte g_levelData blob, copies course/player selection from g_levelTransitionParams, resolves the course via fn_800A4AD8, loads its DVD asset via fn_800A1044 (real 2-arg signature confirmed via direct disasm - the 1st arg is a genuine dead/unused parameter in retail itself, not an m2c artifact), and sets up the shared progress-bar widget (lbl_80262520, same one game/GameBoot.c uses) via fn_801400A0. raw_bytes_match 78/154 (~49%) - every call/global reference confirmed present in the correct order via the relocation list; gap is retail's dynamic-stack-alignment prologue plus 2 un-reproduced rect stack-copies, not a logic error. Several still-unnamed callees (fn_800AD6DC/fn_800B9B10/fn_80136160/fn_800A4AD8/fn_800A0C2C/fn_800A0BF0).
            Object(Matching, "game/SetSlotModeFlag.c"),  # MaybeSetSlotModeFlag (was fn_8000FF00): true 100% - sets ctx+0x1D to 1 or 2 depending on mode. 14 bl callers found, a widely used small setter.
            Object(Matching, "game/sweep/sweep_80010130.c"),
            Object(Matching, "game/SetTargetIdAndFlag.c"),  # MaybeSetTargetIdAndFlag (was fn_800106E4): true 100% - writes an id byte into ctx->0x74's +0x7A field and ORs 0x50000000 into its first word, then calls fn_8012C2B0(ctx, 0).
            Object(Matching, "game/sweep/sweep_80010F80.c"),
            Object(Matching, "game/sweep/sweep_80024850.c"),
            Object(Matching, "game/sweep/sweep_80025B60.c"),
            Object(Matching, "game/sweep/sweep_80026E2C.c"),
            Object(Matching, "game/SetGlobalStateFlagByte.c"),  # MaybeSetGlobalStateFlagByte (was fn_80026ECC): true 100% - dead first arg; truncates a stack-relative request block's s32 field into lbl_8029C0D8's own +2 byte field.
            Object(Matching, "game/ForwardActorInitValue2.c"),  # MaybeForwardActorInitValue2 (was fn_80026EDC): true 100% - same dispatch-table wrapper shape, forwards to fn_8006FF98.
            Object(Matching, "game/sweep/sweep_80026F00.c"),
            Object(Matching, "game/sweep/sweep_80027300.c"),
            Object(Matching, "game/ForwardActorInitValue3.c"),  # MaybeForwardActorInitValue3 (was fn_8002731C): true 100% - same dispatch-table wrapper shape, forwards to fn_80043D68.
            Object(Matching, "game/sweep/sweep_8002742C.c"),
            Object(Matching, "game/SetSlotByteField0x70.c"),  # MaybeSetSlotByteField0x70 (was fn_800275D0): TRUE 100%, confirmed via raw_bytes_match. Batch-mined from g_actorInitValueHandlers. Indexes g_levelData's per-player record array (its own +0xE byte selects the player, +0x14 sub-offset) and stores list[-1] into that player's own +0x70 byte - but only if g_levelData's own +0x29C-derived mode is 0xF and the existing value isn't already >= list[-1] (min-tracking behavior on that one mode).
            Object(Matching, "game/ForwardLevelTransitionFields0x94.c"),  # MaybeForwardLevelTransitionFields0x94 (was fn_80027620): true 100% - event-forwarder setting g_levelTransitionParams+0x95/+0x94 (same offsets NewGameSetup.c writes directly).
            Object(Matching, "game/SetLevelDataFlagByte.c"),  # MaybeSetLevelDataFlagByte (was fn_8002763C): true 100% - byte-identical shape to MaybeSetGlobalStateFlagByte but targets g_levelData's own +2 byte field.
            Object(Matching, "game/sweep/sweep_8002770C.c"),
            Object(Matching, "game/AddStatePositionOffsetToTarget.c"),  # MaybeAddStatePositionOffsetToTarget (was fn_80027754): TRUE 100%, confirmed via raw_bytes_match. Batch-mined from g_actorInitValueHandlers. Adds a stored position (g_levelData's own +0x2DC/+0x2E0/+0x2E4 floats) to list[-3..-1] and stores the sum into list[-4]'s own +0x38/+0x3C/+0x40 fields. No-op if list[-4] or g_levelData is NULL.
            Object(Matching, "game/sweep/sweep_800277A0.c"),
            Object(Matching, "game/SetChannelIndexedFloatField0x4C.c"),  # MaybeSetIndexedChannelFloatField0x4C (was fn_800277D8): TRUE 100%, confirmed via raw_bytes_match. Batch-mined from g_actorInitValueHandlers. Simplified "channels" family member - indexes base+0x68's flat pointer array with no NULL check, writes a f32 into the target's own +0x4C field.
            Object(Matching, "game/ForwardThreeValues1.c"),  # MaybeForwardThreeValues1 (was fn_800277F8): true 100% - forwards 3 values to fn_80055B60, target not independently landed.
            Object(NonMatching, "game/SetChannelFloatField.c"),  # MaybeSetChannelFloatField0x58/0x40/0x6C/0x60/0x4C, MaybeSetChannelFourFloatField0xF0 (were fn_8002788C/fn_80027904/fn_8002797C/fn_80027AF4/fn_80027B6C/fn_800279F4): batch-mined from g_actorInitValueHandlers. "channels" family - base+0x68 is a flat 4-pointer array, list[-2]==-1 broadcasts a f32 write to all 4 (indexed `else` branch matches retail exactly), otherwise indexes one. Real logic confirmed, but the broadcast path is 1 instruction (4 bytes) short on every function - see the file's own header comment for the documented MWCC constant-folding plateau.
            Object(NonMatching, "game/ClearChannelFlagAndResetFloat0x48.c"),  # MaybeClearChannelFlagAndResetFloat0x48 (was fn_80027BE4): the sibling formerly noted here as unlanded - the .sdata2 address cited then (0x8029D2B8) was stale (SDA2 base has since shifted with other .sdata2 growth); the real constant is lbl_8029CF98 (0.0f), already claimed. Same "channels" family: clears bit 0x4 of each selected channel's +0x18 u16 field and resets its own +0x48 float to 0.0f. Real logic 100% confirmed; same broadcast-path plateau as game/SetChannelBitField0x18.c (retail's real runtime `addi r3, r3, 8` for the 2nd channel pair gets constant-folded into flat +0x70/+0x74 immediate offsets here too).
            Object(NonMatching, "game/SetChannelBitField0x18.c"),  # MaybeClearChannelBitField0x18/MaybeSetChannelBitField0x18 (were fn_80027C9C/fn_80027D4C): same "channels" family, bit-clear(andc)/bit-set(or) variants on the +0x18 u16 field. Same 1-instruction broadcast-path plateau as game/SetChannelFloatField.c.
            Object(Matching, "game/sweep/sweep_800283E0.c"),
            Object(Matching, "game/ForwardPtrThreeFloats1.c"),  # MaybeForwardPtrThreeFloats1 (was fn_800284D8): true 100% - reads lbl_8029C074's +0xC field, forwards it plus 3 float argSlots values to fn_8012D274. Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/SetGameContextByte0x2F0.c"),  # MaybeSetGameContextByte0x2F0 (was fn_800285BC): true 100% - dead first arg; truncates a request block's s32 field into lbl_8029C074->0xC's own +0x2F0 byte field.
            Object(Matching, "game/sweep/sweep_800285D0.c"),
            Object(Matching, "game/SetVec3FieldViaIndirectPtr0x1C.c"),  # MaybeSetVec3FieldViaIndirectPtr0x1C (was fn_8002860C): true 100% - sibling to MaybeSetVec3FieldViaIndirectPtr0x38 (same shape), writes to +0x1C/+0x20/+0x24.
            Object(Matching, "game/SetVec3FieldViaIndirectPtr0x10.c"),  # MaybeSetVec3FieldViaIndirectPtr0x10 (was fn_8002862C): true 100% - sibling to MaybeSetVec3FieldViaIndirectPtr0x38 (same shape), writes to +0x10/+0x14/+0x18.
            Object(Matching, "game/SetIndirectFloatField0x2C.c"),  # MaybeSetIndirectFloatField0x2C (was fn_8002864C): true 100% - dead first arg; writes a stack-relative request block's f32 field into *(void**)(end-8)'s own +0x2C field. Part of a small cluster of byte-identical shapes at different target offsets. Merged with its address-contiguous neighbor MaybeSetIndirectFloatField0x28 (was fn_8002865C, formerly game/SetIndirectFloatField0x28.c): same shape, offset +0x28.
            Object(Matching, "game/SetVec3FieldViaIndirectPtr0x30.c"),  # MaybeSetVec3FieldViaIndirectPtr0x30 (was fn_8002866C): true 100% - sibling to MaybeSetVec3FieldViaIndirectPtr0x38 (same shape), writes to +0x30/+0x34/+0x38.
            Object(Matching, "game/ForwardPtrTwoValues1.c"),  # MaybeForwardPtrTwoValues1 (was fn_80028A54): true 100% - reads lbl_8029C074's +0x58 field (same field as game/ForwardPoolFieldToArrayCopy.c), forwards it plus 2 argSlots values to fn_800A62B4. Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/ConfigureRenderSlotFromCtx.c"),  # MaybeConfigureRenderSlotFromCtx (was fn_80028AC0): true 100% - dead first arg; configures a render slot found at ctx-0x10 via fn_8003E6B8/fn_800874A8/fn_8008748C. No bl callers found, likely function-pointer-table referenced.
            Object(Matching, "game/ActorSpawnQueue.c"),  # MaybeQueueActorSpawnA (was fn_80028BE0): true 100% - pushes an actor node onto lbl_8029C074's +0x24 list. Merged with address-contiguous neighbors MaybeQueueActorSpawnB (was fn_80028C60, formerly game/ActorSpawnQueueB.c): true 100% - sibling of MaybeQueueActorSpawnA, +0x20 list instead; and MaybeForwardActorExtraDataPtrEvent (was fn_80028CE0, formerly game/ForwardActorExtraDataPtrEvent.c): true 100% - event-forwarder installing a new extra-data buffer pointer into actor+0x74 and setting actor+0x10's top bit (AllocExtraBuffer.c's 0x80000000 flag).
            Object(Matching, "game/SetActorExtraDataNegatedXYAndWord0x10.c"),  # MaybeSetActorExtraDataNegatedXYAndWord0x10 (was fn_80028CFC): TRUE 100%, confirmed via raw_bytes_match. Batch-mined from g_actorInitValueHandlers. Writes -list[-3]/-list[-2] (negated f32) into an actor's extra-data buffer (+0x74) at +0x10/+0x14, then list[-1] unmodified at +0x18.
            Object(Matching, "game/ForwardIntTwoFloats3.c"),  # MaybeForwardIntTwoFloats3 (was fn_80028D28): true 100% - forwards 3 argSlots values (1 int/pointer, 2 float) to fn_80031980. Batch-mined from g_actorInitValueHandlers. Merged with address-contiguous neighbors MaybeSetActorSubStateVec2AndClearFlags (was fn_80028D54, formerly game/SetActorSubStateVec2AndClearFlags.c): true 100% - uses list[-3] directly as an actor pointer, writes 2 float argSlots values into its own +0x74 sub-struct then zeroes 4 u16 flag fields. Batch-mined from g_actorInitValueHandlers; and MaybeForwardIntTwoFloats4 (was fn_80028D84, formerly game/ForwardIntTwoFloats4.c): true 100% - byte-identical shape to MaybeForwardIntTwoFloats3, forwards to fn_80032148 instead.
            Object(Matching, "game/sweep/sweep_80028E84.c"),
            Object(NonMatching, "game/SetActorExtraDataFloatField0xC.c"),  # MaybeSetActorExtraDataFloatField0xC (was fn_80028F94): batch-mined from g_actorInitValueHandlers. Real logic 100% confirmed. Writes list[-1] into list[-2]'s own extra-data buffer (+0x74) at +0xC, resets its +8 field to 0.0f (lbl_8029CF98), and clears bit 0x2000 of its +6 u16 flags word. Remaining gap is a pure register-scheduling tie: retail loads the two independent floats (list[-1], the 0.0f constant) into f1/f0 in one order, MWCC's -O4 scheduler picks the other order regardless of source statement order tried - not chased further (small function, no logic difference).
            Object(Matching, "game/SpawnActorFromList.c"),  # MaybeSpawnActorFromList (was fn_80028FBC): true 100% - spawns via fn_800A62EC and sets flags on the render slot.
            Object(Matching, "game/SetActorExtraDataFourFloatField.c"),  # MaybeSetActorExtraDataFourFloatField0x20/0x10 (were fn_800290E0/fn_8002910C): both TRUE 100%, confirmed via raw_bytes_match. Batch-mined from g_actorInitValueHandlers. Writes 4 consecutive f32 fields into an actor's extra-data buffer (+0x74) from list[-4..-1], at +0x20..+0x2C and +0x10..+0x1C respectively.
            Object(Matching, "game/ForwardExtraDataClearFlags0x6.c"),  # MaybeForwardExtraDataClearFlags0x6 (was fn_80029138): true 100% - event-forwarder clearing mask bits from actor's extra-data buffer (+0x74)'s own +6 u16 field. Merged with address-contiguous neighbors MaybeForwardExtraDataSetFlags0x6 (was fn_80029154, formerly game/ForwardExtraDataSetFlags0x6.c): true 100% - sibling of MaybeForwardExtraDataClearFlags0x6, ORs the mask instead of clearing; MaybeSetActorSubStateByte0x5 (was fn_80029170, formerly game/SetActorSubStateByte0x5.c): true 100% - writes a request block field into (end-8)->0x74's own +5 byte. Same +0x74 indirection as MaybeGetActorSubStateFlagByte; and MaybeSetActorSubStateByte0x4 (was fn_80029184, formerly game/SetActorSubStateByte0x4.c): true 100% - same shape, offset +4.
            Object(Matching, "game/SetActorExtraDataVec3Field0x18.c"),  # MaybeSetActorExtraDataVec3Field0x18 (was fn_80029198): TRUE 100%, confirmed via raw_bytes_match. Batch-mined from g_actorInitValueHandlers. Writes 3 consecutive f32 fields (likely a Vec3) into an actor's extra-data buffer (+0x74) at +0x18/+0x1C/+0x20 from list[-3..-1].
            Object(Matching, "game/sweep/sweep_800291BC.c"),
            Object(Matching, "game/SetActorExtraDataShortTriple0x10.c"),  # MaybeSetActorExtraDataShortTriple0x10 (was fn_800291D0): TRUE 100%, confirmed via raw_bytes_match. Batch-mined from g_actorInitValueHandlers. Sibling of MaybeSetActorExtraDataVec3Field0x18 (same shape, u16 fields), writes to +0x10/+0x12/+0x14.
            Object(NonMatching, "game/InitActorExtraDataPositionFields.c"),  # MaybeInitActorExtraDataPositionFields (was fn_80029390): batch-mined from g_actorInitValueHandlers. Real logic 100% confirmed. list[-5]'s own +0x0 pointer ("source") supplies a position: its own +0x38/+0x3C/+0x40 fields are copied both raw (into list[-5]'s extra-data buffer +0x50/+0x54/+0x58) and reinterpreted as floats (+0x10/+0x14/+0x18); list[-3..-1] (a Vec3) go to +0x20/+0x24/+0x28, list[-4] to +0xC, and +8 is reset to 0.0f (lbl_8029CF98). No-op if source is NULL. Remaining gap is a register-allocation tie: retail keeps the extra-data pointer in its own register (r6) separate from the actor pointer (r3) and interleaves pairs of loads/stores; MWCC here reuses one register for both roles instead - tried several statement groupings, same instruction count either way, not chased further (permuter candidate).
            Object(Matching, "game/SetActorSubStateWord0x0.c"),  # MaybeSetActorSubStateWord0x0 (was fn_800294A0): true 100% - same +0x74 indirection, writes the full s32 at offset 0.
            Object(Matching, "game/AllocRenderSlotEntry.c"),  # MaybeAllocRenderSlotEntry (was fn_80029550): true 100% - allocates a render-slot entry and writes 2 bytes into its ctx+0x74 sub-struct.
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_800296C8.c"),
            Object(Matching, "game/GetActorExtraDataField.c"),  # MaybeGetActorExtraDataField/MaybeGetActorExtraDataField2 (were fn_80029784/fn_800297AC): TRUE 100% match on both. Getters reading a sub-field of the actor's own extra-data buffer with a NULL fallback default. Part of the same 0x800296E8-0x800298B8 function cluster as game/ForwardActorPoolValue.c's own dispatch table. Found via a fresh m2c_sweep scan (90.0% match out of the gate each).
            Object(Matching, "game/SetActorExtraDataIntFieldWithSignFlag0xC0.c"),  # MaybeSetActorExtraDataIntFieldWithSignFlag0xC0 (was fn_800297D4): TRUE 100%, confirmed via raw_bytes_match. Batch-mined from g_actorInitValueHandlers. NULL-checks the actor's extra-data pointer, stores list[-1] into its +0xC0 field, then sets/clears a sign flag bit (0x40000000) in the buffer's first word based on list[-1]'s sign.
            Object(Matching, "game/sweep/sweep_800298B8.c"),
            Object(Matching, "game/sweep/sweep_80029950.c"),
            Object(Matching, "game/ForwardPoolFieldToReleaseNode.c"),  # MaybeForwardPoolFieldToReleaseNode (was fn_800299A4): true 100% - forwards lbl_8029C074's +0x48 field plus 1 argSlots value to the already-named MaybeReleasePoolNode.
            Object(Matching, "game/sweep/sweep_80029FD4.c"),
            Object(Matching, "game/sweep/sweep_8002A3E0.c"),
            Object(Matching, "game/sweep/sweep_8002A6FC.c"),
            Object(Matching, "game/RequestBocapTransition.c"),  # MaybeRequestBocapTransition (was fn_8002A718): true 100% - the r3-vs-r0 register tie-break (recurring across all 6 RequestXxxTransition siblings) is fixed by writing the flags-OR statement BEFORE the index store, not the "natural" order; requests a transition to game state 15 (bocap feature) via g_nextGameStateIndex/g_gameStateFlags.
            Object(Matching, "game/ForwardIntFloatWithZeros1.c"),  # MaybeForwardIntFloatWithZeros1 (was fn_8002A730): true 100% - forwards 1 int and 1 float argSlots value to fn_80087844 with 2 hardcoded-zero args interspersed. Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/RequestScorecardTransition.c"),  # MaybeRequestScorecardTransition (was fn_8002A838): true 100% - fixed by statement-order swap, see RequestBocapTransition.c. Requests a transition to game state 9 (scorecard/round-summary).
            Object(Matching, "game/SetUnlockRecordFlag3.c"),  # MaybeSetUnlockRecordFlag3 (was fn_8002A984): true 100% - dead first arg; sets *(lbl_8029C038+end[-4])'s own +9 byte to 3 via a single combined array-subscript (fixes the indexed_load_store_plateau). Same lbl_8029C038 global as GetSoundEngineField.c/ApplyUnlockMask.c. Merged with its address-contiguous neighbor MaybeSetUnlockRecordFlag1 (was fn_8002A99C, formerly game/SetUnlockRecordFlag1.c): true 100% - same fix as MaybeSetUnlockRecordFlag3, writes 1 instead of 3.
            Object(Matching, "game/GetSlotByteField0x84.c"),  # MaybeGetSlotByteField0x84 (was fn_8002AB54): TRUE 100%, confirmed via raw_bytes_match. Batch-mined from g_actorInitValueHandlers. Indexes g_levelData's per-player record array (list[-1] selects the player); if that player's own +0x8B byte is 0, dest->result=0, else it adds that same byte as a raw pointer offset (real retail behavior, not independently understood why) and reads the resulting sub-record's +0x84 byte into dest->result.
            Object(Matching, "game/ForwardArraySlotField0x94.c"),  # MaybeForwardArraySlotField0x94 (was fn_8002AB8C): true 100% - sibling of MaybeForwardArraySlotField0x9C, sets player[index]+0x94 (byte) instead. Same struct-array-subscript cast needed.
            Object(Matching, "game/sweep/sweep_8002ABF4.c"),
            Object(Matching, "game/RequestGashaponTransition.c"),  # MaybeRequestGashaponTransition (was fn_8002AC50): true 100% - fixed by statement-order swap, see RequestBocapTransition.c. Requests a transition to game state 8 (Gashapon minigame).
            Object(Matching, "game/sweep/sweep_8002AC68.c"),
            Object(Matching, "game/sweep/sweep_8002AD0C.c"),
            Object(Matching, "game/RequestSoundTestTransition.c"),  # MaybeRequestSoundTestTransition (was fn_8002AD44): true 100% - fixed by statement-order swap, see RequestBocapTransition.c. Requests a transition to game state 6 (Sound Test debug menu).
            Object(Matching, "game/sweep/sweep_8002ADA8.c"),
            Object(Matching, "game/sweep/sweep_8002AE00.c"),
            Object(Matching, "game/RequestShopTransition.c"),  # MaybeRequestShopTransition (was fn_8002AE5C): true 100% - fixed by statement-order swap, see RequestBocapTransition.c. Requests a transition to game state 5 (item Shop).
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
            Object(Matching, "game/ForwardFourValues2.c"),  # MaybeForwardFourValues2 (was fn_8002C52C): true 100% - byte-identical shape to MaybeForwardFourValues1, forwards to fn_8008CA48 instead. Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/sweep/sweep_8002C560.c"),
            Object(Matching, "game/ForwardPoolFieldToArrayCopy.c"),  # MaybeForwardPoolFieldToArrayCopy (was fn_8002C594): true 100% - reads lbl_8029C074's +0x58 field as an array base, forwards it plus 1 argSlots value to the already-named MaybeCopyArrayElementField0x48. Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/ForwardPtrIntFloat1.c"),  # MaybeForwardPtrIntFloat1 (was fn_8002C5FC): true 100% - reads lbl_8029C074's +0x1C field, forwards it plus 2 argSlots values (1 int, 1 float) to fn_800C6F68. Batch-mined from g_actorInitValueHandlers.
            Object(NonMatching, "game/SetChannelFloatField0x50Conditional.c"),  # MaybeSetChannelFloatField0x50Conditional (was fn_8002C76C): batch-mined from g_actorInitValueHandlers. Same "channels" family as game/SetChannelFloatField.c, but gated by an extra list[-4]!=0 check re-read fresh per channel. Same broadcast-path plateau, plus retail keeps the NULL-check and the gate-check as 2 separate branches (an explicit skip-jump) rather than one merged condition - tried both a combined `&&` and a nested if, MWCC merges both into one branch regardless.
            Object(NonMatching, "game/SetChannelBitField0x102.c"),  # MaybeSetChannelBitField0x102 (was fn_8002C990): batch-mined from g_actorInitValueHandlers. Same "channels" family, bit-set(or) variant on the +0x102 u16 field, plus an upfront NULL check on the channel array's own owner. Same 1-instruction broadcast-path plateau.
            Object(Matching, "game/ForwardSpawnParams7.c"),  # MaybeForwardSpawnParams7 (was fn_8002CCE4): true 100% - forwards 4 argSlots values (2 int, 2 float) to fn_8008F370. Part of the SpawnParams family.
            Object(Matching, "game/sweep/sweep_8002CE48.c"),
            Object(Matching, "game/ForwardGlobalThreeValues1.c"),  # MaybeForwardGlobalThreeValues1 (was fn_8002CE7C): true 100% - forwards lbl_8029C074 itself (not a dereferenced field) plus 3 argSlots values to fn_800ABE98. Batch-mined from g_actorInitValueHandlers.
            Object(Matching, "game/ForwardGlobalThreeValues2.c"),  # MaybeForwardGlobalThreeValues2 (was fn_8002CEB0): true 100% - byte-identical shape to MaybeForwardGlobalThreeValues1, forwards to fn_800ABF1C instead.
            Object(Matching, "game/sweep/sweep_8002CEE4.c"),
            Object(Matching, "game/sweep/sweep_8002CF84.c"),
            Object(Matching, "game/InstallEasedValueInterpolator.c"),  # MaybeInstallEasedValueInterpolator (was fn_8002D32C): TRUE 100%, confirmed via raw_bytes_match. Batch-mined from g_actorInitValueHandlers. Installs MaybeInterpolateEasedValue's own address (game/InterpolateEasedValue.c) into a "channels"-style indexed pointer array's +0x14 field.
            Object(Matching, "game/sweep/sweep_8002D420.c"),
            Object(Matching, "game/sweep/sweep_8002D464.c"),
            Object(Matching, "game/SetGameContextByte0x38D.c"),  # MaybeSetGameContextByte0x38D (was fn_8002D474): true 100% - byte-identical shape to MaybeSetGameContextByte0x2F0, offset +0x38D.
            Object(Matching, "game/sweep/sweep_8002D5C8.c"),
            Object(Matching, "game/sweep/sweep_8002D730.c"),
            Object(Matching, "game/sweep/sweep_8002D9B4.c"),
            Object(Matching, "game/ForwardIndexToHelper.c"),  # MaybeForwardIndexToHelper (was fn_8002DA70): true 100% - confirmed the systemic m2c dead-first-register hypothesis for a cluster of ~17 identically-shaped tiny functions this sweep pass found (single-field-forward wrappers with a real but unused leading arg, matching the same convention as MaybeQueueActorSpawnA/B). Merged with address-contiguous neighbors MaybeForwardTwoValues14 (was fn_8002DA94, formerly game/ForwardTwoValues14.c): true 100% - forwards 2 values from an event-list pointer to fn_80078C40. Part of the g_actorInitValueHandlers batch-mined cluster; and MaybeForwardParams3_3 (was fn_8002DABC, formerly game/ForwardParams3_3.c): true 100% - forwards 3 argSlots values (2 int/pointer, 1 float) to fn_800798D0.
            Object(Matching, "game/sweep/sweep_8002DC04.c"),
            Object(Matching, "game/ForwardSpawnParams8.c"),  # MaybeForwardSpawnParams8 (was fn_8002DC24): true 100% - forwards 4 argSlots values (2 int, 2 float) to fn_800748C0. Part of the SpawnParams family.
            Object(Matching, "game/ActorEventForwarders.c"),  # MaybeForwardIntEvent1/2, MaybeForwardFloatEvent1/2 (were fn_8002DCE4/fn_8002DD08/fn_8002DD2C/fn_8002DD50): all true 100% - part of the ~17-function m2c dead-first-register cluster confirmed via MaybeForwardIndexToHelper. Merged with its address-contiguous neighbor MaybeForwardTwoValues31 (was fn_8002DD74, formerly game/ForwardTwoValues31.c): true 100% - forwards 2 values from an event-list pointer to fn_800627B0. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/SetActorExtraDataBitFlag0x1F.c"),  # MaybeSetActorExtraDataBitFlag0x1F (was fn_8002DD9C): TRUE 100%, confirmed via raw_bytes_match. Batch-mined from g_actorInitValueHandlers. Same real bitfield struct as MaybeForwardSetExtraDataFlagBits0x1F (game/ForwardIntEvent3.c) - ORs 0x10 into the actor's extra-data buffer's +0x1F byte's 7-bit field sub-field.
            Object(Matching, "game/ForwardIntEvent3.c"),  # MaybeForwardIntEvent3 (was fn_8002DDBC): true 100% - same cluster. Merged with address-contiguous neighbors MaybeForwardSetExtraDataFlagBits0x1F (was fn_8002DDE0, formerly game/ForwardSetExtraDataFlagBits0x1F.c): true 100% - event-forwarder that only uses list-4 (actor), value is a hardcoded constant. Sets bits 1-6 of actor's extra-data buffer (+0x74)'s own +0x1F byte to 1; and MaybeForwardTwoValues18 (was fn_8002DDFC, formerly game/ForwardTwoValues18.c): true 100% - forwards 2 values from an event-list pointer to fn_80067514. Part of the g_actorInitValueHandlers batch-mined cluster.
            Object(Matching, "game/ForwardThreeFloats1.c"),  # MaybeForwardThreeFloats1 (was fn_8002E08C): true 100% - forwards 3 argSlots values (all float) directly to the already-named MaybeSetVec3State0xCC. Batch-mined from g_actorInitValueHandlers.
            Object(NonMatching, "game/ForwardTableLookupScaledFloat1.c"),  # MaybeForwardTableLookupScaledFloat1 (was fn_8002E10C): real logic 100% correct - looks up lbl_80262AD8[list[-2]-1] and forwards it plus list[-1] converted to float and scaled by kOneThirtieth to fn_80060DE8. Remaining gap is a pure list-scheduling tie (array-base/scale-constant load timing), same class as the __GXData-load-scheduling gap elsewhere, not chased. Batch-mined from g_actorInitValueHandlers.
            Object(NonMatching, "game/ForwardTableLookupScaledFloat2.c"),  # MaybeForwardTableLookupScaledFloat2 (was fn_8002E16C): byte-identical shape to MaybeForwardTableLookupScaledFloat1, forwards to fn_80060E20 instead.
            Object(NonMatching, "game/ForwardTableLookupScaledFloat3.c"),  # MaybeForwardTableLookupScaledFloat3 (was fn_8002E1CC): byte-identical shape to MaybeForwardTableLookupScaledFloat1, forwards to fn_80060E58 instead.
            Object(NonMatching, "game/ForwardTableLookupScaledFloat4.c"),  # MaybeForwardTableLookupScaledFloat4 (was fn_8002E22C): byte-identical shape to MaybeForwardTableLookupScaledFloat1, forwards to fn_80060E90 instead.
            Object(Matching, "game/sweep/sweep_8002E28C.c"),
            Object(Matching, "game/sweep/sweep_8002E5C8.c"),
            Object(Matching, "game/sweep/sweep_8002E668.c"),
            Object(NonMatching, "game/FindNthActorByTypeField.c"),  # MaybeFindNthActorByTypeField0x16 (was fn_8002E8B0): batch-mined from g_actorInitValueHandlers. Walks a singly-linked list looking for the list[-1]'th node whose own +0x16 byte matches list[-2], writes the match (or 0) to dest->result. Real logic confirmed, 1 instruction (4 bytes) short - see the file's own doc comment for the specific branch-merging plateau.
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
            Object(Matching, "game/ActorEventForwarders2.c"),  # MaybeForwardIntEvent5/6 (were fn_8002F1A0/fn_8002F1C4): both true 100% - same m2c dead-first-register cluster.
            Object(Matching, "game/sweep/sweep_8002F250.c"),
            Object(Matching, "game/sweep/sweep_8002F4A4.c"),
            Object(Matching, "game/sweep/sweep_8002F538.c"),
            Object(Matching, "game/ReleaseActorPoolNode.c"),  # MaybeReleaseActorPoolNode (was fn_8002F5C0): TRUE 100% match. Per-actor pool-node teardown, calls the already-named-but-unimplemented MaybeReleasePoolNode. Found via a fresh m2c_sweep scan (92.31% match out of the gate; the actor's own type byte at +0x16 is real s8, not u8 - retail uses a signed compare).
            Object(Matching, "game/sweep/sweep_80032AA4.c"),
            Object(Matching, "game/sweep/sweep_80032C34.c"),
            Object(Matching, "game/SetRenderSlotFlags2.c"),  # MaybeSetRenderSlotFlags2 (was fn_80032DB4): true 100%.
            Object(Matching, "game/sweep/sweep_80033378.c"),
            Object(Matching, "game/sweep/sweep_800343F0.c"),
            Object(Matching, "game/sweep/sweep_800353CC.c"),
            Object(Matching, "game/sweep/sweep_80039CD0.c"),
            Object(Matching, "game/sweep/sweep_8003F12C.c"),
            Object(Matching, "game/sweep/sweep_80042700.c"),
            Object(NonMatching, "game/AllocActorWithBytes.c"),  # MaybeAllocActorWithBytes (was fn_80042A88): 2/24 words differ (register-scheduling artifact, see file's own comment) - allocates a type-8 actor via AllocActor and writes 2 bytes into its own +0x74 sub-struct on success. 7 bl callers found, none yet identified.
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
            Object(Matching, "game/CheckAndMarkSlotFlag.c"),  # MaybeCheckAndMarkSlotFlag (was fn_8004AD78): true 100% - gated flag-set-and-return-1 helper, returns 0 unless g_levelData's own sub-struct chain has a state byte of 6. 2 bl callers found, neither yet identified.
            Object(Matching, "game/sweep/sweep_8004D280.c"),
            Object(Matching, "game/FinishHitReaction.c"),  # MaybeFinishHitReaction (was fn_8004D908): true 100% - the previous "2-instruction register tie-break" diagnosis was wrong; the real bug was a missing 2nd argument to MaybeReleasePoolNode (retail's real r4 at that call still holds the earlier-loaded pool-node handle value, which IS the real `node` argument). Releases ctx->0x74's own pool-node handle if set, ORs bit 0x40 into ctx+0x10 and dispatches via fn_80134D70 if bit 0x800000 is set, resets ctx->0x74's cooldown float+state byte.
            Object(Matching, "game/sweep/sweep_8004D99C.c"),
            Object(Matching, "game/IsChainedFieldClear.c"),  # MaybeIsChainedFieldClear (was fn_80051084): true 100% - getter/setter cluster, walks ctx+8->0x68 to check its +0x38 flag word for all-clear. No bl callers found. Merged with its 5 address-contiguous cluster siblings: MaybeSetChainedFieldFlag (was fn_800510BC, formerly game/SetChainedFieldFlag.c): true 100% - paired setter, ORs bit 0x4 into ctx+8->0x68's +0x18 u16 flags; MaybeIsChainedFieldClear2 (was fn_800510F0, formerly game/IsChainedFieldClear2.c): true 100% - byte-identical duplicate of MaybeIsChainedFieldClear; MaybeSetChainedFieldFlag2 (was fn_80051128, formerly game/SetChainedFieldFlag2.c): true 100% - byte-identical duplicate of MaybeSetChainedFieldFlag; MaybeIsChainedFieldClear3 (was fn_8005115C, formerly game/IsChainedFieldClear3.c): true 100% - byte-identical duplicate of MaybeIsChainedFieldClear; MaybeSetChainedFieldFlag3 (was fn_80051194, formerly game/SetChainedFieldFlag3.c): true 100% - byte-identical duplicate of MaybeSetChainedFieldFlag.
            Object(Matching, "game/sweep/sweep_80051260.c"),
            Object(Matching, "game/sweep/sweep_80058440.c"),
            Object(Matching, "game/sweep/sweep_80059F54.c"),
            Object(Matching, "game/sweep/sweep_8005AC10.c"),
            Object(Matching, "game/sweep/sweep_8005AE28.c"),
            Object(Matching, "game/sweep/sweep_8005B340.c"),
            Object(Matching, "game/BasketballState_2.c"),  # MaybeUpdateBasketballState: true 100% - per-frame update sibling of MaybeExitBasketballState, split due to non-contiguous addresses.
            Object(Matching, "game/CreateFadeTask.c"),  # MaybeCreateFadeTask (was fn_800698DC): true 100% - allocates an object and registers a fade-out countdown task (fn_800690C0) on it.
            Object(Matching, "game/sweep/sweep_80069BDC.c"),
            Object(Matching, "game/GetIndirectArrayField0x24.c"),  # MaybeGetIndirectArrayField0x24 (was fn_8006DC5C): true 100% - re-derived as (index+9)'s own element (remainder 0) to fix the indexed_load_store_plateau. Returns (base+index*4)'s own +0x24 field.
            Object(Matching, "game/GetSignedByteField.c"),  # MaybeGetSignedByteField (was fn_8006DC6C): TRUE 100%, 3/3 instructions byte-identical. Was a 2-instruction r0-vs-r3 register tie-break, closed via decomp-permuter - see file's own comment. Returns ctx's own +2 byte field sign-extended. 4 bl callers found, none yet identified.
            Object(Matching, "game/ResetConfigStateByte2.c"),  # MaybeResetConfigStateByte2 (was fn_8006E2E4): true 100% - byte-identical shape to MaybeResetConfigStateByte but targets the adjacent lbl_80263DA8 global.
            Object(Matching, "game/sweep/sweep_8006F76C.c"),
            Object(Matching, "game/ConfigureSoundSource.c"),  # MaybeConfigureSoundSource (was fn_8006FEE4): true 100% - configures a sound source handle with a cluster of still-unported setters.
            Object(Matching, "game/sweep/sweep_80070E3C.c"),
            Object(Matching, "game/sweep/sweep_8007494C.c"),
            Object(Matching, "game/NotifyActorSoundEvent.c"),  # MaybeNotifyActorSoundEvent (was fn_80074958): TRUE 100% match. Calls the same shared fn_8003E6B8 dispatcher game/RenderSlotFlags.c/RenderSlotMotion.c already call (now shared via include/game/RenderSlotFlags.h instead of 3 scattered externs), sets 2 extra-data fields, then calls fn_800C6F68 with the actor pool's own context. Found via a fresh m2c_sweep scan (91.3% match out of the gate - m2c missed fn_8003E6B8's real first argument, confirmed via the 2 already-landed callers' own established signature).
            Object(Matching, "game/sweep/sweep_80076B48.c"),
            Object(Matching, "game/sweep/sweep_800776DC.c"),
            Object(Matching, "game/ClassifySlotHeight.c"),  # MaybeClassifySlotHeight (was fn_800785E4): true 100% - reaches into a nested struct at ctx+0x74 (same offset pattern as MaybeSetSlotVec3Field) and classifies its float field at +0x2C against a 9.0f threshold. 1 bl caller found, not yet identified.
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
            Object(NonMatching, "game/TevSlotPresets.c"),  # MaybeInitTevSlotPresets (was fn_8007A8DC) - resets 5 render slots to specific TEV-color/blend presets via a cluster of still-unported 0x8013XXXX helpers. Not yet diffed against retail.
            Object(Matching, "game/sweep/sweep_8007D2F4.c"),
            Object(Matching, "game/GetActorSubStateFlagByte.c"),  # MaybeGetActorSubStateFlagByte (was fn_8007D324): TRUE 100%, 4/4 instructions byte-identical. Was a 2-instruction r0-vs-r3 register tie-break, closed the same way as MaybeGetSignedByteField - see file's own comment. Returns ctx->0x74's own +0x21 byte field, sign-extended.
            Object(Matching, "game/sweep/sweep_8007D640.c"),
            Object(Matching, "game/VsSetupState.c"),  # MaybeUpdateVsSetupState: true 100% - per-frame update for a "VS setup" game state, same shape as MaybeUpdateBasketballState/MaybeUpdateBocapState.
            Object(Matching, "game/SetSharedFloatField0x8.c"),  # MaybeSetSharedFloatField0x8 (was fn_80083178): true 100% - setter for lbl_8016D8C8's own +8 f32 field.
            Object(Matching, "game/SetSharedFloatField0x4.c"),  # MaybeSetSharedFloatField0x4 (was fn_80083188): same shape, offset +4.
            Object(Matching, "game/sweep/sweep_80083198.c"),
            Object(Matching, "game/sweep/sweep_80083CBC.c"),
            Object(Matching, "game/sweep/sweep_800850D0.c"),
            Object(Matching, "game/sweep/sweep_80086378.c"),
            Object(Matching, "game/sweep/sweep_8008748C.c"),
            Object(Matching, "game/sweep/sweep_8009916C.c"),
            Object(Matching, "game/sweep/sweep_80099C44.c"),
            Object(Matching, "game/RenderSlotFlags.c"),  # MaybeConfigureRenderSlot (was fn_80099C50): true 100% - reaches into a nested struct at ctx+0x74 to set 2 flag bytes after calling unported fn_8003E6B8(ctx,0x41). 2nd param is a full s32 (not u8) - confirmed by its one caller (game/sweep/sweep_8002C4B0.c), which loads and passes the full word with no masking; a u8 param would insert an extra clrlwi the real callsite doesn't have.
            Object(NonMatching, "game/DrawTiledScrollBackground.c"),  # MaybeDrawTiledScrollBackground (was fn_80099CA0) - draws a scrolling tiled grid of quads over the full 640x480 screen, phase-offset by a caller-supplied scroll value. Not yet diffed against retail.
            Object(NonMatching, "game/DrawGradientQuad.c"),  # MaybeDrawFullscreenGradientQuad (was fn_80099D54) - render-state-reset-and-draw primitive found while chasing MaybeDrawLanguageSelectMenu's own sub-calls: unbinds the text texture, resets several render/slot/channel/Tev options, then draws a full-screen 640x480 untextured quad with a top/bottom color gradient. Not yet diffed against retail.
            Object(NonMatching, "game/DrawText.c"),  # DrawText (was fn_8009A1F4) - real single-line text renderer confirmed via full disasm (measures via LayoutTextLine, centers horizontally, emits one GX_QUADS quad per glyph with POS3f32+COLOR3u8+TEXCOORD2s16). See the file's own top comment for the residual gap: retail branches on an exact scale-equality check to pick between 2 mathematically-equivalent paths, one using paired-single ps_madds0 not reproduced bit-for-bit here. Found tracing the confirmed main-menu/language-menu chain's own text-drawing call.
            Object(Matching, "game/BindTextRenderState.c"),
            Object(NonMatching, "game/InitSoundEngineState.c"),  # MaybeInitSoundEngineState (was fn_8009A9A8) - zeroes and sets up the persistent lbl_80264280 sound-engine state block, seeds its flags/mix-setting fields from g_gameSettings and OSGetSoundMode(). raw_bytes_match 34/37 words (was undiffed) - fixed a real GameSettings.soundModeOffset s16-vs-u16 type bug (retail's read is a zero-extending lhz); residual 3-word diff is retail scheduling that same read after the lbl_8029C03C=0 store where our compile schedules it before, confirmed source-order-independent (4 reorderings tried, same result) - see the file's own comment.  # MaybeBindTextRenderState (was fn_8009A8D8): true 100% - text-specific render-state prep called right before DrawText in MaybeDrawLanguageSelectMenu: invalidates a cache slot via GetMessageTexCacheSlot, configures 3 Tev stages (matching game/Message.c's own text-setup values), re-binds the active text texture, sets channel params.
            Object(Matching, "game/sweep/sweep_8009AA3C.c"),
            Object(Matching, "game/sweep/sweep_800A210C.c"),
            Object(Matching, "game/ConditionalHeapFree2.c"),  # MaybeConditionalHeapFree2 (was fn_800A4AB0): true 100% - byte-for-byte identical shape to MaybeConditionalHeapFree at a different address. 7 bl callers found, 4 consecutive in one not-yet-landed cleanup routine.
            Object(NonMatching, "game/ForwardSimpleEvent1.c"),  # MaybeForwardSimpleEvent1 (was fn_800A5F44). Not yet diffed against retail.
            Object(Matching, "game/CopyArrayElementField0x48.c"),  # MaybeCopyArrayElementField0x48 (was fn_800A60A8): true 100% - array stride 0x60, copies element field +0x48 to +0x4. Struct/field names unconfirmed.
            Object(Matching, "game/sweep/sweep_800A636C.c"),
            Object(Matching, "game/AllocCountedArray.c"),  # MaybeAllocCountedArray (was fn_800A6378): true 100% - generic "counted array of 0x60-byte elements" allocator via GameHeapAlloc. r30/r31 register tie-break fixed by routing the GameHeapAlloc call through a local static-inline wrapper (found via decomp-permuter).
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
            Object(Matching, "game/SetActorTexturedBlendState.c"),  # MaybeSetActorTexturedBlendState (was fn_800ABC10): TRUE 100% match. The per-object rendering sibling of game/SetTexturedBlendState.c's own shared UI-drawing helper (same render-option/TEV-preset shape, plus a per-object texture-id fixup that one doesn't have). Called from 7 real, still-unclaimed sites project-wide. Found via a fresh m2c_sweep scan (93.33% match out of the gate).
            Object(Matching, "game/sweep/sweep_800AE1AC.c"),
            Object(Matching, "game/ResetIndexedArraySlot.c"),  # MaybeResetIndexedArraySlot (was fn_800AE1B8): true 100% - frees+clears the indexed-array pointer at ctx+0x4C via MaybeFreeIndexedElementArray, then resets ctx's own +8/+0x50 fields. 1 bl caller found, not yet identified.
            Object(NonMatching, "game/AllocActor.c"),  # AllocActor (was fn_800B19FC) - the actor system's generic type-dispatched allocator, pulling from lbl_8029C074's pool. raw_bytes_match 61/91 - logic confirmed, switch compiles as if-chain not retail's real jump table.
            Object(Matching, "game/InitRenderSlotFromTemplate.c"),  # MaybeInitRenderSlotFromTemplate (was fn_800B1D88): true 100% - allocates a 0x180-byte render object and fills it from a template.
            Object(Matching, "game/sweep/sweep_800B7B3C.c"),
            Object(NonMatching, "game/FlushMessageTextureCacheEntry.c"),  # MaybeFlushMessageTextureCacheEntry (was fn_800B98D8) - resets a message texture-cache slot's fade-transition state; called from game/Message.c's FlushTextRingSegment1/2. raw_bytes_match 14/61 - real bugs found+fixed (fn_8012D7E0's true 3-arg signature); an unresolved caller/callee register-mapping oddity remains, see the function's own doc comment. CHECKED 2026-09-02: converting to a real RenderState* local declared at function top regressed 22->28 diffs (hoisted the address materialization ahead of a call) - moving the declaration to its first real use point restored 22/61. Kept at 22.
            Object(Matching, "game/GetIndirectArrayField0x8.c"),  # MaybeGetIndirectArrayField0x8 (was fn_800B9A98): true 100% - stale NonMatching claim, retail itself uses lwzx here (this exact stride/offset shape was never part of the indexed_load_store_plateau; verified via raw_bytes_match with no source change needed). Returns `index`'th element (stride 0xC) of the array pointed to by lbl_8029C17C, own +8 field.
            Object(Matching, "game/sweep/sweep_800B9B10.c"),
            Object(Matching, "game/sweep/sweep_800BB8B4.c"),
            Object(Matching, "game/sweep/sweep_800BDC50.c"),
            Object(Matching, "game/sweep/sweep_800BE6B8.c"),
            Object(Matching, "game/sweep/sweep_800BEB88.c"),
            Object(Matching, "game/HolePreviewState.c"),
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
            Object(Matching, "game/SetDebugFlagByte0x4.c"),  # MaybeSetDebugFlagByte0x4 (was fn_800CDA60): true 100% - no argument used, sets lbl_80269990's own +4 byte field to constant 1.
            Object(Matching, "game/GetDebugStateFlagByte.c"),  # MaybeGetDebugStateFlagByte (was fn_800CDE24): true 100% - pure getter for lbl_80269A00's own +0xC9 byte field.
            Object(Matching, "game/sweep/sweep_800D5BCC.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk_bba.c", mw_version="GC/2.6"),
            Object(Matching, "game/sweep/sweep_800D8828.c"),
            Object(Matching, "dolphin/dvd/dvd_9.c"),  # DVDGetCurrentDiskID, real name/signature confirmed via pikmin2 (was raw sweep-tool fn_800DAE88 placeholder) - landed as a dependency of __OSReboot; graduated out of game/sweep/ into its own dvd_N.c file (address range not contiguous with dvd_5.c/dvd_1.c, so kept separate rather than merged)
            Object(Matching, "dolphin/ai/ai_800DF75C.c", mw_version="GC/1.2.5n"),  # AIStartDMA/AIGetDMAStartAddr: real Dolphin SDK functions ported verbatim from pikmin2's ai.c, true 100%. Sandwiched between an unclaimed gap (AIInitDMA/AISetStreamPlayState region) not yet landed.
            Object(Matching, "dolphin/ai/ai_800DF868.c", mw_version="GC/1.2.5n"),
            Object(Matching, "dolphin/ai/ai_800DF958.c", mw_version="GC/1.2.5n"),
            Object(Matching, "dolphin/ai/ai.c", mw_version="GC/1.2.5n"),  # AIGetStreamSampleRate/AISetStreamVolLeft/AIGetStreamVolLeft/AISetStreamVolRight/AIGetStreamVolRight: all true 100%, fused from 5 one-function-per-file splits (ai_800DFA40/50/6C/7C/98.c) into one file now that they're confirmed byte-contiguous (0x800DFA40-0x800DFAA8) - the last one (ai_800DFA98.c) also moved here from the game/sweep lib block it was originally landed in (real dolphin/ai SDK code, same GC/1.2.5n as the rest of this cluster). AISetStreamVolLeft/AISetStreamVolRight's earlier "addressing-strategy scheduling gap" was actually a compiler-version misplacement (was GC/2.7, the temporary linker-hang-workaround version) - fixed by using GC/1.2.5n like the rest of dolphin/ai/*.
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_800E1AEC.c"),
            Object(Matching, "game/sweep/sweep_800E27DC.c"),
            Object(Matching, "game/sweep/sweep_800E36FC.c"),
            Object(Matching, "game/GetArrayField0xB8.c"),  # MaybeGetArrayField0xB8 (was fn_800E4FF4): TRUE 100%, 6/6 instructions byte-identical. Was a register-scheduling tie-break for the base+offset add, closed via decomp-permuter - see file's own comment. Array stride 0x110 into lbl_8026B000 (previously-unclaimed .bss gap, 2 elements), reads field +0xB8. Struct/field names unconfirmed.
            Object(Matching, "game/sweep/sweep_800E500C.c"),
            Object(Matching, "game/sweep/sweep_800E5410.c"),
            Object(Matching, "game/sweep/sweep_800E7E24.c"),
            Object(NonMatching, "dolphin/gx/GXFrameBuf_2.c", mw_version="GC/1.2.5n"),  # GXSetDispCopyFrame2Field true 100%. GXSetCopyClamp real logic 100% (direct pikmin2 port), compiler-version fix reduced 11->7 raw byte diffs but this specific remainder is CONFIRMED still present after the fix (genuine, not a version artifact): retail computes `(clamp&1)==1` via the full cntlzw-based equality idiom (subi/cntlzw/extrwi), ours via a slightly different instruction selection (subfic-based variant) - tried multiple C rewrites earlier, none closed it. Not chased further - not a worklist item. Real addresses 0x800EC9E8/0x800ECA0C. Own file since not contiguous with GXFrameBuf.c's GXSetDispCopyGamma claim.
            Object(NonMatching, "dolphin/gx/GXFrameBuf_5.c", mw_version="GC/1.2.5n"),  # Compiler-version fix applied (was game/sweep GC/2.7). GXSetDispCopyYScale (prepended, real address 0x800ECC9C) direct pikmin2 port with __GXGetNumXfbLines (N/A/inlined) written inline: real logic 100%, 49->45 diffs after the version fix - some improvement but a real residual gap remains, not chased further. GXSetCopyClear, real address 0x800ECD68, direct pikmin2 port, real logic 100%, 29->26 diffs after the version fix - same story, real residual gap, not chased further. Own file since not contiguous with GXFrameBuf.c/_2.c/_3.c/_4.c's claims.
            Object(NonMatching, "dolphin/gx/GXFrameBuf_4.c", mw_version="GC/1.2.5n"),  # GXSetDispCopySrc/GXSetTexCopySrc/GXSetDispCopyDst: FIXED - all true 100%. The "instruction-scheduling gap" was this file's compiler-version misplacement (GC/2.7 instead of real SDK code's GC/1.2.5n, same class as OSReboot.c/the AI functions - see kero_configure_py_lib_block_trap memory); overriding mw_version alone closed all 3 remaining diffs completely. GXSetTexCopySrc confirmed by exact-size identity match, renamed from fn_800EC808 in symbols.txt too - was referenced as fn_800EC808 in game/UIMessageUpdate.c's MaybeUpdateTextDisplay, fixed to call the real name. Real addresses 0x800EC78C/0x800EC808/0x800EC884. GXAdjustForOverscan prepended (real address 0x800EC648, was the unclaimed fn_800EC648 gap between GXGeometry.c and this file - extended this file's split start back to cover it) - identified by exact size match (0x144) to pikmin2's own empty/stripped "UNUSED FUNCTION" listing of the same name; real body ported from ac-decomp's GXFrameBuf.c with 3 corrections against Kero's own disasm (xfbHeight branch condition's exact bitmask, an extra real viHeight conditional ac-decomp lacks, and a signed-division `srawi`/`addze` idiom for one term) plus one real struct-field fix (GXRenderModeObjKero's xFBmode is `s32` not `u32`, confirmed via a `cmpwi` vs `cmplwi` compare). fuzzy_match 94.0%, 11 remaining raw diffs are pure instruction-scheduling order (a `viTVmode` load position difference, same class as the `__GXData`-load-scheduling gap elsewhere), not chased further. Own file since not contiguous with GXFrameBuf.c/_2.c/_3.c's claims.
            Object(NonMatching, "dolphin/gx/GXFrameBuf.c", mw_version="GC/1.2.5n"),  # GXSetDispCopyGamma: true 100%, real SDK match. Renamed from sweep placeholder fn_800ECFE8 while landing GXInit.c/__GXInitGX (called from __GXInitGX and MaybeResetTextWindows/fn_80134584 elsewhere) - real field cpDisp added to GXData at 0x1EC (see GXInit.h). GXCopyDisp/GXCopyTex added (real addresses 0x800ECFFC/0x800ED164, appended - contiguous with this file's existing claim, extending it up to GXFrameBuf_3.c's start). Direct ports of pikmin2's real bodies. FIXED the `newDest >> 5` bitfield-pack step: retail's actual SDK source hand-wrote `__rlwimi(reg, (u32)dest, 27, 11, 31)` directly (the `& 0x3FFFFFFF` mask pikmin2's decomp source shows is dead code once GX_SET_REG's own 21-bit window is applied, and retail folds mask+shift+insert into one instruction with a pre-rotated shift amount) rather than pikmin2's friendly `GX_SET_REG(reg, newDest >> 5, 11, 31)` macro form - confirmed via direct objdump of obj/GXFrameBuf.o (not `elfutil.py diff`'s pretty-print, whose column labels were inverted for this comparison). GXCopyDisp: 46 diffs (incl. a real 4-byte length mismatch) -> 16 diffs, fuzzy_match 89.7%. GXCopyTex: fuzzy_match 91.1%. Remaining diffs in both are the established __GXData-load-scheduling gap, not this bitfield bug - not chased further. Two more real GXData fields confirmed and named along the way: cpTexStride (0x1F8, was unconfirmed padding) and cpTexZ (0x200, was unconfirmed padding) - both per pikmin2's byte-identical-SDK GXData.h offsets, cross-checked against real field usage here.
            Object(NonMatching, "dolphin/gx/GXLight.c", mw_version="GC/1.2.5n"),  # Compiler-version fix (was misplaced in game/sweep at GC/2.7) landed here, FIXING GXSetNumChans and GXSetChanCtrl completely (both true 100%). GXSetChanAmbColor/GXSetChanMatColor (real addresses 0x800ED740/0x800ED830) real logic 100%, still 26 diffs each after the version fix - not chased further, worth another look. Extended backward to 0x800ED328 to prepend the GXInitLight*/GXLoadLightObjImm cluster (9 functions, real addresses 0x800ED328-0x800ED740): GXInitLightAttnA/GXInitLightAttnK/GXInitLightPos/GXInitLightDir/GXInitLightColor/GXLoadLightObjImm all true 100%; GXInitLightDistAttn real logic 100% (dtk 100%, only pooled-constant relocation-name residual); GXInitLightSpot 97.2% and GXInitSpecularDir 79.9% both have real logic 100% but hit a genuine MWCC auto-fusion mismatch (our compile fuses `a*b+c`/`a*b-c` chains into fmadds/fnmsub that retail's real compile leaves as separate fmuls/fadds/fmul/fsub) - permuter search improved but didn't close either, not chased further. Landed as one of GXInit.c/__GXInitGX's ~65 real-named-but-unimplemented dependencies (see that Object() entry).
            Object(Matching, "game/sweep/sweep_800EED08.c"),
            Object(Matching, "dolphin/gx/GXPerf.c", mw_version="GC/1.2.5n"),  # GXSetGPMetric+GXClearGPMetric: both true 100%, real SDK match verbatim against pikmin2's byte-identical-SDK GXPerf.c. GXSetGPMetric (0x848 bytes) was a named-but-unported extern (symbols.txt already had the real name/size); claim expanded to swallow the preceding unclaimed 0x800F0058-0x800F08A0 gap. GXClearGPMetric renamed from sweep placeholder fn_800F08A0 while landing GXInit.c/__GXInitGX.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/TRKRuntimeState.c", mw_version="GC/2.6"),  # Real backing storage for a 0x19BC-byte .bss region, previously an unclaimed auto blob - see this file's own top comment.
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/nubinit.c", mw_version="GC/2.6", extra_cflags=["-sdata 0", "-sdata2 0"]),  # TRKTerminateNub is truly 100%; TRKNubWelcome's only gap is a string-literal pool position/address (@62_801638D8 vs @6) - real logic is byte-identical otherwise, will resolve once more of the project's string layout is filled in. TRKInitializeNub (+ inlined TRKInitializeEndian, pikmin2 Address: N/A): real logic/call order 100% correct, INCLUDING a genuine structural divergence from pikmin2's literal source order (retail calls the UART-init block right after TRKInitializeDispatcher, before TRKInitializeSerialHandler/TRKInitializeTarget, not after - confirmed via retail's own relocation order, not assumed). Also confirmed MWTRACE/InitializeProgramEndTrap (debug-only in the reference decomp) are absent entirely, not just no-ops. FIXED the small-vs-far addressing gap: gTRKBigEndian is real .bss (~0x38 KB from both SDA bases per the link map - genuinely out of SDA21 range), but our compile was emitting invalid sda21-relative stores for it anyway; fixed with -sdata 0/-sdata2 0 (file-level extra_cflags), which also makes our compile reuse retail's single far-address-into-a-register-then-3-stores shape instead of 3 independent sda21 stores. Remaining gap after that fix (55 raw diffs, but almost all one root cause via a uniform +4-byte offset cascade): retail's prologue interleaves the r31 spill-save with `li r31,0` (freeing r31 for TRKInitializeEndian's result/the outer ret immediately), while our compile batches the r31/r30 spill-saves together and needs a temporary (r4) until the merge point - a genuine, isolated register-allocation/spill-scheduling tie, not a logic difference (every instruction past the merge point is byte-identical modulo the offset shift). Tried 17 manual C-level variants plus ~11,500 permuter iterations - no valid/portable improvement found, not chased further.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/serpoll.c", mw_version="GC/2.6"),  # TRKGetInput landed true 100% (ported from pikmin2, real structural divergence: retail reads+checks a byte via TRKReadBuffer1_ui8 before posting the event, releasing the buffer on failure, unlike pikmin2's simpler version). Register-allocation gotcha: `id` must be declared `int`, not `s32` (`signed long`) - MWCC assigns saved registers differently by exact type even though both are 4 bytes; found via the permuter, not by hand. fn_800F1A6C (likely TRKTestForPacket by call-graph position) left undecompiled - out of scope for this entry. (This file's .bss triggers the benign "Alignment expected 8" SPLIT warning at gTRKFramingState - see file-top note.)
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/usr_put.c", mw_version="GC/2.6"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/InitDefaultSaveRecord.c"),  # MaybeInitDefaultSaveRecord (was fn_800F5ED0): true 100% - resets a 0x20-byte record to fixed default values.
            Object(Matching, "game/sweep/sweep_800F5F74.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk.c", mw_version="GC/2.6"),
            Object(Matching, "game/sweep/sweep_800F6EB0.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/targcont.c", mw_version="GC/2.6"),
            Object(Matching, "game/GetTrkTargetByte.c", extra_cflags=["-sdata 0", "-sdata2 0"]),  # MaybeGetTrkTargetByte (was fn_800F73DC): true 100% - trivial getter for lbl_8026FA30, sitting immediately before its own setter. No bl callers found.
            Object(Matching, "game/SetTrkTargetByte.c", extra_cflags=["-sdata 0", "-sdata2 0"]),  # MaybeSetTrkTargetByte (was fn_800F73EC): true 100% - trivial setter for lbl_8026FA30, a real .bss byte (not .sbss) - -sdata/-sdata2 forced to 0 for the same reason as game/SetTrkDispatchWord.c. Sole bl caller at 0x800F1F50, not yet identified.
            Object(Matching, "game/sweep/sweep_8010B090.c"),
            Object(Matching, "game/sweep/sweep_8010CB00.c"),
            Object(Matching, "game/sweep/sweep_8010CB9C.c"),
            Object(Matching, "game/sweep/sweep_8010CCD4.c"),
            Object(Matching, "game/sweep/sweep_8010CD9C.c"),
            Object(Matching, "game/sweep/sweep_8010CE28.c"),
            Object(NonMatching, "game/AdjustClampedFieldFromEvent.c"),  # MaybeAdjustClampedFieldFromEvent (was fn_8010D658): 19/54 words differ (delta-extraction/clamp register-reuse gap, see file's own comment) - unpacks a 32-bit event word, adjusts+clamps a value to [0,0x7F], looks like an input/calibration event handler. 1 bl caller found, not yet identified.
            Object(Matching, "game/sweep/sweep_80112084.c"),
            Object(NonMatching, "game/ScaleU16ToInt.c"),  # MaybeScaleU16ToInt (was fn_801135E8): 99.67% - the only diff is the int-to-float magic-constant pooling gap, same accepted class as game/FloatSplitUtil.c.
            Object(Matching, "game/sweep/sweep_801139CC.c"),
            Object(Matching, "game/sweep/sweep_8011467C.c"),
            Object(Matching, "game/sweep/sweep_80115588.c"),  # MaybeClearScratchBuffer (renamed from fn_80115588, real name/subsystem unconfirmed): true 100%, graduated from raw m2c_sweep output with a proper header include and descriptive Maybe-prefixed names for it + MaybeScratchBufferPtr (was lbl_8029C6A8) - see file's own comment.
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
            Object(Matching, "game/SetSlotRecordField0x1C.c"),  # MaybeSetSlotRecordField0x1C (was fn_8011D570): true 100% - struct-array-subscript cast fixes the indexed_load_store_plateau. Setter for a 0xF4-byte-stride array element's own +0x1C field. 5 bl callers found, none yet identified.
            Object(Matching, "game/GetSlotRecordField0x9C.c"),  # MaybeGetSlotRecordField0x9C (was fn_8011D954): true 100% - same struct-array-subscript fix. Getter, same array, offset +0x9C. Merged with address-contiguous neighbors MaybeGetSlotRecordField0x90 (was fn_8011D968, formerly game/GetSlotRecordField0x90.c): true 100% - same struct-array-subscript fix, offset +0x90; MaybeGetSlotRecordField0x70 (was fn_8011D97C, formerly game/GetSlotRecordField0x70.c): true 100% - same struct-array-subscript fix, u16 field at +0x70; and MaybeSetSlotRecordField0xA0 (was fn_8011D990, formerly game/SetSlotRecordField0xA0.c): true 100% - same struct-array-subscript fix, offset +0xA0.
            Object(Matching, "game/sweep/sweep_8011DDF4.c"),
            Object(Matching, "game/sweep/sweep_8011DEF0.c"),
            Object(Matching, "game/GetTableFieldOnly.c"),  # MaybeGetTableFieldOnly (was fn_8011E050): true 100% - transparent forwarding wrapper calling fn_8011ECD4(index, NULL), discarding its optional out-param write. 1 bl caller found, not yet identified.
            Object(Matching, "game/sweep/sweep_8011E074.c"),
            Object(Matching, "game/ForwardSimpleEvent2.c"),  # MaybeForwardSimpleEvent2 (was fn_8011E0D4): true 100%.
            Object(Matching, "game/sweep/sweep_8011E248.c"),
            Object(Matching, "game/WaitForFlagByte0x281.c"),  # MaybeWaitForFlagByte0x281 (was fn_8011E518): true 100% - spin-waits on lbl_80294AF0+0x281 (opaque runtime-state blob). Struct/field name unconfirmed.
            Object(Matching, "game/sweep/sweep_8011E81C.c"),
            Object(Matching, "game/ShrinkCounter0x368.c"),  # MaybeShrinkCounter0x368 (was fn_8011EBF8): true 100% - dead first arg (real data in r4, dispatch-wrapper pattern); shrinks lbl_8029D368 by size rounded up to 32.
            Object(Matching, "game/sweep/sweep_8011EDB4.c"),
            Object(Matching, "game/sweep/sweep_8011EEF0.c"),
            Object(Matching, "game/DspCommand.c"),  # MaybeSendDspCommand (was fn_8011EFFC): TRUE 100% match. Sends 2 sequential DSPSendMailToDSP commands with DSPCheckMailToDSP busy-wait acks; also calls not-yet-landed fn_80115EC0 and MaybeGetElapsedTimeUnits. Found via a fresh m2c_sweep scan (93.1% match out of the gate, one instruction reorder closed the rest). Sole caller fn_8011D32C not investigated.
            Object(Matching, "game/GetElapsedTimeUnits.c"),  # MaybeGetElapsedTimeUnits (was fn_8011F070): true 100% - literally OSTicksToMicroseconds(OSGetTick() - lbl_8029C71C), the real SDK macro, confirmed by matching its exact __OSBusClock-based divisor. 1 bl caller found, not yet identified.
            Object(Matching, "game/sweep/sweep_8011F0BC.c"),
            Object(Matching, "game/sweep/sweep_8011F248.c"),
            Object(Matching, "game/ForwardSimpleEvent3.c"),  # MaybeForwardSimpleEvent3 (was fn_8011FA60): true 100% - a 2-level dead-first-arg chain (confirmed via fn_8011F6AC own disasm too).
            Object(Matching, "game/sweep/sweep_80127D20.c"),
            Object(Matching, "game/AllocExtraBuffer.c"),  # AllocExtraBuffer (was fn_8012A2EC): TRUE 100% - shared "(re)allocate ctx's extra data buffer" primitive used by AllocActor.c and InitRenderSlotFromTemplate.c.
            Object(NonMatching, "game/PoolNodeList.c"),  # MaybeUnlinkPoolNode (79.5%, pre-existing unreproduced dead-branch gap) + LinkPoolNode (TRUE 100%, its real append counterpart) - intrusive-linked-list unlink/link, either via a node's owner's child list or the global g_poolNodeListHead list.
            Object(Matching, "game/sweep/sweep_8012A4AC.c"),
            Object(Matching, "game/GetArrayElementField0xC.c"),  # MaybeGetArrayElementField0xC (was fn_8012A4F8): true 100% - re-derived as (index+1)'s own +4 field to fix the indexed_load_store_plateau. Returns (base+index*8)'s own +0xC field. 7 bl callers found, widely scattered, none yet identified.
            Object(Matching, "game/AllocCountedWordArray.c"),  # MaybeAllocCountedWordArray (was fn_8012A5C4): true 100% - same r30/r31 register tie-break as MaybeAllocCountedArray, fixed the same way (static-inline GameHeapAlloc wrapper, returning s32* here) - allocates+zeroes a count*8+8-byte block, stores count at offset 0. 1 bl caller found, not yet identified.
            Object(Matching, "game/sweep/sweep_8012B5A8.c"),
            Object(Matching, "game/GetIndirectArrayWord.c"),  # MaybeGetIndirectArrayWord (was fn_8012B5B0): true 100% - reads ctx's own +8 field as an s32 array pointer and returns element `index`.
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
            Object(NonMatching, "game/AllocActorSlot.c"),  # AllocActorSlot (was fn_8012CB5C) - the fixed-size actor pool's raw slot allocator (free-list or bump-allocate), inits a default identity 3x3 matrix + scale-1 vector. raw_bytes_match 21/55 (~62%) - logic confirmed correct, plateaus on 2 register-choice gaps (permuter ran ~50k iterations, best 130/480, never reached 0 - see kero_actor_task_allocators memory).
            Object(Matching, "game/ReleaseAllPoolNodesInArray.c"),  # MaybeReleaseAllPoolNodesInArray (was fn_8012CC30): true 100% - bulk-releases every in-use node in a fixed-stride (0x80-byte) array back to its pool's freelist, same inner logic as MaybeReleasePoolNode's release branch but without the unlink/children-check steps. Found scanning gaps around the AllocCounted*Array cluster.
            Object(Matching, "game/AllocCounted128ByteArray.c"),  # MaybeAllocCounted128ByteArray (was fn_8012CCFC): true 100% - same r30/r31 register tie-break as MaybeAllocCountedArray, fixed the same way (static-inline GameHeapAlloc wrapper) - allocates+zeroes a count*0x80+0x10-byte block, stores count at offset 4. 1 bl caller found, not yet identified.
            Object(Matching, "game/sweep/sweep_8012D274.c"),
            Object(Matching, "game/sweep/sweep_8012D48C.c"),
            Object(Matching, "game/InitCounterState.c"),  # MaybeInitCounterState (was fn_8012D4F8): true 100% - memset(ctx, 0, 0x28) then sets 6 small flag/counter fields to their initial values. Merged with its address-contiguous neighbor GetMessageTexCacheSlot (was fn_8012D54C, formerly game/GetMessageTexCacheSlot.c): TRUE 100%, 5/5 instructions - tiny slot-pointer helper (base + index*0x24 + 0x14). Called from BindTextRenderState.c/MessageTextureCache.c/FlushMessageTextureCacheEntry.c.
            Object(Matching, "game/sweep/sweep_8012D744.c"),
            Object(Matching, "game/sweep/sweep_8012D7D0.c"),
            Object(Matching, "game/GetTexCacheEntryPtr.c"),  # GetTexCacheEntryPtr (was fn_8012DA30): TRUE 100%, 5/5 instructions - tiny slot-pointer helper (base + index*0x40 + 8). Called from game/DrawEngineFlush.c and game/DrawItemListSetup.c (both had a real missing/mistyped-argument bug fixed at their call sites).
            Object(Matching, "game/AllocCounted64ByteArray.c"),  # MaybeAllocCounted64ByteArray (was fn_8012DCA8): true 100% - same r30/r31 register tie-break as MaybeAllocCountedArray, fixed the same way (static-inline GameHeapAlloc wrapper, returning s32* here) - allocates+zeroes a count*0x40+8-byte block, stores count at offset 0. 1 bl caller found, not yet identified.
            Object(Matching, "game/sweep/sweep_8012E58C.c"),
            Object(Matching, "game/sweep/sweep_8012EAD8.c"),
            Object(Matching, "game/sweep/sweep_80135278.c"),
            Object(Matching, "game/sweep/sweep_8013567C.c"),
            Object(NonMatching, "game/CopyIndexedField0x2C.c"),  # MaybeCopyIndexedField0x2C (was fn_80135750): real logic 100% correct, same lwzx-vs-immediate-offset residual as MaybeGetArrayElementField0xC (indexed_load_store_plateau), not chased. Reads self+8 as a raw word-index into self itself, copies that element field +0x2C into self+0x10. Struct/field names unconfirmed.
            Object(Matching, "game/sweep/sweep_80135B1C.c"),
            Object(Matching, "game/sweep/sweep_8013615C.c"),
            Object(NonMatching, "game/AllocTask.c"),  # AllocTask (was fn_80136270) - the scheduler's generic task allocator+registrar, scanning lbl_8029C888's slot array. raw_bytes_match 101/127 - logic confirmed, real unrolled-by-8 fill loop not reproduced.
            Object(Matching, "game/AllocTaskManager.c"),  # MaybeAllocTaskManager (was fn_801364B8): true 100% - one-time allocator for the task manager singleton lbl_8029C888 that AllocTask reads maxSlots/slot-array from. 1 bl caller found, not yet identified.
            Object(Matching, "game/IntegrateClampedValue.c"),  # MaybeIntegrateClampedValue (was fn_80137018): true 100% - generic "integrate then clamp" utility (value += rate*fn_80141044(), then clamp to [min,max]), skipped if rate matches a sentinel constant. 52 bl callers found, a widely shared utility.
            Object(Matching, "game/sweep/sweep_801375C0.c"),
            Object(NonMatching, "game/LayoutTextLine.c"),  # LayoutTextLine (was fn_80137788) - real glyph-layout pass for DrawText's plain-string text (a simpler sibling of LayoutText/game/Message.c's richer message-ID text). Real per-glyph UV-packing formula confirmed via disasm bit-for-bit (12-bit U packed at bit4, 12-bit V packed at bit8 of a wider word, each scaled by the font atlas's cell width/height). UPDATED: retyped its font-atlas global to the real, complete FontAtlasContext* (see include/game/Message.h) as part of a 3-file struct consolidation - regressed from a near-exact 2/73-word residual to 49/74 (296 vs retail's 292 bytes; see the function's own doc comment for the full account of what was tried and the genuine MWCC codegen sensitivity found) in exchange for real structural correctness across game/Message.c/game/BindTextRenderState.c too. A permuter run is in progress to see if this specific residual is closable.
            Object(Matching, "game/sweep/sweep_80137D7C.c"),
            Object(Matching, "game/sweep/sweep_8013AFCC.c"),
            Object(Matching, "game/AllocCounted48ByteArray.c"),  # MaybeAllocCounted48ByteArray (was fn_8013BB58): true 100% - same r30/r31 register tie-break as MaybeAllocCountedArray, fixed the same way (static-inline GameHeapAlloc wrapper, returning s32* here) - allocates+zeroes a count*0x30+0x88-byte block, stores count at offset 0. 1 bl caller found, not yet identified.
            Object(Matching, "game/InvokeTaskCallback.c"),  # MaybeInvokeTaskCallback (was fn_8013D198): true 100% - invokes the function pointer at ctx1+0x24 with 3 args; the same field MaybeCancelAndResetTask calls directly with only 2. 4 bl callers found (one is MaybeCancelAndResetTask's own phase-6 branch), the other 3 not yet identified.
            Object(Matching, "game/AllocQueueNode.c"),  # MaybeAllocQueueNode (was fn_8013DB00): true 100% - allocates+inits a 0x1C-byte node via a pool's own allocator function pointer. MaybeReleaseQueueChannel (was fn_8013DB84, immediately contiguous): true 100% - releases a channel's own sub-items back through the same pool's release callback (pool+0x24), re-fetching the callback/context fresh before each of the 4 calls (never cached), matching game/RenderSlotLink.c/AllocRenderSlotEntry.c's own "always re-fetch" tell. Called from fn_8013C9AC (2 sites), not yet independently landed.
            Object(Matching, "game/CancelAndResetTask.c"),  # MaybeCancelAndResetTask (was fn_8013EBD0): true 100% - cancels ctx0's current phase (calling one of 2 different callbacks depending on phase 4/5/6), then resets several fields and re-invokes a completion callback at ctx0+0x38. 2 bl callers found, neither yet identified.
            Object(Matching, "game/UpdateFadeState.c"),  # MaybeUpdateFadeState (was fn_8013F618): true 100% (raw-byte verified) - classic fade-in/fade-out state machine, advances a position accumulator and an elapsed timer toward a duration. 10 bl callers found, none yet identified.
            Object(Matching, "game/sweep/sweep_8013F710.c"),
            Object(Matching, "game/sweep/sweep_8013FC14.c"),
            Object(Matching, "game/AdvanceGrowState.c"),  # MaybeAdvanceGrowState (was fn_8014003C): true 100% - grows ctx->0x4 toward ctx->0x8 by delta while state is 1 or 2, clamping at target and resetting the state byte to 0 once done if ctx->0x3 bit 0 is set.
            Object(Matching, "game/sweep/sweep_80140098.c"),
            Object(Matching, "game/sweep/sweep_801405A4.c"),
            Object(NonMatching, "game/FloatSplitUtil.c"),  # MaybeSplitFloatToInt/MaybeSplitFloatToFloat/MaybeFmodf (were fn_80141678/fn_801416B4/fn_80141700): ~99.7% each - a contiguous trio of float utility helpers (split into int+frac, split into float+frac, and floating-point modulo). Only diff is an accepted constant-pooling gap, see MaybeSplitFloatToInt's own comment.
            Object(NonMatching, "game/MTRandom.c"),  # MTRandomSmall/MTRandom/MTSeed (were fn_8014126C/fn_80141454/fn_80141634) - standard MT19937 (verified exact match on N/M/matrix constant/all 4 tempering shifts), bundled directly into the game's own code rather than using MSL's actual rand()/srand() (checked against pikmin2's real MSL_C rand.c, a different trivial LCG). ~97/~71 call sites for the 2 output functions project-wide. Logic and output sequence confirmed correct; NonMatching because this version shares the regen algorithm via one static helper instead of retail's 2 duplicated inline copies.
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_8002772C.c"),  # auto-integrated: fn_8002772C
            Object(Matching, "game/sweep/sweep_800BA7E8.c"),  # auto-integrated: fn_800BA7E8
            Object(Matching, "game/StoreDualSlotValue.c"),  # MaybeStoreDualSlotValue (was fn_800BA818): true 100% - "first empty of 2" pending-value store, 19 bl callers scattered across a wide address range, not tied to one subsystem.
            Object(Matching, "game/sweep/sweep_800BAF78.c"),  # auto-integrated: fn_800BAF78
            Object(Matching, "game/sweep/sweep_8010A278.c"),  # auto-integrated: fn_8010A278
            Object(Matching, "game/sweep/sweep_8012E55C.c"),  # auto-integrated: fn_8012E55C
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
            Object(NonMatching, "MSL/ansi_fp.c"),  # __num2dec/__str2dec/__timesdec/__ull2dec/__count_trailing_zerol ported verbatim from pikmin2's MSL_Common_Embedded/ansi_fp.c (decimal<-double print direction only - see include/MSL/ansi_fp.h; the decimal->double half used by strtod/atof was never linked into Kero's retail binary), all 5 confirmed byte-identical. __num2dec_internal is 1 relocation-name-only diff (a pooled 0.0 double literal can't carry retail's shared symbol name from a standalone compile), otherwise byte-identical - see file header. __two_exp has a real, deeper gap (stack frame size, one reordered __timesdec call in the odd-exponent tail) not chased further since it isn't a pikmin2_worklist.txt target itself.
            Object(Matching, "MSL/copysign.c"),  # fdlibm s_copysign.c, ported for ldexp - byte-identical (0 real diffs), no FP literals in its own body
            Object(NonMatching, "MSL/cos.c"),  # fdlibm s_cos.c, ported for GXInitLightSpot's cosf() call
            Object(NonMatching, "MSL/k_cos.c"),  # fdlibm k_cos.c (__kernel_cos), ported for cos()
            Object(NonMatching, "MSL/k_rem_pio2.c"),  # fdlibm k_rem_pio2.c (__kernel_rem_pio2), ported for __ieee754_rem_pio2's large-argument path (unreachable by any currently-landed caller). Includes a `static` floor() helper - real retail address not located, needed only by this unreached path.
            Object(NonMatching, "MSL/k_sin.c"),  # fdlibm k_sin.c (__kernel_sin), ported for cos()
            Object(NonMatching, "MSL/rem_pio2.c"),  # fdlibm e_rem_pio2.c (__ieee754_rem_pio2), ported for cos()
            Object(Matching, "MSL/direct_io.c"),
            Object(Matching, "MSL/file_io.c", extra_cflags=["-inline noauto"]),
            Object(Matching, "MSL/FILE_POS.c"),
            Object(NonMatching, "MSL/frexp.c"),  # fdlibm s_frexp.c, ported for __num2dec_internal - byte-identical except the `two54` subnormal-scaling constant's relocation name (pooled literal, same issue as ansi_fp.c's 0.0 - see there)
            Object(NonMatching, "MSL/ldexp.c"),  # fdlibm s_ldexp.c, ported for __num2dec_internal - byte-identical except 4 pooled-constant relocation names (two54/twom54/big/tiny), same root cause as frexp.c/ansi_fp.c
            Object(NonMatching, "MSL/mbstring.c"),  # wcstombs: r30/r31 swap persists across merge/reorder/type changes; wctomb itself is 100%
            Object(Matching, "MSL/mem.c"),
            Object(Matching, "MSL/mem_funcs.c"),
            Object(Matching, "MSL/misc_io.c"),
            Object(Matching, "MSL/modf.c"),  # fdlibm s_modf.c, ported for __num2dec_internal - byte-identical, no FP literals in its own body so no pooling caveat
            Object(Matching, "MSL/parse_format.c"),
            Object(Matching, "MSL/string.c"),
            Object(NonMatching, "MSL/printf.c"),  # vprintf/printf/__StringWrite/__FileWrite/__pformatter: all true 100% (raw_bytes_match confirmed). sprintf has a real, pre-existing register-allocation/scheduling gap (unrelated to everything below, not yet investigated). float2str/round_decimal/double2hex (formerly their own file, MSL/float2str.c - now deleted) were RECOMBINED into this TU and it fixed both of their previously-documented 4-byte gaps: double2hex is now byte-identical (raw_bytes_match IDENTICAL); float2str is byte-identical except one pooled-0.0-double-constant relocation-name diff (see its own doc comment above `float2str`'s definition below) - the same accepted, not-further-closable class already documented for MSL/ansi_fp.c/frexp.c/ldexp.c. round_decimal is byte-identical.
            #
            # HOW THIS WAS FIXED (a prior session tried recombining these into
            # this same TU once already and reverted it - see git blame/memory
            # kero_float2str_pool_merge if present - it broke __pformatter's
            # own previously-true-100% match without fixing float2str/
            # double2hex). This attempt succeeded by being careful about two
            # things the prior attempt evidently wasn't:
            #  1. Function ORDER inside the merged file matters for MWCC's
            #     string-literal pooling. Authored in TRUE retail source
            #     order confirmed from pikmin2's own printf.c (double2hex,
            #     round_decimal, float2str, __pformatter, __FileWrite,
            #     __StringWrite, printf, vprintf, sprintf - pikmin2 lines
            #     508/641/699/925/1197/1206/1222/1240/1308), not the reversed
            #     "linked address order" this project's files are normally
            #     *written* in (see the old float2str.c's LAYOUT QUIRK
            #     comment) - this project's linker reverses a file's
            #     function-definition order into link order, so writing in
            #     true source order here reproduces retail's actual linked
            #     layout too. Re-derived and confirmed via elfutil.py diff
            #     against real retail disassembly (not just trusted from the
            #     old comment) that the missing `addi r4,r4,0x1` was exactly
            #     a 1-byte shift of the ENTIRE @stringBase0 pool used by
            #     float2str/double2hex's inf/nan strings, consistent with one
            #     extra leading byte contributed by __pformatter's own
            #     `buff_ptr = "";` (and `wcs_ptr = L"";`) literal(s) - sharing
            #     that TU with the pooling functions in the right order closed
            #     it for both functions.
            #  2. double2hex had a SEPARATE, unrelated 11-word gap after the
            #     pool fix: a pure register-rotation in its hex-digit-
            #     extraction loop (retail used r8/r6/r7 for hex_precision/q/
            #     working_byte where our compile used r6/r7/r8 - same 3
            #     registers, different assignment, no logic difference).
            #     Closed by reordering that loop's local variable
            #     declarations (`char *p, *q; char working_byte; int
            #     hex_precision;` instead of declaring hex_precision first) -
            #     a classic MWCC -O4 register-allocator declaration-order
            #     sensitivity, same general class noted elsewhere in this
            #     project (see kero_mwcc_typedef_register_alloc memory).
            # Full regression check after landing: every function in this
            # file, MSL/printf_2.c, and MSL/parse_format.c re-verified via
            # raw_bytes_match/rawdiff - only the pre-existing accepted gaps
            # remain (sprintf's own gap, printf_2.c/parse_format.c's jump-
            # table @N-counter-name gaps) - nothing regressed, in particular
            # __pformatter is still confirmed IDENTICAL.
            Object(NonMatching, "MSL/printf_2.c"),  # longlong2str/long2str: real logic 100% correct on both (raw_bytes_match confirms every mismatch besides 2 relocation-only diffs per function is a display artifact). The 2 real remaining diffs per function are each half of one `lis/addi @ha/@l` pair loading that function's compiler-emitted switch jump table (longlong2str's `@1249`/8025AA00, long2str's `jumptable_8025AA84`) - both already real, confirmed, correctly-addressed symbols in symbols.txt (flipped scope:local->scope:global, and this file's own `.data` range claimed to cover both tables), but MWCC always names a switch's jump table with its own compiler-internal anonymous `@N` counter (dependent on how many other anonymous symbols preceded it earlier in the same TU) - there's no way to force that counter to match retail's from C source, so this is an accepted, not-further-closable gap, same general class as `block$16`/the anonymous-string-pool-numbering gaps found elsewhere this session. The actual jump table BYTES at that real address are identical regardless of which symbol name points to them, so the final linked DOL is unaffected. Own file since real Kero link order puts them contiguous with parse_format.c, not with __pformatter in printf.c (float2str/round_decimal/double2hex are now landed IN printf.c's own TU, immediately before __pformatter - see printf.c's own comment - but that doesn't change the link-order split here). Needed scope:global in symbols.txt (were scope:local, matching pikmin2's `static`) for the cross-file call from __pformatter, same as float2str/double2hex/@stringBase0/@wstringBase0 (the anonymous ""/L"" string-pool labels __pformatter references - also needed scope:global to avoid the classic _ADDRESS-suffix relocation-name mismatch; unlike the "block$16"-style MWCC-identifier case elsewhere in this project, these had no special characters so the scope flip alone fixed them cleanly).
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
