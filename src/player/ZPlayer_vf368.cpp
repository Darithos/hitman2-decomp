// ZPlayer::vf368 -- 0x0045EC20 -- fetch an object with vf369 and pass it, with its ratio of two ints as a float, to vf140.
//
//   uint32_t __thiscall ZPlayer_vf368(ZPlayer* this, uint32_t a);                                     // RET 4; EAX: 0 when vf369 returned null, else the vf140 result
//
// if ((this->0x440 & 3) == 0) a = 0;
// uint32_t local = 0;  o = this.vf369(&local);  if (!o) return;
// this.vf140(o, a, (float)((double)o->0x5C / (double)o->0x6C), 0, local);        // (int32 / int32 via FILD + FIDIV; result stored as a float)
//
// EAX AT THE RET (2026-10-11; it was `void`, the original leaves a value that callers may read): the null path leaves EAX = the vf369 result = 0 (`TEST EAX,EAX ; JZ`), the other path
// ends with `CALL [EDX+0x230]` (vf140) followed by POPs only, so EAX = the full result of vf140. vf140 (0x0047E090) writes EAX itself on every path (MOV EAX,[ESP+4] first), so
// it does not depend on the EAX at its entry and a plain C++ call reads it faithfully. The FILD / FIDIV / FSTP do not touch EAX.
// Verified in the function lab (tests/lab/ZPlayer_vf368.cpp, full EAX compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf368(void* self, void* /*edx*/, uint32_t a) {
    if ((rd<uint8_t>(self, 0x440) & 3u) == 0) a = 0;
    uint32_t local = 0;
    void* const obj = h2::vcall<void*>(self, 369, &local);
    if (obj == nullptr) return 0u;                                          // EAX = the vf369 result, which is exactly 0 here
    const float ratio = static_cast<float>(static_cast<double>(rd<int32_t>(obj, 0x5C)) / static_cast<double>(rd<int32_t>(obj, 0x6C)));
    return h2::vcall<uint32_t>(self, 140, obj, a, ratio, 0u, local);       // the result of the last call stays in EAX
}

} // namespace h2::impl
