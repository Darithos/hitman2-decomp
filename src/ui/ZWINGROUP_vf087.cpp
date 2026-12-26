// ZWINGROUP::vf087 -- 0x004B90B0 -- message handler: message 0x8000 asks the object (slot 171) for a flag and stores it in the message; every other message goes to the base handler.
//
//   uint32_t __thiscall ZWINGROUP_vf087(ZWINGROUP* this, uint32_t a1, void* a2);        // RET 8
//
// if ((uint16_t)a1 == 0x8000) {                          // CMP AX,0x8000: only the LOW WORD of a1 is compared
//     uint8_t al = this->vf171(a2);                       // virtual slot 171 (this->vtable + 0x2AC), one stack arg; only AL of its result is used
//     *(uint8_t*)((char*)a2 + 0x10) = al;                  // a single BYTE store, after the call
// } else {
//     0x0043E7D0(a1, a2);                                  // ZGEOM_vf087, __stdcall (RET 8, no ECX), FULL dword a1 and a2; its result is ignored
// }
// EAX = 0 on both paths (the original ends in `xor eax,eax` before RET 8): the function returns a full uint32_t 0.
// Verified in the function lab (tests/lab/ZWINGROUP_vf087.cpp). Not hooked into the game.
// 2026-11-18: 0x0043E7D0 is __thiscall. The original leaves ECX = this for it (never written before the call) and the callee uses it (0x0043E7D0 hands ECX on to 0x0043E820, which reads [ecx+0x10];
// 0x004704A0 hands it on to 0x0047C440). Read before as __stdcall without a receiver, with a mock that never looked at ECX (tools/audit_this_calls.py). Comments below that say
// `__stdcall` / `no ECX` for this callee are the old reading.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINGROUP_vf087(void* self, void* /*edx*/, uint32_t a1, void* a2) {
    if ((a1 & 0xFFFFu) == 0x8000u) {
        const uint32_t r = h2::vcall<uint32_t>(self, 171, a2);
        wr<uint8_t>(a2, 0x10, static_cast<uint8_t>(r));
        return 0u;
    }
    h2::callThis<uint32_t>(0x0043E7D0, self, a1, a2);
    return 0u;
}

} // namespace h2::impl
