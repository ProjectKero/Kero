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
            Object(NonMatching, "dolphin/os/OS_1.c"),  # ClearArena: persistent r0/r3/r4 register-allocation swap in BOOT_REGION load block
            Object(NonMatching, "dolphin/os/OS.c"),  # OSInit/OSExceptionInit added (prepended, contiguous with this file's existing exception-vector code): real logic 100% correct, confirmed via m2c (run first, per this project's standing rule) cross-checked against pikmin2's own real source almost verbatim. Remaining gap is the same well-established string-pool-position class as DVDInit/__fstLoad's OSReport format strings (a ~0x44-byte offset shift cascades through every subsequent branch target since code size differs slightly with each string's addressing) plus minor instruction-scheduling variance (mr vs addi-0 equivalents, one srwi/srwi. recording-form difference) - not chased further. __ArenaLo/__ArenaHi are real linker-provided address symbols (referenced via far lis+addi, not sda21 - confirmed via disasm, not a variable to dereference); _stack_addr is the real name for the linker's stack-base symbol (m2c found this immediately; pikmin2's own literal `_db_stack_end` name doesn't match Kero's real relocation name here). Found and fixed a real dtk-format bug along the way: dolphin/os.h's `__OSDeviceCode` extern used the AT_ADDRESS macro only in a comment, never actually invoking it, so cross-file use silently required real linkage that doesn't exist for this absolute-address variable - worked around the same way OS_1.c's InquiryCallback already does (a local `: 0x800030E6` binding per TU, not a real extern). AreWeInitialized/BI2DebugFlag/BI2DebugFlagHolder needed scope:global (were scope:local, the classic _ADDRESS-suffix footgun). DriveBlock (renamed via real-offset match, contiguous right after DriveInfo) added to symbols.txt. Caught and fixed a real regression mid-edit: moving __OSSetExceptionHandler/__OSGetExceptionHandler's function bodies earlier in the file (to get their prototypes visible before OSInit/OSExceptionInit use them) changed their own codegen (clrlwi+slwi became a fused clrlslwi) even though nothing about their own bodies changed - fixed by keeping the real definitions in their original position and only forward-declaring prototypes early, a real lesson that -O4 codegen for an unrelated function can be sensitive to pure source-order shuffling elsewhere in the same file, not just to a function's own logic.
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
            Object(NonMatching, "dolphin/os/OSThread.c"),  # Extended to the full real scheduler: OSGetCurrentThread/OSInitThreadQueue/UnsetRun/__OSGetEffectivePriority/OSExitThread/OSSleepThread byte-length exact; most others close (OSSuspendThread/OSCancelThread notably bigger - explicit-case duplication vs real switch-fallthrough, not chased). Still blocked from Matching by __OSUnlockAllMutex (fn_800D4220) having no owning .c file yet.
            Object(Matching, "dolphin/os/OSTime.c"),
            Object(Matching, "dolphin/os/OSAudioSystem.c"),
            Object(NonMatching, "dolphin/os/OSReset.c"),  # ported verbatim from projectPiki/pikmin2; 98.0% overall, 4/6 functions truly byte-identical. Calls into __PADDisableRecalibration, not independently landed yet (declared extern; already has a confirmed address). Remaining gap is bootThisDol's unpinned .sbss addend plus a VI-register immediate-splitting scheduling difference, not logic.
            Object(Matching, "dolphin/os/OSResetSW.c"),  # __OSResetSWInterruptHandler, true 100%. HoldDown is extern (not defined) since OSGetResetButtonState, not yet ported, also needs it.
            Object(NonMatching, "dolphin/os/OSSync.c"),  # __OSInitSystemCall: 14/32 instructions match, real logic/calls confirmed correct (memcpy/DCFlushRangeNoSync/ICInvalidateRange with the right args) but retail schedules the repeated `handler` argument loads differently (mr vs addi r,r,0, and lis grouping) - real -O4 scheduling difference, not chased further.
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
            Object(NonMatching, "dolphin/dvd/dvd_4.c"),  # DVDInit: real logic 100% verbatim, re-ported after an accidental source-loss incident (see kero_dvd_recovery memory) - not re-verified to the original session's exact tuning. bootInfo->boot_code is Kero's already-established "boot_code" field (same 0x20 offset, pre-existing naming choice in this project's OSBootInfo struct). Depends on __DVDInitWA (unlanded, worklist item, real address only). Remaining gaps (confirmed real, not logic bugs): the "load fst\n" string's pool position (not closable per-function, same class as elsewhere), and retail keeps bootInfo->boot_code's loaded value live across both the JTAG-magic and 0xD15EA5E comparisons (single load, reused register) while this compile reloads it - tried caching it in an explicit local, no effect, likely a genuine -O4 CSE-scheduling quirk, not chased further. Own file rather than combined with dvd.c's AlarmHandler - see kero_dvd_recovery memory for the cyclic-link-order reason.
            Object(Matching, "dolphin/dvd/dvd.c"),  # AlarmHandler, 100%. Real body diverges from pikmin2's literal source (stores stateCoverClosed_CMD through DVDLastState and calls it indirectly rather than directly - confirmed via m2c, not guessed). Own file rather than combined with dvd_4.c's DVDInit or dvd_2.c's cbForStateMotorStopped - see kero_dvd_recovery memory.
            Object(NonMatching, "dolphin/dvd/dvd_2.c"),  # cbForStateMotorStopped 70%/stateReady 73%/stateBusy 58% (all real logic 100% via m2c/pikmin2, remaining gaps are confirmed real -O4 register/flow scheduling, see kero_dvd_recovery and kero_undecompiled_leads memory). Own file rather than combined with dvd_5.c - see kero_dvd_recovery memory for the cyclic-link-order reason.
            Object(Matching, "dolphin/dvd/dvd_5.c"),  # DVDReadDiskID: true 100%, including its own copy of issueCommand (pikmin2 Address: N/A, inline static - real address confirmed via disasm before writing). DVDReadAbsAsyncForBS (bonus find, renamed from fn_800DA4F0 via exact-size match): true 100% (raw_bytes_match confirms - objdiff-cli's branch-target display shows false mismatches on both functions here, same known display artifact as elsewhere), reuses this file's existing static issueCommand copy since it's the same TU.
            Object(NonMatching, "dolphin/dvd/fstload.c"),  # cb: true 100%. __fstLoad: real logic 100% verbatim (no structural divergence from pikmin2's literal source, unlike most of the rest of the dvd cluster) - remaining gaps are both cosmetic relocation-name-only (raw bytes differ only in which symbol name a relocation points to, not real logic): the retail passthrough's local `block` static has a dtk-assigned `$16` disambiguation suffix (another TU elsewhere has a same-named local) that MWCC's C frontend won't accept in an identifier under this project's flags, and one OSReport format string lands in a different anonymous string-pool slot (same not-closable-per-function class as DVDInit's "load fst\n"). Own file, exactly contiguous with vi.c's start. `status`/`bb2`/`idTmp` (file-static pointers/int) and `bb2Buf`/`block` (file-static byte buffers) needed scope:global in symbols.txt (were scope:local/unnamed) to avoid the classic cross-object `_ADDRESS`-suffix mismatch - MWCC then placed them at the real retail addresses on its own, no splits.txt claim needed since they're plain C statics.
            Object(Matching, "dolphin/dvd/dvd_1.c"),  # DVDReset/DVDGetCommandBlockStatus/DVDGetDriveStatus/DVDInquiryAsync: all true 100%. FatalErrorFlag/PausingFlag are BOOL (signed) not u32 - matters for codegen (cmpwi vs cmplwi), caught via disasm diff not assumed. FatalErrorFlag/PausingFlag/executing/DummyCommandBlock/stateReady renamed scope:global, most left extern/unclaimed.
            Object(Matching, "dolphin/dvd/dvdlow_5.c"),  # AlarmHandlerForTimeout: true 100%.
            Object(NonMatching, "dolphin/dvd/dvdlow_3.c"),  # DVDLowWaitCoverClose: real logic 100% (4 assignments + return, ported verbatim), tiny -O4 instruction-scheduling difference in which register/order the 4 stores land - not chased, same not-per-function-closable class as elsewhere.
            Object(Matching, "dolphin/dvd/dvdlow_4.c"),  # DVDLowStopMotor: true 100%, including SetTimeoutAlarm (pikmin2 Address: N/A, inline static, folded here matching InitMetroTRK's pattern). AlarmHandlerForTimeout renamed scope:global.
            Object(Matching, "dolphin/dvd/dvdlow_1.c"),  # __DVDInitWA: true 100%. Depends on __DVDLowSetWAType (unlanded, worklist item, real address only). CommandList/NextCommandNumber renamed scope:global in symbols.txt (were scope:local) but left extern/unclaimed via splits.txt - claiming their storage produced a real link-order cycle with dvdlow.c's own claimed ranges.
            Object(Matching, "dolphin/dvd/dvdlow_2.c"),  # __DVDLowSetWAType: true 100%. WorkAroundType/WorkAroundSeekLocation renamed scope:global, left extern/unclaimed (same pattern as dvdlow_1.c).
            Object(NonMatching, "dolphin/dvd/dvdlow.c"),  # DVDLowReset: real logic verbatim matches pikmin2, re-ported after an accidental source-loss incident (see kero_dvd_recovery memory) - not re-verified to the original session's exact tuning. ResetOccurred/LastResetEnd renamed scope:global in symbols.txt (were scope:local, same _ADDRESS-suffix mismatch fix as TRK_mainError/ErrorCode2Num elsewhere). Remaining gap: retail picks r4 for the shared __DIRegs/__PIRegs 0xCC00xxxx base pointer, this compile picks r3 - confirmed real register-allocation-only difference (all 47 instructions otherwise identical), a local-variable experiment to force it made things worse, not chased further.
            Object(NonMatching, "dolphin/dvd/dvdlow_6.c"),  # __DVDInterruptHandler: 85% (28/187 mismatched), real logic 100% via m2c/pikmin2 - see kero_dvd_recovery and kero_undecompiled_leads memory for the remaining -O4 scheduling gap. Own file rather than combined with dvdlow.c's DVDLowReset - one Object() spanning both real address ranges created a cyclic link-order dependency with the auto blobs between them (dtk error: "Cyclic dependency encountered while resolving link order"), same class of issue as dvd.c/dvd_2.c's own AlarmHandler/cbForStateMotorStopped split.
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
            Object(NonMatching, "dolphin/vi/vi_5.c"),  # setVerticalRegs, ported verbatim from pikmin2; 82.8% fuzzy (-O4 register scheduling, same class as VIFlush below). Real live caller is VISetBlack (vi_3.c, 100% Matching)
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
            Object(NonMatching, "dolphin/pad/Pad_4.c"),  # PADInit: real logic 100% correct (confirmed via m2c cross-checked against pikmin2's own source, matches almost verbatim including the CmdProbeDevice loop fully unrolled by -O4 since SI_MAX_CHAN=4 is compile-time-constant). Documented partial: CmdProbeDevice (a separate static array in pikmin2's literal source) isn't independently relocated in the real compiled output - it's addressed as Type's base + a compile-time 0x40 offset (confirmed via disasm, matches Type/Origin/CmdProbeDevice's real contiguous static layout - see pad.h). Remaining gap is the wireless-fix-mode time computation calling __shr2i (logical shift) in our compile vs __ashr2i (arithmetic) in retail for the exact same `(time >> N) & 0xffff` expression - tried forcing (u64) casts, made no difference (MWCC's optimizer picks the helper based on something other than surface cast syntax here, and the masked-off sign bits make both semantically equivalent regardless) - not chased further, plus the resulting register-allocation cascade.
            Object(Matching, "dolphin/pad/Pad_5.c"),  # PADSetSpec: true 100%, verbatim port confirmed via m2c (PAD_SPEC_2/3/4/5 all collapse to one default case targeting SPEC2_MakeStatus, matching pikmin2's own switch exactly - not a divergence). SPEC0_MakeStatus/SPEC1_MakeStatus/SPEC2_MakeStatus (renamed via exact-size match, 0x174/0x174/0x470) referenced by address only, not landed.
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
            Object(NonMatching, "dolphin/gx/GXMisc.c"),  # __GXSetVAT through GXPokeZMode, 20 functions (GXInvalidateVtxCache renamed from fn_800EB818 this session - real SDK match, exact size 0x10), confirmed real SDK names (GXSetArray/GXInvalidateVtxCache/GXFlush byte-length exact; __GXAbort/GXSetDrawSync/GXDrawDone/GXPokeAlphaMode close). fn_800EB828 (VAT component-count table) heavily simplified, not byte-matched - real bit-packing tail not re-derived, AND its true identity is now in question (see its comment - size/call-site evidence points at GXSetTexCoordGen2 instead). GXSetMisc's token 2/3 field mapping was FIXED this session (was writing inDispList/dlSaveContext, real mapping per ac-decomp's GXEnum.h is dlSaveContext/abtWaitPECopy - see GXInit.h). The function at 0x800EBAA8 (previously wrongly named "GXSetNumTevStages") was RENAMED to GXSetNumTexGens this session - the real GXSetNumTevStages is a different address, 0x800EF49C, not address-contiguous with this file, landed in its own file dolphin/gx/GXTev.c instead (see that Object() entry). GXData struct fields confirmed via Kero's own disasm named (see include/dolphin/gx/GXInit.h) - the struct is real Dolphin SDK per pikmin2's byte-identical-SDK GXData.h, and the "larger than tww's" 0x0A8-0x5A8 region flagged as unidentified in earlier sessions is now mostly filled in (landed alongside GXInit.c, see its Object() comment above). GXPokeAlphaRead/GXPokeAlphaUpdate/GXPokeBlendMode/GXPokeColorUpdate/GXPokeDstAlpha/GXPokeDither/GXPokeZMode added (real addresses 0x800EBFF8-0x800EC108, contiguous extension of this file's claim, confirmed via symbols.txt) - direct ports of pikmin2's real GXMisc.c bodies via the same __peReg[] PE-register-poke pattern GXPokeAlphaMode already used.
            Object(NonMatching, "dolphin/gx/GXTev_2.c"),  # GXSetTevSwapMode/GXSetTevSwapModeTable true 100%. GXSetTevKColorSel/GXSetTevKAlphaSel/GXSetAlphaCompare/GXSetZTexture real logic 100% but all hit the __GXData-load-scheduling gap (same class as GXClearBoundingBox/GXSetFieldMask elsewhere - now confirmed on 8 functions this session), not chased further. Contiguous cluster (0x800EF0B0-0x800EF300), direct pikmin2 ports. Own file since not contiguous with GXTev.c's GXSetNumTevStages claim.
            Object(Matching, "dolphin/gx/GXTev.c"),  # GXSetNumTevStages, true 100% - real address 0x800EF49C, size 0x28, confirmed via direct disasm (count-1 packed into genMode bits 18-21, dirtyState|=4, no XF write) matching pikmin2's real GXTev.c byte-for-byte. Own file since it isn't address-contiguous with GXMisc.c (see kero_dvd_recovery memory for the same class of split).
            Object(Matching, "dolphin/gx/GXPixel.c"),  # GXSetBlendMode/GXSetColorUpdate/GXSetAlphaUpdate/GXSetZMode, all true 100% - real addresses 0x800EF80C/0x800EF860/0x800EF88C/0x800EF8B8, confirmed via m2c/disasm matching pikmin2's real GXPixel.c exactly. GXSetColorUpdate/GXSetAlphaUpdate were referenced as fn_800EF860/fn_800EF88C in game/UIMessageUpdate.c's MaybeSetRenderOption (fixed to call these real names). Landed as GXInit.c/__GXInitGX dependencies (see that Object() entry).
            Object(Matching, "dolphin/gx/GXPixel_2.c"),  # GXSetZCompLoc, true 100% - real address 0x800EF8EC, size 0x34, matching pikmin2's real GXPixel.c exactly. Own file since it isn't address-contiguous with GXPixel.c (see kero_dvd_recovery memory for the same class of split).
            Object(NonMatching, "dolphin/gx/GXPixel_3.c"),  # GXSetPixelFmt (prepended, real address 0x800EF920) real logic 100%, direct pikmin2 port - its p2f lookup table claimed at its real .data address 0x8025A338 (moved to file scope to get the real symbol name instead of MWCC's function-local-static "$N" mangling, same class of fix as GXSetTevOp's tables). 37 raw diffs remain: register-allocation swaps plus the __GXData-load-scheduling gap (now confirmed on 9 functions this session) plus one real instruction-count difference (212 our bytes vs 216 real) - not chased further. GXSetDither/GXSetDstAlpha/GXSetFieldMode true 100%; GXSetFieldMask real logic 100% but a pure register-allocation swap (6 raw byte diffs) - same not-per-function-closable -O4 class as GXSetClipMode/GXSetNumChans, see its own comment. Real addresses 0x800EF9F4-0x800EFB0C, contiguous cluster, matching pikmin2's real GXPixel.c exactly. Own file since it isn't address-contiguous with GXPixel.c/GXPixel_2.c.
            Object(NonMatching, "dolphin/gx/GXTransform.c"),  # GXSetScissor (prepended, real address 0x800EFEF4) true 100%. GXSetScissorBoxOffset real logic 100% but 14 diffs, same length - retail fuses the `/2` divide directly into the GX_SET_REG bit-insert's rotate amount (`rlwimi ...,31,...`), ours computes it as a separate srwi first; not chased further. GXSetClipMode, real address 0x800EFFAC, size 0x28, real logic 100% verbatim (confirmed via m2c/disasm). Remaining gap is __GXData load-scheduling/register-choice - see file's own comment for what was tried (explicit local pointer, permuter). Landed as one of GXInit.c/__GXInitGX's ~65 real-named-but-unimplemented dependencies (see that Object() entry).
            Object(Matching, "dolphin/gx/GXFifo.c"),  # 15 functions, all true 100% (5 originally-named + 10 bonus finds via exact size/call-graph match against the reference decomps). GXCPInterruptHandler (0x800EA658, immediately before this file's claimed range) confirmed same real name/size but NOT ported (structurally diverges - inlines 3 handler functions, references an address already claimed by an unrelated function under a different name).
            Object(NonMatching, "dolphin/gx/GXGeometry_2.c"),  # __GXSetDirtyState: ported verbatim from pikmin2, callees confirmed via disasm to match exactly - including __GXUpdateBPMask, a real no-op in this retail build already landed as Nop_800EED08 (its call slot's target confirmed via disasm, not a naming coincidence).
            Object(NonMatching, "dolphin/gx/GXGeometry.c"),  # GXSetLineWidth/GXSetPointSize/GXEnableTexOffsets (prepended, real addresses 0x800EC4E4/0x800EC524/0x800EC564) + GXSetCullMode/GXSetCoPlanar (0x800EC5AC/0x800EC5F0), all true 100%. __GXSetGenMode (7/9 instructions match) - same real -O4 __GXData-load-scheduling gap as GXBump.c's __GXFlushTextureState (identical shape: FIFO cmd write, then a genMode/bpMask read, then bpSentNot write), not chased further.
            Object(Matching, "dolphin/gx/GXBump_2.c"),  # GXSetNumIndStages, real address 0x800EEC9C, direct pikmin2 port. Own file since not contiguous with GXBump.c's claim.
            Object(NonMatching, "dolphin/gx/GXBump.c"),  # __GXSetIndirectMask true 100%. __GXFlushTextureState (7/9 instructions match) has a real -O4 scheduling difference for when it loads __GXData relative to the FIFO command byte write - tried both a local-pointer cache and inline access, neither reproduces retail's exact interleaving; not chased further. GXSetTevOp appended (contiguous, real address 0x800EED60, direct pikmin2 port incl. its 4 static TEVCOpTable/TEVAOpTable rodata arrays claimed at their real .data address 0x8025A2C0): real logic 100%, 2 remaining diffs are a relocation-encoding-only quirk for the one table at its section's offset 0 (anonymous section symbol vs named local symbol, same resolved address) - see file comment.
            Object(NonMatching, "dolphin/gx/GXAttr.c"),  # GXClearVtxDesc (appended, real address 0x800EB1DC, contiguous with __GXCalculateVLim), true 100%. __GXSetVCD (+ __GXXfVtxSpecs, N/A/inlined per reference decomp): real logic 100%, ported verbatim as two functions matching pikmin2's source exactly. Remaining gap is __GXData pointer-reload scheduling around the volatile GXWGFifo writes - retail reloads the global pointer exactly twice at specific points that neither a shared local pointer (over-merges, 184b vs retail's 188b) nor direct global access everywhere (under-merges, 200b) reproduces; same not-per-function-closable -O4 CSE class as __GXFlushTextureState/__GXSetGenMode (see kero_sweep_cleanup_passes), not chased further. __GXCalculateVLim: real logic 100% (69/73 instructions), remaining gap is 3 function-local static tables (tbl1/tbl2/tbl3) landing at a different .sdata position than retail's real ones - same not-per-function-closable class as string-pool-position gaps (see kero_sweep_cleanup_passes rule 14/17), not a real logic bug.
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
            Object(NonMatching, "game/UIMessageUpdate.c", extra_cflags=["-use_lmw_stmw on"]),  # MaybeSetMessageBoxTarget 100%; MaybeRestoreMessageBoxRenderState/MaybeUpdateMessageBoxDisplay size-exact; MaybeResetMessageBoxWindows/MaybeDrawMessageBoxBackground/MaybeAdvanceMessageBoxFrame structurally correct (big shared MessageBoxState struct, several offsets modeled via raw pointer casts) but not byte-tuned. MaybeSetRenderOption: CORRECTED 2026-08-31 - prior "99%+ instruction-identical, only 3 branch targets differ" claim was never actually re-verified with diff_symbol and is WRONG. Real diff_symbol shows a genuine structural gap (~428 raw_bytes_match diffs, most of the function): retail caches &g_messageBoxState into r31 once at function entry and reuses that base in every case body + uses a plain compare-chain for the low case range; our source calls M2C_FIELD(&g_messageBoxState, ...) independently per case (reloading the address every time) and compiles the low range as a jump table instead. Real fix needs a rewrite caching the base pointer once and matching retail's dispatch shape - not attempted yet, not a worklist item, see kero_render_option_and_horver memory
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
            Object(Matching, "dolphin/dsp/dsp.c", mw_version="GC/1.2.5n"),
            Object(NonMatching, "dolphin/gx/GXFrameBuf_3.c", mw_version="GC/1.2.5n"),  # GXClearBoundingBox: real logic 100%, direct pikmin2 port. Compiler-version fix applied (was game/sweep GC/2.7) - 12 diffs remain, real residual __GXData-load-scheduling gap (same class as GXSetClipMode/GXSetFieldMask, both confirmed still real after their own version checks), not chased. Real address 0x800ED2F0. Own file since not contiguous with GXFrameBuf.c/GXFrameBuf_2.c.
            Object(Matching, "game/sweep/sweep_800ED328.c"),
            Object(Matching, "game/sweep/sweep_800ED5A8.c"),
            Object(Matching, "game/sweep/sweep_800EDEA8.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/mainloop.c", mw_version="GC/2.6"),  # TRKNubMainLoop: real logic/control-flow 100% verbatim (24/62 instrs off, all one root cause). All callees (TRKGetNextEvent/TRKGetBuffer/TRKDispatchMessage/TRKTargetInterrupt/TRKTargetSupportRequest/TRKDestructEvent/TRKGetInput/TRKTargetStopped/TRKTargetContinue) already have confirmed real addresses in symbols.txt even where their own C bodies aren't independently landed yet (same as InitMetroTRK calling InitMetroTRKCommTable by name only). Gap: gTRKInputPendingPtr is real .bss (not .sbss) in symbols.txt, but our compile still auto-places it as sda21-addressable (1-instr lwz) where retail uses far 3-instr lis+addi+lwz addressing - same small-vs-far addressing threshold class of gap as TRK_mainError/lc_base elsewhere in this project, not chased.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/nubevent.c", mw_version="GC/2.6"),  # TRKPostEvent/TRKGetNextEvent/TRKInitializeEventQueue all confirmed truly 100% via raw instruction-word comparison; objdiff-cli's branch-target display can show false-positive mismatches comparing two separately-compiled (unlinked) .o files even when bytes are identical - always verify with raw bytes, not the tool's displayed diff, when a mismatch looks like just a branch immediate
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/mutex_TRK.c", mw_version="GC/2.6"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/dispatch.c", mw_version="GC/2.6"),  # Tried the GC/1.2.5n compiler-version fix that helped elsewhere in this audit (see kero_compiler_version_regression_found memory) - made TRKDispatchMessage worse (29 diffs / length 128 vs 132, vs the previous 22-ish under GC/2.7 after the naming fixes), reverted. TRKInitializeDispatcher/TRKDispatchMessage (see file's own big comment): real dispatch is NOT pikmin2's switch statement but a 32-entry function-pointer jump table (MaybeDispatchTable, .data:0x8025A448) bounds-checked against MaybeDispatchTableSize (.bss:0x8026D268) - confirmed via disasm, not guessed. Both functions' real logic is 100% correct; both share the same MaybeDispatchTableSize small-vs-far-addressing threshold gap (same class as TRK_mainError/lc_base elsewhere), and TRKDispatchMessage additionally has one redundant clrlwi mask retail emits that MWCC optimizes away here (permuter ran 450+ iterations without closing it) - neither chased further. 15 of 32 table slots point to distinct not-yet-independently-landed handler functions (several behaviorally identified this session, see file comment), referenced by address only.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/mpc_7xx_603e.c", mw_version="GC/2.6"),  # TRKSaveExtended1Block/TRKRestoreExtended1Block, both true 100% (pure verbatim asm). gTRKCPUState's real size (0x430) is bigger than what these two functions alone touch - other, not-yet-ported code also references it.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/targimpl_5.c", mw_version="GC/2.6"),  # TRK_flush_cache, true 100%, pure verbatim asm - own file since not contiguous with the rest of the deferred targimpl.c cluster.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/targimpl_2.c", mw_version="GC/2.6"),  # __TRK_get_MSR, true 100% - split out of targimpl.c (deferred cluster) since this one function is trivial/self-contained
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/targimpl_3.c", mw_version="GC/2.6"),  # TRKTargetStopped/TRKTargetSetStopped, both true 100% - reuses the gTRKState/TRKState.isStopped field established by dolphin_trk_impl.c (now shared via trk.h). Own file since non-contiguous with the rest of the deferred targimpl.c cluster.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/targimpl_4.c", mw_version="GC/2.6"),  # TRK_ppc_memcpy/TRKInterruptHandler/TRKExceptionHandler/TRKTargetSetInputPendingPtr/TRKInterruptHandlerEnableInterrupts/TRKSwapAndGo: all true 100%, pure verbatim asm. Expanded TRKState with gpr[32]/lr/ctr/xer/dar/dsisr/inputActivated, all confirmed real offsets via disasm. Two same-file forward asm branches (`b TRKInterruptHandlerEnableInterrupts` from TRKSwapAndGo; `bne TRKExceptionHandler` from TRKInterruptHandler) each needed an explicit extern prototype before use - MWCC's asm-block label resolution doesn't see a later same-file definition without one, unlike a genuinely cross-file branch target. TRKExceptionHandler/TRKInterruptHandler use gTRKExceptionStatus/gTRKSaveState/gTRKCPUState/TRK_saved_exceptionID with raw hex offsets rather than pikmin2's struct-member asm syntax (StopInfo_PPC exceptionInfo{PC@0,exceptionID@8}+exceptionDetected@0xd; Default_PPC{GPR[32]@0,PC@0x80,LR@0x84,CR@0x88,CTR@0x8c,XER@0x90}; ProcessorState_PPC{transport_handler_saved_ra@0x42c,Extended1.exceptionID@0x2f8}, all confirmed via disasm), matching this file's existing convention. TRK_saved_exceptionID needed scope:global (was scope:local, only 2 bytes, contiguous right before gTRKState). TRK_ppc_memcpy prepended (contiguous, was previously the boundary with targimpl_2.c).
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/targimpl_8.c", mw_version="GC/2.6", extra_cflags=["-use_lmw_stmw on"]),  # Tried the GC/1.2.5n compiler-version fix that helped elsewhere in this audit (see kero_compiler_version_regression_found memory) - made this file WORSE (126 diffs / length 520 vs 532, vs the previously-documented 16/131-instruction gap under GC/2.7), reverted. This file's extensively-verified GC/2.7 state (4 real bugs found+fixed, ~11000 permuter iterations) stands. TRKTargetSupportRequest: real logic 100% verbatim ported from pikmin2's real source, confirmed via m2c/disasm - 4 real bugs found and fixed along the way (gTRKCPUState.Default.GPR[3..6]/PC map to gTRKCPUState.gpr[3..6]/lr, a real global SEPARATE from gTRKState despite the similar name - see kero_dvd_recovery-style naming-collision class; the WriteFile/ReadFile branch's `length` must be passed as the raw GPR[5] pointer, not dereferenced into a local first; `ioResult` is real 1-byte storage (u8, not the 4-byte DSIOResult enum under -enum int); fn_800F4CA8's fd param is real u8, needs an explicit truncation cast pikmin2's literal C doesn't show). Needed -use_lmw_stmw on to match retail's inline stmw/lmw prologue/epilogue (not the _savegpr/_restgpr runtime-helper calls MWCC defaults to). Remaining gap (16/131 instructions, tried ~11000 permuter iterations plus several hand C-level variants, no improvement past this): `commandId` (and consequently the WriteFile/ReadFile branch's `length` pointer) lands in r27 here vs retail's r28 - a pure register-numbering swap, every actual instruction/opcode/operand otherwise identical. fn_800F495C/fn_800F483C/fn_800F46AC/fn_800F4CA8 (HandleOpenFileSupportRequest/HandleCloseFileSupportRequest/HandlePositionFileSupportRequest/TRKSuppAccessFile) not independently decompiled, referenced by address only.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/targimpl_7.c", mw_version="GC/2.6"),  # TRKPostInterruptEvent: true 100%. TRKTargetReadInstruction (pikmin2 Address: 0x800BF5F8, own real function there) kept as its own static function here too and correctly gets fully inlined away at this sole call site by -inline auto, matching retail exactly - confirmed via disasm before writing (calls TRKTargetAccessMemory directly with the literal MEMACCESS_UserMemory/TRUE args). TRKTargetInterrupt (prepended, exactly contiguous): true 100% (raw_bytes_match confirmed). TRKTargetEnableTrace/TRKTargetStepDone/TRKTargetDoStep/TRKTargetCheckStep (all pikmin2 Address: N/A) written as their own static functions matching pikmin2's source, fully re-inlined by -inline auto exactly like retail (DSSTEP_OverCount's real 0x10 value, not a guessed 1, confirmed via m2c). Two real divergences found and fixed via disasm, not guessed: (1) `gTRKState.isStopped = TRUE/FALSE` is set directly inline, NOT via a `TRKTargetSetStopped()` call like pikmin2's literal source - that function lives in a different translation unit (targimpl_3.c), so -inline auto can't fold a cross-TU call even though it's trivial; (2) `TRKStepStatus.type` is a real single-byte field (`lbz`, not `lwz`) despite pikmin2 declaring it as the 4-byte `DSStepOptions` enum - all `DSSTEP_*` values fit in a byte. TRKDoNotifyStopped (renamed from fn_800F4F84 via structural match - real body calls TRKGetFreeBuffer/TRKReleaseBuffer/TRKRequestSend plus TRKTargetAddStopInfo-or-TRKTargetAddExceptionInfo depending on commandID, all confirmed via m2c but NOT landed, real sizes diverge from pikmin2's listed sizes so each needs its own dedicated m2c pass) referenced by real address only.
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/targimpl_6.c", mw_version="GC/2.6"),  # TRKTargetAccessMemory/TRKValidMemory32: real logic 100% correct on both (verified via disasm - same DS_NoError/DS_InvalidMemory outcome for every real input), documented partial on both. TRKValidMemory32 is now 288/292 real bytes (was 684): m2c confirmed the real control flow has no `for` loop at all (direct gTRKMemMap[0] access, gTRKMemMap renamed from lbl_80163918, real SDK data verbatim from pikmin2's own memmap.h with exactly 1 entry here), but writing it that way self-recursively inlines under -O4 (1176 bytes - a small loopless self-recursive function reads as trivially inlinable); `#pragma dont_inline on` (already used elsewhere in this project for the same class of problem) fixes that, and unexpectedly keeping pikmin2's literal `for` loop form (combined with dont_inline) lands closer to real than the loop-free form, since the loop-free version over-eagerly constant-folds away the readable/writeable checks. Remaining ~4-byte gap is relocation-half ordering + one enum-compare instruction form, not chased further. TRKTargetAccessMemory's own gap is a real callee-saved-register codegen difference (retail inlines stmw/lmw, ours uses the _savegpr_25/_restgpr_25 helpers - a stack-frame-size threshold difference), not cascading from TRKValidMemory32 anymore. TRKTargetAccessMemory needed a real (not raw-byte-array) TRKExceptionStatus struct type, local to this file, so a genuine C struct assignment reproduces the confirmed 4-word inline copy/restore rather than risking a real memcpy() call. gTRKCPUState.Extended1.MSR is at real offset 0x1f8 - confirmed via disasm, NOT the ~0x1cc a hand-computed Default_PPC+Float_PPC+Extended1 struct-arithmetic offset would give (there's an unexplained systematic +4 discrepancy versus pikmin2's own ppc_reg.h layout, also seen in TRKInterruptHandler's Extended1.exceptionID@0x2f8 vs a hand-computed 0x2f4 - always use disasm-confirmed offsets for this struct, never hand arithmetic).
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/dolphin_trk_impl.c", mw_version="GC/2.6"),  # TRKInitializeTarget: 12/20 instructions match, real logic 100% correct (gTRKState.msr/.isStopped both perfect, using real far @ha/@l addressing since the struct is too big for sda21). Only gap is lc_base (a 4-byte extern) landing in .sbss in our compile vs retail's far addressing - same class of gap as TRK_mainError in main_TRK.c, not chased. InitMetroTRK: true 100%, pure verbatim asm - real pikmin2 source is a DIFFERENT file (dolphin_trk.c) but landed here since its address is contiguous with TRKInitializeTarget's, matching this file's existing precedent of merging sources for address-contiguity reasons. TRKTargetTranslate: true 100%, appended (contiguous with this file's end) - real, CONFIRMED structural simplification versus pikmin2's literal source: retail is missing the `if (val >= 0x7E000000 && val <= 0x80000000) return val;` branch entirely, not an omission on our part.
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/main_TRK.c", mw_version="GC/2.6"),  # TRK_main: real logic/call order 100% correct (12/17 instructions match) - our compile places the 4-byte static TRK_mainError in .sbss (sda21-addressable, 1 instruction/ref) while retail's real build keeps it out of small-data (far lis+stw, 2 instructions/ref) - a real compile-flag/threshold difference, not chased further. TRKInitializeNub/TRKNubMainLoop referenced but not ported. TRKLoadContext: true 100% (raw_bytes_match confirms the 2 displayed mismatches are objdiff-cli display artifacts, not real).
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/dolphin_trk_glue_2.c", mw_version="GC/2.6"),  # TRK_board_display/ReserveEXI2Port/UnreserveEXI2Port: true 100%. gDBCommTable's real layout is only partially known - now shared via trk.h (initialize_func@0x0/init_interrupts_func@0x4/post_stop_func@0x14/pre_continue_func@0x18 confirmed via disasm, rest is unconfirmed padding, struct total size 0x1C confirmed via symbols.txt).
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/dolphin_trk_glue_3.c", mw_version="GC/2.6"),  # EnableEXI2Interrupts/TRKInitializeIntDrivenUART: both true 100%, real logic diverges from pikmin2's literal source (confirmed via disasm, not guessed) - EnableEXI2Interrupts calls gDBCommTable.init_interrupts_func() unconditionally (no TRK_Use_BBA/null check, this retail build's stripped comm table has no BBA path); TRKInitializeIntDrivenUART only calls initialize_func, not pikmin2's subsequent open_func() call. InitMetroTRKCommTable (appended, exactly contiguous): true 100%, confirmed via m2c before writing - real logic has only 2 branches (hwId==1 / else), not pikmin2's literal 4-way BBA/GDEV/AMC_DDH/unknown chain, and the leading "Devkit set to" OSReport + TRK_Use_BBA=0 prologue is entirely absent. This landing fully resolves gDBCommTable's real field layout: poll_func@0x8/read_func@0xC/write_func@0x10 confirmed via this disasm (DBQueryData/DBRead/DBWrite for the TRK backend, EXI2_Poll/EXI2_ReadN/EXI2_WriteN for the EXI2 backend) - post_stop_func@0x14/pre_continue_func@0x18 keep their pikmin2-derived field names but really hold DBOpen/DBClose (TRK) or EXI2_Reserve/EXI2_Unreserve (EXI2) here. Hu_IsStub/AMC_IsStub (already-named real stubs at the very end of .text) referenced by real address only, not landed.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/dolphin_trk_glue.c", mw_version="GC/2.6"),  # TRKEXICallBack: true 100%. Own tiny file (not the pre-existing Os/dolphin/dolphin_trk_glue.c, a different, already-claimed 4-byte range) since this function's real address isn't contiguous with the rest of the pikmin2-side dolphin_trk_glue.c cluster - InitMetroTRKCommTable/EnableEXI2Interrupts/etc reference udp_cc_*/gdev_cc_*/ddh_cc_* comm backends that don't exist anywhere in this retail build's symbols.txt (gDBCommTable itself is 0x1C bytes here vs pikmin2's 0x28 - a real, smaller struct), so InitMetroTRKCommTable itself is deliberately NOT ported yet - not safe to blind-port without real disasm investigation of the reduced struct's remaining unnamed fields.
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/msgbuf.c", mw_version="GC/2.6"),  # ported verbatim from projectPiki/pikmin2; TRKSetBufferPosition/TRKReleaseBuffer/TRKGetBuffer/TRKInitializeMessageBuffers all true 100% (raw_bytes_match confirmed - branch-target-display artifacts only on the last one). TRKSetBufferPosition prepended (bonus find, not itself a worklist entry - contiguous right before TRKResetBuffer, extended this file's start). Real Kero link order differs from pikmin2's source order (TRKSetBufferPosition/TRKResetBuffer/TRKReleaseBuffer/TRKGetBuffer/TRKGetFreeBuffer/TRKInitializeMessageBuffers), confirmed via exact size match against every gap. Found and fixed a real bug: TRKResetBuffer's memset call must resolve to TRK_memset (a real, separate-address SDK-internal copy, not libc's memset) - was calling plain memset, now fixed, only a small scheduling-only gap remains. gTRKMsgBufs (was unnamed lbl_8026B8A0) needed scope:global - fixed 3 of the above functions in one shot. usr_puts_serial still not independently landed (no confirmed Kero address); TRKGetFreeBuffer's remaining gap is real callee-saved-register codegen (retail uses _savegpr_27/_restgpr_27 helpers, ours inlines stmw/lmw) plus the usr_puts_serial error string's pool position - not chased further.
            Object(Matching, "game/sweep/sweep_800FE98C.c"),
            Object(NonMatching, "OdemuExi2/DebuggerDriver_7.c", mw_version="GC/1.2.5n"),  # DBRead: real logic 100% verbatim, same swapped prologue/epilogue scheduling class as elsewhere.
            Object(NonMatching, "OdemuExi2/DebuggerDriver_6.c", mw_version="GC/1.2.5n"),  # DBGRead: real logic 100%, DBGEXISelect/DBGEXIDeselect/DBGEXISync correctly inlined this time (no dont_inline mistake). Remaining gap is the same __EXIRegs AT_ADDRESS-folded-base-not-shared-across-inlined-callers class as DebuggerDriver_3.c/_4.c (kero_sweep_cleanup_passes rule 17).
            Object(NonMatching, "OdemuExi2/DebuggerDriver_5.c", mw_version="GC/1.2.5n"),  # DBQueryData + inlined CheckMailBox: real logic 100% verbatim, remaining gap is the familiar swapped prologue/epilogue register-save order (same not-chased -O4 scheduling class as elsewhere).
            Object(NonMatching, "OdemuExi2/DebuggerDriver_8.c", mw_version="GC/1.2.5n"),  # DBInitInterrupts: real logic 100% correct, confirmed via m2c before writing (this project's standing rule) and cross-checked against pikmin2's own literal source (identical, 5 statements). Documented partial: retail's real compiled body has an extra `stwu` (two separate stack-frame pushes totaling more space than our single one) and a swapped instruction order for the two independent statements (DBGCallback=MWCallback / __OSSetInterruptHandler(0x19,DBGHandler)) - looks like -O4 may be partially inlining one of __OSMaskInterrupts/__OSSetInterruptHandler/__OSUnmaskInterrupts at this call site in retail but not here; not chased further. DBGHandler/MWCallback renamed from fn_800FEE4C/fn_800FEE8C via exact-size match, referenced by real address only (not landed) - NOT the same DBGHandler/MWCallback address ambiguity noted elsewhere in this project, that was a different, still-unresolved call site. Own file despite being exactly contiguous with DebuggerDriver_5.c, out of caution after initially (incorrectly) suspecting it regressed DBQueryData's codegen - that turned out to be DBQueryData's own pre-existing documented gap, not a new regression, but kept the split anyway since it's harmless and matches this project's established fallback pattern.
            Object(NonMatching, "OdemuExi2/DebuggerDriver_3.c", mw_version="GC/1.2.5n"),  # _DBGReadStatus (real address despite pikmin2 marking it inline static): real logic 100%. Real gotcha found: pikmin2's #pragma dont_inline on/reset belongs on the DBGReadStatus WRAPPER (not implemented here), not on _DBGReadStatus itself - copying it here by mistake suppressed inlining of DBGEXISelect/DBGEXIDeselect/DBGEXISync (all real N/A/inlined helpers) entirely, a much bigger effect than the usual dont_inline-omission gap (this is the omission's mirror image - wrongly ADDING it, not wrongly dropping it). Removing it recovered correct inlining; remaining gap is __EXIRegs's AT_ADDRESS-folded base address getting recomputed per inlined-helper instead of shared across all of them (see kero_sweep_cleanup_passes rule 17 - AT_ADDRESS folding is known not closable to 100% this way).
            Object(NonMatching, "OdemuExi2/DebuggerDriver_4.c", mw_version="GC/1.2.5n"),  # DBGReadMailbox: real logic 100%, same dont_inline-placement fix + same AT_ADDRESS-folding gap as DebuggerDriver_3.c. DBGEXIImm: real logic correct but a genuinely large -O4 loop-unrolling mismatch (165/278 instructions differ) that a straightforward verbatim port doesn't reproduce - needs the permuter or a dedicated manual pass, not chased further here.
            Object(NonMatching, "OdemuExi2/DebuggerDriver_9.c", mw_version="GC/1.2.5n"),  # DBWrite: real logic 100% verbatim (see file's own comment for full derivation/verification). Remaining gap is a real MWCC GC/2.6 register-rematerialization heuristic - retail holds the EXI ch.2 CSR/CR addresses live in a persistent register pair across the whole function (8 non-volatile regs, 0x78-byte frame) where every C-source variant tried gets them rematerialized fresh per access (5 regs, 0x40-byte frame); permuter ran 8000+ iterations with no close approach (best ~14210 vs ~15135 baseline), confirming structural not scheduling. fn_800FEF74 (DBGWrite)/lbl_8029BF50 (SendCount) identified via exact size/offset match against pikmin2's contiguous DBClose/DBOpen/DBWrite/.../DBGEXIImm cluster layout, not yet independently landed/renamed.
            Object(NonMatching, "OdemuExi2/DebuggerDriver_2.c", mw_version="GC/1.2.5n"),  # DBInitComm: real logic 100% verbatim. Found and fixed a real gap along the way: include/dolphin/exi/EXIBios.h's `extern vu32 __EXIRegs[16]` was missing AT_ADDRESS (present on the real definition in EXIBios.c but not the header's extern) - every OTHER file's __EXIRegs access up to now happened to go through EXIBios.c itself or a locally-shadowing macro, so this was never caught; fixed here (verified no regression in EXIUart.c/EXIBios.c). Remaining gap: retail keeps a real (non-eliminated) dead store for pEXIInputFlag's first, immediately-overwritten assignment (`pEXIInputFlag = (u8*)EXIInputFlag;`) that our -O4 optimizes away - tried marking the globals `volatile` to suppress the elimination, but that requires an explicit cast at the assignment (`*a = pEXIInputFlag`) that pikmin2's source doesn't have, so reverted rather than diverge from the reference source; cascades into a swapped prologue/epilogue register-save order, not chased further. Deliberately does NOT include DBInitInterrupts/DBGHandler/MWCallback (real, unresolved 8-byte address ambiguity found and reverted earlier in this project - see kero_pikmin2_port_worklist memory).
            Object(Matching, "OdemuExi2/DebuggerDriver.c", mw_version="GC/1.2.5n"),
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
            Object(Matching, "game/sweep/sweep_800D5BCC.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk_bba.c", mw_version="GC/2.6"),
            Object(Matching, "game/sweep/sweep_800D8828.c"),
            Object(Matching, "game/sweep/sweep_800DAADC.c"),  # DVDSetAutoInvalidation, real name/signature confirmed via pikmin2 (was raw sweep-tool fn_800DAADC placeholder)
            Object(Matching, "game/sweep/sweep_800DAE88.c"),  # DVDGetCurrentDiskID, real name/signature confirmed via pikmin2 (was raw sweep-tool fn_800DAE88 placeholder) - landed as a dependency of __OSReboot
            Object(Matching, "dolphin/ai/ai_800DF868.c", mw_version="GC/1.2.5n"),
            Object(Matching, "dolphin/ai/ai_800DF958.c", mw_version="GC/1.2.5n"),
            Object(Matching, "dolphin/ai/ai_800DFA40.c", mw_version="GC/1.2.5n"),
            Object(Matching, "dolphin/ai/ai_800DFA50.c", mw_version="GC/1.2.5n"),  # AISetStreamVolLeft: FIXED - true 100%. The documented "addressing-strategy scheduling gap" was actually this file's compiler-version misplacement (was compiling GC/2.7, the temporary linker-hang-workaround version, like every other file in this game/sweep block - see kero_configure_py_lib_block_trap memory) - as dolphin/ai/* real SDK code it should use GC/1.2.5n. Overriding just this Object's mw_version (not migrating the whole block, per established conservative policy) fixed it immediately, confirming the "gap" was never a real -O4 register-scheduling limitation.
            Object(Matching, "dolphin/ai/ai_800DFA6C.c", mw_version="GC/1.2.5n"),
            Object(Matching, "dolphin/ai/ai_800DFA7C.c", mw_version="GC/1.2.5n"),  # AISetStreamVolRight: FIXED - true 100%, same compiler-version fix as ai_800DFA50.c/AISetStreamVolLeft above.
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "dolphin/ai/ai_800DFA98.c", mw_version="GC/1.2.5n"),
            Object(Matching, "game/sweep/sweep_800E1AEC.c"),
            Object(Matching, "game/sweep/sweep_800E27DC.c"),
            Object(Matching, "game/sweep/sweep_800E36FC.c"),
            Object(Matching, "game/sweep/sweep_800E500C.c"),
            Object(Matching, "game/sweep/sweep_800E5410.c"),
            Object(Matching, "game/sweep/sweep_800E7E24.c"),
            Object(NonMatching, "dolphin/gx/GXFrameBuf_2.c", mw_version="GC/1.2.5n"),  # GXSetDispCopyFrame2Field true 100%. GXSetCopyClamp real logic 100% (direct pikmin2 port), compiler-version fix reduced 11->7 raw byte diffs but this specific remainder is CONFIRMED still present after the fix (genuine, not a version artifact): retail computes `(clamp&1)==1` via the full cntlzw-based equality idiom (subi/cntlzw/extrwi), ours via a slightly different instruction selection (subfic-based variant) - tried multiple C rewrites earlier, none closed it. Not chased further - not a worklist item. Real addresses 0x800EC9E8/0x800ECA0C. Own file since not contiguous with GXFrameBuf.c's GXSetDispCopyGamma claim.
            Object(NonMatching, "dolphin/gx/GXFrameBuf_5.c", mw_version="GC/1.2.5n"),  # Compiler-version fix applied (was game/sweep GC/2.7). GXSetDispCopyYScale (prepended, real address 0x800ECC9C) direct pikmin2 port with __GXGetNumXfbLines (N/A/inlined) written inline: real logic 100%, 49->45 diffs after the version fix - some improvement but a real residual gap remains, not chased further. GXSetCopyClear, real address 0x800ECD68, direct pikmin2 port, real logic 100%, 29->26 diffs after the version fix - same story, real residual gap, not chased further. Own file since not contiguous with GXFrameBuf.c/_2.c/_3.c/_4.c's claims.
            Object(Matching, "dolphin/gx/GXFrameBuf_4.c", mw_version="GC/1.2.5n"),  # GXSetDispCopySrc/GXSetTexCopySrc/GXSetDispCopyDst: FIXED - all true 100%. The "instruction-scheduling gap" was this file's compiler-version misplacement (GC/2.7 instead of real SDK code's GC/1.2.5n, same class as OSReboot.c/the AI functions - see kero_configure_py_lib_block_trap memory); overriding mw_version alone closed all 3 remaining diffs completely. GXSetTexCopySrc confirmed by exact-size identity match, renamed from fn_800EC808 in symbols.txt too - was referenced as fn_800EC808 in game/UIMessageUpdate.c's MaybeUpdateMessageBoxDisplay, fixed to call the real name. Real addresses 0x800EC78C/0x800EC808/0x800EC884. Own file since not contiguous with GXFrameBuf.c/_2.c/_3.c's claims.
            Object(Matching, "dolphin/gx/GXFrameBuf.c", mw_version="GC/1.2.5n"),  # GXSetDispCopyGamma: true 100%, real SDK match. Renamed from sweep placeholder fn_800ECFE8 while landing GXInit.c/__GXInitGX (called from __GXInitGX and MaybeResetMessageBoxWindows/fn_80134584 elsewhere) - real field cpDisp added to GXData at 0x1EC (see GXInit.h).
            Object(NonMatching, "dolphin/gx/GXLight.c", mw_version="GC/1.2.5n"),  # Compiler-version fix (was misplaced in game/sweep at GC/2.7 - see kero_configure_py_lib_block_trap memory) landed here, FIXING GXSetNumChans and GXSetChanCtrl completely (both true 100% now - their previously-documented "confirmed via permuter as not source-fixable" / "genuinely different codegen strategy" conclusions were WRONG, both were compiler-version artifacts, not real -O4 limits) and roughly HALVING GXSetChanAmbColor/GXSetChanMatColor's gap (50->26 diffs each). GXSetChanAmbColor/GXSetChanMatColor (prepended, real addresses 0x800ED740/0x800ED830) real logic 100%, direct pikmin2 ports (added real ambColor[2]/matColor[2] GXData fields at 0x0A8/0x0B0 + GX_SET_TRUNC/GXCOLOR_AS_U32 macros), still 26 diffs each after the version fix - not chased further this session but worth another look given how wrong the pre-fix diagnosis was. Landed as one of GXInit.c/__GXInitGX's ~65 real-named-but-unimplemented dependencies (see that Object() entry).
            Object(Matching, "game/sweep/sweep_800ED6B8.c"),
            Object(Matching, "game/sweep/sweep_800EED08.c"),
            Object(Matching, "dolphin/gx/GXPerf.c", mw_version="GC/1.2.5n"),  # GXClearGPMetric: true 100%, real SDK match. Renamed from sweep placeholder fn_800F08A0 while landing GXInit.c/__GXInitGX (called from __GXInitGX and MaybeResetMessageBoxWindows elsewhere).
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/Portable/nubinit.c", mw_version="GC/2.6"),  # TRKTerminateNub is truly 100%; TRKNubWelcome's only gap is a string-literal pool position/address (@62_801638D8 vs @6) - real logic is byte-identical otherwise, will resolve once more of the project's string layout is filled in. TRKInitializeNub (+ inlined TRKInitializeEndian, pikmin2 Address: N/A): real logic/call order 100% correct, INCLUDING a genuine structural divergence from pikmin2's literal source order (retail calls the UART-init block right after TRKInitializeDispatcher, before TRKInitializeSerialHandler/TRKInitializeTarget, not after - confirmed via retail's own relocation order, not assumed). Also confirmed MWTRACE/InitializeProgramEndTrap (debug-only in the reference decomp) are absent entirely, not just no-ops. Remaining gap: gTRKBigEndian is real .bss (not .sbss), so retail computes its far address once into a register and reuses it across 3 stores, while our compile uses 3 independent sda21-direct stores - same small-vs-far addressing threshold class as gTRKInputPendingPtr/TRK_mainError/lc_base elsewhere in this project, not chased further.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/serpoll.c", mw_version="GC/2.6"),  # TRKGetInput landed true 100% (ported from pikmin2, real structural divergence: retail reads+checks a byte via TRKReadBuffer1_ui8 before posting the event, releasing the buffer on failure, unlike pikmin2's simpler version). Register-allocation gotcha: `id` must be declared `int`, not `s32` (`signed long`) - MWCC assigns saved registers differently by exact type even though both are 4 bytes; found via the permuter, not by hand. fn_800F1A6C (likely TRKTestForPacket by call-graph position) left undecompiled - out of scope for this entry.
            Object(Matching, "TRK_MINNOW_DOLPHIN/Portable/usr_put.c", mw_version="GC/2.6"),
        ],
    },
    {
        "lib": "game/sweep",
        "mw_version": config.linker_version,
        "cflags": cflags_base,
        "progress_category": "game",
        "objects": [
            Object(Matching, "game/sweep/sweep_800F5F74.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk.c", mw_version="GC/2.6"),
            Object(Matching, "game/sweep/sweep_800F6EB0.c"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/dolphin_trk_glue.c", mw_version="GC/2.6"),
            Object(Matching, "TRK_MINNOW_DOLPHIN/Os/dolphin/targcont.c", mw_version="GC/2.6"),
            Object(Matching, "game/sweep/sweep_8010B090.c"),
            Object(Matching, "game/sweep/sweep_8010CB00.c"),
            Object(Matching, "game/sweep/sweep_8010CB9C.c"),
            Object(Matching, "game/sweep/sweep_8010CCD4.c"),
            Object(Matching, "game/sweep/sweep_8010CD9C.c"),
            Object(Matching, "game/sweep/sweep_8010CE28.c"),
            Object(Matching, "game/sweep/sweep_80112084.c"),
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
            Object(NonMatching, "MSL/ansi_fp.c"),  # __num2dec/__str2dec/__timesdec/__ull2dec/__count_trailing_zerol ported verbatim from pikmin2's MSL_Common_Embedded/ansi_fp.c (decimal<-double print direction only - see include/MSL/ansi_fp.h; the decimal->double half used by strtod/atof was never linked into Kero's retail binary), all 5 confirmed byte-identical. __num2dec_internal is 1 relocation-name-only diff (a pooled 0.0 double literal can't carry retail's shared symbol name from a standalone compile), otherwise byte-identical - see file header. __two_exp has a real, deeper gap (stack frame size, one reordered __timesdec call in the odd-exponent tail) not chased further since it isn't a pikmin2_worklist.txt target itself.
            Object(Matching, "MSL/copysign.c"),  # fdlibm s_copysign.c, ported for ldexp - byte-identical (0 real diffs), no FP literals in its own body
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
            Object(NonMatching, "MSL/printf.c"),  # vprintf/printf/__StringWrite/__FileWrite/__pformatter: all true 100% (raw_bytes_match confirmed). sprintf has a real, pre-existing register-allocation/scheduling gap (predates the float2str.c/ansi_fp.c work below - confirmed via object mtime, not caused by it) not yet investigated. float2str/double2hex landed in their own file, MSL/float2str.c (see that Object() entry) - printf.c itself needed no changes, it already called them by their real names. TRIED recombining float2str/round_decimal/double2hex into this same TU (to test whether sharing __pformatter's own `buff_ptr = "";` literal pool would close float2str.c's documented 4-byte gap) - reverted: it broke __pformatter's own previously-true-100% match (adjacent-function -O4 codegen sensitivity) without actually fixing float2str/double2hex. Don't retry without a real new idea.
            Object(NonMatching, "MSL/float2str.c"),  # float2str + round_decimal (fn_800FB0DC) + double2hex, ported verbatim from pikmin2's MSL_Common/printf.c using the new ansi_fp.c; separate object from printf.c because __pformatter sits between them (see printf.c's own comment - recombining them was tried and reverted). round_decimal is byte-identical; float2str/double2hex are each 4 bytes short (one missing `addi r4,r4,0x1`) because the shared inf/nan string pool's leading byte comes from __pformatter's own `buff_ptr = "";` pooling into the same table in the original single-TU printf.c. float2str/double2hex stay on tools/pikmin2_worklist.txt.
            Object(NonMatching, "MSL/printf_2.c"),  # longlong2str/long2str: real logic 100% correct on both (raw_bytes_match confirms every mismatch besides 2 relocation-only diffs per function is a display artifact). The 2 real remaining diffs per function are each half of one `lis/addi @ha/@l` pair loading that function's compiler-emitted switch jump table (longlong2str's `@1249`/8025AA00, long2str's `jumptable_8025AA84`) - both already real, confirmed, correctly-addressed symbols in symbols.txt (flipped scope:local->scope:global, and this file's own `.data` range claimed to cover both tables), but MWCC always names a switch's jump table with its own compiler-internal anonymous `@N` counter (dependent on how many other anonymous symbols preceded it earlier in the same TU) - there's no way to force that counter to match retail's from C source, so this is an accepted, not-further-closable gap, same general class as `block$16`/the anonymous-string-pool-numbering gaps found elsewhere this session. The actual jump table BYTES at that real address are identical regardless of which symbol name points to them, so the final linked DOL is unaffected. Own file since real Kero link order puts them contiguous with parse_format.c, not with __pformatter in printf.c (float2str/round_decimal/double2hex sit unclaimed in between, not yet ported - see printf.c's own comment). Needed scope:global in symbols.txt (were scope:local, matching pikmin2's `static`) for the cross-file call from __pformatter, same as float2str/double2hex/@stringBase0/@wstringBase0 (the anonymous ""/L"" string-pool labels __pformatter references - also needed scope:global to avoid the classic _ADDRESS-suffix relocation-name mismatch; unlike the "block$16"-style MWCC-identifier case elsewhere in this project, these had no special characters so the scope flip alone fixed them cleanly).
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
