// ZIKLNKOBJ vtable slot 233 -- 0x00470530 -- returns 2 when the first argument is the constant 0x00472230 and the other three arguments are all zero, else 0.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf233(ZIKLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10; `this` is not used
//
// (The original also has a branch for a1 == 0 that can never be taken after the compare with 0x00472230.) Verified in the function lab
// (tests/lab/ZIKLNKOBJ_vf233.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf233(void* /*self*/, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    return (a1 == 0x00472230u && a2 == 0 && a3 == 0 && a4 == 0) ? 2u : 0u;
}

} // namespace h2::impl
