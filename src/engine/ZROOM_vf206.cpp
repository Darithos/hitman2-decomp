// ZROOM vtable slot 206 -- 0x0044EF30 -- if the room owns a child object (this->0x97): update it; when it reports "done", destroy it and walk up the room chain
// until a room that is of class 0x100021 and owns no child.
//
//   uint32_t __thiscall ZROOM_vf206(ZROOM* this, uint32_t a1);   // RET 4; second parameter is `entryEax` (see below)
//
// c = this->0x97;  if (c == 0) return <caller's EAX>;                   // the original never writes EAX on this path -> `entryEax`
// c.vf15(a1);                                                          // vtable slot 0x3C/4 = 15, result ignored
// r = this->0x97.vf5();  if (r != 0) return r;                         // slot 0x14/4 = 5 (re-reads this->0x97); EAX = r
// if (this->0x97 != 0) this->0x97.vf0(1);                              // slot 0 with 1 = scalar deleting destructor (re-read again)
// p = this->0x50;  this->0x97 = 0;                                     // read first, then cleared
// e = callThis(0x00429240, p);                                         // __thiscall, no args, plain RET; the result is tested as a full EAX
// while (e != 0) { if (p->0x3C & 0x400000) return e;  p = p->0x60;  e = callThis(0x00429240, p); }     // EAX = e
// for (;;) {                                                           // `this` (ESI) is replaced by the result of vf9 at the bottom
//     e = this.vf115(0x100021);  if ((e & 0xFF) == 0) return e;        // slot 0x1CC/4 = 115, only AL tested, EAX = the full result
//     e = this->0x97;  if (e != 0) return e;                           // re-read after the call
//     callThis(0x005BBFA0, this->0x08, 0, 0x400000);                   // (the original pushes 0x400000 first, then 0)
//     e = this.vf9();  if (e == 0) return 0;  this = e;                // slot 0x24/4 = 9; the next iteration runs on the returned object
// }
// EAX is therefore never a clean 0/1: it is the result of whichever call was last (or the caller's EAX on the first path). Verified in the function lab
// (tests/lab/ZROOM_vf206.cpp, original called through lab::EaxThunk, all 32 bits of EAX compared).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZROOM_vf206(void* self, uint32_t entryEax, uint32_t a1) {
    if (rd<uint32_t>(self, 0x97) == 0) return entryEax;
    h2::vcall<uint32_t>(rdp(self, 0x97), 15, a1);
    const uint32_t r = h2::vcall<uint32_t>(rdp(self, 0x97), 5);
    if (r != 0) return r;
    if (rd<uint32_t>(self, 0x97) != 0) h2::vcall<uint32_t>(rdp(self, 0x97), 0, 1u);
    void* p = rdp(self, 0x50);
    wr<uint32_t>(self, 0x97, 0u);
    uint32_t e = h2::callThis<uint32_t>(0x00429240, p);
    while (e != 0) {
        if (rd<uint32_t>(p, 0x3C) & 0x00400000u) return e;
        p = rdp(p, 0x60);
        e = h2::callThis<uint32_t>(0x00429240, p);
    }
    for (;;) {
        e = h2::vcall<uint32_t>(self, 115, 0x00100021u);
        if ((e & 0xFFu) == 0) return e;
        e = rd<uint32_t>(self, 0x97);
        if (e != 0) return e;
        h2::callThis<uint32_t>(0x005BBFA0, rdp(self, 0x8), 0u, 0x00400000u);
        e = h2::vcall<uint32_t>(self, 9);
        if (e == 0) return 0u;
        self = reinterpret_cast<void*>(static_cast<uintptr_t>(e));
    }
}

} // namespace h2::impl
