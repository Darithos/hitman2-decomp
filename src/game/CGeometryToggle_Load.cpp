// CGeometryToggle_Load -- 0x004D4AB0 -- CGeometryToggle::Load(ZLoadGame*) (slot 3 of the vtable 0x006531C8 that CGeometryToggle's constructor 0x004D4790 stores into [this]; no direct caller):
// clear flag bit 0x40 of [this+8], then read two reference tables (this+0x72, this+0x11E) and the state byte (this+0x1CC) from the stream. Always reports success.
//
//   uint32_t __thiscall CGeometryToggle_Load(void* this, void* stream);   // RET 4; EAX = (result of the last stream call & 0xFFFFFF00) | 1
//
//   [this+8] &= ~0x40;
//   0x0042C010(stream, this+0x72);              // __thiscall, one stack argument (RET 4): operator>>(REFTAB*) (a vtable call); its result is dead
//   0x0042C010(stream, this+0x11E);             // the same
//   r = 0x0042BE20(stream, this+0x1CC);         // __thiscall, one stack argument (RET 4), returns the stream (`mov eax,esi`, all of EAX on its only path)
//   return (r & 0xFFFFFF00) | 1;                // `mov al,1`
//
// Callee-EAX: 0x0042BE20 ends `mov eax,esi ; pop esi ; ret 4`, one path, all of EAX is written, so a plain call result is exact here. PS2 twin: Load(ZLoadGame*) returns 1 (PC: AL only).
// Verified in the function lab (tests/lab/CGeometryToggle_Load.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CGeometryToggle_Load(void* self, void* /*edx*/, void* stream) {
    const uint32_t self32 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042C010, stream, self32 + 0x72u);
    h2::callThis<uint32_t>(0x0042C010, stream, self32 + 0x11Eu);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE20, stream, self32 + 0x1CCu);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
