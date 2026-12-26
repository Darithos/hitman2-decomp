// FUN_004d5e80 -- 0x004D5E80 -- hm2lights object method (slot 2 of the vtable 0x006533E8 that the constructor code stores into [this] at 0x004D5BFF): save to a writer object. Clears flag
// 0x40 in the dword at +8, writes the dword at +0x72 and the byte at +0x76 to the writer. Returns with AL = 1.
//
//   uint32_t __thiscall FUN_004d5e80(void* this, void* writer);   // RET 4; EAX = (r2 & 0xFFFFFF00) | 1, r2 = the result of the second call (`mov al,1` writes only AL)
//
//   [this+8] &= ~0x40;                                   // read before, stored before the first call
//   0x0042BFF0(writer, *(uint32_t*)(this+0x72));         // __thiscall, one stack argument (RET 4); result dead
//   r2 = 0x0042BE00(writer, (uint32_t)*(uint8_t*)(this+0x76));   // __thiscall, one stack argument (RET 4); `mov eax,esi` = returns the writer, all of EAX
//   return (r2 & 0xFFFFFF00u) | 1u;
//
// Callee-EAX: 0x0042BFF0 and 0x0042BE00 end `mov eax,esi ; pop esi ; ret 4` (ESI = the receiver), so both write all of EAX and plain calls keep r2. Callers: vtable slot only.
// Verified in the function lab (tests/lab/FUN_004d5e80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d5e80(void* self, void* /*edx*/, void* writer) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    const uint32_t v = h2::rd<uint32_t>(self, 0x72);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BFF0, writer, v);
    const uint32_t b = h2::rd<uint8_t>(self, 0x76);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BE00, writer, b);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
