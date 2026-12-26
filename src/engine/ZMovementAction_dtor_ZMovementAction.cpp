// ZMovementAction_dtor_ZMovementAction -- 0x0045B070 -- scalar deleting destructor of ZMovementAction (vtable slot 1 of 0x006467E0, data ref 0x006467E4): run the destructor body 0x0045B090 and,
// when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall ZMovementAction_dtor_ZMovementAction(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x0045B090(this);                                 // __thiscall, no stack argument, plain RET (it ends in `jmp 0x00457C00`); its result (the caller's EAX) is not used
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/ZMovementAction_dtor_ZMovementAction.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZMovementAction_dtor_ZMovementAction(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x0045B090, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
