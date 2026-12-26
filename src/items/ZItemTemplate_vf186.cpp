// ZItemTemplate::vf186 -- 0x00472AF0 -- setter: store the stack argument into the dword at this+0x5C.
//
//   uint32_t __thiscall ZItemTemplate_vf186(ZItemTemplate* this, uint32_t value);     // RET 4; RETURNS the argument in EAX
//
// EAX AT THE RET: `mov eax,[esp+4] ; mov [ecx+0x5C],eax ; ret 4`: EAX = the argument (full 32 bits), so the function is not void.
// Verified in the function lab (tests/lab/ZItemTemplate_vf186.cpp), EAX and the stack pop compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplate_vf186(void* self, void* /*edx*/, uint32_t value) {
    h2::wr<uint32_t>(self, 0x5C, value);
    return value;
}

} // namespace h2::impl
