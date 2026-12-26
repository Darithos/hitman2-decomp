// ZViewNotifyCheckBox_Load -- 0x004B0A40 -- vtable method (data ref 0x0064E6C4): clear flag 0x40 of this+8 and read 4 bytes from the stream argument into this+0x76 through 0x0042BDE0.
//
//   uint32_t __thiscall ZViewNotifyCheckBox_Load(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of 0x0042BDE0 (the stream itself: `mov eax,esi`)
//
//   [this+8] &= ~0x40;
//   r = 0x0042BDE0(stream, this+0x76);   // __thiscall on the STREAM (ECX = stream), one stack argument (the address this+0x76), RET 4
//   return (r & 0xFFFFFF00) | 1;         // `mov al,1`: only AL is written
//
// Callee-EAX (R1): 0x0042BDE0 has a single `ret` preceded by `mov eax,esi` (it writes ALL of EAX), so a plain callThis is correct; EAX is loaded before use, the caller's EAX plays no part.
// Convention read from the asm (ECX = this, one stack argument, RET 4); only a vtable reference exists.
// Verified in the function lab (tests/lab/ZViewNotifyCheckBox_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZViewNotifyCheckBox_Load(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    void* const field = static_cast<uint8_t*>(self) + 0x76;
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, stream, field);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
