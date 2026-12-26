// FUN_0040eda0 -- 0x0040EDA0 -- open an existing file for reading (KERNEL32!CreateFileA): returns the handle, or 0 when CreateFileA failed.
//
//   uint32_t __thiscall FUN_0040eda0(void* this /*unused*/, const char* path);     // RET 4: one stack argument; ECX is not read; vtable slot 4 of the class at 0x0063BA40 (data ref 0x0063BA50)
//
//   h = CreateFileA(path, 0x80000000 /*GENERIC_READ*/, 1 /*FILE_SHARE_READ*/, 0, 3 /*OPEN_EXISTING*/, 0x10000080 /*SEQUENTIAL_SCAN|NORMAL*/, 0);     // call [0x0063B1A0], __stdcall, 7 arguments
//   return (h == 0xFFFFFFFF) ? 0 : h;                                // `xor ecx,ecx ; cmp eax,-1 ; setz cl ; dec ecx ; and eax,ecx`: ALL of EAX
//
// The IAT slot is read at the call, like the original. The lab points it at a logging __stdcall mock (the real API never runs; see the test header).
// Verified in the function lab (tests/lab/FUN_0040eda0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040eda0(void* /*ecx*/, void* /*edx*/, const char* path) {
    typedef uint32_t(__stdcall * CreateFileA_t)(const char*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const uint32_t h = reinterpret_cast<CreateFileA_t>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B1A0)))(path, 0x80000000u, 1u, 0u, 3u, 0x10000080u, 0u);
    return (h == 0xFFFFFFFFu) ? 0u : h;
}

} // namespace h2::impl
