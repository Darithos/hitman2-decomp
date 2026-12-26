// ZActionArbiter::vf142 -- 0x00462000 -- set dwords +4 and +8 of every entry of the embedded collection at this+0x40 to -1, then clear this->0x38.
//
//   uint32_t __thiscall ZActionArbiter_vf142(ZActionArbiter* this);                                   // RET; RETURNS the EAX the original leaves (always 0, see below)
//
// list = this + 0x40;  list.vf18(&cookie);  for (e = list.vf21(&cookie); e; e = list.vf21(&cookie)) { e->4 = -1;  e->8 = -1; }
// this->0x38 = 0;
// EAX at the ret = the result of the LAST vf21 call (the loop ends when it is 0, `test eax,eax / jz`), so a caller always sees 0. The only other way to the ret
// is `this+0x40 == 0` (this == 0xFFFFFFC0), which returns the caller's EAX untouched but then faults on the store to this+0x38: unreachable, not reproduced.
// (`cookie` is a 12-byte local of the original; only its address is passed.) Verified in the function lab (tests/lab/ZActionArbiter_vf142.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActionArbiter_vf142(void* self, void* /*edx*/) {
    uint8_t* const list = static_cast<uint8_t*>(self) + 0x40;
    uint32_t eax = 0;                                  // the last vf21 result (0 when the loop ends)
    if (list != nullptr) {
        uint32_t cookie[3];
        h2::vcall<void>(list, 18, &cookie[0]);
        void* e = h2::vcall<void*>(list, 21, &cookie[0]);
        while (e != nullptr) {
            wr<uint32_t>(e, 0x4, 0xFFFFFFFFu);
            wr<uint32_t>(e, 0x8, 0xFFFFFFFFu);
            e = h2::vcall<void*>(list, 21, &cookie[0]);
        }
        eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(e));
    }
    wr<uint32_t>(self, 0x38, 0);
    return eax;
}

} // namespace h2::impl
