// FUN_0040f3a0 -- 0x0040F3A0 -- delete a file (KERNEL32!DeleteFileA) and report whether the call succeeded.
//
//   uint32_t __thiscall FUN_0040f3a0(void* this /*unused*/, const char* path);     // RET 4: one stack argument; ECX not read; vtable slot 22 of the class at 0x0063BA40 (data ref 0x0063BA98)
//
//   r = DeleteFileA(path);                                           // call [0x0063B05C], __stdcall, 1 argument
//   return (r & 0xFFFFFF00) | (r != 0);                              // `test eax,eax ; setnz al`: ONLY AL is written, EAX bits 8..31 stay the API's result
//
// The IAT slot is read at the call. The lab points it at a logging __stdcall mock returning a random full EAX (the real API never runs; see the test header).
// Verified in the function lab (tests/lab/FUN_0040f3a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040f3a0(void* /*ecx*/, void* /*edx*/, const char* path) {
    typedef uint32_t(__stdcall * DeleteFileA_t)(const char*);
    const uint32_t r = reinterpret_cast<DeleteFileA_t>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B05C)))(path);
    return (r & 0xFFFFFF00u) | (r != 0u ? 1u : 0u);
}

} // namespace h2::impl
