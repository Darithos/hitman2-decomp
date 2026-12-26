// FUN_0052dfc0 -- 0x0052DFC0 -- (winevents.h) getter: return the dword at the global 0x006908B4.
//
//   uint32_t __thiscall FUN_0052dfc0(void* this);       // plain RET, no stack argument, ECX/EDX not read; referenced only by a vtable (data ref 0x00659A1C)
//
//   mov eax,[0x006908B4] ; ret          -- EAX = the whole dword
//
// Global read (declared in the lab test): 0x006908B4 (4 bytes, .data).
// Verified in the function lab (tests/lab/FUN_0052dfc0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0052dfc0(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x006908B4);
}

} // namespace h2::impl
