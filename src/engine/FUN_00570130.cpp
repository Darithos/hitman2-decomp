// FUN_00570130 -- 0x00570130 -- levelcontrol_if.cpp (module guess): a virtual method (slot of the tables 0x0065D570 / 0x0065D5B8 / 0x0065D600 / 0x0065D648 ...;
// no direct caller): run the base 0x00584A70(this, a, b), resolve this->0x1C through 0x00424310 on the engine object (g_pSysInterface->0x98) and hand the result
// to 0x0042BDC0 on the object a->0x15.
//
//   uint32_t __thiscall FUN_00570130(void* this, void* a, uint32_t b);   // RET 8; ECX = this is handed straight to 0x00584A70 (`mov esi,ecx` after the pushes)
//
//   0x00584A70(this, a, b);                         // __thiscall RET 8; result dead
//   f = this->0x1C;  sys = g_pSysInterface;  o = a->0x15;          // all three read before the next call (o kept in EDI)
//   r = 0x00424310(sys->0x98, f);                   // `mov ecx,[ecx+4] ; jmp 0x004283E0` (RET 4): one stack argument, popped
//   return 0x0042BDC0(o, r);                        // __thiscall RET 4
//
// EAX: the result of 0x0042BDC0, which always ends in `mov eax,esi` (its ECX): all of EAX written, no preload needed.
// Verified in the function lab (tests/lab/FUN_00570130.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00570130(void* self, void* /*edx*/, void* a, uint32_t b) {
    h2::callThis<uint32_t>(0x00584A70, self, a, b);
    const uint32_t f = h2::rd<uint32_t>(self, 0x1C);
    void* const sys = h2::gp(0x006A8C64);
    void* const o = h2::rdp(a, 0x15);
    const uint32_t r = h2::callThis<uint32_t>(0x00424310, h2::rdp(sys, 0x98), f);
    return h2::callThis<uint32_t>(0x0042BDC0, o, r);
}

} // namespace h2::impl
