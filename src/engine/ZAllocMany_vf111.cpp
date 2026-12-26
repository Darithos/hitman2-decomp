// ZAllocMany vtable slot 111 -- 0x0045FF50 -- copy-from: run the ZGROUP base copy with `other`, then, when other.vf115(0x1000CA) says "yes", copy the dword other+0x5C to this+0x5C.
//
//   uint32_t __thiscall ZAllocMany_vf111(ZAllocMany* this, ZAllocMany* other);          // RET 4; EAX = the result of other.vf115 (see below)
//
// 0x0043F960(this, other)                 (__thiscall, one stack argument that the callee pops: the call site pushes one dword and does no clean-up; it ends in a tail jmp to
//                                          0x0043C870 so the lab-side "RET n" is not visible in the callee itself; the result is ignored)
// r = other.vf115(0x001000CA)             (virtual slot 115 = 0x0043E880 in every class: walks the chain at +0x0C looking for a node whose dword +0x23 equals the argument)
// if ((r & 0xFF) != 0) this->0x5C = other->0x5C;           (test al,al : only AL is tested; the dword is read from `other` after the call)
// return r;                               (nothing writes EAX after the vcall: ecx/edi/esi only)
//
// EAX AT THE RET: the full EAX of the vf115 call. 0x0043E880 writes EAX completely before it sets AL (mov eax,[ecx+0xC] first; found -> (node & 0xFFFFFF00) | 1,
// not found -> 0), so no value of the caller's EAX before the call can leak into the result and a plain vcall is exact. Slot 115 is 0x0043E880 in all 114 classes that
// have that slot; ZAllocMany has no derived class in the registry.
// Verified in the function lab (tests/lab/ZAllocMany_vf111.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZAllocMany_vf111(void* self, void* /*edx*/, void* other) {
    h2::callThis<void>(0x0043F960, self, other);
    const uint32_t r = h2::vcall<uint32_t>(other, 115, 0x001000CAu);
    if ((r & 0xFFu) != 0) wr<uint32_t>(self, 0x5C, rd<uint32_t>(other, 0x5C));
    return r;
}

} // namespace h2::impl
