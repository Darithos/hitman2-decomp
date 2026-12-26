// ZHELPER::vf055 -- 0x00441DD0 -- forward up to four calls to `target`, gated by the bits 0x01, 0x08, 0x02 and 0x04 of the byte at this+0x18.
//
//   uint32_t __thiscall ZHELPER_vf055(ZHELPER* this, void* target, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10; RETURNS EAX (callers use it)
//
// if (this->0x18 & 1) target.vf105(a3, a4, a2);
// if (this->0x18 & 8) target.vf128(a3, a4, this->0x8 + 0x40);
// if (this->0x18 & 2) target.vf107(a3, a4, this->0x8 + 0x40);
// if (this->0x18 & 4) { w = {0.1f, 0.1f, (float)((double)this->0x34 * D)};  target.vf128(a3, a4, &w); }      // D = the double at 0x0063FCA8
// (the flag byte is re-read for every test; w is a 12-byte local of the original, only its address is passed; x87: the product is rounded to double
// precision before it is stored as a float.)
// EAX AUDIT: the original never touches EAX after a call, so it returns the result of the LAST of those calls that was made; when none is made (none of the
// bits 0x01 / 0x08 / 0x02 / 0x04 set) it never writes EAX at all and returns the CALLER's EAX (entryEax, the hook stub passes it in EDX).
// Verified in the function lab (tests/lab/ZHELPER_vf055.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHELPER_vf055(void* self, uint32_t entryEax, void* target, uint32_t a2, uint32_t a3, uint32_t a4) {
    uint32_t eax = entryEax;
    if ((rd<uint8_t>(self, 0x18) & 1u) != 0) eax = h2::vcall<uint32_t>(target, 105, a3, a4, a2);
    if ((rd<uint8_t>(self, 0x18) & 8u) != 0) eax = h2::vcall<uint32_t>(target, 128, a3, a4, reinterpret_cast<const void*>(static_cast<uintptr_t>(rd<uint32_t>(self, 0x8) + 0x40u)));
    if ((rd<uint8_t>(self, 0x18) & 2u) != 0) eax = h2::vcall<uint32_t>(target, 107, a3, a4, reinterpret_cast<const void*>(static_cast<uintptr_t>(rd<uint32_t>(self, 0x8) + 0x40u)));
    if ((rd<uint8_t>(self, 0x18) & 4u) != 0) {
        const double k = rd<double>(reinterpret_cast<const void*>(static_cast<uintptr_t>(0x0063FCA8u)), 0);
        float w[3];
        w[0] = 0.1f;
        w[1] = 0.1f;
        w[2] = static_cast<float>(static_cast<double>(rd<float>(self, 0x34)) * k);
        eax = h2::vcall<uint32_t>(target, 128, a3, a4, static_cast<const void*>(&w[0]));
    }
    return eax;
}

} // namespace h2::impl
