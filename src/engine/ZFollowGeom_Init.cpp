// ZFollowGeom_Init -- 0x0049BAE0 -- init (vtable slot at 0x0064CD68): register the second argument via 0x0049BBF0, then cache the position vector of the followed geometry in this->0x76.
//
//   uint32_t __thiscall ZFollowGeom_Init(void* this, uint32_t a1, uint32_t a2);   // RET 8 (a1 is never read); EAX = [[this+0x6E]+8] + 0x24 (a pointer), all of EAX
//
//   0x0049BBF0(this /*ECX*/, a2);                       // __thiscall, 1 stack argument, RET 4 (ends `mov al,1`: partial EAX, result dead here)
//   p = [[this + 0x6E] + 0x8] + 0x24;                    // geometry -> its transform block; both pointers loaded AFTER the call (ECX = [esi+0x6e] is read then)
//   dword[this + 0x76] = dword[p + 0];  dword[this + 0x7A] = dword[p + 4];  dword[this + 0x7E] = dword[p + 8];   // one load, one store, in this order (p may overlap this)
//   return p;                                            // `add eax,0x24` : EAX = the vector's address
//
// No direct caller (vtable slot only): the convention comes from the asm (`mov eax,[esp+8]` = the second stack argument pushed for the callee, `ret 8`).
// Verified in the function lab (tests/lab/ZFollowGeom_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZFollowGeom_Init(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t a2) {
    h2::callThis<uint32_t>(0x0049BBF0, self, a2);
    const void* const geom = h2::rdp(self, 0x6E);
    const void* const blk = h2::rdp(geom, 0x8);
    const uint8_t* const p = static_cast<const uint8_t*>(blk) + 0x24;
    const uint32_t v0 = h2::rd<uint32_t>(p, 0);
    h2::wr<uint32_t>(self, 0x76, v0);
    const uint32_t v1 = h2::rd<uint32_t>(p, 4);
    h2::wr<uint32_t>(self, 0x7A, v1);
    const uint32_t v2 = h2::rd<uint32_t>(p, 8);
    h2::wr<uint32_t>(self, 0x7E, v2);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
}

} // namespace h2::impl
