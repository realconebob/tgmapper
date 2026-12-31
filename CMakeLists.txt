cmake_minimum_required(VERSION 3.22.1)

project(
    tgmapper
    VERSION 0.5
    # TDLib has C sources (sqlite), so enable C here too. Otherwise TDLib
    # enables it inside its own scope and the C compiler is picked up there.
    LANGUAGES C CXX)

option(ENABLE_CLANG_TIDY "Run clang-tidy on tgmapper's own sources" ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---------------------------------------------------------------------------
# Global settings. These reach TDLib as well, so keep them to things that are
# safe for third-party code: PIE, hardening and optimization, no warnings.
# ---------------------------------------------------------------------------
include(CheckPIESupported)
check_pie_supported()
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

add_compile_options(
    "$<$<CONFIG:Release>:-march=native;-fstack-protector-strong;-fstack-clash-protection;-fcf-protection=full;-U_FORTIFY_SOURCE;-D_FORTIFY_SOURCE=2;-D_GLIBCXX_ASSERTIONS>")
add_link_options(
    "$<$<CONFIG:Release>:LINKER:-z,relro,-z,now,-z,noexecstack>")

# ---------------------------------------------------------------------------
# TDLib (git submodule at src/td)
#
# EXCLUDE_FROM_ALL: only the TDLib targets that `mapper` links against get
#   built. Without it, `cmake --build` also builds tdjson (shared), tg_cli
#   and the benchmarks, which roughly doubles the build time.
# SYSTEM (CMake >= 3.25): TDLib's include dirs become -isystem for us, so
#   our -Wall/-Wpedantic and clang-tidy don't report problems in its headers.
#
# TDLib sets its own language level (-std=c++17, -fno-rtti, -fno-exceptions)
# inside its directory scope, so it is unaffected by the C++20 setting below.
# ---------------------------------------------------------------------------
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/td/CMakeLists.txt")
  message(FATAL_ERROR
    "TDLib submodule is missing. Run: git submodule update --init src/td")
endif()

if(CMAKE_VERSION VERSION_GREATER_EQUAL 3.25)
  add_subdirectory(src/td EXCLUDE_FROM_ALL SYSTEM)
else()
  add_subdirectory(src/td EXCLUDE_FROM_ALL)
endif()

# ---------------------------------------------------------------------------
# raylib (git submodule at src/raylib), pulled in the same way as TDLib.
# It builds as a static library with its own bundled copy of GLFW.
# ---------------------------------------------------------------------------
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/raylib/CMakeLists.txt")
  message(FATAL_ERROR
    "raylib submodule is missing. Run: git submodule update --init --depth 1 src/raylib")
endif()

if(CMAKE_VERSION VERSION_GREATER_EQUAL 3.25)
  add_subdirectory(src/raylib EXCLUDE_FROM_ALL SYSTEM)
else()
  add_subdirectory(src/raylib EXCLUDE_FROM_ALL)
endif()

# raylib leaves JPEG loading out by default, and channel icons can be JPEGs.
target_compile_definitions(raylib PRIVATE SUPPORT_FILEFORMAT_JPG=1)

# ---------------------------------------------------------------------------
# Settings for tgmapper's own code only. Targets get these by linking
# tgmapper::options; nothing here leaks into TDLib or raylib.
# ---------------------------------------------------------------------------
add_library(tgmapper_options INTERFACE)
add_library(tgmapper::options ALIAS tgmapper_options)

target_compile_features(tgmapper_options INTERFACE cxx_std_20)
set(CMAKE_CXX_EXTENSIONS OFF)

target_compile_options(tgmapper_options INTERFACE
    -Wall -Wextra -Wpedantic -Wno-unknown-pragmas
    -Wnon-virtual-dtor -Wno-overloaded-virtual -Wsuggest-override
    -fdiagnostics-show-template-tree
    "$<$<CONFIG:Debug>:-fsanitize=address,undefined;-fno-sanitize=vptr;-fno-omit-frame-pointer;-ggdb3;-Og>"
    "$<$<CONFIG:Release>:-flto=auto>")
target_link_options(tgmapper_options INTERFACE
    "$<$<CONFIG:Debug>:-fsanitize=address,undefined>"
    "$<$<CONFIG:Release>:-flto=auto>")

if(ENABLE_CLANG_TIDY)
  find_program(CLANGTIDY clang-tidy)
  if(NOT CLANGTIDY)
    message(FATAL_ERROR "clang-tidy could not be found (configure with -DENABLE_CLANG_TIDY=OFF to skip it)")
  endif()
endif()

# Call on each of our own targets (not the submodules') to turn clang-tidy on.
function(tgmapper_enable_clang_tidy target)
  if(ENABLE_CLANG_TIDY)
    set_target_properties(${target} PROPERTIES CXX_CLANG_TIDY "${CLANGTIDY}")
  endif()
endfunction()

add_subdirectory(src)

enable_testing()
add_subdirectory(tests)
