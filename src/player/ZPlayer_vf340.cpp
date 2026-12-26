// ZPlayer vtable slot 340 -- 0x0045C140 -- clear 0x4D dwords at this+0x444, increment the dword at this+0xB22, clear the byte at this+0xB0F.
//
//   uint32_t __thiscall ZPlayer_vf340(ZPlayer* this);              // plain RET; EAX = 0 (xor eax,eax before the `rep stosd`, never changed afterwards)
//
// `rep stosd` with EAX = 0, ECX = 0x4D, EDI = this+0x444 (77 dwords = 308 bytes, up to this+0x578); ++*(uint32_t*)(this+0xB22) (unaligned, wraps); *(uint8_t*)(this+0xB0F) = 0.
// Verified in the function lab (tests/lab/ZPlayer_vf340.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf340(void* self, void* /*edx*/) {
    uint8_t* d = static_cast<uint8_t*>(self) + 0x444;
    for (uint32_t n = 0x4D; n != 0; --n) {                     // rep stosd
        *reinterpret_cast<volatile uint32_t*>(d) = 0;
        d += 4;
    }
    h2::wr<uint32_t>(self, 0xB22, h2::rd<uint32_t>(self, 0xB22) + 1u);
    h2::wr<uint8_t>(self, 0xB0F, 0);
    return 0u;
}

} // namespace h2::impl
