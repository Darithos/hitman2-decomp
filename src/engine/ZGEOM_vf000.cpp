// ZGEOM vtable slot 0 -- 0x005A0E2D -- the C runtime's pure-virtual-call stub: calls __amsg_exit(0x19) (run-time error R6025 "pure virtual function call").
//
//   uint32_t __thiscall ZGEOM_vf000(ZGEOM* this);        // plain RET; `this` (ECX) is ignored; EAX = the result of the __amsg_exit call
//
// push 0x19; call 0x005A2D04 (__amsg_exit, __cdecl: plain RET, the caller pops the argument with `pop ecx`); ret.
// __amsg_exit prints the error banner and ends the process (ExitProcess), so in the game it never returns; if it did, EAX would be its result (the last thing the
// original does), so that is what is returned -- the function is NOT void. Verified in the function lab (tests/lab/ZGEOM_vf000.cpp) with __amsg_exit mocked.
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf000(void* /*ecx*/, void* /*edx*/) {
    return h2::callCdecl<uint32_t>(0x005A2D04, 0x19u);
}

} // namespace h2::impl
