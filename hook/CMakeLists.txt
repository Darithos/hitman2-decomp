# h2hook.dll -- injected into hitman2.exe; replaces original functions with our reimplementations.
file(GLOB_RECURSE H2_REIMPL_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")

add_library(h2hook SHARED
  dllmain.cpp
  trace.cpp
  decomp.cpp
  decomp_table.gen.cpp
  fpu.cpp
  diag.cpp
  ${H2_REIMPL_SOURCES}
)
target_include_directories(h2hook PUBLIC "${CMAKE_SOURCE_DIR}/include")
target_link_libraries(h2hook PRIVATE minhook)
target_compile_definitions(h2hook PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
set_target_properties(h2hook PROPERTIES OUTPUT_NAME "h2hook")
# Keep the injected code on plain x87/integer instructions: the game is a 2002 build and must never see SSE state change.
target_compile_options(h2hook PRIVATE /arch:IA32)
# A link map (build/bin/Release/h2hook.map) turns a crash offset reported by Windows Error Reporting into a function name.
target_link_options(h2hook PRIVATE /MAP)
