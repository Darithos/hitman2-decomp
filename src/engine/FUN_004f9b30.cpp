// FUN_004f9b30 -- 0x004F9B30 -- returns the dword at the global 0x0068C894 (`mov eax,[0x0068c894] ; ret`). Data reference only (0x00655118, a vtable slot), no direct caller.
//
//   uint32_t __thiscall FUN_004f9b30(void* this);     // plain RET, no stack argument, ECX is not read; EAX = the full dword read from 0x0068C894
//
//   return g_0068C894;
//
// Verified in the function lab (tests/lab/FUN_004f9b30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_004f9b30(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x0068C894);
}

} // namespace h2::impl
