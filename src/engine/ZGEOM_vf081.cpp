// ZGEOM_vf081 -- 0x00484B70 -- does nothing: a bare `RET 4`. It never writes EAX, so EAX at return is the CALLER's EAX on entry.
//
//   uint32_t __thiscall ZGEOM_vf081(void* this, uint32_t a1);   // RET 4
//   EAX = the caller's EAX on entry (`entryEax`; the hook stub copies it into EDX)
// Verified in the function lab (tests/lab/ZGEOM_vf081.cpp), full EAX and ESP balance of the `RET 4` compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZGEOM_vf081(void* /*self*/, uint32_t entryEax, uint32_t /*a1*/) {
    return entryEax;
}

} // namespace h2::impl
