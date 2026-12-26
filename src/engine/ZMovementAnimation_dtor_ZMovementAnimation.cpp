// ZMovementAnimation_dtor_ZMovementAnimation -- 0x0045B110 -- scalar deleting destructor (slot 1 of the class with vtable 0x00646840, `ZMovementAnimation`): run the destructor body 0x0045B130
// (the tail-jump thunk FUN_0045b130) and, when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall ZMovementAnimation_dtor_ZMovementAnimation(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x0045B130(this);                                  // __thiscall, no stack argument, plain RET (its result is not used: EAX is reloaded from ESI)
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// Convention from the asm (ECX moved to ESI, `test byte ptr [esp+8],1` = the flag argument, RET 4); the function is only reached through the vtable (data xref 0x00646844), so no direct caller.
// Verified in the function lab (tests/lab/ZMovementAnimation_dtor_ZMovementAnimation.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZMovementAnimation_dtor_ZMovementAnimation(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x0045B130, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
