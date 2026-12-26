// ZScrollbar::vf206 -- 0x004C0150 -- add x to the position at this->0xBC (floored at K1, capped at this->0xC0) and vf205(); nothing happens when x == K1.
//
//   uint32_t __thiscall ZScrollbar_vf206(ZScrollbar* this, uint32_t xBits);                            // RET 4; RETURNS EAX (callers read it): see below
//                                                                                                       // (the float argument is taken as raw bits)
//
// K1 = the float at 0x0063B7F0;   if (x == K1) return;
// sum = x + this->0xBC;  this->0xBC = (float)sum;  if (sum < K1) this->0xBC = 0;                          // the compare uses the unrounded sum
// if ((double)(int32_t)this->0xC0 < (double)this->0xBC) this->0xBC = (float)(int32_t)this->0xC0;
// return this.vf205();
//
// EAX AT THE RET (ENTRY-EAX + x87 status; the audit tool saw only the `call`):
//   x == K1  : the compare is `fld [arg]; fcomp [K1]; fnstsw ax; test ah,0x44; jnp ret` and the jump goes straight to the RET: EAX = (caller's EAX & 0xFFFF0000)
//              | x87 status word (condition codes, TOP, sticky exception bits of the LIVE FPU) = `(entryEax & 0xFFFF0000) | ax`;
//   otherwise: the result of the vf205 call, passed straight through (both calls are the last instruction before their RET).
// `entryEax` is the caller's EAX (the hook stub copies it into EDX for functions whose 2nd parameter is named so). The status word is reproduced by running
// the same FLD / FCOMP / FNSTSW AX on the same FPU in an __asm block (first thing in the function, as in the original), so it is identical in the hooked game.
// Verified in the function lab (tests/lab/ZScrollbar_vf206.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZScrollbar_vf206(void* self, uint32_t entryEax, uint32_t xBits) {
    uint32_t sw = 0;                                  // AX after `fnstsw ax`
    __asm {
        fld   dword ptr [xBits]
        fcomp dword ptr ds:[0x0063B7F0]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    const uint32_t t = (sw >> 8) & 0x44u;             // test ah,0x44 ; jnp -> exactly one of C3 / C2 set (parity odd)
    if (t == 0x04u || t == 0x40u) return (entryEax & 0xFFFF0000u) | (sw & 0xFFFFu);
    float x;
    memcpy(&x, &xBits, 4);
    const float k1 = rd<float>(reinterpret_cast<const void*>(static_cast<uintptr_t>(0x0063B7F0u)), 0);
    const double sum = static_cast<double>(x) + static_cast<double>(rd<float>(self, 0xBC));
    wr<float>(self, 0xBC, static_cast<float>(sum));
    if (sum < static_cast<double>(k1)) wr<uint32_t>(self, 0xBC, 0);
    const double n = static_cast<double>(rd<int32_t>(self, 0xC0));
    const float f = rd<float>(self, 0xBC);
    if (n < static_cast<double>(f)) wr<float>(self, 0xBC, static_cast<float>(n));
    return h2::vcall<uint32_t>(self, 205);
}

} // namespace h2::impl
