// FUN_0048ff60 -- 0x0048FF60 -- returns the dword global at 0x006885C8 (a vtable slot, data reference 0x0064BD7C only).
//
//   uint32_t __thiscall FUN_0048ff60(void* this);     // plain RET, `this` unused; EAX = the whole dword [0x006885C8]
//
//   mov eax,[0x006885C8] ; ret          (initial image value 0x20856800)
// Global read: 0x006885C8 (declared in the lab test).
// Verified in the function lab (tests/lab/FUN_0048ff60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0048ff60(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x006885C8);
}

} // namespace h2::impl
