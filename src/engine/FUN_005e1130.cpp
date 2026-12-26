// FUN_005e1130 -- 0x005E1130 -- virtual getter that returns the ADDRESS of a constant-like global (0x0069C6D8). `mov eax,0x69C6D8 ; ret`.
//
//   void* __thiscall FUN_005e1130(void* this);        // plain RET, no stack argument; ECX is not read; EAX = the address (all of EAX); vtable slot only (data ref 0x006612E0)
//
// The global is not read or written here (the address is the result), so there is nothing to declare in the lab test.
// Verified in the function lab (tests/lab/FUN_005e1130.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_005e1130(void* /*self*/, void* /*edx*/) {
    return h2::gaddr(0x0069C6D8);
}

} // namespace h2::impl
