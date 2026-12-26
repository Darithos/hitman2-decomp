// ZGATE::vf131 -- 0x0043A920 -- forward to the helper object at this->0x49 (unaligned field) and release it once it reports "no more".
//
//   uint32_t __thiscall ZGATE_vf131(ZGATE* this /*, EAX = caller's EAX*/, uint32_t a);               // RET 4; RETURNS EAX (callers read it): see below
//
// if (this->0x49) {
//     this->0x49.vf15(a);
//     if (this->0x49.vf5() == 0) { if (this->0x49) this->0x49.vf0(1);  this->0x49 = 0; }              // vf0(1) = destroy; the field is re-read before every call
// }
//
// EAX AT THE RET (ENTRY-EAX): nothing but the calls writes EAX.
//   this->0x49 == 0 at entry:                  the early RET never touches EAX: EAX = the caller's EAX = `entryEax` (the hook stub passes it in the 2nd parameter);
//   vf5() != 0:                                EAX = the vf5 result (non-zero);
//   vf5() == 0, field still set:               EAX = the vf0(1) result (the last call);
//   vf5() == 0, field cleared meanwhile:       EAX = 0 (the vf5 result).
// Verified in the function lab (tests/lab/ZGATE_vf131.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGATE_vf131(void* self, uint32_t entryEax, uint32_t a) {
    void* obj = rdp(self, 0x49);
    if (obj == nullptr) return entryEax;
    h2::vcall<void>(obj, 15, a);
    obj = rdp(self, 0x49);
    uint32_t r = h2::vcall<uint32_t>(obj, 5);
    if (r != 0) return r;
    obj = rdp(self, 0x49);
    if (obj != nullptr) r = h2::vcall<uint32_t>(obj, 0, 1u);
    wr<uint32_t>(self, 0x49, 0);
    return r;
}

} // namespace h2::impl
