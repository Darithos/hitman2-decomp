// ZPlayer_vf373 -- 0x0045B880 -- does nothing: a bare `RET 12`. It never writes EAX, so EAX at return is the CALLER's EAX on entry.
//
//   uint32_t __thiscall ZPlayer_vf373(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12
//   EAX = the caller's EAX on entry (`entryEax`; the hook stub copies it into EDX)
// Verified in the function lab (tests/lab/ZPlayer_vf373.cpp), full EAX and ESP balance of the `RET 12` compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZPlayer_vf373(void* /*self*/, uint32_t entryEax, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    return entryEax;
}

} // namespace h2::impl
