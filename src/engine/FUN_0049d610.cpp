// FUN_0049d610 -- 0x0049D610 -- vtable method (slot 32 of the event class with vtable 0x0064CDF8): read a value from a stream and reset the cached index fields.
//
//   uint32_t __thiscall FUN_0049d610(void* this, uint32_t a1, void* a2);   // RET 8; a1 is never read; EAX = the result of 0x005C1430
//
//   r = FUN_005c1430(a2);                       // call 0x005C1430 with ECX = a2 (the SECOND stack argument: after `push esi` it is [esp+0xC]), no stack argument, plain RET
//   this->0x7A = r;  this->0x7E = 0xFFFFFFFF;  this->0x82 (byte) = 0;
//   return r;
//
// EAX AT THE RET: the result of 0x005C1430 (`pop esi` leaves it). That callee ends every path with `mov eax,edx` (all of EAX), so a plain call is enough (no preload).
// Verified in the function lab (tests/lab/FUN_0049d610.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0049d610(void* self, void* /*edx*/, uint32_t /*a1*/, void* a2) {
    const uint32_t r = h2::callThis<uint32_t>(0x005C1430, a2);
    h2::wr<uint32_t>(self, 0x7A, r);
    h2::wr<uint32_t>(self, 0x7E, 0xFFFFFFFFu);
    h2::wr<uint8_t>(self, 0x82, 0);
    return r;
}

} // namespace h2::impl
