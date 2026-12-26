// FUN_005988f0 -- 0x005988F0 -- CMoveAlongPath speed-profile setter (a1 = a float), the sibling of 0x005988B0 with other constants:
//   v = (a1 == 0.0f) ? 80.0f : a1 ; this->0x00598A20(25000.0f, 2000.0f, v).
//
//   uint32_t __thiscall FUN_005988f0(void* this, float a1);   // RET 4; EAX = the result of 0x00598A20
//
//   push ecx ; fld [esp+8](a1) ; mov eax,[esp+8] ; fcomp [0x0063B7F0](0.0f) ; mov [esp],eax ; fnstsw ax ; test ah,0x44 ; jp keep ; mov [esp],0x42A00000(80.0f) ;
//   keep: mov edx,[esp] ; push edx ; push 0x44FA0000(2000.0f) ; push 0x46C35000(25000.0f) ; call 0x00598A20 (thiscall, ECX = this, three stack args, RET 12) ; pop ecx ; ret 4
//
// See 0x005988B0 for the parity logic. EAX = the callee's result (0x00598A20 starts with `mov eax,[esp+0xC]`, a plain call suffices). Direct caller: 0x00597EBA (FUN_00597e80), 0x00598796.
// Verified in the function lab (tests/lab/FUN_005988f0.cpp, 0x00598A20 mocked). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005988f0(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t kv = h2::g<uint32_t>(0x0063B7F0);
    uint32_t sw;
    __asm {
        fld    dword ptr [a1]
        fcomp  dword ptr [kv]
        fnstsw ax
        movzx  eax, ax
        mov    sw, eax
    }
    const uint32_t cc = (sw >> 8) & 0x44u;
    uint32_t v = a1;
    if (cc == 0x40u || cc == 0x04u) v = 0x42A00000u;          // jp not taken: odd parity
    return h2::callThis<uint32_t>(0x00598A20, self, 0x46C35000u, 0x44FA0000u, v);
}

} // namespace h2::impl
