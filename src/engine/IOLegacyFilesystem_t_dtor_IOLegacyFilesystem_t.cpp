// IOLegacyFilesystem_t::~IOLegacyFilesystem_t -- 0x005B6220 -- scalar deleting destructor (data ref: slot 0 of the vtable at 0x0065F4B0; it resets the vtable pointer to the base class's table 0x0065F480) and,
// when bit 0 of the flag argument is set, free the object through the global allocator. Returns this.
//
//   void* __thiscall IOLegacyFilesystem_t_dtor(void* this, uint32_t flags);       // RET 4; EAX = this (`mov eax,esi` on every path, all of EAX)
//
//   [this] = 0x0065F480;                               // the vtable pointer is written BEFORE the flag test, on every path
//   if (flags & 1) {                                   // operator_delete inlined (same code as 0x005F4400):
//       a = [[0x006643CC]];                            // 0x006643CC (.rdata) holds the ADDRESS of the allocator global 0x006A8C58; the original reads that global once
//       if (a != 0) a->vf3(this);                      // call [vt+0xC], one stack argument (the slot pops it), ECX = a
//       else        0x005A0D12(this);                  // CRT free: __cdecl, `push esi ; call ; add esp,4`
//   }
//   return this;
//
// Only the flag byte's bit 0 is tested (`test byte ptr [esp+4],1`). Calling convention from the asm (ECX = this read first, `RET 4`); referenced from the vtable data only (no direct caller).
// Globals: 0x006A8C58 (read, a pointer; declared in the lab test as a pointer global). Verified in the function lab (tests/lab/IOLegacyFilesystem_t_dtor_IOLegacyFilesystem_t.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

void* __fastcall IOLegacyFilesystem_t_dtor_IOLegacyFilesystem_t(void* self, void* /*edx*/, uint32_t flags) {
    h2::wr<uint32_t>(self, 0, 0x0065F480u);
    if (flags & 1u) {
        void* const alloc = h2::gp(h2::g<uint32_t>(0x006643CC));
        if (alloc) h2::vcall<uint32_t>(alloc, 3, self);
        else h2::callCdecl<uint32_t>(0x005A0D12, self);
    }
    return self;
}

} // namespace h2::impl
