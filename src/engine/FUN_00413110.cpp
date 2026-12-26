// FUN_00413110 -- 0x00413110 (called from 0x00412A96 with ECX = this, argument 0x3E99999A) -- store a float and its reciprocal-style companion:
//   this[0xBE] = a (raw dword);  this[0xC2] = K / (K - a)         (K = .rdata float 0x0063B7E8; the x87 ops run at the live precision control)
//   return a (the raw dword: `mov eax,[esp+4]` is the only EAX write)
//
//   uint32_t __thiscall FUN_00413110(void* this, uint32_t a);  // RET 4; EAX = the argument's bits (NOT void: FUN_00413140 returns it)
//
// The compute is an __asm FLD / FSUB / FDIVR / FSTP on the raw dwords (R7): same operand order as the original.
// Verified in the function lab (tests/lab/FUN_00413110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00413110(void* self, void* /*edx*/, uint32_t a) {
    const uint32_t k = h2::g<uint32_t>(0x0063B7E8);
    uint32_t r;
    h2::wr<uint32_t>(self, 0xBE, a);
    __asm {
        fld   dword ptr [k]
        fsub  dword ptr [a]
        fdivr dword ptr [k]
        fstp  dword ptr [r]
    }
    h2::wr<uint32_t>(self, 0xC2, r);
    return a;
}

} // namespace h2::impl
