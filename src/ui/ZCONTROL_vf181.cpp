// ZCONTROL vtable slot 181 (also ZBUTTON / ZScrollbar / ZScrollArea / ZSlider) -- 0x004BF9A0 -- walk the child controls (this+0x54, linked through 0x005BB070) and apply the message
// selector a1 to each child: a flag-guarded "visible/enabled" update through the child's own slot 139, or a call of 0x004BF8D0.
//
//   uint32_t __thiscall ZCONTROL_vf181(ZCONTROL* this, uint32_t a1);     // RET 4; EAX = 1 when this[0x6C] == 0 (nothing to do), otherwise 0 (the loop ends on a zero result)
//
//   if (this[0x6C] == 0) return 1;                                       // `xor eax,eax; test edx,edx; setz al; test al,1; jnz`: EAX = 1 (full)
//   if (byte this[0x8B] != 0) {
//       ebx = 0xFFFF9988;                                                // default for every other selector
//       switch (a1) { case 1: ebx = this[0x8C]; case 2: ebx = this[0x98]; case 4: ebx = this[0x90]; case 8: ebx = this[0x94]; case 0x10: ebx = this[0xA0]; case 0x20: ebx = this[0x9C]; }
//                                                                        // byte table 0x004BFAC0 + dword table 0x004BFAA4: a1-1 in {0,1,3,7,15,31} select, ja 0x1F / others -> default
//       for (n = this[0x54]; 0x004347F0(n) != 0; n = 0x005BB070(n)) {    // 0x004347F0: RET 0, writes 0 or 1 into EAX on every path; 0x005BB070: next sibling, RET 0
//           if (0x005BDB40(n, 0x20002D) & 0xFF) {                        // __thiscall, RET 4, only AL is defined (tested as `test al,al`)
//               c = n[0x54];                                              // the object the node wraps
//               if (c[0x24] != 0x80) c.vf139(ebx);                        // slot 139 (+0x22C), 1 stack arg (RET 4), result ignored
//           } else 0x004BF8D0(this, a1, n);                              // RET 8 (ECX unused by the callee, passed as in the original)
//       }
//   } else {
//       for (n = this[0x54]; 0x004347F0(n) != 0; n = 0x005BB070(n)) 0x004BF8D0(this, a1, n);
//   }
//   return 0;                                                            // EAX = the zero result of the last 0x004347F0 (all its paths write EAX fully)
//
// Callee-EAX: 0x004347F0 writes the full EAX (xor eax,eax / mov eax,1) on every path, 0x005BB070 returns 0 or a pointer (full), and the results of 0x005BDB40 / vf139 / 0x004BF8D0 never reach
// EAX at the `ret`; so plain calls are enough. R2: no locals. No globals (0x005BB070 reads one inside the callee, mocked in the lab).
// Verified in the function lab (tests/lab/ZCONTROL_vf181.cpp): every jump-table target executes. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
}

uint32_t __fastcall ZCONTROL_vf181(void* self, void* /*edx*/, uint32_t a1) {
    if (h2::rd<uint32_t>(self, 0x6C) == 0) return 1u;
    uint32_t node;
    if (h2::rd<uint8_t>(self, 0x8B) != 0) {
        uint32_t ebx = 0xFFFF9988u;
        switch (a1) {
            case 0x01: ebx = h2::rd<uint32_t>(self, 0x8C); break;
            case 0x02: ebx = h2::rd<uint32_t>(self, 0x98); break;
            case 0x04: ebx = h2::rd<uint32_t>(self, 0x90); break;
            case 0x08: ebx = h2::rd<uint32_t>(self, 0x94); break;
            case 0x10: ebx = h2::rd<uint32_t>(self, 0xA0); break;
            case 0x20: ebx = h2::rd<uint32_t>(self, 0x9C); break;
            default: break;
        }
        node = h2::rd<uint32_t>(self, 0x54);
        while (h2::callThis<uint32_t>(0x004347F0, P(node)) != 0) {
            if ((h2::callThis<uint32_t>(0x005BDB40, P(node), 0x0020002Du) & 0xFFu) != 0) {
                void* const child = h2::rdp(P(node), 0x54);
                if (h2::rd<uint32_t>(child, 0x24) != 0x80u) h2::vcall<uint32_t>(child, 139, ebx);
            } else {
                h2::callThis<uint32_t>(0x004BF8D0, self, a1, node);
            }
            node = h2::callThis<uint32_t>(0x005BB070, P(node));
        }
        return 0u;
    }
    node = h2::rd<uint32_t>(self, 0x54);
    while (h2::callThis<uint32_t>(0x004347F0, P(node)) != 0) {
        h2::callThis<uint32_t>(0x004BF8D0, self, a1, node);
        node = h2::callThis<uint32_t>(0x005BB070, P(node));
    }
    return 0u;
}

} // namespace h2::impl
