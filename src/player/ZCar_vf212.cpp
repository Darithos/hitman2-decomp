// ZCar vtable slot 212 -- 0x00591B30 -- set a smoothing factor from a float and store two raw argument dwords.
//
//   uint32_t __thiscall ZCar_vf212(ZCar* this, float a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = a2 (the raw argument dword, ALWAYS)
//
// if (a1 != 0.0f /* [0x0063B7F0]; NaN counts as different */) {
//     p = (float)(a1 * 0.05f /* [0x006412E4] */);                          // FLD a1 ; FMUL m32 ; FSTP m32 (x87 at the live precision control)
//     this->0x1024 = (float)callStd(0x004475A0, 10.0f /* 0x41200000 */, p);   // __stdcall, RET 8, float result in ST0 stored with FSTP m32
// }
// this->0x1028 = a2;   this->0x102C = a3;      (raw dwords, unaligned fields)
// return a2;                                   (`mov eax,[esp+0xc]` on both paths, before the stores; nothing writes EAX afterwards)
//
// The compare is `fld a1 ; fcomp [K] ; fnstsw ax ; test ah,0x44 ; jnp skip`: the jump is taken exactly when C3 is set and C2 clear (equal, +0 == -0). It and the
// product / the float result are executed with the same x87 instructions in __asm blocks, so rounding (24/53/64-bit precision control), NaN payloads and the FPU
// exception flags are those of the original. The arguments of 0x004475A0 are raw dwords: 10.0f first, then the product that FSTP wrote to the stack slot.
// Verified in the function lab (tests/lab/ZCar_vf212.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// fld a1 ; fcomp [0x0063B7F0] ; fnstsw ax   -> the x87 status word (C3 = bit 14, C2 = bit 10, C0 = bit 8)
__declspec(noinline) uint32_t ZCar_vf212_Compare(uint32_t a1) {
    uint32_t sw = 0;
    const uintptr_t k = 0x0063B7F0u;
    __asm {
        mov    edx, k
        fld    dword ptr [a1]
        fcomp  dword ptr [edx]
        fnstsw ax
        movzx  eax, ax
        mov    sw, eax
    }
    return sw;
}

// fld a1 ; fmul [0x006412E4] ; fstp p ; push 10.0f, p ; call 0x004475A0 (stdcall, float in ST0) ; fstp out    -> the raw bits of the float the callee returned
__declspec(noinline) uint32_t ZCar_vf212_Pow(uint32_t a1) {
    uint32_t prod = 0;
    uint32_t result = 0;
    const uintptr_t fn = h2::resolveCall(0x004475A0);
    const uintptr_t k = 0x006412E4u;
    __asm {
        mov   edx, k
        fld   dword ptr [a1]
        fmul  dword ptr [edx]
        fstp  dword ptr [prod]
        push  dword ptr [prod]
        push  0x41200000
        call  dword ptr [fn]
        fstp  dword ptr [result]
    }
    return result;
}
} // namespace

uint32_t __fastcall ZCar_vf212(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    const uint32_t sw = ZCar_vf212_Compare(a1);
    const uint32_t cc = (sw >> 8) & 0x44u;                  // test ah,0x44 ; jnp: parity odd (exactly one of C3 / C2) = the equal case
    if (!(cc == 0x40u || cc == 0x04u)) wr<uint32_t>(self, 0x1024, ZCar_vf212_Pow(a1));
    wr<uint32_t>(self, 0x1028, a2);
    wr<uint32_t>(self, 0x102C, a3);
    return a2;
}

} // namespace h2::impl
