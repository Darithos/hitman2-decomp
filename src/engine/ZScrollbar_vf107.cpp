// ZScrollbar::vf107 -- 0x004BFEB0 -- run the ZGROUP vf107 (0x0043FC60) with all five arguments, then copy the scrollbar state (7 dwords) from this into the object it returned.
//
//   uint32_t __thiscall ZScrollbar_vf107(ZScrollbar* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14; EAX = the object returned by 0x0043FC60
//
// r = 0x0043FC60(this, a1, a2, a3, a4, a5)      (__thiscall, RET 0x14: the five arguments are forwarded unchanged and in order; the result is a pointer that is dereferenced, never null-checked)
// then, in this order, loading each dword from `this` right before it is stored into `r` (so an r that overlaps this behaves as in the original):
//   r[0xA4] = this[0xA4]; r[0xA8] = this[0xA8]; r[0xAC] = this[0xAC]; r[0xB0] = this[0xB0]; r[0xBC] = this[0xBC]; r[0xC0] = this[0xC0]; r[0xC4] = this[0xC4];   (all dwords)
// return r;     // EAX stays the call's result: 0x0043FC60 has a single exit (`mov eax,edi ; pop edi ; pop esi ; pop ebx ; ret 0x14`), so it always writes the whole of EAX.
// Verified in the function lab (tests/lab/ZScrollbar_vf107.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZScrollbar_vf107(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043FC60, self, a1, a2, a3, a4, a5);
    void* const o = reinterpret_cast<void*>(static_cast<uintptr_t>(r));
    wr<uint32_t>(o, 0xA4, rd<uint32_t>(self, 0xA4));
    wr<uint32_t>(o, 0xA8, rd<uint32_t>(self, 0xA8));
    wr<uint32_t>(o, 0xAC, rd<uint32_t>(self, 0xAC));
    wr<uint32_t>(o, 0xB0, rd<uint32_t>(self, 0xB0));
    wr<uint32_t>(o, 0xBC, rd<uint32_t>(self, 0xBC));
    wr<uint32_t>(o, 0xC0, rd<uint32_t>(self, 0xC0));
    wr<uint32_t>(o, 0xC4, rd<uint32_t>(self, 0xC4));
    return r;
}

} // namespace h2::impl
