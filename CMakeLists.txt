cmake_minimum_required(VERSION 3.24)
project(hitman2_decomp LANGUAGES C CXX)

# hitman2.exe is a 32-bit MSVC 6 binary: everything injected into it MUST be x86.
#   cmake -S . -B build -G "Visual Studio 17 2022" -A Win32
#   cmake --build build --config Release
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "h2re must be built for x86 (Win32). Re-run with: -A Win32")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Static CRT: the DLL is injected into a 1990s process; it must not depend on a VC++ redistributable being installed.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Everything (h2hook.dll, h2launch.exe, smoke_host.exe) lands side by side so it can be copied as one set.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

include(FetchContent)
FetchContent_Declare(minhook
  GIT_REPOSITORY https://github.com/TsudaKageyu/minhook.git
  GIT_TAG        c3fcafdc10146beb5919319d0683e44e3c30d537 # v1.3.4
)
FetchContent_MakeAvailable(minhook)

add_subdirectory(hook)

add_executable(h2launch launcher/h2launch.cpp)
option(H2_BUILD_TESTS "Build the offline self-test of h2hook.dll (tools/hook_selftest.py)" OFF)
option(H2_BUILD_LAB "Build the function lab: one differential test per reimplemented function (docs/FNLAB.md)" OFF)

if(H2_BUILD_TESTS OR H2_BUILD_LAB)
add_executable(smoke_host tests/smoke_host.cpp)
# Function lab: fnlab_host.exe is a stub whose image reserves the game's address range (0x400000..0x6E0000) so fnlab.dll can copy the
# pristine exe over it and call ORIGINAL functions with mock objects (no game process, nothing executed). See docs/FNLAB.md.
add_executable(fnlab_host tests/fnlab_host.cpp)
target_link_options(fnlab_host PRIVATE /BASE:0x00400000 /FIXED /DYNAMICBASE:NO /INCREMENTAL:NO)
# Fixed base + no relocation + no incremental thunks: the addresses `smoke_host --addrs` prints stay valid for the next run.
target_link_options(smoke_host PRIVATE /DYNAMICBASE:NO /FIXED /BASE:0x00900000 /INCREMENTAL:NO)
endif()

if(H2_BUILD_LAB)
# tests/lab/*.cpp: one differential test per reimplemented function (each includes the src/ file it checks). Same x87 code generation
# as the injected h2hook.dll (/arch:IA32), so the lab sees what the hooked game would run.
file(GLOB H2_LAB_TESTS CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/tests/lab/*.cpp")
# -DH2_LAB_ONLY="ZActor_vf338;ZGROUP_vf055": build only these lab tests (file stems) (a much faster build).
# Empty = all tests.
set(H2_LAB_ONLY "" CACHE STRING "only these lab tests (semicolon-separated file stems); empty = all")
if(H2_LAB_ONLY)
    set(H2_LAB_TESTS "")
    foreach(_t IN LISTS H2_LAB_ONLY)
        list(APPEND H2_LAB_TESTS "${CMAKE_SOURCE_DIR}/tests/lab/${_t}.cpp")
    endforeach()
endif()
add_library(fnlab SHARED tests/fnlab.cpp ${H2_LAB_TESTS})
target_include_directories(fnlab PRIVATE "${CMAKE_SOURCE_DIR}/include" "${CMAKE_SOURCE_DIR}/tests/lab")
target_compile_options(fnlab PRIVATE /arch:IA32)
target_compile_definitions(fnlab PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX H2_LAB=1)
target_link_options(fnlab PRIVATE /DYNAMICBASE:NO /FIXED:NO /BASE:0x20000000 /INCREMENTAL:NO)
endif()

if(H2_BUILD_TESTS)
# hooktest.dll: loads the real h2hook.dll into the lab host (pristine exe mapped, game not started) and drives the [decomp] switch,
# the tracer and the FPU probe against the real bytes. Run it with tools/hook_selftest.py.
add_library(hooktest SHARED tests/hook_test.cpp)
target_compile_options(hooktest PRIVATE /arch:IA32)
target_compile_definitions(hooktest PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_options(hooktest PRIVATE /DYNAMICBASE:NO /FIXED:NO /BASE:0x30000000 /INCREMENTAL:NO)
add_dependencies(fnlab_host hooktest h2hook)
endif()
