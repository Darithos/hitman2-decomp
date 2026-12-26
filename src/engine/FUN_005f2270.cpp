// FUN_005f2270 -- 0x005F2270 -- returns the ADDRESS of the global 0x0069CE88 (`mov eax,0x69CE88 ; ret`). Referenced only from a vtable (data ref 0x00661D7C).
//
//   void* __thiscall FUN_005f2270(void* this);      // plain RET, no stack argument, ECX never read (no direct caller: vtable slot only)
//
//   return 0x0069CE88 ;                             // all of EAX = the address of the global (no memory access)
// Verified in the function lab (tests/lab/FUN_005f2270.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_005f2270(void* /*self*/, void* /*edx*/) {
    return h2::gaddr(0x0069CE88);
}

} // namespace h2::impl
