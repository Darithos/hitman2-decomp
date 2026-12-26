// ZItemTemplate::vf175 -- 0x004732B0 -- setter: store the stack argument into the dword at this+0x64.
//
//   uint32_t __thiscall ZItemTemplate_vf175(ZItemTemplate* this, uint32_t value);     // RET 4; RETURNS the argument in EAX
//
// EAX AT THE RET: `mov eax,[esp+4] ; mov [ecx+0x64],eax ; ret 4`: EAX = the argument (full 32 bits), so the function is not void.
// Verified in the function lab (tests/lab/ZItemTemplate_vf175.cpp), EAX and the stack pop compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplate_vf175(void* self, void* /*edx*/, uint32_t value) {
    h2::wr<uint32_t>(self, 0x64, value);
    return value;
}

} // namespace h2::impl
