// ZGEOM vtable slot 57 -- 0x0043D2D0 -- copy the child list of another geometry object into this one: for every entry of the other object's list that still resolves to a live
// object, re-create it in this object (vtable slot 62 / 60), or -- when the entry is dead -- remove it from the other list (list slot 17).
//
//   uint32_t __thiscall ZGEOM_vf057(ZGEOM* this, ZGEOM* src);        // RET 4; EAX = see below
//
//   this.vf77();                                                         // vtable +0x134, no args, result ignored
//   if (o = [this+0x10]) [o+4] = 0;
//   r = 0x005BDBA0(ecx = [src+8]);                                       // AL = "has a list" (thiscall, RET 0; writes all of EAX: 0 or 1)
//   if (AL(r) == 0) return r;                                            // EAX = the callee's result as is
//   this.vf17();                                                         // vtable +0x44, no args, result ignored
//   p = cdecl 0x004DFA10(0x1C);  h = p ? thiscall 0x005ADE50(p, 2, 0) : 0;    // RET 8 (EAX = p in the game)
//   [[this+0x10] + 8] = h;                                               // [this+0x10] re-read, used unchecked
//   L = [[src+0x10] + 8];  if (!L) return h;                             // EAX = h on this path
//   L.vf18(&A);  it = [[src+0x10]+8].vf21(&A);                           // list slots 18 / 21 (vtable +0x48 / +0x54), __thiscall, 1 stack arg (RET 4); A = 3 dwords (12 bytes)
//   while (it) {                                                         // every `[[src+0x10]+8]` below is re-read from memory, EDI = src is restored
//       d = thiscall 0x0040D7D0(ecx = [it]);                             // handle -> descriptor (0 or a pointer; writes all of EAX)
//       if (!d)                    [[src+0x10]+8].vf17(&A);              // vtable +0x44, 1 stack arg
//       else if ([d+0x28] != 0)    this.vf62([d+0x20], [d+0x10]);        // vtable +0xF8, 2 stack args (RET 8), result ignored
//       else {
//           n = this.vf60([[d+0x6A]], [d+0x10]);                          // vtable +0xF0, 2 stack args; EAX = object pointer
//           0x005C09F0(ecx = n+0x38, [d+0x38]);   [n+0x5E] = [d+0x5E];    // RET 4
//           if ([n+0x38]) [0x006A8C58]->vf45([n+0x38]);                  // vtable +0xB4 of the object in global 0x006A8C58, 1 stack arg
//           0x005C09F0(ecx = n+0x34, [n+0x38]);                           // [n+0x38] re-read after the call
//       }
//       it = [[src+0x10]+8].vf21(&A);
//   }
//   return 0;
// EAX AT THE RET: AL==0 path: the 0x005BDBA0 result; list-less path: h; otherwise 0 (the failed `test eax,eax` of the slot-21 result). Callee EAX: 0x005BDBA0 / 0x0040D7D0 / the allocator write all of
// EAX; the slot targets (list slot 21 = 0x005AE2F0 / 0x0043BAD0 / 0x00441540, slot 60 = 0x0043D440 / 0x005AF2B0) are checked statically (tools/audit_callee_eax.py `leaky`) and write EAX on every path.
// R2: the iterator A is a 12-byte slot in a 12-byte hole of the original's frame (`sub esp,0x10`: dword temp + 12). The MSVC 6 C++ exception frame (push -1 / handler / fs:[0]) is NOT reproduced.
// Globals: 0x006A8C58 (pointer, read only when [n+0x38] != 0, used unchecked). Verified in the function lab (tests/lab/ZGEOM_vf057.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline const void* P(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
inline void* PW(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
// [[src+0x10]+8]
inline const void* list(const void* src) { return h2::rdp(h2::rdp(src, 0x10), 0x08); }
}

uint32_t __fastcall ZGEOM_vf057(void* self, void* /*edx*/, void* src) {
    uint32_t it_[3];                                        // the iterator: 12 bytes (the original's local at [esp+0xc])
    h2::vcall<uint32_t>(self, 77);
    void* const owner0 = h2::rdp(self, 0x10);
    if (owner0 != nullptr) h2::wr<uint32_t>(owner0, 0x04, 0u);
    const uint32_t r = h2::callThis<uint32_t>(0x005BDBA0, h2::rdp(src, 0x08));
    if ((r & 0xFFu) == 0u) return r;
    h2::vcall<uint32_t>(self, 17);
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
    uint32_t h = 0u;
    if (p != 0u) h = h2::callThis<uint32_t>(0x005ADE50, P(p), 2u, 0u);
    h2::wr<uint32_t>(h2::rdp(self, 0x10), 0x08, h);
    const void* l = list(src);
    if (l == nullptr) return h;
    h2::vcall<uint32_t>(l, 18, A(it_));
    uint32_t item = h2::vcall<uint32_t>(list(src), 21, A(it_));
    if (item == 0u) return 0u;
    for (;;) {
        const uint32_t d = h2::callThis<uint32_t>(0x0040D7D0, P(h2::rd<uint32_t>(P(item), 0)));
        if (d == 0u) {
            h2::vcall<uint32_t>(list(src), 17, A(it_));
        } else if (h2::rd<uint32_t>(P(d), 0x28) != 0u) {
            const uint32_t x20 = h2::rd<uint32_t>(P(d), 0x20);
            const uint32_t x10 = h2::rd<uint32_t>(P(d), 0x10);
            h2::vcall<uint32_t>(self, 62, x20, x10);
        } else {
            const uint32_t q = h2::rd<uint32_t>(P(d), 0x6A);
            const uint32_t a0 = h2::rd<uint32_t>(P(q), 0);
            const uint32_t a1 = h2::rd<uint32_t>(P(d), 0x10);
            const uint32_t n = h2::vcall<uint32_t>(self, 60, a0, a1);
            h2::callThis<uint32_t>(0x005C09F0, P(n + 0x38u), h2::rd<uint32_t>(P(d), 0x38));
            h2::wr<uint32_t>(PW(n), 0x5E, h2::rd<uint32_t>(P(d), 0x5E));
            const uint32_t v = h2::rd<uint32_t>(P(n), 0x38);
            if (v != 0u) h2::vcall<uint32_t>(h2::gp(0x006A8C58), 45, v);
            const uint32_t v2 = h2::rd<uint32_t>(P(n), 0x38);
            h2::callThis<uint32_t>(0x005C09F0, P(n + 0x34u), v2);
        }
        item = h2::vcall<uint32_t>(list(src), 21, A(it_));
        if (item == 0u) return 0u;
    }
}

} // namespace h2::impl
