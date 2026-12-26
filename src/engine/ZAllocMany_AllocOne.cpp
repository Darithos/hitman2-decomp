// ZAllocMany_AllocOne -- 0x00460370 -- pop one clone off the free list: `VerifyClones()`, then if the count at this+0x60 is positive, resolve the last reference of the array at [this+0x68] through the
// engine object ([g_pSysInterface+0x98], `GeomRefToPtr`) and decrement the count. Returns the resolved pointer, or 0 when the list is empty.
// Called by Duplicate 0x0046041E and DuplicateInit 0x0046046E.
//
//   uint32_t __thiscall ZAllocMany_AllocOne(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0xC (the three arguments are not used); EAX = 0, or the result of 0x00424330 (all of EAX)
//
//   0x00404C80(this);                                   // VerifyClones: a bare `ret`, __thiscall, no stack argument; its result is dead
//   n = *(int*)(this + 0x60);
//   if (n <= 0) return 0;                               // `jle` (signed), `xor eax,eax`
//   ref = ((uint32_t*)[this + 0x68])[n - 1];            // mov edx,[ecx+eax*4-4]
//   sys = [0x006A8C64] ; eng = sys.p[+0x98]
//   r = 0x00424330(eng, ref);                           // __thiscall, one stack argument (`jmp 0x00428470`, RET 4); EAX at the call = sys
//   *(int*)(this + 0x60) -= 1;                          // `dec dword [esi+0x60]` RE-READS the count after the call
//   return r;
//
// Callee-EAX: 0x00424330 jumps to 0x00428470, whose first instruction is `mov eax,[esp+4]` and which returns with EAX written on both its paths (the loaded field, or the zero tested by
// `test eax,eax`): it cannot leave the caller's EAX. A plain call is enough. 0x00404C80 is a bare `ret`, its EAX is overwritten by `mov eax,[esi+0x60]`.
// Global read: 0x006A8C64 (g_pSysInterface, a pointer).
// Verified in the function lab (tests/lab/ZAllocMany_AllocOne.cpp), both callees mocked (the 0x00424330 mock rewrites the count in some cases). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZAllocMany_AllocOne(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    h2::callThis<uint32_t>(0x00404C80, self);
    const int32_t n = h2::rd<int32_t>(self, 0x60);
    if (n <= 0) return 0u;
    void* const arr = h2::rdp(self, 0x68);
    const uint32_t ref = h2::rd<uint32_t>(arr, static_cast<uintptr_t>(static_cast<uint32_t>(n) * 4u - 4u));
    void* const sys = h2::gp(0x006A8C64);
    void* const eng = h2::rdp(sys, 0x98);
    const uint32_t r = h2::callThis<uint32_t>(0x00424330, eng, ref);
    h2::wr<int32_t>(self, 0x60, h2::rd<int32_t>(self, 0x60) - 1);
    return r;
}

} // namespace h2::impl
