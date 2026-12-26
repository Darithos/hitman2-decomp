// ZPianoWirePart vtable slot 87 -- 0x00505050 -- compare the low word of `a` with the words at +0x1D / +0x1F and update the flag byte at +0x18 according to the state dword at +0x19;
// no match: tail-jump to 0x0043E7D0 (ZGEOM_vf087).
//
//   uint32_t __thiscall ZPianoWirePart_vf087(ZPianoWirePart* this, uint32_t a, uint32_t b);       // RET 8 (own `ret 8` on the local paths, the jump target's RET 8 on the tail path)
//
//   s = *(uint32_t*)(this+0x19);
//   if ((uint16_t)a == *(uint16_t*)(this+0x1D)) {
//       if (s == 1 || s == 2) 0x00505040(this);                  // __thiscall, no args: `mov byte [ecx+0x18],1 ; ret` (does not touch EAX)
//       else if (s == 0)      *(uint8_t*)(this+0x18) = 0;        // (0x00505094)
//       return 0;                                                // xor eax,eax
//   }
//   if ((uint16_t)a == *(uint16_t*)(this+0x1F)) {
//       if (s == 0)           { 0x00505040(this); return 0; }    // EAX = s = 0 still (the callee leaves EAX alone)
//       if (s == 1 || s == 2) *(uint8_t*)(this+0x18) = 0;
//       return 0;
//   }
//   return 0x0043E7D0(a, b);                                     // __stdcall tail call (RET 8); the callee ends in `xor eax,eax` so it writes all of EAX
//
// EAX AT THE RET: 0 on every local path (checked: the `ret 8` after `call 0x505040` has EAX = s = 0), the callee's result (always 0) on the tail path.
// Verified in the function lab (tests/lab/ZPianoWirePart_vf087.cpp), full EAX compared. Not hooked into the game.
// 2026-11-18: 0x0043E7D0 is __thiscall. The original leaves ECX = this for it (untouched at the tail jump) and the callee uses it (0x0043E7D0 hands ECX on to 0x0043E820, which reads [ecx+0x10];
// 0x004704A0 hands it on to 0x0047C440). Read before as __stdcall without a receiver, with a mock that never looked at ECX (tools/audit_this_calls.py). Comments below that say
// `__stdcall` / `no ECX` for this callee are the old reading.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPianoWirePart_vf087(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    const uint16_t lo = static_cast<uint16_t>(a);
    if (lo == rd<uint16_t>(self, 0x1D)) {
        const uint32_t s = rd<uint32_t>(self, 0x19);
        if (s == 0) {
            wr<uint8_t>(self, 0x18, 0);
        } else if (s == 1 || s == 2) {
            h2::callThis<void>(0x00505040, self);
        }
        return 0u;
    }
    if (lo == rd<uint16_t>(self, 0x1F)) {
        const uint32_t s = rd<uint32_t>(self, 0x19);
        if (s == 0) {
            h2::callThis<void>(0x00505040, self);
        } else if (s == 1 || s == 2) {
            wr<uint8_t>(self, 0x18, 0);
        }
        return 0u;
    }
    return h2::callThis<uint32_t>(0x0043E7D0, self, a, b);
}

} // namespace h2::impl
