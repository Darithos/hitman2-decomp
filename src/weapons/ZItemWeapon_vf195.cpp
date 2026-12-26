// ZItemWeapon_vf195 -- 0x00476FD0 -- getter: return the dword at this+0xA7 (unaligned field).
//
//   uint32_t __thiscall ZItemWeapon_vf195(void* this);                       // RET; EAX = *(uint32_t*)(this+0xA7)
//
// EAX at the RET: the loaded dword, all 32 bits (mov eax,[ecx+0xA7]). Nothing else is read or written.
// Verified in the function lab (tests/lab/ZItemWeapon_vf195.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemWeapon_vf195(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0xA7);
}

} // namespace h2::impl
