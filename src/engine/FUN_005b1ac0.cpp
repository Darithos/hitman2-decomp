// FUN_005b1ac0 -- 0x005B1AC0 -- scalar deleting destructor (slot 0 of the class with vtable 0x0065F270): run the destructor body 0x005B1B00 and, when bit 0 of the flag argument is set,
// free the object through the global allocator. Returns this.
//
//   void* __thiscall FUN_005b1ac0(void* this, uint32_t flags);       // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   0x005B1B00(this);                                  // __thiscall, no stack argument, plain RET; it never writes EAX, but its result is dead here (EAX = this afterwards)
//   if (flags & 1) {                                   // `test byte ptr [esp+8],1`: bit 0 only; operator_delete inlined (same code as 0x005F4400):
//       a = [[0x006643CC]];                            // 0x006643CC (.rdata) holds the ADDRESS of the allocator global 0x006A8C58; the original reads the global once
//       if (a != 0) a->vf3(this);                      // call [vt+0xC], ECX = a, one stack argument (the slot pops it)
//       else        0x005A0D12(this);                  // CRT free: __cdecl, `push esi ; call ; add esp,4`
//   }
//   return this;
//
// Globals: 0x006A8C58 (read, a pointer; declared in the lab test as a pointer global). Verified in the function lab (tests/lab/FUN_005b1ac0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005b1ac0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005B1B00, self);
    if (flags & 1u) {
        void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
        if (alloc) h2::vcall<uint32_t>(alloc, 3, self);
        else h2::callCdecl<uint32_t>(0x005A0D12, self);
    }
    return self;
}

} // namespace h2::impl
