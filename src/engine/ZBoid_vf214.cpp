// ZBoid vtable slot 214 -- 0x004F6620 -- replace the stored value at +0x20D, keeping the count (+0x1C9) and the running total (+0x1CD) consistent.
//
//   uint32_t __thiscall ZBoid_vf214(ZBoid* this, uint32_t a1);               // RET 4
//
// old = this->+0x20D.  a1 != 0: if old == 0 then ++count else total -= old;  total += a1;  this->+0x20D = a1.
//                      a1 == 0: if old != 0 then --count, total -= old;  this->+0x20D = 0.
// EAX: on both paths the dword loaded from +0x20D at entry (`old`, also when it is 0) is still in EAX at the ret. Callers use it.
// Verified in the function lab (tests/lab/ZBoid_vf214.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBoid_vf214(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t old = rd<uint32_t>(self, 0x20D);
    if (a1 != 0) {
        if (old == 0) wr<uint32_t>(self, 0x1C9, rd<uint32_t>(self, 0x1C9) + 1);
        else wr<uint32_t>(self, 0x1CD, rd<uint32_t>(self, 0x1CD) - old);
        wr<uint32_t>(self, 0x1CD, rd<uint32_t>(self, 0x1CD) + a1);
        wr<uint32_t>(self, 0x20D, a1);
    } else {
        if (old != 0) {
            wr<uint32_t>(self, 0x1C9, rd<uint32_t>(self, 0x1C9) - 1);
            wr<uint32_t>(self, 0x1CD, rd<uint32_t>(self, 0x1CD) - old);
        }
        wr<uint32_t>(self, 0x20D, 0);
    }
    return old;
}

} // namespace h2::impl
