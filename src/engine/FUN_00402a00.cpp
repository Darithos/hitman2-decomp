// FUN_00402a00 -- 0x00402A00 -- C++ static-initializer body: store the ADDRESS 0x006A5430 into the global dword 0x006A5428 (census r1225 row; reached only by
// the tail jump of the __xc wrapper xcinit_004029F0 (`jmp 0x00402A00`), which the CRT's _initterm calls indirectly with nothing pushed).
//
//   uint32_t __cdecl FUN_00402a00(void);              // plain RET, no stack argument; ECX / EDX NOT read; EAX is NOT written: the caller's EAX comes back
//
//   g_006A5428 = &g_006A5430;
//
// EAX: never written, so the second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX) and it is returned unchanged.
// Global: 0x006A5428 (dword, written once); 0x006A5430 is only taken as an address.
// Verified in the function lab (tests/lab/FUN_00402a00.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00402a00(void* /*ecx*/, uint32_t entryEax) {
    h2::gset<uint32_t>(0x006A5428, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006A5430))));
    return entryEax;
}

} // namespace h2::impl
