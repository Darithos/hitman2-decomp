// ZT1GuideController_Save -- 0x0049B750 -- vtable method (data ref 0x0064CB58): clear flag 0x40 of this+8 and write the dword at this+0x74 to the stream argument through 0x0042BDC0.
//
//   uint32_t __thiscall ZT1GuideController_Save(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of 0x0042BDC0 (the stream itself: `mov eax,esi`)
//
//   v = [this+0x74]; [this+8] &= ~0x40;
//   r = 0x0042BDC0(stream, v);        // __thiscall on the STREAM (ECX = stream), one stack argument (the value), RET 4
//   return (r & 0xFFFFFF00) | 1;      // `mov al,1`: only AL is written
//
// Callee-EAX (R1): 0x0042BDC0 has a single `ret` preceded by `mov eax,esi` (it writes ALL of EAX), so a plain callThis is correct; the caller's EAX plays no part (EAX is loaded before use).
// Convention read from the asm (ECX = this, one stack argument, RET 4); only a vtable reference exists.
// Verified in the function lab (tests/lab/ZT1GuideController_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZT1GuideController_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    const uint32_t v = h2::rd<uint32_t>(self, 0x74);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDC0, stream, v);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
