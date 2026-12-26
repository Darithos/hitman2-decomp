// ZCar::vf170 -- 0x00590280 -- vf204((this->0x103B != 1) as a bool).
//
//   uint32_t __thiscall ZCar_vf170(ZCar* this);                                                       // RET; RETURNS the result of the vf204 call (EAX passes straight through, callers use it)
//
// return this.vf204(this->0x103B != 1 ? 1 : 0);                      // unaligned dword field
// The original builds the bool in a stack dword that still holds the pushed ECX (= this) in its upper three bytes, so the argument dword is
// (this & 0xFFFFFF00) | flag; that is reproduced exactly. The vf204 call is the last instruction before the ret: its EAX is the function's result.
// Verified in the function lab (tests/lab/ZCar_vf170.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCar_vf170(void* self, void* /*edx*/) {
    const uint32_t flag = (rd<uint32_t>(self, 0x103B) != 1u) ? 1u : 0u;
    const uint32_t arg = (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) & 0xFFFFFF00u) | flag;
    return h2::vcall<uint32_t>(self, 204, arg);
}

} // namespace h2::impl
