// FUN_005f1420 -- 0x005F1420 -- returns the ADDRESS of the global 0x006CD070 (`mov eax,0x6CD070 ; ret`). Referenced only from the vtable of class 0x00661B58 (slot 41, data ref 0x00661BFC).
//
//   void* __thiscall FUN_005f1420(void* this);      // plain RET, no stack argument, ECX never read (no direct caller: vtable slot only)
//
//   return 0x006CD070 ;                             // all of EAX = the address of the global (no memory access)
// Verified in the function lab (tests/lab/FUN_005f1420.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_005f1420(void* /*self*/, void* /*edx*/) {
    return h2::gaddr(0x006CD070);
}

} // namespace h2::impl
