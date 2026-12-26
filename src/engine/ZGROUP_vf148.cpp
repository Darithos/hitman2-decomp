// ZGROUP::vf148 -- 0x0043F2F0 -- forward to the helper object at this->0x44 and release it once it reports "no more".
//
//   uint32_t __thiscall ZGROUP_vf148(ZGROUP* this, uint32_t a);                                      // RET 4; returns the EAX the original leaves (callers use it)
//
// if (this->0x44) {
//     this->0x44.vf15(a);
//     if (this->0x44.vf5() == 0) { if (this->0x44) this->0x44.vf0(1);  this->0x44 = 0; }     // vf0(1) = destroy
// }
// this->0x44 is re-read before every call, like the original. Verified in the function lab (tests/lab/ZGROUP_vf148.cpp). Not hooked into the game.
//
// EAX at the RET (audited; the second parameter is `entryEax`: the hook stub passes the caller's EAX at entry in EDX for this function):
//   this->0x44 == 0 at the start: EAX is never written -> the caller's EAX at entry (entryEax);
//   vf5 result non-zero: that result (the vf15 result is overwritten);
//   vf5 result 0: the full result of the vf0(1) call (destroy) when this->0x44 is still non-null, else 0 (= the vf5 result).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_vf148(void* self, uint32_t entryEax, uint32_t a) {
    void* obj = rdp(self, 0x44);
    if (obj == nullptr) return entryEax;
    h2::vcall<void>(obj, 15, a);
    obj = rdp(self, 0x44);
    uint32_t eax = h2::vcall<uint32_t>(obj, 5);
    if (eax != 0) return eax;
    obj = rdp(self, 0x44);
    if (obj != nullptr) eax = h2::vcall<uint32_t>(obj, 0, 1u);
    wr<uint32_t>(self, 0x44, 0);
    return eax;
}

} // namespace h2::impl
