// FUN_0058a0d0 -- 0x0058A0D0 -- tracklink_if.cpp (module guess; census r1225, no Ghidra function; referenced by the script method tables at 0x0065D570,
// 0x0065D5B8, 0x0065D600, 0x0065D648 (+8 more): no direct caller): asks the object at this+0x14 for two frame records (slot 33 fills them), then hands them
// with the three arguments and the float constants 50.0f (0x42480000) and -130.0f (0xC3020000) to its slot 214 and returns 1 when its byte result is
// non-zero, else 0.
//
//   uint32_t __thiscall FUN_0058a0d0(void* this, a1, a2, a3);   // ECX = this (read: `mov esi,ecx`), RET 0xC
//
//   if (a1 == 0) return 0;
//   uint8_t loc[0x30];   o = [this+0x14];  o->vf33(&loc[0xC], &loc[0]);
//   o = [this+0x14] (re-read);  return (uint8_t)o->vf214(a1, a2, a3, &loc[0xC], &loc[0], 0x42480000, 0xC3020000) != 0;
//
// EAX: 0 or 1 (`neg al ; sbb eax,eax ; neg eax`): all of EAX defined.
// Pop counts (frame evidence): slot 33 pops 8 (after it a3 / a2 are read at [esp+0x54] after 5 pushes = entry+0xC / entry+8, which holds only with both
// pushed dwords gone); slot 214 pops 0x1C (after it only pop edi / pop esi / add esp,0x30 / RET 0xC follow).
// receiver unknown slots 33 / 214: the object at this+0x14 (no stored vtable visible here).
// Frame: the 0x30-byte local area is passed by address uninitialised; slot 33 is expected to fill it (as in the original).
// Verified in tests/lab/FUN_0058a0d0.cpp. Size 102 (0x0058A0D0..0x0058A135). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0058a0d0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    if (a1 == 0) return 0u;
    uint8_t loc[0x30];
    h2::vcall<uint32_t>(h2::rdp(self, 0x14), 33, (void*)(loc + 0xC), (void*)loc);
    const uint32_t r = h2::vcall<uint32_t>(h2::rdp(self, 0x14), 214, a1, a2, a3, (void*)(loc + 0xC), (void*)loc, 0x42480000u, 0xC3020000u);
    return (r & 0xFFu) != 0u ? 1u : 0u;
}

} // namespace h2::impl
