// ZGROUP::vf074 -- 0x0043F1B0 -- forward a 3-argument call to the base behaviour, then to the vf074 of every child in the group's node list.
//
//   uint32_t __thiscall ZGROUP_vf074(ZGROUP* this, uint32_t a, uint32_t b, uint32_t c);   // RET 0xC; EAX see below
//
// r = 0x0043E4E0(this, a, b, c)     (__thiscall, 3 stack args; a 16-byte thunk that tail-jumps through this->vtable[70]; its result is the base result)
// for (node = this->0x50; node != 0; node = node->0x60)     (the next link is re-read after each child call)
//     child = node->0x54;  if (child != 0)  r = child.vf074(a, b, c);        (virtual slot 74 = [vtable + 0x128])
// return r;                         (EAX = the result of the LAST child call that was made, else the result of 0x0043E4E0)
//
// Verified in the function lab (tests/lab/ZGROUP_vf074.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_vf074(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    uint32_t r = h2::callThis<uint32_t>(0x0043E4E0, self, a, b, c);
    for (void* node = rdp(self, 0x50); node != nullptr; node = rdp(node, 0x60)) {
        void* const child = rdp(node, 0x54);
        if (child != nullptr) r = h2::vcall<uint32_t>(child, 74, a, b, c);
    }
    return r;
}

} // namespace h2::impl
