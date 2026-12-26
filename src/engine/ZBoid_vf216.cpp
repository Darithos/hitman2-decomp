// ZBoid vtable slot 216 -- 0x004F6430 -- three-argument update of this's counters and last values, then a call of 0x00424330 on g_pSysInterface+0x98.
//
//   uint32_t __thiscall ZBoid_vf216(ZBoid* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12
//
// if (a3 != 0) {
//     if (this->0x1DD == 0) this->0x1C9++;              // inc dword
//     else                  this->0x1CD -= this->0x1DD; // sub dword
//     this->0x1DD = a3;
//     this->0x1CD = this->0x1CD + a3;
//     this->0x1E1 = a2;
//     eax = 0x00424330(g_pSysInterface->0x98 /*ECX*/, a1);  // __thiscall, 1 stack arg; the full EAX of the callee is the result
//     this->0x1E5 = eax;
//     return eax;
// } else {
//     eax = this->0x1DD;                               // the value loaded at entry stays in EAX
//     if (eax != 0) { this->0x1C9--; this->0x1CD -= eax; }
//     this->0x1DD = 0; this->0x1E5 = 0;
//     return eax;                                      // the OLD value of this->0x1DD
// }
//
// Callee-EAX: 0x00424330 writes the full EAX on every path (see ZAllocMany_vf191), so a plain callThis is exact. Global read: 0x006A8C64 (pointer, used unchecked).
// Verified in the function lab (tests/lab/ZBoid_vf216.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZBoid_vf216(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint32_t eax = h2::rd<uint32_t>(self, 0x1DD);
    if (a3 == 0) {
        if (eax != 0) {
            h2::wr<uint32_t>(self, 0x1C9, h2::rd<uint32_t>(self, 0x1C9) - 1u);
            h2::wr<uint32_t>(self, 0x1CD, h2::rd<uint32_t>(self, 0x1CD) - eax);
        }
        h2::wr<uint32_t>(self, 0x1DD, 0u);
        h2::wr<uint32_t>(self, 0x1E5, 0u);
        return eax;
    }
    if (eax == 0) h2::wr<uint32_t>(self, 0x1C9, h2::rd<uint32_t>(self, 0x1C9) + 1u);
    else          h2::wr<uint32_t>(self, 0x1CD, h2::rd<uint32_t>(self, 0x1CD) - eax);
    const uint32_t edx = h2::rd<uint32_t>(self, 0x1CD) + a3;
    h2::wr<uint32_t>(self, 0x1DD, a3);
    h2::wr<uint32_t>(self, 0x1CD, edx);
    h2::wr<uint32_t>(self, 0x1E1, a2);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    eax = h2::callThis<uint32_t>(0x00424330, engine, a1);
    h2::wr<uint32_t>(self, 0x1E5, eax);
    return eax;
}

} // namespace h2::impl
