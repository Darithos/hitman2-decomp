// ZSelectNotify::Command -- 0x004A1ED0 -- if the command id (low word of the first argument) equals the word at this+0x7C, store the second argument at this+0x78.
//
//   uint32_t __thiscall ZSelectNotify_Command(ZSelectNotify* this, uint32_t id, uint32_t data);   // RET 8 (vtable reference 0x0064D27C); EAX = 0 (`xor eax,eax`, all of EAX)
//
//   if ((uint16_t)id == *(uint16_t*)(this+0x7C)) *(uint32_t*)(this+0x78) = data ;  return 0 ;
// The 16-bit compare is `mov ax,[esp+4] ; cmp ax,[ecx+0x7c]`. Verified in the function lab (tests/lab/ZSelectNotify_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZSelectNotify_Command(void* self, void* /*edx*/, uint32_t id, uint32_t data) {
    if (static_cast<uint16_t>(id) == h2::rd<uint16_t>(self, 0x7C)) {
        h2::wr<uint32_t>(self, 0x78, data);
    }
    return 0u;
}

} // namespace h2::impl
