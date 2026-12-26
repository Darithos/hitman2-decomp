// ZGEOM vtable slot 26 -- 0x0043C7D0 -- when 0x005BDBA0(this->8) reports yes, iterate the container at (this->0x10)->8 and call vf0(a1..a4) on every element's object.
//
//   uint32_t __thiscall ZGEOM_vf026(ZGEOM* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10; EAX see below (4 sources)
//
// r = 0x005BDBA0(this->8);  if ((r & 0xFF) == 0) return r;     (__thiscall, no stack args; the original returns its full EAX, test al,al only looks at AL)
// d = this->0x10;  c = d->8;  if (!c) return d;                (EAX = d)
// c.vf18(&it);  r = (this->0x10->8).vf20(&it);                 (it = 12-byte iterator, the original's whole frame (`sub esp,0xc`); vf20 returns a handle in EAX)
// while (it[0] != 0) {                                         (the loop tests the iterator's first dword, NOT the vf20 result)
//     o = 0x0040D7D0(r);                                       (__thiscall with ECX = the handle r: handle -> object)
//     0x005C09F0(o + 0x34, o->0x38);                           (__thiscall, one stack arg)
//     o.vf0(a1, a2, a3, a4);
//     r = (this->0x10->8).vf20(&it);                           (re-read through this each time)
// }
// return r;                                                    (EAX = the last vf20 result, both when the first vf20 ended the walk and after the loop)
//
// Verified in the function lab (tests/lab/ZGEOM_vf026.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf026(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    const uint32_t ok = h2::callThis<uint32_t>(0x005BDBA0, rdp(self, 8));
    if ((ok & 0xFFu) == 0) return ok;
    void* const d = rdp(self, 0x10);
    void* const c = rdp(d, 8);
    if (c == nullptr) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(d));
    uint32_t it[3];                                              // the original's frame: 12 bytes (sub esp,0xc) handed to vf18 / vf20
    h2::vcall<uint32_t>(c, 18, it);
    uint32_t r = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 8), 20, it);
    if (it[0] == 0) return r;
    do {
        void* const o = h2::callThis<void*>(0x0040D7D0, reinterpret_cast<const void*>(static_cast<uintptr_t>(r)));
        const uint32_t f = rd<uint32_t>(o, 0x38);
        h2::callThis<uint32_t>(0x005C09F0, static_cast<uint8_t*>(o) + 0x34, f);
        h2::vcall<uint32_t>(o, 0, a1, a2, a3, a4);
        r = h2::vcall<uint32_t>(rdp(rdp(self, 0x10), 8), 20, it);
    } while (it[0] != 0);
    return r;
}

} // namespace h2::impl
