// FUN_005b5cf0 -- 0x005B5CF0 -- scalar deleting destructor (slot 0 of the class with vtable 0x0065F3E0) whose destructor body is inlined: reset the vtable pointer, then, when bit 0 of the
// flag argument is set, free the object through the global allocator. Returns this.
//
//   void* __thiscall FUN_005b5cf0(void* this, uint32_t flags);       // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX); only a vtable slot refers to it (no direct caller)
//
//   [this] = 0x0065F3E0;                               // the original tests the flag first (`test byte [esp+4],1`) but stores before the branch: the store always happens
//   if (flags & 1) {                                   // operator_delete inlined (same code as 0x005F4400 / FUN_005ae7a0):
//       a = [[0x006643CC]];                            // 0x006643CC (.rdata) holds the ADDRESS of the allocator global 0x006A8C58; the original reads the global once
//       if (a != 0) a->vf3(this);                      // call [vt+0xC], one stack argument (the slot pops it: RET 4), ECX = a; result dead
//       else        0x005A0D12(this);                  // CRT free: __cdecl, `push esi ; call ; add esp,4`; result dead
//   }
//   return this;
//
// Globals: 0x006A8C58 (read, a pointer; declared in the lab test as a pointer global). Verified in the function lab (tests/lab/FUN_005b5cf0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_005b5cf0(void* self, void* /*edx*/, uint32_t flags) {
    h2::wr<uint32_t>(self, 0, 0x0065F3E0u);
    if (flags & 1u) {
        void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
        if (alloc) h2::vcall<uint32_t>(alloc, 3, self);
        else h2::callCdecl<uint32_t>(0x005A0D12, self);
    }
    return self;
}

} // namespace h2::impl
