// ZItemWeapon vtable slot 220 -- 0x00476B90 -- create an item from the source weapon `src` (vf107), copy its transform from `a2`, then walk both item lists in
// step and re-apply per-item state. The ECX (`this`) passed by the caller is NOT used at all; the object that does the work is the first STACK argument.
//
//   uint32_t __thiscall ZItemWeapon_vf220(void* /*ecx, ignored*/, void* src, void* a2, uint32_t a3, uint32_t a4);   // RET 16; EAX = the new item (ESI), or 0
//
//   itm = src.vf107(a3, 0x4954454D, 0, 0, 1);                      // slot 0x1AC; 0 -> return 0 (EAX = 0)
//   callThis(0x005BBFA0, itm->0x8, 0, 0x800000);
//   if (low byte of a4) itm.vf12();                                // slot 0x30
//   ch = itm.vf58(0x006872A4);  if (ch) ch.vf16(itm);              // slots 0xE8 / 0x40
//   callThis(0x005BCCA0, a2->0x8, &P, &Q);                         // P = 36-byte matrix at frame+0xC, Q = 12-byte vector at frame+0 (one 0x30-byte frame, as in the original)
//   itm.vf30(&P, &Q);                                              // slot 0x78
//   other = src->0x8;  cur = itm->0x8;                             // read AFTER the calls above; the two stack slots a3 / a1 of the original hold them
//   while (cur != 0) {                                             // (cur == 0 on entry skips the loop)
//       if (!(cur->0x3C & 0x800000)) {
//           old = cur->0x68;  x = cur->0x54;  if (x) x.vf82();                       // slot 0x148
//           callThis(0x005BBFA0, cur, 0x800000, 0);
//           callThis(0x005BDB80, cur, 1, 0, 0, 0);  callThis(0x005BDB80, cur, 2, 0, 0, 0);
//           x = cur->0x54 (re-read);  if (x) x.vf83();                               // slot 0x14C
//           if (cur->0x68 != old) callThis(0x005BAA20, other, cur->0x68);            // both re-read from memory
//       }
//       src.vf21(&other);  itm.vf21(&cur);                          // slot 0x54: advance the two iterators (they write the slot); `cur` is re-read for the loop test
//   }
//   return itm;
// Verified in the function lab (tests/lab/ZItemWeapon_vf220.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemWeapon_vf220(void* /*ecx: unused by the original*/, void* /*edx*/, void* src, void* a2, uint32_t a3, uint32_t a4) {
    // The original's 0x30-byte local frame: Q (12-byte vector) at +0, P (36-byte matrix) at +0xC. The real callees (0x005BCCA0, vf30) write into both, so
    // both must have their full room.
    uint32_t frame[12];
    uint32_t* const q = &frame[0];
    uint32_t* const p = &frame[3];

    void* const itm = h2::vcall<void*>(src, 107, a3, 0x4954454Du, 0u, 0u, 1u);
    if (itm == nullptr) return 0u;

    h2::callThis<uint32_t>(0x005BBFA0, rdp(itm, 8), 0u, 0x800000u);
    if ((a4 & 0xFFu) != 0) h2::vcall<uint32_t>(itm, 12);
    void* const child = h2::vcall<void*>(itm, 58, 0x006872A4u);
    if (child != nullptr) h2::vcall<uint32_t>(child, 16, itm);

    h2::callThis<uint32_t>(0x005BCCA0, rdp(a2, 8), p, q);
    h2::vcall<uint32_t>(itm, 30, p, q);

    // Iterator slots of the original (its own stack-argument slots): the callee of slot 21 reads and rewrites the pointer in place.
    uint32_t other = rd<uint32_t>(src, 8);
    uint32_t cur = rd<uint32_t>(itm, 8);
    while (cur != 0) {
        void* const item = reinterpret_cast<void*>(static_cast<uintptr_t>(cur));
        if ((rd<uint32_t>(item, 0x3C) & 0x800000u) == 0) {
            void* x = rdp(item, 0x54);
            const uint32_t old68 = rd<uint32_t>(item, 0x68);
            if (x != nullptr) h2::vcall<uint32_t>(x, 82);
            h2::callThis<uint32_t>(0x005BBFA0, item, 0x800000u, 0u);
            h2::callThis<uint32_t>(0x005BDB80, item, 1u, 0u, 0u, 0u);
            h2::callThis<uint32_t>(0x005BDB80, item, 2u, 0u, 0u, 0u);
            x = rdp(item, 0x54);
            if (x != nullptr) h2::vcall<uint32_t>(x, 83);
            const uint32_t new68 = rd<uint32_t>(item, 0x68);
            if (new68 != old68) h2::callThis<uint32_t>(0x005BAA20, reinterpret_cast<void*>(static_cast<uintptr_t>(other)), new68);
        }
        h2::vcall<uint32_t>(src, 21, &other);
        h2::vcall<uint32_t>(itm, 21, &cur);
    }
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(itm));
}

} // namespace h2::impl
