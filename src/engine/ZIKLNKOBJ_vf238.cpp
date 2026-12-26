// ZIKLNKOBJ_vf238 -- 0x00471590 -- stores the byte 0 at this+0x136.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf238(void* this);   // RET
//
// EAX at return: EAX is never written: it is the CALLER's EAX on entry -> `entryEax`.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf238.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZIKLNKOBJ_vf238(void* self, uint32_t entryEax) {
    wr<uint8_t>(self, 0x136, static_cast<uint8_t>(0u));
    return entryEax;
}

} // namespace h2::impl
