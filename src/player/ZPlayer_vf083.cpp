// ZPlayer vtable slot 83 -- 0x0045C3D0 -- run the base handler 0x00480710, then call virtual slot 0 of every non-null entry of the "hands" array, in order.
//
//   uint32_t __thiscall ZPlayer_vf083(ZPlayer* this);                          // RET; EAX = the entry count as last read from this->dword[0x9B5]
//
// callThis(0x00480710, this);                                                 // __thiscall, RET 0 (ZLNKWHANDS' own handler); its result is overwritten
// eax = this->dword[0x9B5];  if (eax < 1) return eax;                         // unsigned: only a count of 0 leaves here (EAX = 0)
// for (i = 1; ; ) { o = this->dword[0x9B5 + 4*(i+1)]; if (o) o.vf0(); eax = this->dword[0x9B5]; ++i; if (!(i <= eax)) break; }     // unsigned compare, count RE-READ every pass
// return eax;
//
// The loop starts at this+0x9BD and runs `count` times, so it visits this+0x9BD .. this+0x9B9+4*count: exactly the entries vf205 visits, in the opposite order. The entry pointer is read
// right before each call, the count after each call. EAX at the RET is that last re-read of the count (`mov eax,[edi+0x9b5]` follows every call), so the slot-0 results never matter.
// Verified in the function lab (tests/lab/ZPlayer_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf083(void* self, void* /*edx*/) {
    h2::callThis<void>(0x00480710, self);
    uint32_t eax = rd<uint32_t>(self, 0x9B5);
    if (eax < 1u) return eax;
    uint32_t i = 1u;
    uint32_t p = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x9BDu;
    do {
        void* const o = rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0);
        if (o != nullptr) h2::vcall<void>(o, 0);
        eax = rd<uint32_t>(self, 0x9B5);
        ++i;
        p += 4u;
    } while (i <= eax);
    return eax;
}

} // namespace h2::impl
