// ZItemWeapon_vf207 -- 0x00476F70 -- setter: store the stack argument as a dword at this+0x96 (unaligned field).
//
//   uint32_t __thiscall ZItemWeapon_vf207(void* this, uint32_t value);       // RET 4; EAX = value (the original leaves the argument in EAX)
//
// EAX at the RET: mov eax,[esp+4] ; mov [ecx+0x96],eax ; ret 4  -> EAX = the argument, all 32 bits (callers may read it).
// Verified in the function lab (tests/lab/ZItemWeapon_vf207.cpp), including the ESP balance of RET 4. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemWeapon_vf207(void* self, void* /*edx*/, uint32_t value) {
    wr<uint32_t>(self, 0x96, value);
    return value;
}

} // namespace h2::impl
