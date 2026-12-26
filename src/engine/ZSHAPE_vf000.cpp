// ZSHAPE vtable slot 0 -- 0x004552B0 -- call 0x005BBB50 on the this->0x08 object with (1) and return its result.
//
//   uint32_t __thiscall ZSHAPE_vf000(ZSHAPE* this);        // plain RET; EAX = the result of the 0x005BBB50 call (the original is NOT void)
//
// return 0x005BBB50(this->0x08, 1);        (__thiscall, RET 4: ECX = the dword at this+8, one stack argument = 1; the call is the last thing before the RET)
// Verified in the function lab (tests/lab/ZSHAPE_vf000.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSHAPE_vf000(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x005BBB50, rdp(self, 0x08), 1u);
}

} // namespace h2::impl
