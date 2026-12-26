// FUN_004f4650 -- 0x004F4650 -- returns the dword at the global 0x0068C5EC (`mov eax,[0x0068c5ec] ; ret`). Data reference only (0x00654BD8, a vtable slot), no direct caller.
//
//   uint32_t __thiscall FUN_004f4650(void* this);     // plain RET, no stack argument, ECX is not read; EAX = the full dword read from 0x0068C5EC
//
//   return g_0068C5EC;
//
// Verified in the function lab (tests/lab/FUN_004f4650.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_004f4650(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x0068C5EC);
}

} // namespace h2::impl
