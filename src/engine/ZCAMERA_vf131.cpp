// ZCAMERA vtable slot 131 -- 0x00430570 -- set the float at +0x5C when it changes, and raise the "dirty" flag 0x2 in the dword at +0x44.
//
//   uint32_t __thiscall ZCAMERA_vf131(ZCAMERA* this, float value);           // RET 4; the argument's raw bits are stored; RETURNS EAX (callers read it): see below
//
// The compare is an x87 compare of the old float against the argument: equal (including +0.0 == -0.0) does nothing; unequal or unordered (NaN) stores
// the raw 32 bits of the argument (a signalling NaN keeps its payload) and sets bit 0x2 of the dword at +0x44.
//
// EAX AT THE RET (ENTRY-EAX + x87 status): the compare is `fld [this+0x5C]; fcomp [arg]; fnstsw ax; test ah,0x44; jnp ret`.
//   equal (C3 set, C2 clear): the jump goes straight to the RET after `fnstsw ax`: EAX = (caller's EAX & 0xFFFF0000) | x87 status word
//                             (condition codes, TOP, sticky exception bits of the LIVE FPU) = `(entryEax & 0xFFFF0000) | ax`;
//   otherwise (less, greater, unordered): `mov eax,[esp+4]` before the stores: EAX = the argument's raw bits.
// `entryEax` is the caller's EAX (the hook stub copies it into EDX for functions whose 2nd parameter is named so). The status word is reproduced by running
// the same FLD / FCOMP / FNSTSW AX on the same FPU in an __asm block, so it is identical in the hooked game.
// Verified in the function lab (tests/lab/ZCAMERA_vf131.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCAMERA_vf131(void* self, uint32_t entryEax, uint32_t valueBits) {
    const void* const oldp = static_cast<const uint8_t*>(self) + 0x5C;
    uint32_t sw;
    __asm {
        mov   ecx, oldp
        fld   dword ptr [ecx]
        fcomp dword ptr [valueBits]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    const uint32_t cc = (sw >> 8) & 0x44u;                  // test ah,0x44 ; jnp: parity odd (exactly one of C3 / C2) = the equal case
    if (cc == 0x40u || cc == 0x04u) return (entryEax & 0xFFFF0000u) | (sw & 0xFFFFu);
    wr<uint32_t>(self, 0x5C, valueBits);
    wr<uint32_t>(self, 0x44, rd<uint32_t>(self, 0x44) | 0x2u);
    return valueBits;
}

} // namespace h2::impl
