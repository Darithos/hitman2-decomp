// ZBloodSplatters vtable slot 130 -- 0x0044DBA0 -- copy c records of 24 bytes from `src` to this + 0x388 + a * 0x300.
//
//   uint32_t __thiscall ZBloodSplatters_vf130(ZBloodSplatters* this, uint32_t a, const void* src, uint32_t c);   // RET 12; EAX = a * 0x300 (32-bit wrap; the lea/shl result left in EAX)
//
// bytes = (c * 3) << 3;  dst = this + 0x388 + ((a * 3) << 8);  forward `rep movsd` (bytes >> 2 dwords) then `rep movsb` (bytes & 3: always 0 because bytes is a multiple of 8,
// kept anyway).  Explicit forward loops: an overlapping src/dst smears exactly like the string op.
// Verified in the function lab (tests/lab/ZBloodSplatters_vf130.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBloodSplatters_vf130(void* self, void* /*edx*/, uint32_t a, const void* src, uint32_t c) {
    const uint32_t bytes = (c * 3u) << 3;
    const uint32_t off = (a * 3u) << 8;
    const uint8_t* s = static_cast<const uint8_t*>(src);
    uint8_t* d = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + off + 0x388u));
    for (uint32_t n = bytes >> 2; n != 0; --n) {                           // rep movsd
        const uint32_t v = *reinterpret_cast<const volatile uint32_t*>(s);
        *reinterpret_cast<volatile uint32_t*>(d) = v;
        s += 4;
        d += 4;
    }
    for (uint32_t n = bytes & 3u; n != 0; --n) {                           // rep movsb
        const uint8_t v = *reinterpret_cast<const volatile uint8_t*>(s);
        *reinterpret_cast<volatile uint8_t*>(d) = v;
        ++s;
        ++d;
    }
    return off;
}

} // namespace h2::impl
