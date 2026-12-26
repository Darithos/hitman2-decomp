// FUN_0058a060 -- 0x0058A060 -- tracklink_if.cpp (module guess; census r1225, no Ghidra function; referenced by the script method tables at 0x0065D570,
// 0x0065D5B8, 0x0065D600, 0x0065D648 (+8 more): no direct caller): asks the object at this+0x14 for two frame records (slot 33 fills them), then hands them
// with the five arguments to its slot 214 and returns that byte result zero-extended.
//
//   uint32_t __thiscall FUN_0058a060(void* this, a1, a2, a3, a4, a5);   // ECX = this (read: `mov esi,ecx`), RET 0x14
//
//   if (a1 == 0) return 0;
//   uint8_t loc[0x30];   o = [this+0x14];  o->vf33(&loc[0xC], &loc[0]);
//   o = [this+0x14] (re-read);  return (uint8_t)o->vf214(a1, a2, a3, &loc[0xC], &loc[0], a4, a5);
//
// EAX: 0 or the low byte of slot 214's result zero-extended (`movzx eax,al`): all of EAX defined.
// Pop counts (frame evidence): slot 33 pops 8 (after it the args are read at [esp+0x4C] = entry+0x14 = a5 and [esp+0x4C] again = a4 after one push, which
// holds only with both pushed dwords gone); slot 214 pops 0x1C (after it only pop edi / pop esi / add esp,0x30 / RET 0x14 follow: all 7 pushed dwords gone).
// receiver unknown slots 33 / 214: the object at this+0x14 (no stored vtable visible here).
// Frame: the 0x30-byte local area (the original's `sub esp,0x30`) is passed by address uninitialised; slot 33 is expected to fill it (reads
// uninitialised locals only if slot 33 does not: the original is the same there).
// Verified in tests/lab/FUN_0058a060.cpp. Size 99 (0x0058A060..0x0058A0C2). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0058a060(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    if (a1 == 0) return 0u;
    uint8_t loc[0x30];
    h2::vcall<uint32_t>(h2::rdp(self, 0x14), 33, (void*)(loc + 0xC), (void*)loc);
    const uint32_t r = h2::vcall<uint32_t>(h2::rdp(self, 0x14), 214, a1, a2, a3, (void*)(loc + 0xC), (void*)loc, a4, a5);
    return r & 0xFFu;
}

} // namespace h2::impl
