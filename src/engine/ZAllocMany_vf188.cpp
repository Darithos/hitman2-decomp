// ZAllocMany vtable slot 188 -- 0x0042C410 -- clear the dword at this->+0x1C.
//
//   void* __thiscall ZAllocMany_vf188(ZAllocMany* this);                     // RET; RETURNS &this->+0x1C (EAX = LEA EAX,[ECX+0x1C]), callers use it
//
// The original compares the address this+0x1C with the address of its own pushed-ECX stack slot and skips the store when they are equal. A real
// object can never overlap the callee's stack slot, so that test is not reproduced here (the lab never makes it true either).
// Verified in the function lab (tests/lab/ZAllocMany_vf188.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZAllocMany_vf188(void* self, void* /*edx*/) {
    wr<uint32_t>(self, 0x1C, 0);
    return static_cast<uint8_t*>(self) + 0x1C;                         // EAX = this + 0x1C (the ADDRESS of the cleared field), also when the store is skipped
}

} // namespace h2::impl
