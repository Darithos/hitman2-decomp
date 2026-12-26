// FUN_0040f380 -- 0x0040F380 -- copy a file, failing if the destination exists (KERNEL32!CopyFileA(src, dst, TRUE)). Returns the API's result.
//
//   uint32_t __thiscall FUN_0040f380(void* this /*unused*/, const char* src, const char* dst);     // RET 8: two stack arguments; ECX not read; vtable slot 21 of the class at 0x0063BA40 (data ref 0x0063BA94)
//
//   return CopyFileA(src, dst, 1 /*bFailIfExists*/);                  // call [0x0063B094], __stdcall, 3 arguments; its EAX is the function's EAX, in full (nothing runs after the call)
//
// The IAT slot is read at the call. The lab points it at a logging __stdcall mock returning a random full EAX (the real API never runs; see the test header).
// Verified in the function lab (tests/lab/FUN_0040f380.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040f380(void* /*ecx*/, void* /*edx*/, const char* src, const char* dst) {
    typedef uint32_t(__stdcall * CopyFileA_t)(const char*, const char*, uint32_t);
    return reinterpret_cast<CopyFileA_t>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B094)))(src, dst, 1u);
}

} // namespace h2::impl
