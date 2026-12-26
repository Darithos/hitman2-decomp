// FUN_00571040 -- 0x00571040 -- tracklnk_hm2_if.cpp (module guess; census r1225, no Ghidra function; referenced only by the pointer immediate at 0x00570A3A,
// the interface's method registration; no direct caller): when flag 0x1000 of [[[this+0x1C]+8]+0x3C] is set, looks up a value by the name at 0x00684B74
// through the engine object of g_pSysInterface (0x006A8C64), resolves it to an object with 0x00424330 and, if one exists, calls 0x0042DD40 on it with
// [this+0x1C].
//
//   uint32_t __thiscall FUN_00571040(void* this, uint32_t arg);   // ECX = this (read: `mov esi,ecx`), RET 4 (arg not read)
//
//   f = [[[this+0x1C]+8]+0x3C];  if (!(f & 0x1000)) return f;
//   o = 0x00422270([sys+0x98]);  uint32_t v = 0;  o->vf34(0x00684B74, &v);
//   r = 0x00424330([sys+0x98] (sys re-read), v);  if (!r) return 0;  return 0x0042DD40(r, [this+0x1C]);
//
// Callees: 0x00422270 thiscall, no args (`lea eax,[ecx+0x1C4B] ; ret`); 0x00424330 thiscall, 1 arg (`mov ecx,[ecx+4] ; jmp 0x00428470`, which ends in
// RET 4 on both paths; the .calls.txt `RET []` is that tail jump); 0x0042DD40 thiscall RET 4, writes EAX in its first instruction.
// Slot 34 (+0x88) pops 8: frame evidence: after it `mov edx,[esp+4]` reads the local v (pushed `push ecx` slot at entry-4) with ESP = entry-8, so both
// pushed dwords are gone. receiver unknown slot 34: the object 0x00422270 returns (engine object + 0x1C4B).
// EAX: f (flag clear), 0, or 0x0042DD40's result. The argument slot is not read; v is the original's `push ecx` local (initialised to 0 before slot 34).
// Globals: 0x006A8C64 (read twice, pointer); the ADDRESS 0x00684B74 is passed.
// Verified in tests/lab/FUN_00571040.cpp. Size 104 (0x00571040..0x005710A7). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00571040(void* self, void* /*edx*/, uint32_t /*arg*/) {
    const uint32_t f = h2::rd<uint32_t>(h2::rdp(h2::rdp(self, 0x1C), 8), 0x3C);
    if ((f & 0x1000u) == 0) return f;
    void* const o = (void*)(uintptr_t)h2::callThis<uint32_t>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
    uint32_t v = 0;
    h2::vcall<uint32_t>(o, 34, h2::gaddr(0x00684B74), (void*)&v);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), v);
    if (r == 0) return 0u;
    return h2::callThis<uint32_t>(0x0042DD40, (void*)(uintptr_t)r, h2::rdp(self, 0x1C));
}

} // namespace h2::impl
