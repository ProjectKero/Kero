# Kero web port (Emscripten + WebGPU via Aurora).
# Not part of the matching build: configure.py/ninja never look here.
cmake_minimum_required(VERSION 3.25)
project(kero_port LANGUAGES C CXX)

set(KERO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
set(AURORA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/aurora" CACHE PATH "Aurora checkout (patched)")
set(KERO_DEPS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party" CACHE PATH "Pre-cloned dependency sources")

# Dependencies are cloned by port/tools/web_setup.py; point FetchContent at them so
# configure never downloads anything.
foreach(_dep IN ITEMS ABSEIL-CPP:abseil XXHASH:xxhash FMT:fmt IMGUI:imgui
                      TRACY:tracy PNG:libpng NLOHMANN_JSON:json SDL:sdl3)
  string(REPLACE ":" ";" _pair "${_dep}")
  list(GET _pair 0 _name)
  list(GET _pair 1 _dir)
  if (EXISTS "${KERO_DEPS_DIR}/${_dir}")
    set(FETCHCONTENT_SOURCE_DIR_${_name} "${KERO_DEPS_DIR}/${_dir}" CACHE PATH "" FORCE)
  endif ()
endforeach()

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(ZLIB_BUILD_SHARED OFF CACHE BOOL "" FORCE)
if (EMSCRIPTEN)
  set(AURORA_ENABLE_DVD OFF CACHE BOOL "" FORCE)
else ()
  # For nod, which reads the player's disc image (.iso, .rvz and the rest).
  set(AURORA_ENABLE_DVD ON CACHE BOOL "" FORCE)
  set(AURORA_NOD_LINKAGE static CACHE STRING "" FORCE)
endif ()
set(AURORA_ENABLE_THP ON CACHE BOOL "" FORCE) # its decoder stands in for the SDK's asm one
set(AURORA_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
set(AURORA_CACHE_USE_ZSTD OFF CACHE BOOL "" FORCE)
set(AURORA_SDL3_PROVIDER vendor CACHE STRING "" FORCE)
set(AURORA_SDL3_LINKAGE static CACHE STRING "" FORCE)

if (EMSCRIPTEN)
  # Emscripten's WebGPU bindings (emdawnwebgpu) stand in for Dawn.
  set(EMDAWN_PORT "${KERO_DEPS_DIR}/emdawnwebgpu/emdawnwebgpu_pkg/emdawnwebgpu.port.py")
  add_library(kero_emdawn INTERFACE)
  target_compile_options(kero_emdawn INTERFACE "--use-port=${EMDAWN_PORT}")
  target_link_options(kero_emdawn INTERFACE "--use-port=${EMDAWN_PORT}")
  add_library(dawn::webgpu_dawn ALIAS kero_emdawn)
  set(Dawn_FOUND TRUE)
  set(AURORA_DAWN_PROVIDER system CACHE STRING "" FORCE)
endif ()

# Plain zlib (zlib-ng's CPU dispatch trips Binaryen on wasm).
if (NOT TARGET ZLIB::ZLIB)
  file(GLOB _zlib_src "${KERO_DEPS_DIR}/zlib/*.c")
  add_library(kero_zlib STATIC ${_zlib_src})
  target_include_directories(kero_zlib PUBLIC "${KERO_DEPS_DIR}/zlib")
  target_compile_options(kero_zlib PRIVATE -w)
  target_compile_definitions(kero_zlib PRIVATE HAVE_UNISTD_H)
  add_library(ZLIB::ZLIB ALIAS kero_zlib)
  set(ZLIB_FOUND TRUE)
  set(ZLIB_INCLUDE_DIR "${KERO_DEPS_DIR}/zlib")
  set(ZLIB_INCLUDE_DIRS "${KERO_DEPS_DIR}/zlib")
  set(ZLIB_LIBRARY kero_zlib)
  set(ZLIB_LIBRARIES kero_zlib)
endif ()

# GXColor reads as a packed 0xRRGGBBAA word, the way the game moves colors around.
add_compile_definitions(AURORA_GXCOLOR_WORD_ORDER)
if (NOT EMSCRIPTEN)
  # The game keeps pointers in 32-bit integers (script values, MusyX's DSP
  # structures); with MEM1 low in the address space they survive that.
  add_compile_definitions(AURORA_MEM1_ADDRESS=0x10000000)
endif ()
add_subdirectory("${AURORA_DIR}" aurora)

# Aurora and the libraries it pulls in are other people's code: don't show
# their warnings, so the build's own stand out.
function(kero_quiet_targets dir)
  get_property(_targets DIRECTORY "${dir}" PROPERTY BUILDSYSTEM_TARGETS)
  foreach(_target IN LISTS _targets)
    get_target_property(_type ${_target} TYPE)
    if (_type MATCHES "^(STATIC_LIBRARY|OBJECT_LIBRARY|SHARED_LIBRARY|MODULE_LIBRARY|EXECUTABLE)$")
      target_compile_options(${_target} PRIVATE -w)
    endif ()
  endforeach()
  get_property(_subdirs DIRECTORY "${dir}" PROPERTY SUBDIRECTORIES)
  foreach(_subdir IN LISTS _subdirs)
    kero_quiet_targets("${_subdir}")
  endforeach()
endfunction()
kero_quiet_targets("${AURORA_DIR}")

option(KERO_SAFE_HEAP "Check every wasm memory access (slow; turns out-of-bounds accesses into stack traces)" OFF)

if (EMSCRIPTEN)
  set(KERO_WEB_LINK_OPTIONS
      -sASYNCIFY=1
      -sASYNCIFY_STACK_SIZE=1048576
      -sALLOW_MEMORY_GROWTH=1 -sMAXIMUM_MEMORY=536870912
      -sINITIAL_MEMORY=268435456
      -sSTACK_SIZE=1048576
      -sEXIT_RUNTIME=0
      -sENVIRONMENT=web
      -sASSERTIONS=1)
  if (KERO_SAFE_HEAP)
    list(APPEND KERO_WEB_LINK_OPTIONS -sSAFE_HEAP=2)
  endif ()
endif ()

# ---------------------------------------------------------------------------
# Kero itself: the decompiled game, MusyX, THP, zlib and the Doom zone heap.
file(GLOB KERO_GAME_SOURCES CONFIGURE_DEPENDS "${KERO_ROOT}/src/game/*.c")
file(GLOB_RECURSE KERO_MUSYX_SOURCES CONFIGURE_DEPENDS "${KERO_ROOT}/src/musyx/*.c")
file(GLOB KERO_LIB_SOURCES CONFIGURE_DEPENDS
     "${KERO_ROOT}/src/thp/*.c" "${KERO_ROOT}/src/zlib/*.c"
     "${KERO_ROOT}/src/doom/*.c" "${KERO_ROOT}/src/perlin/*.c")
if (EMSCRIPTEN)
  set(KERO_PLATFORM web)
else ()
  set(KERO_PLATFORM native)
endif ()
file(GLOB KERO_PORT_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
     "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/src/${KERO_PLATFORM}/*.c")

add_executable(kero ${KERO_GAME_SOURCES} ${KERO_MUSYX_SOURCES} ${KERO_LIB_SOURCES} ${KERO_PORT_SOURCES})
target_include_directories(kero BEFORE PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
# Kero's own include/ holds MSL's libc headers too; search it after the
# system and Aurora headers so libc wins and only Kero's own headers come from it.
target_compile_options(kero PRIVATE
    "SHELL:-idirafter ${KERO_ROOT}/include"
    "SHELL:-include ${CMAKE_CURRENT_SOURCE_DIR}/include/kero_port.h"
    $<$<COMPILE_LANGUAGE:C>:-std=gnu11>
    -fdeclspec -fno-strict-aliasing -w
    -Wno-error=incompatible-pointer-types
    -Wno-error=incompatible-function-pointer-types
    -Wno-error=int-conversion)
target_compile_definitions(kero PRIVATE KERO_PORT MUSY_TARGET=MUSY_TARGET_DOLPHIN
    # Kero carries its own zlib; keep its symbols apart from the one libpng uses.
    Z_PREFIX MY_ZCALLOC inflate_copyright=kero_inflate_copyright zcalloc=kero_zcalloc zcfree=kero_zcfree
    zError=kero_zError z_errmsg=kero_z_errmsg zlibVersion=kero_zlibVersion
    inflate_fast=kero_inflate_fast)
target_link_libraries(kero PRIVATE aurora::core aurora::gx aurora::main aurora::vi aurora::pad aurora::os
                                   aurora::card aurora::mtx aurora::thp)
# The game's main() becomes kero_main(); port_main.c's aurora_main() calls it.
set_source_files_properties("${KERO_ROOT}/src/game/main.c" PROPERTIES COMPILE_DEFINITIONS "main=kero_main")

# The port stands between the game and a few SDK calls (port_input.c,
# port_misc.c, port_widescreen.c): the game's calls to each go to
# __wrap_<name>, which calls the SDK's as __real_<name>.
set(KERO_WRAPPED PADRead GXSetFog GXSetProjection GXSetViewport GXSetViewportJitter GXSetScissor)
if (EMSCRIPTEN)
  list(JOIN KERO_WRAPPED ",--wrap=" _wraps)
  target_link_options(kero PRIVATE "SHELL:-Wl,--wrap=${_wraps}" "SHELL:-Wl,--undefined=OSReport")
else ()
  # Not every desktop linker has --wrap, so the names are swapped as the
  # sources are compiled instead.
  foreach (_name IN LISTS KERO_WRAPPED)
    list(APPEND _game_defs "${_name}=__wrap_${_name}")
    list(APPEND _port_defs "__real_${_name}=${_name}")
  endforeach ()
  set_property(SOURCE ${KERO_GAME_SOURCES} ${KERO_MUSYX_SOURCES} ${KERO_LIB_SOURCES}
               APPEND PROPERTY COMPILE_DEFINITIONS ${_game_defs})
  set_property(SOURCE ${KERO_PORT_SOURCES} APPEND PROPERTY COMPILE_DEFINITIONS ${_port_defs})

  # nod reads the player's disc image. It comes with Aurora's DVD library,
  # which the port doesn't use (port_dvd.c reads through nod itself).
  target_link_libraries(kero PRIVATE aurora::dvd)

  # Leave out code nothing calls, so SDK calls in dead code (ARQ, zlib's
  # dictionary support) need no stand-ins.
  target_compile_options(kero PRIVATE -ffunction-sections -fdata-sections)
  # The game keeps pointers in 32-bit integers, so everything it points at
  # has to sit below 2GB: the program itself too, not just MEM1.
  if (WIN32)
    target_link_options(kero PRIVATE -fuse-ld=lld "SHELL:-Wl,/OPT:REF" "SHELL:-Wl,/DYNAMICBASE:NO"
                        "SHELL:-Wl,/HIGHENTROPYVA:NO" "SHELL:-Wl,/BASE:0x400000" "SHELL:-Wl,/STACK:8388608")
  elseif (APPLE)
    # x86-64 only (Apple silicon runs it through Rosetta): an arm64 program
    # can't use memory below 4GB.
    target_link_options(kero PRIVATE "SHELL:-Wl,-dead_strip" "SHELL:-Wl,-pagezero_size,0x10000"
                        "SHELL:-Wl,-image_base,0x400000" "SHELL:-Wl,-no_pie")
  else ()
    target_link_options(kero PRIVATE -fuse-ld=lld "SHELL:-Wl,--gc-sections" -no-pie)
  endif ()
endif ()

if (EMSCRIPTEN)
  set_target_properties(kero PROPERTIES SUFFIX ".html")
  # Debug info is wanted (source-level stacks), so binaryen optimizing less is expected.
  target_link_options(kero PRIVATE ${KERO_WEB_LINK_OPTIONS} -Wno-limited-postlink-optimizations "SHELL:-sERROR_ON_UNDEFINED_SYMBOLS=1" "SHELL:-Wl,--error-limit=0")
  # Memory cards are kept in IndexedDB (src/port_card.c, web/save.js).
  target_link_options(kero PRIVATE -lidbfs.js
    "SHELL:-Wl,--wrap=CARDWrite,--wrap=CARDCreate,--wrap=CARDFastDelete,--wrap=CARDRename,--wrap=CARDFormat,--wrap=CARDSetStatus")
  # The page asks for the player's disc image; it ships no game data.
  target_link_options(kero PRIVATE "SHELL:--shell-file ${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html")
  set_property(TARGET kero APPEND PROPERTY LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html")
  set(KERO_WEB_PRE_JS web/fzstd.js web/rvz.js web/disc_manifest.js web/disc.js web/save.js web/page.js)
  foreach (js ${KERO_WEB_PRE_JS})
    target_link_options(kero PRIVATE "SHELL:--pre-js ${CMAKE_CURRENT_SOURCE_DIR}/${js}")
    set_property(TARGET kero APPEND PROPERTY LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${js}")
  endforeach ()
endif ()
