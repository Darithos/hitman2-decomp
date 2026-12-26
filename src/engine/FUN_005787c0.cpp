// FUN_005787c0 -- 0x005787C0 -- tracklnk_hm2_if.cpp (census r1225; referenced only by the pointer immediate at 0x00570C33, the interface's method registration;
// no direct caller): looks a geometry object up by the name at 0x00684EB4 through the engine, and hands its reference and the reference of [this+0x1C] to
// 0x00521550 (ECX = the first object).
//
//   uint32_t __thiscall FUN_005787c0(void* this, void* a1);      // RET 4; ECX read first (`mov esi,ecx`); a1 is never read (its slot is only popped)
//
//   o  = 0x00422270(ECX = [g_pSysInterface]+0x98);              // thiscall, plain RET, no stack argument (`lea eax,[ecx+0x1C4B] ; ret`)
//   local = 0;  o->vf34(0x00684EB4, &local);                    // [vtable+0x88]; receiver unknown slot 34 (whatever 0x00422270 returns); pops 2 (frame evidence:
//                                                               // `mov edx,[esp+8]` right after the call reads the local at its pre-push offset = 8 bytes popped)
//   r1 = 0x00424330(ECX = [g_pSysInterface]+0x98, local);       // thiscall RET 4 (mov ecx,[ecx+4] ; jmp 0x00428470)      -- global re-read
//   r2 = 0x00424310(ECX = [g_pSysInterface]+0x98, [this+0x1C]); // thiscall RET 4 (mov ecx,[ecx+4] ; jmp 0x004283E0)      -- [this+0x1C] read before the re-read
//   return 0x00521550(ECX = r1, r2);                            // thiscall RET 4 (mov ecx,[ecx+0x108C] ; jmp 0x005287C0: writes all of EAX on both paths)
//
// EAX AT THE RET: the result of 0x00521550 (its tail target 0x005287C0 ends `mov eax,[esi+0x20] ; inc eax ... ret 4` on both paths: all of EAX written).
// The vf34 result is not used. The local is the original's `push ecx` slot (4 bytes), zeroed before its address is passed.
// Globals: 0x006A8C64 (pointer, read 3 times, unchecked), address-of 0x00684EB4 (passed). Size 107.
// Verified in the function lab (tests/lab/FUN_005787c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005787c0(void* self, void* /*edx*/, uint32_t /*a1*/) {
    void* const o = h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
    uint32_t local = 0;
    h2::vcall<uint32_t>(o, 34, h2::gaddr(0x00684EB4), &local);
    const uint32_t r1 = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), local);
    const uint32_t f = h2::rd<uint32_t>(self, 0x1C);
    const uint32_t r2 = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), f);
    return h2::callThis<uint32_t>(0x00521550, (void*)(uintptr_t)r1, r2);
}

} // namespace h2::impl
