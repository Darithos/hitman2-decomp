// ZItemWeapon vtable slot 191 -- 0x00476EC0 -- convert the argument through g_pSysInterface+0x98 with 0x00424310 (GeomPtrToRef) and store the result at this->0x92.
//
//   uint32_t __thiscall ZItemWeapon_vf191(ZItemWeapon* this, uint32_t a1);   // RET 4; EAX = the result of 0x00424310
//
// sys = [0x006A8C64];                                // g_pSysInterface (global POINTER, used unchecked)
// r = 0x00424310(sys->0x98 /*ECX*/, a1);             // __thiscall, 1 stack arg
// this->0x92 = r;                                    // a dword store at an unaligned offset (MOV [ESI+0x92],EAX)
// return r;                                          // EAX is still the callee's result
// Callee-EAX: 0x00424310 is `mov ecx,[ecx+4]; jmp 0x004283E0`; 0x004283E0 returns 0 (zero argument) or tail-jumps to 0x00428370, whose paths all end with EAX written
// (0, or a copy of EBX from 0x004282C0 / 0x004282F0 + 0x004282D0). tools/audit_callee_eax.py (leaky check) reports the whole chain as NOT leaky, so a plain callThis is enough.
// Global read: 0x006A8C64 (pointer; the test gives it a mock block).
// Verified in the function lab (tests/lab/ZItemWeapon_vf191.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemWeapon_vf191(void* self, void* /*edx*/, uint32_t a1) {
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424310, helper, a1);
    h2::wr<uint32_t>(self, 0x92, r);
    return r;
}

} // namespace h2::impl
