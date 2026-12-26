// ZLIST::vf133 -- 0x004453F0 -- let the helper at this->0x1C handle `value`; release it once it reports "no more".
//
//   uint32_t __thiscall ZLIST_vf133(ZLIST* this, uint32_t value);                                     // RET 4; returns the EAX the original leaves (callers use it)
//
// h = this->0x1C;  if (!h) return;
// if (!h.vf16(value)) return;                                                // only AL is tested
// if (this->0x1C.vf5() != 0) return;
// if (this->0x1C) this->0x1C.vf0(1);  this->0x1C = 0;                        // vf0(1) = destroy; the field is re-read before every call
//
// EAX at the RET (audited; the second parameter is `entryEax`: the hook stub passes the caller's EAX at entry in EDX for this function):
//   this->0x1C == 0 at the start: EAX is never written -> the caller's EAX at entry (entryEax);
//   vf16 reports 0 in AL: the FULL result of the vf16 call (upper bytes are whatever the callee left);
//   vf5 result non-zero: that result;
//   vf5 result 0: the full result of the vf0(1) call when this->0x1C is still non-null, else 0 (= the vf5 result).
// Verified in the function lab (tests/lab/ZLIST_vf133.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIST_vf133(void* self, uint32_t entryEax, uint32_t value) {
    void* obj = rdp(self, 0x1C);
    if (obj == nullptr) return entryEax;
    uint32_t eax = h2::vcall<uint32_t>(obj, 16, value);
    if ((eax & 0xFFu) == 0) return eax;                                // TEST AL,AL
    obj = rdp(self, 0x1C);
    eax = h2::vcall<uint32_t>(obj, 5);
    if (eax != 0) return eax;
    obj = rdp(self, 0x1C);
    if (obj != nullptr) eax = h2::vcall<uint32_t>(obj, 0, 1u);
    wr<uint32_t>(self, 0x1C, 0);
    return eax;
}

} // namespace h2::impl
