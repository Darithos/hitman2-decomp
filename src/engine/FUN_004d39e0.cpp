// FUN_004d39e0 -- 0x004D39E0 -- load-game method of an unnamed elevator class (slot 3 of the vtable that starts at 0x006530B8; data reference 0x006530C4, the vtable start is inferred from the
// table layout): clear flag bit 0x40 of [this+8], then read the dword at this+0x72 and the 16-bit value at this+0x76 from the stream object. No direct caller.
//
//   uint32_t __thiscall FUN_004d39e0(void* this, void* stream);   // RET 4; EAX = (result of the second stream call & 0xFFFFFF00) | 1
//
//   [this+8] &= ~0x40;
//   0x0042BFA0(stream, this+0x72);              // __thiscall, one stack argument (RET 4): ZLoadGame-style `operator>>(char**)`; its result is dead
//   r = 0x0042BDA0(stream, this+0x76);          // __thiscall, one stack argument (RET 4), returns the stream (`mov eax,esi`, all of EAX on its only path)
//   return (r & 0xFFFFFF00) | 1;                // `mov al,1`
//
// Callee-EAX: 0x0042BDA0 ends `mov eax,esi ; pop esi ; ret 4`, one path, all of EAX is written, so a plain call result is exact here.
// Verified in the function lab (tests/lab/FUN_004d39e0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d39e0(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    const uint32_t self32 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BFA0, stream, self32 + 0x72u);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDA0, stream, self32 + 0x76u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
