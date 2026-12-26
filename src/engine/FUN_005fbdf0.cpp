// FUN_005fbdf0 -- 0x005FBDF0 -- scalar deleting destructor (slot 0 of the class with vtable 0x006622A0): run the destructor body 0x005FBE10 and, when bit 0 of the flag argument is set,
// free the object. Returns this.
//
//   void* __thiscall FUN_005fbdf0(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX). No direct caller (vtable slot 0 at 0x006622A0 only).
//
//   0x005FBE10(this);                                 // __thiscall, no stack argument, plain RET (SEH frame inside; its result is not used)
//   if (flags & 1) 0x005F4400(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4`; its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/FUN_005fbdf0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005fbdf0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005FBE10, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl
