// FUN_00496ed0 -- 0x00496ED0 -- cut-sequence "proxy" event handler: when the low word of `a` equals the word at this+0x72, convert this+0x6E through the engine object (0x00424310 on
// g_pSysInterface+0x98) and call slot 71 of the object at this+0x6E twice (first with the word at this+0x74 and the converted value, then with the word at this+0x72 and `b`).
//
//   uint32_t __thiscall FUN_00496ed0(void* this, uint32_t a, uint32_t b);       // RET 8; EAX = 0 (xor eax,eax) on every path
//
//   if ((uint16_t)a == [this+0x72] (word)) {
//       r = 0x00424310(sys->0x98, [this+0x6E]);                                  // __thiscall, 1 stack arg (`mov ecx,[ecx+4] ; jmp 0x004283E0`); result passed on as an argument
//       [[this+0x6E]].vf71([this+0x76], (uint16_t)[this+0x74], r);               // call [edx+0x11C] (0x11C/4 = 71), 3 stack args; [this+0x6E] and its vtable re-read for each call
//       [[this+0x6E]].vf71([this+0x76], (uint16_t)[this+0x72], b);
//   }
//   return 0;
//
// Callee-EAX: no call result reaches EAX (xor eax,eax before the ret); the vf71 results are ignored. No convention was confirmed from a caller (vtable slot only).
// Verified in the function lab (tests/lab/FUN_00496ed0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00496ed0(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    if (static_cast<uint16_t>(a) == h2::rd<uint16_t>(self, 0x72)) {
        const void* const o1 = h2::rdp(self, 0x6E);
        const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t r = h2::callThis<uint32_t>(0x00424310, helper, reinterpret_cast<uint32_t>(o1));
        const void* const o2 = h2::rdp(self, 0x6E);
        h2::vcall<uint32_t>(o2, 71, h2::rd<uint32_t>(self, 0x76), static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x74)), r);
        const void* const o3 = h2::rdp(self, 0x6E);
        h2::vcall<uint32_t>(o3, 71, h2::rd<uint32_t>(self, 0x76), static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x72)), b);
    }
    return 0u;
}

} // namespace h2::impl
