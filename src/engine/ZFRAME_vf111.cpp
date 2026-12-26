// ZFRAME vtable slot 111 -- 0x004C0FC0 -- run the base routine 0x004B9680 (ZWINOBJ_vf111) on `other`, then, if other->vf115(0x200045) says yes (AL != 0), copy part of `other` into this.
//
//   uint32_t __thiscall ZFRAME_vf111(ZFRAME* this, ZFRAME* other);   // RET 4; EAX = the FULL EAX of the vf115 call on every path (the copy only touches ECX/EDX/ESI/EDI)
//
//   callThis(0x004B9680, this, other);                              // result ignored (EAX is overwritten by the next load)
//   r = other->vf115(0x200045);                                     // slot 0x1CC/4 = 115 (ZGEOM_vf115 0x0043E880: xor al,al / mov al,1; deterministic, never the entry EAX per the audit); RET 4
//   if (AL(r) == 0) return r;
//   forward `rep movsd` x9: other+0x98 -> this+0x98;  *(this+0xC0) = *(other+0xC0);  *(this+0xC4) = *(other+0xC4);   (the two dwords are read after the block copy, in this order)
//   return r;
// Verified in the function lab (tests/lab/ZFRAME_vf111.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZFRAME_vf111(void* self, void* /*edx*/, void* other) {
    h2::callThis<uint32_t>(0x004B9680, self, other);
    const uint32_t r = h2::vcall<uint32_t>(other, 115, 0x200045u);
    if ((r & 0xFFu) == 0) return r;
    const uint8_t* s = static_cast<const uint8_t*>(other) + 0x98;
    uint8_t* d = static_cast<uint8_t*>(self) + 0x98;
    for (uint32_t n = 9; n != 0; --n) {                                    // rep movsd
        const uint32_t v = *reinterpret_cast<const volatile uint32_t*>(s);
        *reinterpret_cast<volatile uint32_t*>(d) = v;
        s += 4;
        d += 4;
    }
    h2::wr<uint32_t>(self, 0xC0, h2::rd<uint32_t>(other, 0xC0));
    h2::wr<uint32_t>(self, 0xC4, h2::rd<uint32_t>(other, 0xC4));
    return r;
}

} // namespace h2::impl
