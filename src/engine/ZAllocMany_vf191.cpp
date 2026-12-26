// ZAllocMany vtable slot 191 -- 0x0042C760 -- call GeomRefToPtr-like helper 0x00424330 on g_pSysInterface+0x98 with this->0x48, store the argument in this->0x14 when the result is non-zero.
//
//   uint32_t __thiscall ZAllocMany_vf191(ZAllocMany* this, uint32_t arg);     // RET 4
//
// eax = 0x00424330(g_pSysInterface->0x98 /*ECX*/, this->0x48);   // __thiscall, 1 stack arg
// if (eax != 0) this->0x14 = arg;
// return eax;
//
// Global read: 0x006A8C64 (g_pSysInterface, a pointer used unchecked). Callee-EAX: 0x00424330 is `mov ecx,[ecx+4]; jmp 0x00428470`, and 0x00428470 writes the full EAX on
// both of its paths, so the result of the call is the full EAX of the original at the ret (plain callThis, no thunk). Verified in the function lab (tests/lab/ZAllocMany_vf191.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZAllocMany_vf191(void* self, void* /*edx*/, uint32_t arg) {
    const uint32_t field48 = h2::rd<uint32_t>(self, 0x48);
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t eax = h2::callThis<uint32_t>(0x00424330, engine, field48);
    if (eax != 0) h2::wr<uint32_t>(self, 0x14, arg);
    return eax;
}

} // namespace h2::impl
