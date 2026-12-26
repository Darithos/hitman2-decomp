// FUN_0054a880 -- 0x0054A880 -- (inventorymenu.cpp) vtable method (only data reference: 0x0065BC30) that returns the global dword 0x006924F0 (its initial value 0x006924B8 is an address in .data).
//
//   uint32_t __thiscall FUN_0054a880(void* this);        // plain RET, no stack argument, ECX not read: `mov eax,[0x006924F0] ; ret`; EAX = the whole dword
//
//   return *(uint32_t*)0x006924F0;
//
// No direct caller (vtable slot only): the convention comes from the asm (ECX unused, no stack argument).
// Verified in the function lab (tests/lab/FUN_0054a880.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0054a880(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x006924F0);
}

} // namespace h2::impl
