// FUN_004d5eb0 -- 0x004D5EB0 -- hm2lights object method (slot 3 of the vtable 0x006533E8 that the constructor code stores into [this] at 0x004D5BFF): load from a reader object. Clears flag
// 0x40 in the dword at +8, runs 0x004D5EF0 on this, then reads the dword at +0x72 and the 0x76 field through the reader's methods. Returns with AL = 1.
//
//   uint32_t __thiscall FUN_004d5eb0(void* this, void* reader);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the last call (`mov al,1` writes only AL)
//
//   [this+8] &= ~0x40;                                   // stored BEFORE the first call
//   0x004D5EF0(this);                                    // __thiscall, no stack argument, plain RET; result dead (EAX is overwritten by the next load)
//   0x0042C010(reader, *(uint32_t*)(this+0x72));         // __thiscall, one stack argument (RET 4); result dead
//   r = 0x0042BE20(reader, this+0x76);                   // __thiscall, one stack argument (RET 4): the ADDRESS of the byte at +0x76; `mov eax,esi` = all of EAX
//   return (r & 0xFFFFFF00u) | 1u;
//
// Callee-EAX: 0x0042C010 and 0x0042BE20 end `mov eax,esi ; pop esi ; ret 4`, so both write all of EAX and plain calls keep r. Callers: vtable slot, and 0x004D60F0.
// Verified in the function lab (tests/lab/FUN_004d5eb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d5eb0(void* self, void* /*edx*/, void* reader) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x004D5EF0, self);
    const uint32_t v = h2::rd<uint32_t>(self, 0x72);
    h2::callThis<uint32_t>(0x0042C010, reader, v);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE20, reader, reinterpret_cast<uint32_t>(static_cast<uint8_t*>(self) + 0x76));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
