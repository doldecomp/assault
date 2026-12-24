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
    "GF7E01",  # 0
    "GF7J01",  # 1
    "GF7P01",  # 2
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
config.dtk_tag = "v1.9.0"
config.objdiff_tag = "v3.8.3"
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

# Main DOL game code
cflags_main = [
    *cflags_base,
    "-Cpp_exceptions on",
    "-RTTI on",  # vtables point at local __RTTI__ objects in .sdata
    "-str reuse,readonly",  # literals live in .sdata2 (<= 8 bytes) and .rodata
    "-i include/libc",
]

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-Cpp_exceptions off",
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# MetroTRK flags (the DOL contains "MetroTRK for GAMECUBE v2.6")
cflags_trk = [
    *cflags_runtime,
    "-inline deferred",
    "-sdata 0",
    "-sdata2 0",
]

# CRI ADX/Sofdec flags. CRI built these libraries itself (the version banners carry
# "MW2407 GC20Apr2004Patch1", built Sep 3 2004). The CRI code has no small-data
# references, so -sdata 0 -sdata2 0 is required.
cflags_cri = [
    *cflags_base,
    "-Cpp_exceptions off",
    "-sdata 0",
    "-sdata2 0",
    "-str readonly",
    "-use_lmw_stmw on",
]

# REL flags
cflags_rel = [
    *cflags_base,
    "-Cpp_exceptions off",
    "-sdata 0",
    "-sdata2 0",
]

# Dolphin SDK flags (release build flags from doldecomp/dolsdk2004)
cflags_dolphin = [
    "-nodefaults",
    "-proc gekko",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-enum int",
    "-O4,p",
    "-inline auto",
    "-sym on",
    "-char unsigned",
    "-warn pragmas",
    "-requireprotos",
    '-pragma "cats off"',
    "-maxerrors 1",
    "-D__GEKKO__",
    "-DSDK_REVISION=1",
    "-DRELEASE",
    "-I-",
    "-i include",
    "-i include/libc",
    "-ir src/dolphin",
]
cflags_dolphin_o3 = ["-O3,p" if f == "-O4,p" else f for f in cflags_dolphin]

config.linker_version = "GC/2.6"


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_dolphin,
        "progress_category": "sdk",
        "objects": objects,
    }


# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/2.6",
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
        "lib": "main",
        "mw_version": "GC/2.6",
        "cflags": cflags_main,
        "progress_category": "game",
        "objects": [
            Object(NonMatching, "main/unk_8000DDA0.cpp"),
            Object(NonMatching, "main/unk_8000EBAC.cpp"),
            Object(NonMatching, "main/unk_800119A0.cpp"),
            Object(NonMatching, "main/unk_80011D4C.cpp"),
            Object(NonMatching, "main/unk_800138A0.cpp"),
            Object(NonMatching, "main/unk_80014E84.cpp"),
            Object(Matching, "main/random.cpp"),
            Object(NonMatching, "main/unk_80015B38.cpp"),
            Object(NonMatching, "main/unk_800168CC.cpp"),
            Object(NonMatching, "main/unk_80016D70.cpp"),
            Object(NonMatching, "main/unk_80017F98.cpp"),
            Object(NonMatching, "main/unk_80018068.cpp"),
            Object(NonMatching, "main/librel.c"),
            Object(NonMatching, "main/unk_8001CDA4.cpp"),
            Object(NonMatching, "main/unk_8001D904.cpp"),
            Object(Matching, "main/vs.cpp"),
            Object(NonMatching, "main/unk_8001E290.cpp"),
            Object(NonMatching, "main/unk_8001EE00.cpp"),
            Object(NonMatching, "main/unk_8001EE30.cpp"),
            Object(NonMatching, "main/unk_80020288.cpp"),
            Object(NonMatching, "main/unk_800208A0.cpp"),
            Object(NonMatching, "main/unk_80020DB4.cpp"),
            Object(NonMatching, "main/unk_80020FD4.cpp"),
            Object(NonMatching, "main/unk_80021438.cpp"),
            Object(NonMatching, "main/unk_800238AC.cpp"),
            Object(NonMatching, "main/unk_80023E60.cpp"),
            Object(NonMatching, "main/unk_80024194.cpp"),
            Object(NonMatching, "main/unk_8002617C.cpp"),
            Object(NonMatching, "main/unk_80029178.cpp"),
            Object(NonMatching, "main/unk_80029520.cpp"),
            Object(NonMatching, "main/unk_8002A14C.cpp"),
            Object(NonMatching, "main/unk_8002AAE8.cpp"),
            Object(NonMatching, "main/unk_80030C70.cpp"),
            Object(NonMatching, "main/unk_80032188.cpp"),
            Object(NonMatching, "main/unk_80032DF8.cpp"),
            Object(NonMatching, "main/unk_8003A23C.cpp"),
            Object(NonMatching, "main/unk_8003ACC4.cpp"),
            Object(NonMatching, "main/unk_8003AEB0.cpp"),
            Object(NonMatching, "main/unk_8003B3A0.cpp", extra_cflags=["-use_lmw_stmw on"]),
            Object(NonMatching, "main/unk_8003D6F0.cpp"),
            Object(NonMatching, "main/unk_8003DB74.cpp"),
            Object(NonMatching, "main/unk_8003DBF4.cpp"),
            Object(NonMatching, "main/unk_8003E14C.cpp"),
            Object(NonMatching, "main/unk_80040EE0.cpp"),
            Object(NonMatching, "main/unk_80042068.cpp"),

            # These techincally match, but I want to get the sdata2 exact
            Object(Matching, "main/unk_80042DE4.cpp"),
            Object(Matching, "main/unk_80043144.cpp"),

            Object(NonMatching, "main/unk_800433EC.cpp"),
            Object(NonMatching, "main/unk_80043BBC.cpp"),
            Object(NonMatching, "main/unk_800447A4.cpp"),
            Object(NonMatching, "main/unk_80047DF4.cpp"),
            Object(NonMatching, "main/unk_8004A790.cpp"),
            Object(NonMatching, "main/unk_80050F24.cpp"),
            Object(NonMatching, "main/unk_80055010.cpp"),
            Object(NonMatching, "main/unk_80057414.cpp"),
            Object(NonMatching, "main/unk_80057E9C.cpp"),
            Object(NonMatching, "main/unk_80059348.cpp"),
            Object(NonMatching, "main/unk_8005E0F0.cpp"),
            Object(NonMatching, "main/unk_8005E508.cpp"),
            Object(NonMatching, "main/unk_8005ECA4.cpp"),
            Object(NonMatching, "main/unk_8005F5EC.cpp"),
            Object(NonMatching, "main/unk_80068774.cpp"),
            Object(NonMatching, "main/unk_80072060.cpp"),
            Object(NonMatching, "main/unk_80073D24.cpp"),
            Object(NonMatching, "main/unk_800748BC.cpp"),
            Object(NonMatching, "main/unk_80077328.cpp", extra_cflags=["-use_lmw_stmw on"]),
            Object(NonMatching, "main/unk_8007A608.cpp"),
            Object(NonMatching, "main/unk_800809E4.cpp"),
            Object(NonMatching, "main/unk_80086940.cpp"),
            Object(NonMatching, "main/unk_800888C4.cpp"),
            Object(NonMatching, "main/unk_80089A24.cpp"),
            Object(NonMatching, "main/unk_8008A1DC.cpp"),
            Object(NonMatching, "main/unk_8008ABB4.cpp"),
            Object(NonMatching, "main/unk_8008AF3C.cpp"),
            Object(NonMatching, "main/unk_8008DD70.cpp"),
            Object(NonMatching, "main/unk_8008E480.cpp"),
            Object(NonMatching, "main/unk_8008EB2C.cpp"),
            Object(NonMatching, "main/unk_8009040C.cpp"),
            Object(NonMatching, "main/unk_800924A4.cpp"),
            Object(NonMatching, "main/unk_80092630.cpp"),
            Object(NonMatching, "main/unk_800958A8.cpp"),
            Object(NonMatching, "main/unk_80095C00.cpp"),
            Object(NonMatching, "main/unk_80096384.cpp"),
            Object(NonMatching, "main/unk_80096F04.cpp"),
            Object(NonMatching, "main/unk_8009789C.cpp"),
            Object(NonMatching, "main/unk_80097F80.cpp"),
            Object(NonMatching, "main/unk_8009858C.cpp"),
            Object(NonMatching, "main/unk_8009A438.cpp"),
            Object(NonMatching, "main/unk_8009A75C.cpp"),
            Object(NonMatching, "main/unk_8009D054.cpp"),
            Object(NonMatching, "main/unk_8009DCD8.cpp"),
            Object(NonMatching, "main/unk_8009ECC8.cpp"),
            Object(NonMatching, "main/unk_8009FA68.cpp"),
            Object(NonMatching, "main/unk_800A0EEC.cpp"),
            Object(NonMatching, "main/unk_800A2210.cpp"),
            Object(NonMatching, "main/unk_800A3804.cpp"),
            Object(NonMatching, "main/unk_800A63E4.cpp"),
            Object(NonMatching, "main/unk_800A7478.cpp"),
            Object(NonMatching, "main/unk_800A92F4.cpp"),
            Object(NonMatching, "main/unk_800AC854.cpp"),
            Object(NonMatching, "main/unk_800B14D8.cpp"),
            Object(NonMatching, "main/unk_800C2E18.cpp"),
            Object(NonMatching, "main/unk_800C3A04.cpp"),
            Object(NonMatching, "main/unk_800C3EF0.cpp"),
            Object(NonMatching, "main/ns_file.c"),
            Object(NonMatching, "main/unk_800C5590.cpp"),
            Object(NonMatching, "main/unk_800C6808.cpp"),
            Object(NonMatching, "main/unk_800C93A0.cpp"),
            Object(NonMatching, "main/unk_800C9790.cpp"),
            Object(NonMatching, "main/unk_800D3850.cpp"),
            Object(NonMatching, "main/unk_800D782C.cpp"),
            Object(NonMatching, "main/unk_800D92A4.cpp"),
            Object(NonMatching, "main/unk_800E385C.cpp"),
            Object(NonMatching, "main/unk_800E871C.cpp"),
            Object(NonMatching, "main/unk_800E9D24.cpp"),
            Object(NonMatching, "main/unk_800EB4A0.cpp"),
            Object(NonMatching, "main/unk_800EC104.cpp"),
            Object(NonMatching, "main/unk_800ED024.cpp"),
            Object(NonMatching, "main/unk_800EE208.cpp"),
            Object(NonMatching, "main/unk_800EFF64.cpp"),
            Object(NonMatching, "main/unk_800F1918.cpp"),
            Object(NonMatching, "main/unk_800F29DC.cpp"),
            Object(NonMatching, "main/unk_800F4474.cpp"),
            Object(NonMatching, "main/unk_800F4F34.cpp"),
            Object(NonMatching, "main/unk_800F5FB0.cpp"),
            Object(NonMatching, "main/unk_800F7828.cpp"),
            Object(NonMatching, "main/unk_800F964C.cpp"),
            Object(NonMatching, "main/unk_800FB918.cpp"),
            Object(NonMatching, "main/unk_800FCD50.cpp"),
            Object(NonMatching, "main/unk_80101E8C.cpp"),
            Object(NonMatching, "main/unk_80101FF0.cpp"),
            Object(NonMatching, "main/unk_80102D38.cpp"),
            Object(NonMatching, "main/unk_80104900.cpp"),
            Object(NonMatching, "main/unk_801050D8.cpp"),
            Object(NonMatching, "main/unk_80105758.cpp"),
            Object(NonMatching, "main/unk_801075BC.cpp"),
            Object(NonMatching, "main/unk_801083F0.cpp"),
            Object(NonMatching, "main/unk_80108A84.cpp"),
            Object(NonMatching, "main/unk_80109044.cpp"),
            Object(NonMatching, "main/unk_80109B08.cpp"),
            Object(NonMatching, "main/unk_80109FE0.cpp"),
            Object(NonMatching, "main/unk_8010A7D0.cpp"),
            Object(NonMatching, "main/unk_8010AF68.cpp"),
            Object(NonMatching, "main/unk_8010B1F8.cpp"),
            Object(NonMatching, "main/unk_8010C78C.cpp"),
            Object(NonMatching, "main/unk_8010D72C.cpp"),
            Object(NonMatching, "main/unk_8010E80C.cpp"),
            Object(NonMatching, "main/unk_80110358.cpp"),
            Object(NonMatching, "main/unk_80110844.cpp"),
            Object(NonMatching, "main/unk_80111474.cpp"),
            Object(NonMatching, "main/unk_80112178.cpp"),
            Object(NonMatching, "main/unk_80112F24.cpp"),
            Object(NonMatching, "main/unk_801131C0.cpp"),
            Object(NonMatching, "main/unk_801136AC.cpp"),
            Object(NonMatching, "main/unk_80114490.cpp"),
            Object(NonMatching, "main/unk_80115770.cpp"),
            Object(NonMatching, "main/unk_80115D10.cpp"),
            Object(NonMatching, "main/unk_8011622C.cpp"),
            Object(NonMatching, "main/unk_8011AA4C.cpp"),
            Object(NonMatching, "main/unk_80121ABC.cpp"),
            Object(NonMatching, "main/unk_801243F0.cpp"),
            Object(NonMatching, "main/unk_80125804.cpp"),
            Object(NonMatching, "main/unk_80126188.cpp"),
            Object(NonMatching, "main/unk_801264EC.cpp"),
            Object(NonMatching, "main/unk_801273B4.cpp"),
            Object(NonMatching, "main/unk_8012764C.cpp"),
            Object(NonMatching, "main/unk_80127CC8.cpp"),
            Object(NonMatching, "main/nk_memcard.c"),
        ],
    },
    {
        "lib": "Runtime.PPCEABI.H",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(NonMatching, "Runtime.PPCEABI.H/__mem.c"),
            Object(NonMatching, "Runtime.PPCEABI.H/__va_arg.c"),
            Object(NonMatching, "Runtime.PPCEABI.H/global_destructor_chain.c"),
            Object(NonMatching, "Runtime.PPCEABI.H/CPlusLibPPC.cp"),
            Object(NonMatching, "Runtime.PPCEABI.H/NMWException.cp", extra_cflags=["-Cpp_exceptions on"]),
            Object(NonMatching, "Runtime.PPCEABI.H/ptmf.c"),
            Object(NonMatching, "Runtime.PPCEABI.H/MWRTTI.cp", extra_cflags=["-Cpp_exceptions on"]),
            Object(NonMatching, "Runtime.PPCEABI.H/runtime.c"),
            Object(NonMatching, "Runtime.PPCEABI.H/__init_cpp_exceptions.cpp"),
            Object(NonMatching, "Runtime.PPCEABI.H/Gecko_ExceptionPPC.cp", extra_cflags=["-Cpp_exceptions on"]),
            Object(NonMatching, "Runtime.PPCEABI.H/GCN_mem_alloc.c"),
        ],
    },
    DolphinLib(
        "base",
        [
            Object(Matching, "dolphin/base/PPCArch.c"),
        ],
    ),
    DolphinLib(
        "os",
        [
            Object(Matching, "dolphin/os/OS.c"),
            Object(Matching, "dolphin/os/OSAlarm.c"),
            Object(Matching, "dolphin/os/OSAlloc.c"),
            Object(Matching, "dolphin/os/OSArena.c"),
            Object(Matching, "dolphin/os/OSAudioSystem.c"),
            Object(Matching, "dolphin/os/OSCache.c"),
            Object(Matching, "dolphin/os/OSContext.c"),
            Object(Matching, "dolphin/os/OSError.c"),
            Object(Matching, "dolphin/os/OSExec.c"),
            Object(Matching, "dolphin/os/OSFatal.c"),
            Object(Matching, "dolphin/os/OSFont.c"),
            Object(Matching, "dolphin/os/OSInterrupt.c"),
            Object(Matching, "dolphin/os/OSLink.c"),
            Object(Matching, "dolphin/os/OSMessage.c"),
            Object(Matching, "dolphin/os/OSMemory.c"),
            Object(Matching, "dolphin/os/OSMutex.c"),
            Object(Matching, "dolphin/os/OSReboot.c"),
            Object(Matching, "dolphin/os/OSReset.c"),
            Object(Matching, "dolphin/os/OSResetSW.c"),
            Object(Matching, "dolphin/os/OSRtc.c"),
            Object(Matching, "dolphin/os/OSStopwatch.c"),
            Object(Matching, "dolphin/os/OSSync.c"),
            Object(Matching, "dolphin/os/OSThread.c"),
            Object(Matching, "dolphin/os/OSTime.c"),
            Object(Matching, "dolphin/os/__start.c"),
            Object(Matching, "dolphin/os/__ppc_eabi_init.c"),
        ],
    ),
    DolphinLib(
        "exi",
        [
            Object(Matching, "dolphin/exi/EXIBios.c", cflags=cflags_dolphin_o3),
            Object(Matching, "dolphin/exi/EXIUart.c"),
        ],
    ),
    DolphinLib(
        "si",
        [
            Object(Matching, "dolphin/si/SIBios.c"),
            Object(Matching, "dolphin/si/SISamplingRate.c"),
        ],
    ),
    DolphinLib(
        "db",
        [
            Object(Matching, "dolphin/db/db.c"),
        ],
    ),
    DolphinLib(
        "mtx",
        [
            Object(Matching, "dolphin/mtx/mtx.c", extra_cflags=["-char signed"]),
            Object(Matching, "dolphin/mtx/mtxvec.c"),
            Object(Matching, "dolphin/mtx/mtx44.c", extra_cflags=["-char signed"]),
            Object(Matching, "dolphin/mtx/vec.c"),
        ],
    ),
    DolphinLib(
        "dvd",
        [
            Object(Matching, "dolphin/dvd/dvdlow.c", extra_cflags=["-char signed"]),
            Object(Matching, "dolphin/dvd/dvdfs.c", extra_cflags=["-char signed"]),
            Object(Matching, "dolphin/dvd/dvd.c", extra_cflags=["-char signed"]),
            Object(Matching, "dolphin/dvd/dvdqueue.c", extra_cflags=["-char signed"]),
            Object(Matching, "dolphin/dvd/dvderror.c", extra_cflags=["-char signed"]),
            Object(Matching, "dolphin/dvd/dvdidutils.c", extra_cflags=["-char signed"]),
            Object(Matching, "dolphin/dvd/dvdFatal.c", extra_cflags=["-char signed"]),
            Object(Matching, "dolphin/dvd/fstload.c", extra_cflags=["-char signed"]),
        ],
    ),
    DolphinLib(
        "vi",
        [
            Object(Matching, "dolphin/vi/vi.c"),
        ],
    ),
    DolphinLib(
        "pad",
        [
            Object(Matching, "dolphin/pad/Pad.c"),
        ],
    ),
    DolphinLib(
        "ai",
        [
            Object(Matching, "dolphin/ai/ai.c"),
        ],
    ),
    DolphinLib(
        "ar",
        [
            Object(Matching, "dolphin/ar/ar.c"),
            Object(Matching, "dolphin/ar/arq.c"),
        ],
    ),
    DolphinLib(
        "ax",
        [
            Object(Matching, "dolphin/ax/AX.c"),
            Object(Matching, "dolphin/ax/AXAlloc.c"),
            Object(Matching, "dolphin/ax/AXAux.c"),
            Object(Matching, "dolphin/ax/AXCL.c"),
            Object(Matching, "dolphin/ax/AXOut.c"),
            Object(Matching, "dolphin/ax/AXSPB.c"),
            Object(Matching, "dolphin/ax/AXVPB.c"),
            Object(Matching, "dolphin/ax/AXComp.c"),
            Object(Matching, "dolphin/ax/DSPCode.c"),
            Object(Matching, "dolphin/ax/AXProf.c"),
        ],
    ),
    DolphinLib(
        "axfx",
        [
            Object(Matching, "dolphin/axfx/reverb_hi.c"),
            Object(Matching, "dolphin/axfx/reverb_std.c"),
            Object(Matching, "dolphin/axfx/chorus.c"),
            Object(Matching, "dolphin/axfx/delay.c"),
            Object(Matching, "dolphin/axfx/axfx.c"),
        ],
    ),
    DolphinLib(
        "mix",
        [
            Object(Matching, "dolphin/mix/mix.c"),
        ],
    ),
    DolphinLib(
        "dsp",
        [
            Object(Matching, "dolphin/dsp/dsp.c"),
            Object(Matching, "dolphin/dsp/dsp_debug.c"),
            Object(Matching, "dolphin/dsp/dsp_task.c"),
        ],
    ),
    DolphinLib(
        "card",
        [
            Object(Matching, "dolphin/card/CARDBios.c"),
            Object(Matching, "dolphin/card/CARDUnlock.c"),
            Object(Matching, "dolphin/card/CARDRdwr.c"),
            Object(Matching, "dolphin/card/CARDBlock.c"),
            Object(Matching, "dolphin/card/CARDDir.c"),
            Object(Matching, "dolphin/card/CARDCheck.c"),
            Object(Matching, "dolphin/card/CARDMount.c"),
            Object(Matching, "dolphin/card/CARDFormat.c"),
            Object(Matching, "dolphin/card/CARDOpen.c", extra_cflags=["-char signed"]),
            Object(Matching, "dolphin/card/CARDCreate.c"),
            Object(Matching, "dolphin/card/CARDRead.c"),
            Object(Matching, "dolphin/card/CARDWrite.c"),
            Object(Matching, "dolphin/card/CARDDelete.c"),
            Object(Matching, "dolphin/card/CARDStat.c"),
            Object(Matching, "dolphin/card/CARDNet.c"),
        ],
    ),
    DolphinLib(
        "gx",
        [
            Object(Matching, "dolphin/gx/GXInit.c"),
            Object(Matching, "dolphin/gx/GXFifo.c"),
            Object(Matching, "dolphin/gx/GXAttr.c"),
            Object(Matching, "dolphin/gx/GXMisc.c"),
            Object(Matching, "dolphin/gx/GXGeometry.c"),
            Object(Matching, "dolphin/gx/GXFrameBuf.c"),
            Object(Matching, "dolphin/gx/GXLight.c"),
            Object(Matching, "dolphin/gx/GXTexture.c"),
            Object(Matching, "dolphin/gx/GXBump.c"),
            Object(Matching, "dolphin/gx/GXTev.c"),
            Object(Matching, "dolphin/gx/GXPixel.c"),
            Object(Matching, "dolphin/gx/GXDisplayList.c"),
            Object(Matching, "dolphin/gx/GXTransform.c"),
            Object(Matching, "dolphin/gx/GXPerf.c"),
        ],
    ),
    {
        # libgd was built with the game's compiler, not the SDK's:
        # GDOverflowed only matches with GC 2.x
        "lib": "gd",
        "mw_version": config.linker_version,
        "cflags": cflags_dolphin,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/gd/GDBase.c"),
        ],
    },
    {
        "lib": "libadxgca",
        "mw_version": "GC/2.7",
        "cflags": cflags_cri,
        "progress_category": "cri",
        "objects": [
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_inis.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_sjd.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_bwav.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_bahx.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_baif.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_bau.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_bsc.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_bsps.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_amp.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_crs.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_dcd.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_dcd3.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_errs.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_fsvr.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_insh.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_sfa.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_sje.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_stmc.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_tlk.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_tsvr.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_xpnd.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/srcgc/adx_mgc.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/srcgc/adx_gc.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/srcgc/adx_rnaa.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxt/adx_dcd5.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxf/adx_fini.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxf/adx_fcch.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/adxf/adx_fs.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/cvfs/cri_cvfs.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/lsc/lsc_err.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/lsc/lsc_crs.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/lsc/lsc.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/lsc/lsc_ini.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/lsc/lsc_svr.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/sj/sj_crs.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/sj/sj_mem.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/sj/sj_rbf.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/sj/sj_uni.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/sj/sj_utl.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/sj/sj_err.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/svm/svm.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/axrna/rna_err.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/axrna/rna_crs.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/axrna/ax_rna.c"),
            Object(NonMatching, "libadxgca/crimw/dev/adx/src/axrna/rna_res.c"),
        ],
    },
    {
        "lib": "libmwsfdg",
        "mw_version": "GC/2.7",
        "cflags": cflags_cri,
        "progress_category": "cri",
        "objects": [
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sud/sud_lib.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfx/sfx_set.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfx/sfx_cnv.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfx/sfx_inf.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfx/sfx_lib.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfx/sfx_alp.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfx/sfx_zmv.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfx/sfx_sud.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfx/sfx_cnv_to_ARGB8888PLN.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfx/sfx_YCC420PLN_to_ARGB8888PLN.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/dct/dct_ac.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/dct/dct_ver.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/dct/dct_fsri.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/memcpy/mcp_not.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mps/mps_dec.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mps/mps_del.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mps/mps_get.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mps/mps_lib.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpv_bdec.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpv_cdec.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpv_cmc.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpv_dec.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpv_deli.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpv_emp.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpv_err.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpv_frm.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpv_get.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpv_hdec.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpv_lib.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpv_mc.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpv_vlc.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpv_umc.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpv_mcy.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpv_m2v.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/mpv/mpvabdec.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_adxt.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_aoap.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_buf.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_con.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_hds.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_lib.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_mem.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_mps.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_mpv.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_mpvf.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_pl2.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_ply.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_pts.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_see.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_set.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_tim.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_trn.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_uo.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_vom.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_tmr.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfd/sfd_tst.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/sfh/sfh_main.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/uty/cmptime.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/uty/memcpyd.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/uty/memsetd.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/uty/muldiv.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/uty/muldivr.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/uty/uty_tmr.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/sfdcore/uty/uty_ppc.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/mwply/mwsfdfrm.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/mwply/mwsfdrna.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/mwply/mwsfdrsc.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/mwply/mwsfdsl.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/mwply/mwsfdsvm.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/mwply/mwstm.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/mwply/mwsfdsee.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/mwply/mwsfdsfx.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/mwply/mwsfdcre.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/mwply/mwsfdlib.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/mwply/mwsfdply.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/mwply/mwsfdset.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/mwply/mwsfdsvr.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/mwply/mwsfdsst.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/mwply/mwsfx_ARGB8888PLN.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/cft/srcgc/cftyp422_ppc.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/cft/srcgc/cftfx.c"),
            Object(NonMatching, "libmwsfdg/crimw/dev/sofdec/src/cft/srcgc/cftcoladj.c"),
        ],
    },
    {
        "lib": "TRK_MINNOW_DOLPHIN",
        "mw_version": config.linker_version,
        "cflags": cflags_trk,
        "progress_category": "sdk",
        "objects": [
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Portable/mainloop.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Portable/nubevent.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Portable/nubinit.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Portable/msg.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Portable/msgbuf.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Portable/serpoll.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Os/dolphin/usr_put.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Portable/dispatch.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Portable/msghndlr.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Portable/support.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Portable/mutex_TRK.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Portable/notify.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Processor/ppc/Generic/flush_cache.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Portable/mem_TRK.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Processor/ppc/Generic/__exception.s"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Processor/ppc/Generic/targimpl.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Processor/ppc/Export/targsupp.s"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Processor/ppc/Generic/mpc_7xx_603e.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Os/dolphin/dolphin_trk.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Portable/main_TRK.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Os/dolphin/dolphin_trk_glue.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Os/dolphin/targcont.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Os/dolphin/target_options.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Export/mslsupp.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/MetroTRK/Os/dolphin/UDP_Stubs.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/runtime_libs/gamedev/cust_connection/cc/exi2/GCN/EXI2_DDH_GCN/main.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/runtime_libs/gamedev/cust_connection/utils/common/CircleBuffer.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/runtime_libs/gamedev/cust_connection/cc/exi2/GCN/EXI2_GDEV_GCN/main.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/runtime_libs/gamedev/cust_connection/utils/common/MWTrace.c"),
            Object(NonMatching, "TRK_MINNOW_DOLPHIN/runtime_libs/gamedev/cust_connection/utils/gc/MWCriticalSection_gc.c"),
        ],
    },
    {
        "lib": "MSL_C.PPCEABI.bare.H",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "sdk",
        "objects": [
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/abort_exit.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/alloc.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/ansi_files.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Src/ansi_fp.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/arith.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/buffer_io.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/PPC_EABI/SRC/critical_regions.gamecube.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/ctype.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/direct_io.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/errno.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/file_io.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/FILE_POS.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/locale.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/mbstring.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/mem.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/mem_funcs.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/misc_io.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/printf.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/rand.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/float.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/scanf.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/signal.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/string.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/strtold.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/strtoul.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common/Src/wchar_io.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/PPC_EABI/SRC/uart_console_io_gcn.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_acos.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_asin.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_atan2.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_exp.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_fmod.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_log.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_pow.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_rem_pio2.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_cos.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_rem_pio2.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_sin.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/k_tan.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_atan.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_ceil.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_copysign.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_cos.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_floor.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_frexp.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_ldexp.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_modf.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_sin.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/s_tan.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_acos.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_asin.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_atan2.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_exp.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_fmod.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_log.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_pow.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/e_sqrt.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/PPC_EABI/SRC/math_ppc.c"),
            Object(NonMatching, "MSL_C.PPCEABI.bare.H/MSL/MSL_C/MSL_Common_Embedded/Math/Double_precision/w_sqrt.c"),
        ],
    },
    DolphinLib(
        "amcstubs",
        [
            Object(NonMatching, "dolphin/amcstubs/AmcExi2Stubs.c"),
        ],
    ),
    DolphinLib(
        "OdemuExi2",
        [
            Object(NonMatching, "dolphin/OdemuExi2/OdemuExi2Lib/DebuggerDriver.c"),
        ],
    ),
    DolphinLib(
        "odenotstub",
        [
            Object(NonMatching, "dolphin/odenotstub/odenotstub.c"),
        ],
    ),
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
    ProgressCategory("cri", "CRI Middleware"),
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
