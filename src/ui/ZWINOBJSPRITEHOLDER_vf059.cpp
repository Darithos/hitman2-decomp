// ZWINOBJSPRITEHOLDER vtable slot 59 -- 0x005AEFF0 -- allocate an element slot (from the pool object at this+0x24 when there is one, else with vf001) and link its header into the
// doubly linked element list BEFORE the element `pos` (or at the tail when pos maps to null). Returns the address just past the element's first dword.
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf059(ZWINOBJSPRITEHOLDER* this, uint32_t pos, uint32_t value);     // RET 8; EAX = elem + 4 (an address)
//
// Fields of this: +0x18 = element size in dwords (sz), +0x1C = list head, +0x20 = list tail, +0x24 = pool object (or 0). An element is sz dwords; its LAST TWO dwords are the list header
// {+0 prev, +4 next}: header(elem) = elem + sz*4 - 8.
//
// pool = this->0x24
// if (pool != 0) {
//     uint32_t L[3];                                                 // the original's 12-byte stack local (esp+8..+0x13): the callees below may write all of it
//     pool->vf18(L);                                                 // slot 18 (+0x48)  __thiscall, 1 arg (RET 4)
//     r = this->0x24->vf20(L);                                       // slot 20 (+0x50)  __thiscall, 1 arg; result kept in EAX (the pool pointer is RE-READ from this+0x24 before each call)
//     if (L[0] != 0) {  elem = r + (2 - this->0x18) * 4;  this->0x24->vf17(L);   }      // slot 17 (+0x44), 1 arg, result ignored   (this->0x18 is read BEFORE the vf17 call)
//     else           {  elem = value;   }                            // (sic) the value itself is used as the element address
//     *(uint32_t*)elem = value;
//     if (this->0x24->vf5() == 0) {                                  // slot 5 (+0x14), no argument; the whole EAX is tested
//         p = this->0x24;  if (p != 0) p->vf0(1);                    // slot 0 (+0x00): scalar deleting destructor, 1 arg
//         this->0x24 = 0;
//     }
// } else {
//     elem = callThis(0x005ADEC0, this, value) - 4;                  // ZWINOBJSPRITEHOLDER_vf001 (append a dword to the chunked list): returns slot + 4
// }
// n = elem + this->0x18*4 - 8;  n->0 = 0;  n->4 = 0;                 // header of the new element; this->0x18 is READ AGAIN here
// m = pos + this->0x18*4 - 8;                                        // header of the element `pos` (this->0x18 read again AFTER the two stores above)
// if (m != 0) { p = m->0;  n->0 = p;  n->4 = m;  if (p != 0) { p->4 = n; m->0 = n; } else { this->0x1C = n; m->0 = n; } }          // insert before m
// else        { t = this->0x20;  n->0 = t;  n->4 = 0;  t = this->0x20 (read again);  if (t != 0) { t->4 = n; this->0x20 = n; } else { this->0x1C = n; this->0x20 = n; } }   // append
// return elem + 4;
//
// L is zero-initialised here; the original leaves its 12-byte local uninitialised and relies on vf18 / vf20 writing L[0] (a callee that wrote nothing would make the original read stack garbage).
// All reads and writes keep the original's order (matters when the new header overlaps the list or `this`). Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf059.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline void* ZWINOBJSPRITEHOLDER_vf059_at(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf059(void* self, void* /*edx*/, uint32_t pos, uint32_t value) {
    uint32_t elem;
    if (rdp(self, 0x24) != nullptr) {
        uint32_t L[3] = {0, 0, 0};
        h2::vcall<uint32_t>(rdp(self, 0x24), 18, static_cast<void*>(L));
        const uint32_t r = h2::vcall<uint32_t>(rdp(self, 0x24), 20, static_cast<void*>(L));
        if (L[0] != 0) {
            elem = r + (2u - rd<uint32_t>(self, 0x18)) * 4u;
            h2::vcall<uint32_t>(rdp(self, 0x24), 17, static_cast<void*>(L));
        } else {
            elem = value;
        }
        wr<uint32_t>(ZWINOBJSPRITEHOLDER_vf059_at(elem), 0, value);
        if (h2::vcall<uint32_t>(rdp(self, 0x24), 5) == 0) {
            void* const pool = rdp(self, 0x24);
            if (pool != nullptr) h2::vcall<uint32_t>(pool, 0, 1u);
            wr<uint32_t>(self, 0x24, 0);
        }
    } else {
        elem = h2::callThis<uint32_t>(0x005ADEC0, self, value) - 4u;
    }
    void* const n = ZWINOBJSPRITEHOLDER_vf059_at(elem + rd<uint32_t>(self, 0x18) * 4u - 8u);
    const uint32_t nAddr = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(n));
    wr<uint32_t>(n, 0, 0);
    wr<uint32_t>(n, 4, 0);
    const uint32_t mAddr = pos + rd<uint32_t>(self, 0x18) * 4u - 8u;
    if (mAddr != 0) {
        void* const m = ZWINOBJSPRITEHOLDER_vf059_at(mAddr);
        const uint32_t p = rd<uint32_t>(m, 0);
        wr<uint32_t>(n, 0, p);
        wr<uint32_t>(n, 4, mAddr);
        if (p != 0) {
            wr<uint32_t>(ZWINOBJSPRITEHOLDER_vf059_at(p), 4, nAddr);
            wr<uint32_t>(m, 0, nAddr);
        } else {
            wr<uint32_t>(self, 0x1C, nAddr);
            wr<uint32_t>(m, 0, nAddr);
        }
    } else {
        wr<uint32_t>(n, 0, rd<uint32_t>(self, 0x20));
        wr<uint32_t>(n, 4, 0);
        const uint32_t tail = rd<uint32_t>(self, 0x20);
        if (tail != 0) {
            wr<uint32_t>(ZWINOBJSPRITEHOLDER_vf059_at(tail), 4, nAddr);
            wr<uint32_t>(self, 0x20, nAddr);
        } else {
            wr<uint32_t>(self, 0x1C, nAddr);
            wr<uint32_t>(self, 0x20, nAddr);
        }
    }
    return elem + 4u;
}

} // namespace h2::impl
