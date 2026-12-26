// ZGEOM vtable slot 65 -- 0x0043D550 -- merge the flag bits of `p` (p->0x20) into the record at this->0x10, creating a 8-byte helper object when bit 3 is newly set.
//
//   uint32_t __thiscall ZGEOM_vf065(ZGEOM* this, ZObj* p, uint32_t unused);   // RET 8 (the second stack argument is never read); EAX = see below
//
// flags = p->0x20;
// if ((this->0x8->0x3C bit 10) != 0 && (flags & 0x200) == 0)  return EAX0;   // EAX0 = this->0x8 (the pointer loaded at the top and never overwritten again)
// if (flags == 0)                                            return EAX0;
// this->vf17();                                              // result ignored
// rec = this->0x10;  old = rec->4;  added = ~old & flags;  rec->4 = old | added;
// if ((added & 8) != 0 && this->0x10->0x10 == 0) {           // this->0x10 is re-read from memory
//     m = 0x004DFA10(8);                                     // __cdecl, "allocate 8 bytes"
//     if (m != 0) this->0x10->0x10 = 0x00472250(m, this);    // __thiscall ctor(this = m, arg = this); the value STORED is its EAX result, not m
//     else        this->0x10->0x10 = 0;
// }
// return p->vf22(flags);                                     // __thiscall slot 22 (0x58), result stays in EAX (last call before the RET)
//
// EAX is NOT void: the early exits leave this->0x8 in EAX, every other path leaves the result of p->vf22(flags).
// Verified in the function lab (tests/lab/ZGEOM_vf065.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf065(void* self, void* /*edx*/, void* p, uint32_t /*unused*/) {
    const uint32_t eax0 = rd<uint32_t>(self, 0x8);                       // EAX at the early exits
    const uint32_t owner40 = rd<uint32_t>(rdp(self, 0x8), 0x3C);
    const uint32_t flags = rd<uint32_t>(p, 0x20);
    const bool bit10Clear = (((owner40 >> 10) & 1u) == 0u);
    if (!bit10Clear && (flags & 0x200u) == 0u) return eax0;
    if (flags == 0u) return eax0;

    h2::vcall<uint32_t>(self, 17);                                      // call [vtable+0x44], result ignored

    void* const rec = rdp(self, 0x10);
    const uint32_t old = rd<uint32_t>(rec, 0x4);
    const uint32_t added = ~old & flags;
    wr<uint32_t>(rec, 0x4, old | added);                                // stored before this->0x10 is read again (rec+4 could alias this+0x10)
    if ((added & 8u) != 0u && rd<uint32_t>(rdp(self, 0x10), 0x10) == 0u) {
        const uint32_t m = h2::callCdecl<uint32_t>(0x004DFA10, 8u);
        if (m != 0u) {
            const uint32_t obj = h2::callThis<uint32_t>(0x00472250, reinterpret_cast<void*>(static_cast<uintptr_t>(m)), self);
            wr<uint32_t>(rdp(self, 0x10), 0x10, obj);                   // the callee's EAX result is stored (not m)
        } else {
            wr<uint32_t>(rdp(self, 0x10), 0x10, 0u);
        }
    }
    return h2::vcall<uint32_t>(p, 22, flags);                           // call [vtable+0x58](flags)
}

} // namespace h2::impl
