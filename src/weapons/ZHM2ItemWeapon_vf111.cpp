// ZHM2ItemWeapon vtable slot 111 -- 0x00503F50 -- copy-from-template: base copy (0x00475D40), then, if the source object answers a type query, copy 16 bytes of state.
//
//   uint32_t __thiscall ZHM2ItemWeapon_vf111(ZHM2ItemWeapon* this, void* a1);   // RET 4; EAX as below (full 32 bits)
//
// 0x00475D40(this, a1)                       -- __thiscall, 1 stack argument (result ignored)
// r = a1->vf115(0x0010042A)                  -- virtual (vtable +0x1CC) on a1, 1 stack argument; only AL of r is tested
// if (AL(r) == 0) return r;                  -- EAX = the whole result of the virtual call (upper bits are whatever it returned)
// the four dwords a1+0xF5, +0xF9, +0xFD, +0x101 are copied to this+same offsets, in that order (read, write, read, write, ...; an overlapping
// a1/this behaves as in the original)
// return the dword read from a1+0xFD          -- the original leaves it in EAX (`mov eax,[esi+0xfd]`, the next copy goes through ECX)
// Verified in the function lab (tests/lab/ZHM2ItemWeapon_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHM2ItemWeapon_vf111(void* self, void* /*edx*/, void* a1) {
    h2::callThis<uint32_t>(0x00475D40, self, a1);
    const uint32_t r = h2::vcall<uint32_t>(a1, 115, 0x0010042Au);
    if ((r & 0xFFu) == 0) return r;
    wr<uint32_t>(self, 0xF5, rd<uint32_t>(a1, 0xF5));
    wr<uint32_t>(self, 0xF9, rd<uint32_t>(a1, 0xF9));
    const uint32_t eax = rd<uint32_t>(a1, 0xFD);
    wr<uint32_t>(self, 0xFD, eax);
    wr<uint32_t>(self, 0x101, rd<uint32_t>(a1, 0x101));
    return eax;
}

} // namespace h2::impl
