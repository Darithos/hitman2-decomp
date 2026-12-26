// ZPlayer vtable slot 338 ("CanDie") -- 0x0045C2D0 -- true when the global float 0x006AB614 equals the constant float 0x0063B7F0 (x87 compare).
//
//   bool-ish __thiscall ZPlayer_vf338(ZPlayer* this, uint32_t unused);       // RET 4; `this` and the argument are not used; EAX: see below
//
// fld [0x6AB614]; fcomp [0x63B7F0]; fnstsw ax; test ah,0x44; jnp L; xor al,al; ret   |   L: mov al,1; ret
// The parity test on C3/C2 makes AL = 1 exactly when the two floats compare EQUAL (C3 set, C2 clear); less, greater and unordered (NaN) give 0.
// EAX AT THE RET (entry-EAX + x87 status): only AL is written after `fnstsw ax`, so EAX = (caller EAX & 0xFFFF0000) | (x87 status word & 0xFF00) | AL.
// `entryEax` is the caller EAX (the hook stub copies it into EDX for functions whose 2nd parameter is named so). The compare is executed on the same FPU in an __asm block;
// the float bits are fetched through h2::g<uint32_t> (a raw dword, exactly what FLD m32 loads); 0x0063B7F0 is a .rdata constant (a real value in the lab, no fixture needed).
// Verified in the function lab (tests/lab/ZPlayer_vf338.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZPlayer_vf338(void* /*self*/, uint32_t entryEax, uint32_t /*unused*/) {
    const uint32_t gv = h2::g<uint32_t>(0x006AB614);
    const uint32_t kv = h2::g<uint32_t>(0x0063B7F0);
    uint32_t sw;
    __asm {
        fld   dword ptr [gv]
        fcomp dword ptr [kv]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    const uint32_t cc = (sw >> 8) & 0x44u;                  // test ah,0x44 ; jnp: parity odd = exactly one of C3 / C2 set
    const uint32_t al = (cc == 0x40u || cc == 0x04u) ? 1u : 0u;
    return (entryEax & 0xFFFF0000u) | (sw & 0xFF00u) | al;
}

} // namespace h2::impl
