// FUN_005e32f0 -- 0x005E32F0 -- vtable method (data ref 0x00661330): returns the ADDRESS of the global 0x00687EE0 (a static class-info record).
//
//   void* __thiscall FUN_005e32f0(void* this);        // plain RET, no stack argument, ECX never read; `mov eax,0x687EE0` writes all of EAX
//
// Verified in the function lab (tests/lab/FUN_005e32f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_005e32f0(void* /*ecx*/, void* /*edx*/) {
    return h2::gaddr(0x00687EE0);
}

} // namespace h2::impl
