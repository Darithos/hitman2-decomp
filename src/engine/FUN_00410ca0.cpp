// FUN_00410ca0 -- 0x00410CA0 -- vtable method (slot 11 of the class with vtable 0x0063BBC8, same body in 0x0063BCC4 / 0x0063BCF8 / 0x0063BD2C / 0x0063BD68): returns the float constant
// at 0x0063B7F0 (0.0f in this exe) and ignores its one stack argument.
//
//   float __thiscall FUN_00410ca0(void* this, uint32_t a1);   // RET 4; result in ST0 (`fld dword ptr [0x0063B7F0]`), EAX untouched (a float function: callers read ST0)
//
// 0x0063B7F0 is an .rdata constant (read for real in the lab, no fixture). The original leaves EAX as the caller's EAX; a float-returning function is read through ST0 only.
// Verified in the function lab (tests/lab/FUN_00410ca0.cpp), ST0 compared and the x87 stack depth checked. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

float __fastcall FUN_00410ca0(void* /*self*/, void* /*edx*/, uint32_t /*a1*/) {
    return h2::g<float>(0x0063B7F0);
}

} // namespace h2::impl
