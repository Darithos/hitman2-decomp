// FUN_004169d0 -- 0x004169D0 -- scalar-deleting destructor: run the body destructor 0x004169F0, then free `this` when bit 0 of the argument is set; returns this.
//
//   void* __thiscall FUN_004169d0(void* this, uint32_t flags);   // RET 4; EAX = this
//
//   0x004169F0(this)                  __thiscall, no stack args (397 bytes, SEH frame; result not used)
//   if (flags & 1) free(this)         0x004029D0, __cdecl, 1 arg (the caller pops with `add esp,4`); result not used
//   return this                       `mov eax,esi`: EAX = this on every path
//
// Convention: __thiscall (ECX saved in ESI, RET 4; held in the vtable data at 0x0063BED4: slot 0 of its class).
// Verified in the function lab (tests/lab/FUN_004169d0.cpp), both callees mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_004169d0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<void>(0x004169F0, self);
    if (flags & 1u) h2::callCdecl<void>(0x004029D0, reinterpret_cast<uint32_t>(self));
    return self;
}

} // namespace h2::impl
