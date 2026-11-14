# Kero as a desktop program (Aurora's GX on WebGPU through Dawn).
# Not part of the matching build: configure.py/ninja never look here.
cmake_minimum_required(VERSION 3.25)
project(kero_port LANGUAGES C CXX)

set(KERO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
set(AURORA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/aurora" CACHE PATH "Aurora checkout (patched)")
set(KERO_DEPS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party" CACHE PATH "Pre-cloned dependency sources")

# Dependencies are cloned by port/tools/setup_libs.py; point FetchContent at them so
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
# For nod, which reads the player's disc image (.iso, .rvz and the rest).
set(AURORA_ENABLE_DVD ON CACHE BOOL "" FORCE)
set(AURORA_NOD_LINKAGE static CACHE STRING "" FORCE)
set(AURORA_ENABLE_THP ON CACHE BOOL "" FORCE) # its decoder stands in for the SDK's asm one
set(AURORA_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
set(AURORA_CACHE_USE_ZSTD OFF CACHE BOOL "" FORCE)
set(AURORA_SDL3_PROVIDER vendor CACHE STRING "" FORCE)
set(AURORA_SDL3_LINKAGE static CACHE STRING "" FORCE)
# SDL uses XTest only to warp the mouse pointer, which the game never does.
set(SDL_X11_XTEST OFF CACHE BOOL "" FORCE)

# Plain zlib, built from the pinned source.
if (NOT TARGET ZLIB::ZLIB)
  file(GLOB _zlib_src "${KERO_DEPS_DIR}/zlib/*.c")
  add_library(kero_zlib STATIC ${_zlib_src})
  target_include_directories(kero_zlib PUBLIC "${KERO_DEPS_DIR}/zlib")
  target_compile_options(kero_zlib PRIVATE -w)
  if (NOT WIN32)
    target_compile_definitions(kero_zlib PRIVATE HAVE_UNISTD_H)
  endif ()
  add_library(ZLIB::ZLIB ALIAS kero_zlib)
  set(ZLIB_FOUND TRUE)
  set(ZLIB_INCLUDE_DIR "${KERO_DEPS_DIR}/zlib")
  set(ZLIB_INCLUDE_DIRS "${KERO_DEPS_DIR}/zlib")
  set(ZLIB_LIBRARY kero_zlib)
  set(ZLIB_LIBRARIES kero_zlib)
endif ()

# GXColor reads as a packed 0xRRGGBBAA word, the way the game moves colors around.
add_compile_definitions(AURORA_GXCOLOR_WORD_ORDER)
# The game keeps pointers in 32-bit slots (script values, MusyX's DSP
# structures) as offsets from MEM1, which must then be near the program.
add_compile_definitions(AURORA_MEM1_NEAR_IMAGE)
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

# ---------------------------------------------------------------------------
# Kero itself: the decompiled game, MusyX, THP, zlib and the Doom zone heap.
file(GLOB KERO_GAME_SOURCES CONFIGURE_DEPENDS "${KERO_ROOT}/src/game/*.c")
file(GLOB_RECURSE KERO_MUSYX_SOURCES CONFIGURE_DEPENDS "${KERO_ROOT}/src/musyx/*.c")
file(GLOB KERO_LIB_SOURCES CONFIGURE_DEPENDS
     "${KERO_ROOT}/src/thp/*.c" "${KERO_ROOT}/src/zlib/*.c"
     "${KERO_ROOT}/src/doom/*.c" "${KERO_ROOT}/src/perlin/*.c")
file(GLOB KERO_PORT_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
     "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/src/native/*.c")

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
if (WIN32)
  # nod's Windows package hands clang its DLL's import library: link its
  # static library first instead, so kero.exe needs no nod.dll.
  include(FetchContent)
  FetchContent_GetProperties(nod_prebuilt SOURCE_DIR _nod_dir)
  if (EXISTS "${_nod_dir}/lib/nod_static.lib")
    target_link_libraries(kero PRIVATE "${_nod_dir}/lib/nod_static.lib" ntdll userenv ws2_32 dbghelp bcrypt)
  endif ()
endif ()

# Leave out code nothing calls, so SDK calls in dead code (ARQ, zlib's
# dictionary support) need no stand-ins.
target_compile_options(kero PRIVATE -ffunction-sections -fdata-sections)
if (WIN32)
  target_link_options(kero PRIVATE -fuse-ld=lld "SHELL:-Wl,/OPT:REF" "SHELL:-Wl,/STACK:8388608")
  # Windows looks for a program's DLLs next to it: copy over the ones the
  # prebuilt Dawn package comes with (Dawn's shader compiler too). Dawn's
  # Windows package comes only as a DLL.
  include(FetchContent)
  FetchContent_GetProperties(dawn_prebuilt SOURCE_DIR _dir)
  file(GLOB_RECURSE _dlls "${_dir}/*.dll")
  if (_dlls)
    add_custom_command(TARGET kero POST_BUILD
      COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${_dlls} "$<TARGET_FILE_DIR:kero>")
  endif ()
elseif (APPLE)
  target_link_options(kero PRIVATE "SHELL:-Wl,-dead_strip")
else ()
  target_link_options(kero PRIVATE -fuse-ld=lld "SHELL:-Wl,--gc-sections")
endif ()

