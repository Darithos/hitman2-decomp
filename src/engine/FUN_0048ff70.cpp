// FUN_0048ff70 -- 0x0048FF70 -- returns the ADDRESS of the global 0x006885CC (callers: FUN_005315A0 at 0x005316A0, MapActionStrings at 0x0056FAA1).
//
//   void* __thiscall FUN_0048ff70(void* this);        // plain RET, nothing read; EAX = 0x006885CC
//
//   mov eax,0x006885CC ; ret          (an immediate: the full EAX is the address, no memory access)
// Verified in the function lab (tests/lab/FUN_0048ff70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_0048ff70(void* /*self*/, void* /*edx*/) {
    return h2::gaddr(0x006885CC);
}

} // namespace h2::impl
