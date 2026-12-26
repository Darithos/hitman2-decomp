// FUN_004d60f0 -- 0x004D60F0 -- hm2lights object method (slot 3 of the vtable 0x006534F8 that the constructor code stores into [this] at 0x004D672B): load from a reader object. Clears
// flag 0x40 in the dword at +8, runs the base loader 0x004D5EB0 and then reads three more fields through the reader's methods. Returns with AL = 1.
//
//   uint32_t __thiscall FUN_004d60f0(void* this, void* reader);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the last call (`mov al,1` writes only AL)
//
//   [this+8] &= ~0x40;                                   // read-modify-write straight on memory
//   0x004D5EB0(this, reader);                            // __thiscall, one stack argument (RET 4); result dead (EAX is overwritten by the next `lea`)
//   0x0042BDE0(reader, this+0x7B);                       // __thiscall, one stack argument (RET 4): addresses of three fields; `mov eax,esi` = all of EAX
//   0x0042BE20(reader, this+0x83);
//   r = 0x0042BDE0(reader, this+0x7F);
//   return (r & 0xFFFFFF00u) | 1u;
//
// Callee-EAX: 0x0042BDE0 and 0x0042BE20 end `mov eax,esi ; pop esi ; ret 4`, so both write all of EAX and plain calls keep r. Callers: vtable slot only.
// Verified in the function lab (tests/lab/FUN_004d60f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d60f0(void* self, void* /*edx*/, void* reader) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x004D5EB0, self, reinterpret_cast<uint32_t>(reader));
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042BDE0, reader, reinterpret_cast<uint32_t>(p + 0x7B));
    h2::callThis<uint32_t>(0x0042BE20, reader, reinterpret_cast<uint32_t>(p + 0x83));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BDE0, reader, reinterpret_cast<uint32_t>(p + 0x7F));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
