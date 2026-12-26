// FUN_00563db0 -- 0x00563DB0 -- scalar deleting destructor (zonscreendisplay.cpp; slot 0 of the class whose constructor stores vtable 0x0065D570, referenced only from that vtable's first
// dword 0x0065D570): run the destructor body 0x00563DD0 and, when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall FUN_00563db0(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00563DD0(this);                                 // __thiscall, no stack argument, plain RET (it is a store + tail jump thunk); its result is not used
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/FUN_00563db0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00563db0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00563DD0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
