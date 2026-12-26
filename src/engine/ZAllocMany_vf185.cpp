// ZAllocMany_vf185 -- 0x00407130 -- does nothing: a bare `RET 8`. It never writes EAX, so EAX at return is the CALLER's EAX on entry.
//
//   uint32_t __thiscall ZAllocMany_vf185(void* this, uint32_t a1, uint32_t a2);   // RET 8
//   EAX = the caller's EAX on entry (`entryEax`; the hook stub copies it into EDX)
// Verified in the function lab (tests/lab/ZAllocMany_vf185.cpp), full EAX and ESP balance of the `RET 8` compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZAllocMany_vf185(void* /*self*/, uint32_t entryEax, uint32_t /*a1*/, uint32_t /*a2*/) {
    return entryEax;
}

} // namespace h2::impl
