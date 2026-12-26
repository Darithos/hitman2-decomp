// FUN_004c0590 -- 0x004C0590 -- scalar deleting destructor (classinfo.h; listed in vtable data at 0x00650BDC, class vtable start not verified from a constructor, no direct caller): run the
// destructor body 0x004C05B0 and, when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall FUN_004c0590(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x004C05B0(this);                                 // __thiscall, no stack argument, plain RET (a tail-jump thunk to 0x004BB0F0); its result is not used
//   if (flags & 1) 0x0043EE40(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// The slot number is NOT used by this code (no virtual call here). Verified in the function lab (tests/lab/FUN_004c0590.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_004c0590(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004C05B0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return self;
}

} // namespace h2::impl
