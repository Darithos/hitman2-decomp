// FUN_00495f20 -- 0x00495F20 -- cut-sequence character-sound event reset: copy the dword at g_pSysInterface+0x38 into this+0x7A (skipped when the two addresses coincide) and, when the object at
// g_pSysInterface+0x189C is set, clear this+0x8A and this+0x96 and store this+0x8E (float) * 0.0 (the .rdata float 0x0063B7F0) into this+0x92.
//
//   uint32_t __thiscall FUN_00495f20(void* this, uint32_t a1, uint32_t a2);     // RET 8 (two stack arguments, not read); EAX = 0 (`xor eax,eax`) on every path
//
//   if (this+0x7A != sys+0x38) [this+0x7A] = [sys+0x38];            // the address compare is real (an aliasing test; never equal in the game, driven in the lab with `this` inside the sys block)
//   if ([sys2+0x189C] != 0) {                                       // the global is read twice (2 x `mov reg,[0x006A8C64]`); only the dword value is tested
//       st0 = fld [this+0x8E];  [this+0x8A] = 0;  st0 *= [0x0063B7F0] (= 0.0f);  [this+0x96] (byte) = 0;  [this+0x92] = fstp(st0);
//   }
//   return 0;
//
// x87: the load / multiply / store stay real x87 instructions in an __asm block (the product keeps the NaN / sign behaviour of the original: a NaN or infinite this+0x8E gives a NaN,
// a negative one gives -0.0). The constant is read from .rdata inside the asm block (a real constant, never written). Callee-EAX: no calls.
// Verified in the function lab (tests/lab/FUN_00495f20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00495f20(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    uint8_t* const src = static_cast<uint8_t*>(h2::gp(0x006A8C64)) + 0x38;
    uint8_t* const dst = static_cast<uint8_t*>(self) + 0x7A;
    if (dst != src) h2::wr<uint32_t>(self, 0x7A, h2::rd<uint32_t>(src, 0));
    if (h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x189C) != 0u) {
        uint8_t* const p = static_cast<uint8_t*>(self);
        __asm {
            mov  ecx, p
            fld  dword ptr [ecx + 0x8E]
            mov  dword ptr [ecx + 0x8A], 0
            fmul dword ptr ds:[0x0063B7F0]
            mov  byte ptr [ecx + 0x96], 0
            fstp dword ptr [ecx + 0x92]
        }
    }
    return 0u;
}

} // namespace h2::impl
