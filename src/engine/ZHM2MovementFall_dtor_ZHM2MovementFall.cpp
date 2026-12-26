// ZHM2MovementFall_dtor_ZHM2MovementFall -- 0x0052BB00 -- scalar deleting destructor of ZHM2MovementFall (a vtable slot): run the destructor body 0x0052BB20 and, when bit 0 of the flag
// argument is set, free the object. Returns this.
//
//   void* __thiscall ZHM2MovementFall_dtor_ZHM2MovementFall(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x0052BB20(this);                                 // __thiscall, no stack argument, plain RET (its result is not used)
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, `test byte [esp+8],1` = the first stack argument, `ret 4`).
// Verified in the function lab (tests/lab/ZHM2MovementFall_dtor_ZHM2MovementFall.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZHM2MovementFall_dtor_ZHM2MovementFall(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x0052BB20, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
