// ZBOUND vtable slot 110 -- 0x0042F4F0 -- property-stream hook: notify 0x0047E340, skip one record of the stream, then call 0x005BBFA0 on the object at this+8.
//
//   uint32_t __thiscall ZBOUND_vf110(ZBOUND* this, void* stream);                  // RET 4; EAX = the result of the LAST call (0x005BBFA0), see below
//
// 0x0047E340(stream)                      (__stdcall, a bare `ret 4` stub; result unused)
// 0x005BF900(stream)                      (__thiscall on the stream, no stack args: skip one record; result unused, overwritten below)
// return 0x005BBFA0(this->[+8], 0, 3)     (__thiscall, RET 8: pushes 3 then 0, so the C arguments are (0, 3); ECX = the dword at this+8, RE-READ after the 0x005BF900 call)
//
// EAX AT THE RET: it is the 0x005BBFA0 result. Read in the asm of 0x005BBFA0: every path passes `mov eax,edi` at 0x005BBFFB (a full write) before its `ret 8`, and no
// path uses the EAX it was entered with, so a plain call is exact (no entry-EAX preload needed; 0x0047E340 and the partial-EAX 0x005BF900 only feed values that are
// overwritten). 0x0047E340 is a bare `ret 4` (EAX untouched) but its result is never read here.
//
// Verified in the function lab (tests/lab/ZBOUND_vf110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBOUND_vf110(void* self, void* /*edx*/, void* stream) {
    h2::callStd<uint32_t>(0x0047E340, stream);
    h2::callThis<uint32_t>(0x005BF900, stream);
    return h2::callThis<uint32_t>(0x005BBFA0, rdp(self, 8), 0u, 3u);
}

} // namespace h2::impl
