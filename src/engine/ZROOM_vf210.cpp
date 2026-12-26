// ZROOM::vf210 -- 0x0044EB30 -- ask the object at this->0x9B (unaligned field) whether it takes `a` (vf10) and if so hand it over (vf15).
//
//   uint32_t __thiscall ZROOM_vf210(ZROOM* this, uint32_t a);                                         // RET 4; returns the EAX the original leaves (callers use it)
//
// o = this->0x9B;  if (!o) return;  if (o.vf10(a) == 0) return;  this->0x9B.vf15(a);          // the field is re-read before the second call
//
// EAX at the RET (audited; the second parameter is `entryEax`: the hook stub passes the caller's EAX at entry in EDX for this function):
//   this->0x9B == 0: EAX is never written -> the caller's EAX at entry (entryEax);
//   vf10 returned 0: 0 (the vf10 result);   otherwise the full result of the vf15 call.
// Verified in the function lab (tests/lab/ZROOM_vf210.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZROOM_vf210(void* self, uint32_t entryEax, uint32_t a) {
    void* obj = rdp(self, 0x9B);
    if (obj == nullptr) return entryEax;
    const uint32_t eax = h2::vcall<uint32_t>(obj, 10, a);
    if (eax == 0) return 0;
    obj = rdp(self, 0x9B);
    return h2::vcall<uint32_t>(obj, 15, a);
}

} // namespace h2::impl
