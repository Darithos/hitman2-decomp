// ZIKLNKOBJ vtable slot 219 -- 0x004706C0 -- forward three stack arguments to the helper object at this+0x6C (0x00613A10), arguments reordered.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf219(ZIKLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);    // RET 0xC; EAX = the result of the 0x00613A10 call
//
// return 0x00613A10(ECX = this->0x6C, /*stack args, first = top*/ a2, a3, a1, this);       // __thiscall, RET 0x10; the original pushes this, a1, a3, a2 in that order
//
// EAX AT THE RET: the result of 0x00613A10 stays in EAX (nothing follows the call but `ret 0xc`). 0x00613A10 starts with `mov eax,0x1200` (it overwrites the whole of EAX before
// any branch, so the caller's EAX never matters) and ends in `xor al,al` (EAX = 0x00613A00: the `_chkstk` helper leaves the return address 0x00613A1A in EAX) or in
// `mov al,1` after its 0x00613B10 call: the upper 24 bits are whatever the real callee leaves. The plain call result is therefore exactly the original's EAX.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf219.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf219(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    return h2::callThis<uint32_t>(0x00613A10, rdp(self, 0x6C), a2, a3, a1, static_cast<const void*>(self));
}

} // namespace h2::impl
