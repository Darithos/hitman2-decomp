// FUN_005f3b50 -- 0x005F3B50 -- returns the ADDRESS of the global 0x006CD270 (slot 41 of the vtable at 0x00661E50, data ref 0x00661EF4 only).
//
//   void* __thiscall FUN_005f3b50(void* this);      // plain RET, no stack argument, ECX never read; no direct caller (vtable slot only)
//
//   mov eax,0x006CD270 ; ret          // all of EAX = the address (not a read of the global)
// Verified in the function lab (tests/lab/FUN_005f3b50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_005f3b50(void* /*self*/, void* /*edx*/) {
    return h2::gaddr(0x006CD270);
}

} // namespace h2::impl
