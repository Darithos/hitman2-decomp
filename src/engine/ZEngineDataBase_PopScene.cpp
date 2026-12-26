// ZEngineDataBase::PopScene -- 0x0041CD00 -- walk the scene list embedded at this+0x18 and update the flag bytes of the entry it settles on.
//
//   uint32_t __thiscall ZEngineDataBase_PopScene(ZEngineDataBase* this);                             // RET; EAX is NOT void (see below)
//
// list = this + 0x18;  list.vf18(&cookie);  e = list.vf21(&cookie);  if (!e) return;
// loop: f = (uint8_t*)e + 4;
//   if (f[1]) { if (f[0]) { f[2] = 0; list.vf17(&cookie); return; }  break; }       // entry flagged "next" and already active -> step the list
//   e = list.vf21(&cookie);  if (!e) break;                                          // else keep walking; the last entry is the one used
// f[1] = 0; f[0] = 1; f[2] = 0;  this->0xBA9 = 1;  this->0x10 = 0;
// EAX at the ret (callers use it): the early exit and the "break" exits leave the LAST vf21 result `e` in EAX (0 when the walk ran off the end, the
// entry pointer when f[1] && !f[0]); the vf17 exit returns whatever vf17 returned. (The `list == nullptr` test can only fire for this == 0xFFFFFFE8:
// there the original would leave the caller's entry EAX, not reproducible; 0 here, never reached.)
// `cookie` is a 12-byte local of the original (only its address is passed). Verified in the function lab (tests/lab/ZEngineDataBase_PopScene.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_PopScene(void* self, void* /*edx*/) {
    uint8_t* const list = static_cast<uint8_t*>(self) + 0x18;
    if (list == nullptr) return 0;
    uint32_t cookie[3];
    h2::vcall<void>(list, 18, &cookie[0]);
    void* e = h2::vcall<void*>(list, 21, &cookie[0]);
    if (e == nullptr) return 0;                                        // EAX = e = 0
    uint8_t* f;
    for (;;) {
        f = static_cast<uint8_t*>(e) + 4;
        if (f[1] != 0) {
            if (f[0] == 0) break;
            f[2] = 0;
            return h2::vcall<uint32_t>(list, 17, &cookie[0]);          // EAX = vf17's result
        }
        e = h2::vcall<void*>(list, 21, &cookie[0]);
        if (e == nullptr) break;
    }
    f[1] = 0;
    f[0] = 1;
    f[2] = 0;
    wr<uint8_t>(self, 0xBA9, 1);
    wr<uint32_t>(self, 0x10, 0);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(e));     // EAX = the last vf21 result (0 or the entry the walk settled on)
}

} // namespace h2::impl
