# Kero web port (Emscripten + WebGPU via Aurora).
# Not part of the matching build: configure.py/ninja never look here.
cmake_minimum_required(VERSION 3.25)
project(kero_port LANGUAGES C CXX)

set(KERO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
set(AURORA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/aurora" CACHE PATH "Aurora checkout (patched)")
set(KERO_DEPS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party" CACHE PATH "Pre-cloned dependency sources")

# Dependencies are cloned by port/setup.sh; point FetchContent at them so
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
set(AURORA_ENABLE_DVD OFF CACHE BOOL "" FORCE)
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

add_subdirectory("${AURORA_DIR}" aurora)

if (EMSCRIPTEN)
  set(KERO_WEB_LINK_OPTIONS
      -sASYNCIFY=1
      -sASYNCIFY_STACK_SIZE=1048576
      -sALLOW_MEMORY_GROWTH=1
      -sINITIAL_MEMORY=268435456
      -sSTACK_SIZE=1048576
      -sEXIT_RUNTIME=0
      -sENVIRONMENT=web
      -sASSERTIONS=1)
endif ()

# Aurora's minimal sample, used to bring up the web renderer.
add_executable(aurora_simple "${AURORA_DIR}/examples/simple.c")
target_link_libraries(aurora_simple PRIVATE aurora::core aurora::gx aurora::main aurora::vi)
if (EMSCRIPTEN)
  set_target_properties(aurora_simple PROPERTIES SUFFIX ".html")
  target_link_options(aurora_simple PRIVATE ${KERO_WEB_LINK_OPTIONS})
endif ()
