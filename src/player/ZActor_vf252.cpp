// ZActor::vf252 -- 0x0046AC80 -- true when the helper at 0x00471FA0 agrees, vf346() returns 2, and the float at this+0x686 is not below 1.0 (the constant at 0x0063B7E8).
//
//   bool __thiscall ZActor_vf252(ZActor* this);                                                       // RET; bool in AL
//
// if (!0x00471FA0(this)) return false;  if (this.vf346() != 2) return false;  return !(this->0x686 < K);       // K = the float at 0x0063B7E8; NaN counts as "not below"
// Verified in the function lab (tests/lab/ZActor_vf252.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZActor_vf252(void* self, void* /*edx*/) {
    if (!h2::callThis<bool>(0x00471FA0u, self)) return false;
    if (h2::vcall<int32_t>(self, 346) != 2) return false;
    const float v = rd<float>(self, 0x686);
    const float k = rd<float>(reinterpret_cast<const void*>(static_cast<uintptr_t>(0x0063B7E8u)), 0);
    return !(v < k);
}

} // namespace h2::impl
