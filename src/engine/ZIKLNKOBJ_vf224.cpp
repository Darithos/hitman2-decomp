// ZIKLNKOBJ_vf224 -- 0x005F13C0 -- `xor eax,eax; ret`: returns 0 in all of EAX. `this` and the stack are untouched.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf224(void* this);   // RET
//   EAX = 0 (full)
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf224.cpp), full EAX and ESP balance of the `RET` compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZIKLNKOBJ_vf224(void* /*self*/, void* /*edx*/) {
    return 0u;
}

} // namespace h2::impl
