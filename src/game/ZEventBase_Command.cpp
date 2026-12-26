// ZEventBase::Command -- 0x004CCDC0 -- (slot 13 of the vtable 0x00652E70: 0x652E70 + 0x34 = 0x00652EA4; also used by sibling classes) when the message number matches the one registered at this+0x9F,
// forward the dword that the argument points at to the embedded base at this + 0x72 through its virtual slot 3.
//
//   uint32_t __thiscall ZEventBase_Command(void* this, uint32_t msg /*low word used*/, void* data);      // RET 8; EAX = 0 (`xor eax,eax`, all of EAX)
//
//   if ((uint16_t)msg == *(uint16_t*)(this + 0x9F)) {                          // `mov ax,[esp+4] ; cmp ax,[ecx+0x9F]` (16-bit compare, unaligned word)
//       (this + 0x72).vf3(*(uint32_t*)data);                                    // call [[this+0x72]+0xC]: ECX = this + 0x72, one stack argument (slot 3 of the base vtable 0x00652C98 / 0x00652D84 = 0x004CCA00, RET 4); result ignored
//   }
//   return 0;
//
// Verified in the function lab (tests/lab/ZEventBase_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZEventBase_Command(void* self, void* /*edx*/, uint32_t msg, void* data) {
    if (static_cast<uint16_t>(msg) == h2::rd<uint16_t>(self, 0x9F)) {
        const uint32_t v = h2::rd<uint32_t>(data, 0);
        h2::vcall<uint32_t>(static_cast<uint8_t*>(self) + 0x72, 3, v);
    }
    return 0u;
}

} // namespace h2::impl
