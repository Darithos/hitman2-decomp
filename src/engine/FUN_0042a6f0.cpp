// FUN_0042a6f0 -- 0x0042A6F0 -- store 0x200 through the argument pointer and return the ADDRESS of the global at 0x006A8458 (vtable slot, data reference 0x0063F630, no direct caller).
//
//   void* __stdcall FUN_0042a6f0(uint32_t* p);                    // RET 4; ECX is not read; EAX = 0x006A8458 (`mov eax,0x6a8458`: the address of a global, not a read of it)
//
//   *p = 0x200;  return &g_006A8458;
//
// Global: 0x006A8458 is only handed out as an address (h2::gaddr, no access), so nothing is declared in the lab test.
// Verified in the function lab (tests/lab/FUN_0042a6f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_0042a6f0(void* /*ecx*/, void* /*edx*/, void* p) {
    h2::wr<uint32_t>(p, 0, 0x200u);
    return h2::gaddr(0x006A8458);
}

} // namespace h2::impl
