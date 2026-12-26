// ZAllocMany_vf170 -- 0x00422470 -- does nothing: a bare `RET 16`. It never writes EAX, so EAX at return is the CALLER's EAX on entry.
//
//   uint32_t __thiscall ZAllocMany_vf170(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 16
//   EAX = the caller's EAX on entry (`entryEax`; the hook stub copies it into EDX)
// Verified in the function lab (tests/lab/ZAllocMany_vf170.cpp), full EAX and ESP balance of the `RET 16` compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZAllocMany_vf170(void* /*self*/, uint32_t entryEax, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/) {
    return entryEax;
}

} // namespace h2::impl
