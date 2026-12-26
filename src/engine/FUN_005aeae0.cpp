// FUN_005aeae0 -- 0x005AEAE0 -- scalar deleting destructor (vtable slot 0 of the class at 0x0065EFB0, data reference 0x0065F020): run the destructor body 0x005ADE90 and, when bit 0 of the flag
// argument is set, free the object through the global allocator. Returns this.
//
//   void* __thiscall FUN_005aeae0(void* this, uint32_t flags);       // RET 4; vtable-only; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   0x005ADE90(this);                                  // __thiscall, no stack argument, plain RET (its result is dead; it is another function of this wave, FUN_005ade90)
//   if (flags & 1) {                                   // operator_delete inlined (same code as FUN_005ae7a0 / 0x005F4400):
//       a = [[0x006643CC]];                            // 0x006643CC (.rdata) holds the ADDRESS of the allocator global 0x006A8C58; the global is read once
//       if (a != 0) a->vf3(this);                      // `mov edx,[ecx] ; call [edx+0xC]`, ECX = a, one stack argument that the slot pops (the function does no `add esp` after it)
//       else        0x005A0D12(this);                  // CRT free: __cdecl, `push esi ; call ; add esp,4`
//   }
//   return this;
//
// Globals: 0x006A8C58 (read, a pointer; declared in the lab test as a pointer global). Verified in the function lab (tests/lab/FUN_005aeae0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall FUN_005aeae0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005ADE90, self);
    if (flags & 1u) {
        void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
        if (alloc) h2::vcall<uint32_t>(alloc, 3, self);
        else h2::callCdecl<uint32_t>(0x005A0D12, self);
    }
    return self;
}

} // namespace h2::impl
