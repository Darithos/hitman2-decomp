// FUN_00527e30 -- 0x00527E30 -- scalar deleting destructor of the class with vtable 0x006595C0 (ctor FUN_00527e00): run the destructor body 0x00527E50 and, when bit 0 of the flag argument is set,
// free the object. Returns this.
//
//   void* __thiscall FUN_00527e30(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00527E50(this);                                 // a 5-byte tail-jump thunk `jmp 0x005277D0` (__thiscall, no stack argument, plain RET); its result is not used
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4`; its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/FUN_00527e30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00527e30(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00527E50, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
